/* ===================== 3D device viewer ===================== */
const viewer=(()=>{
  const T=window.THREE;
  const host=document.getElementById('viewport');
  const canvas=document.getElementById('glcanvas');
  const sheet=document.getElementById('vpSheet');
  const tip=document.getElementById('vpTip');
  const noop={select(){},clear(){},toggleSpin(){},reset(){},standUp(){}};
  if(!T||!window.KALLISTI_MODEL){ host.insertAdjacentHTML('beforeend','<p class="vp-err">3D viewer unavailable — WebGL could not start in this browser.</p>'); return noop; }

  const MODEL=window.KALLISTI_MODEL, parts=MODEL.manifest;
  const raw=atob(window.KALLISTI_BIN), u8=new Uint8Array(raw.length);
  for(let i=0;i<raw.length;i++) u8[i]=raw.charCodeAt(i);
  const bin=u8.buffer;
  const reduced=window.matchMedia('(prefers-reduced-motion: reduce)').matches;

  let renderer;
  try{ renderer=new T.WebGLRenderer({canvas,antialias:true,alpha:true,powerPreference:'high-performance'}); }
  catch(err){ host.insertAdjacentHTML('beforeend','<p class="vp-err">3D viewer unavailable — WebGL is disabled in this browser.</p>'); return noop; }
  renderer.setPixelRatio(Math.min(window.devicePixelRatio||1,2));
  renderer.toneMapping=T.ACESFilmicToneMapping;
  renderer.toneMappingExposure=1.02;
  renderer.outputColorSpace=T.SRGBColorSpace;

  const scene=new T.Scene();
  const pmrem=new T.PMREMGenerator(renderer);
  try{ scene.environment=pmrem.fromScene(new window.RoomEnvironment(),0.05).texture; }catch(e){}

  scene.add(new T.HemisphereLight(0xc6d8d0,0x101914,0.58));
  const key=new T.DirectionalLight(0xfff2e8,1.25); key.position.set(35,55,80); scene.add(key);
  const fill=new T.DirectionalLight(0x8fc8d8,0.5); fill.position.set(-60,15,45); scene.add(fill);
  const head=new T.DirectionalLight(0xfff4ec,0.38); head.position.set(0,0,120); scene.add(head); scene.add(head.target);
  const bounce=new T.DirectionalLight(0x9fc0c8,0.22); bounce.position.set(0,-70,25); scene.add(bounce);
  const back=new T.DirectionalLight(0xfff2e8,1.0); back.position.set(-20,40,-95); scene.add(back);
  const back2=new T.DirectionalLight(0x8fc8d8,0.45); back2.position.set(50,-30,-70); scene.add(back2);
  const red=new T.PointLight(0x91b7a5,1250,300,2); red.position.set(-55,5,-25); scene.add(red);
  const cyan=new T.PointLight(0x5cffb1,1750,300,2); cyan.position.set(55,-5,-25); scene.add(cyan);

  const camera=new T.PerspectiveCamera(32,1,0.5,900);
  camera.position.set(46,12,110);
  const controls=new window.OrbitControls(camera,canvas);
  controls.enableDamping=true; controls.dampingFactor=0.08;
  controls.minDistance=5; controls.maxDistance=240;
  controls.rotateSpeed=0.72; controls.zoomSpeed=0.75; controls.panSpeed=0.7;
  controls.zoomToCursor=true; controls.screenSpacePanning=true;
  controls.autoRotate=false; controls.autoRotateSpeed=0.7;
  controls.target.set(0,0,0);
  const mobileTouch=window.matchMedia('(max-width:700px)');
  const syncTouchAction=()=>{canvas.style.touchAction=mobileTouch.matches?'pan-y':'none';};
  syncTouchAction();
  window.addEventListener('resize',syncTouchAction);

  /* wheel zoom: magnitude-aware, cursor-anchored, much stronger per notch than OrbitControls */
  const dollyTo=(k,cx,cy)=>{
    if(tw) tw=null;
    const off=new T.Vector3().subVectors(camera.position,controls.target);
    const dist=off.length();
    const nd=Math.min(controls.maxDistance,Math.max(controls.minDistance,dist*k));
    const rk=nd/dist;
    if(Math.abs(rk-1)<1e-4) return;
    const r=canvas.getBoundingClientRect();
    const rc=new T.Raycaster();
    rc.setFromCamera(new T.Vector2(((cx-r.left)/Math.max(r.width,1))*2-1,-((cy-r.top)/Math.max(r.height,1))*2+1),camera);
    const camDir=new T.Vector3(); camera.getWorldDirection(camDir);
    const den=Math.max(0.25,rc.ray.direction.dot(camDir));
    const pUnder=camera.position.clone().addScaledVector(rc.ray.direction,dist/den);
    const tgt=controls.target.clone().lerp(pUnder,1-rk);
    controls.target.copy(tgt);
    camera.position.copy(tgt).addScaledVector(off.normalize(),nd);
    camera.updateMatrixWorld(true);
  };
  host.addEventListener('wheel',e=>{
    e.preventDefault(); e.stopPropagation();
    const unit=e.deltaMode===1?16:(e.deltaMode===2?host.clientHeight:1);
    const d=Math.max(-700,Math.min(700,e.deltaY*unit));
    if(!d) return;
    dollyTo(Math.exp(d*0.0020),e.clientX,e.clientY);
  },{passive:false,capture:true});

  /* ---------- model ---------- */
  let mn=[1e9,1e9,1e9], mx=[-1e9,-1e9,-1e9];
  parts.forEach(p=>{for(let k=0;k<3;k++){mn[k]=Math.min(mn[k],p.center[k]-p.size[k]/2); mx[k]=Math.max(mx[k],p.center[k]+p.size[k]/2);}});
  const ctr=new T.Vector3((mn[0]+mx[0])/2,(mn[1]+mx[1])/2,(mn[2]+mx[2])/2);

  const pivot=new T.Group();
  const model=new T.Group();
  model.position.set(-ctr.x,-ctr.y,-ctr.z);
  pivot.add(model); scene.add(pivot);

  const loader=new T.TextureLoader();
  function loadTex(src){
    const t=loader.load(src);
    t.colorSpace=T.SRGBColorSpace;
    t.anisotropy=renderer.capabilities.getMaxAnisotropy();
    t.wrapS=t.wrapT=T.ClampToEdgeWrapping;
    return t;
  }
  const texFront=loadTex(window.KALLISTI_TEX.front);
  const texBack=loadTex(window.KALLISTI_TEX.back);

  /* split one mesh into body / terminal triangles so small parts read correctly */
  function splitTriangles(geom,p){
    const pos=geom.attributes.position.array, out=[[],[]];
    const sw=/^SW_SPST/.test(p.cls);
    const ax=p.size[0]>=p.size[1]?0:1, half=p.size[ax]/2, c0=p.center[ax], zc=p.center[2], hz=p.size[2]/2;
    for(let i=0;i<pos.length;i+=9){
      const cx=(pos[i]+pos[i+3]+pos[i+6])/3, cy=(pos[i+1]+pos[i+4]+pos[i+7])/3, cz=(pos[i+2]+pos[i+5]+pos[i+8])/3;
      const term=sw ? (cz>zc+hz*0.56) : (Math.abs((ax?cy:cx)-c0)>half*0.55);
      const arr=out[term?1:0];
      for(let k=0;k<9;k++) arr.push(pos[i+k]);
    }
    if(!out[0].length||!out[1].length) return null;
    return out.map(arr=>{
      const ge=new T.BufferGeometry();
      ge.setAttribute('position',new T.Float32BufferAttribute(arr,3));
      return ge;
    });
  }

  const objs=[];
  parts.forEach((p,pi)=>{
    const g=new T.Group(); g.userData.pi=pi;
    const mats=p.mats.map(s=>new T.MeshStandardMaterial({
      color:new T.Color(s.c), metalness:s.m, roughness:s.r,
      emissive:new T.Color(s.e||'#000000'),
      emissiveIntensity:(s.e&&s.e!=='#000000')?1.5:0,
      envMapIntensity:1.05,
      side:T.DoubleSide
    }));
    if(p.special==='pcb'){
      mats[0].map=texFront; mats[1].map=texBack;
      mats[0].color.setScalar(0.92); mats[1].color.setScalar(0.92);
      p.mapTint=0.92;
      mats[0].metalness=0.08; mats[1].metalness=0.08;
      mats[0].roughness=0.55; mats[1].roughness=0.58;
      const x0=p.center[0]-p.size[0]/2, y0=p.center[1]-p.size[1]/2;
      const W=p.size[0], H=p.size[1];
      const buckets=[[],[],[]];
      p.meshes.forEach(m=>{
        const pos=new Float32Array(bin,m.ps,m.pc), idx=new Uint32Array(bin,m.is,m.ic);
        for(let i=0;i<idx.length;i+=3){
          const a=idx[i]*3,b=idx[i+1]*3,c=idx[i+2]*3;
          const ux=pos[b]-pos[a],uy=pos[b+1]-pos[a+1],uz=pos[b+2]-pos[a+2];
          const vx=pos[c]-pos[a],vy=pos[c+1]-pos[a+1],vz=pos[c+2]-pos[a+2];
          let nx=uy*vz-uz*vy, ny=uz*vx-ux*vz, nz=ux*vy-uy*vx;
          const L=Math.hypot(nx,ny,nz)||1; nz/=L;
          const face=nz>0.55?0:(nz<-0.55?1:2);
          const arr=buckets[face];
          arr.push(pos[a],pos[a+1],pos[a+2], pos[b],pos[b+1],pos[b+2], pos[c],pos[c+1],pos[c+2]);
        }
      });
      buckets.forEach((arr,fi)=>{
        if(!arr.length) return;
        const geom=new T.BufferGeometry();
        geom.setAttribute('position',new T.Float32BufferAttribute(arr,3));
        if(fi<2){
          const uv=new Float32Array(arr.length/3*2);
          for(let i=0;i<arr.length;i+=3){
            let u=(arr[i]-x0)/W; const v=(arr[i+1]-y0)/H;
            if(fi===1) u=1-u;
            uv[(i/3)*2]=u; uv[(i/3)*2+1]=v;
          }
          geom.setAttribute('uv',new T.BufferAttribute(uv,2));
        }
        geom.computeVertexNormals();
        geom.computeBoundingSphere();
        const mesh=new T.Mesh(geom,mats[fi]);
        mesh.userData.pi=pi;
        g.add(mesh);
      });
    } else {
      p.meshes.forEach(m=>{
        const pos=new Float32Array(bin,m.ps,m.pc);
        const idx=new Uint32Array(bin,m.is,m.ic);
        let geom=new T.BufferGeometry();
        geom.setAttribute('position',new T.BufferAttribute(pos,3));
        geom.setIndex(new T.BufferAttribute(idx,1));
        geom=geom.toNonIndexed();
        let groups=null;
        if(mats.length>1 && /^(R_0805|C_0805|SW_SPST)/.test(p.cls)) groups=splitTriangles(geom,p);
        (groups||[geom]).forEach((ge,mi)=>{
          ge.computeVertexNormals();
          ge.computeBoundingSphere();
          const mesh=new T.Mesh(ge,groups?(mats[mi]||mats[0]):(mats[m.mt]||mats[0]));
          mesh.userData.pi=pi;
          g.add(mesh);
        });
      });
    }
    model.add(g);
    const baseColors=p.mats.map(s=>new T.Color(s.c));
    const dimColors=baseColors.map(c=>c.clone().multiplyScalar(0.45).lerp(new T.Color(0x1a262c),0.35));
    objs.push({p,g,mats,baseColors,dimColors});
    if(p.cat==='Indicator'){
      const l=new T.PointLight(new T.Color(p.mats[0].e),55,20,2);
      l.position.set(p.center[0],p.center[1],p.center[2]-1.5);
      model.add(l);
    }
  });

  // soft halo behind the device
  function halo(){
    const c=document.createElement('canvas'); c.width=c.height=256;
    const x=c.getContext('2d');
    const g=x.createRadialGradient(128,128,0,128,128,127);
    g.addColorStop(0,'rgba(92,255,177,.17)');
    g.addColorStop(.32,'rgba(143,163,173,.10)');
    g.addColorStop(.66,'rgba(92,255,177,.035)');
    g.addColorStop(1,'rgba(0,0,0,0)');
    x.fillStyle=g; x.fillRect(0,0,256,256);
    const t=new T.CanvasTexture(c); t.colorSpace=T.SRGBColorSpace; return t;
  }
  const haloTex=halo();
  const haloMat=new T.SpriteMaterial({map:haloTex,transparent:true,blending:T.AdditiveBlending,depthWrite:false,depthTest:false,opacity:0.85});
  const haloSp=new T.Sprite(haloMat); haloSp.scale.set(58,58,1); haloSp.renderOrder=-10;
  haloSp.position.set(ctr.x,ctr.y,ctr.z-6); scene.add(haloSp);

  /* floor rings under the device (crisp vector geometry instead of CSS) */
  const baseY=mn[1]+1.8;
  const base=new T.Group();
  base.position.set(ctr.x,baseY,0);
  base.scale.set(1,0.34,1);
  [[5.6,6.0,0x5cffb1,0.52],[8.9,9.3,0x8fa3ad,0.20],[11.8,12.1,0x5cffb1,0.10]].forEach(([ri,ro,c,o])=>{
    const g=new T.RingGeometry(ri,ro,192,1);
    const m=new T.MeshBasicMaterial({color:c,transparent:true,opacity:o,blending:T.AdditiveBlending,depthWrite:false,side:T.DoubleSide});
    base.add(new T.Mesh(g,m));
  });
  const baseGlow=new T.Mesh(new T.PlaneGeometry(32,32),new T.MeshBasicMaterial({map:haloTex,transparent:true,blending:T.AdditiveBlending,depthWrite:false,opacity:0.5}));
  baseGlow.renderOrder=-9; base.add(baseGlow);
  scene.add(base);


  /* ---------- state ---------- */
  let hover=-1, selected=null, sheetOpen=false, spinOn=false;

  function refreshLook(){
    objs.forEach((o,pi)=>{
      const sel=pi===selected, hov=pi===hover;
      const dim=(selected!==null && !sel);
      o.mats.forEach((m,mi)=>{
        const isLit=m.emissiveIntensity>0.05 || (m.emissive.r+m.emissive.g+m.emissive.b)>0.01;
        if(dim){
          if(m.map){ m.color.setScalar(0.22*(o.p.mapTint||1)); }
          else m.color.copy(o.dimColors[mi]);
          m.metalness=0.15; m.roughness=0.85; m.envMapIntensity=0.5;
          m.emissive.setRGB(0,0,0); m.emissiveIntensity=0;
        } else {
          const s=o.p.mats[o.mats.indexOf(m)]||o.p.mats[0];
          if(m.map) m.color.setScalar(o.p.mapTint||1); else m.color.copy(o.baseColors[mi]);
          m.metalness=s.m; m.roughness=s.r; m.envMapIntensity=m.map?0.55:1.05;
          if(isLit && !sel && !hov){ m.emissive.set(s.e||'#000000'); m.emissiveIntensity=1.5; }
          else if(sel){ m.emissive.set(0x5cffb1); m.emissiveIntensity=m.map?0.24:0.32; if(m.map) m.color.setScalar(1.06*(o.p.mapTint||1)); }
          else if(hov){ m.emissive.set(0x5e2a14); m.emissiveIntensity=m.map?0:0.1; }
          else { m.emissive.set(s.e||'#000000'); m.emissiveIntensity=(s.e&&s.e!=='#000000')?1.5:0; }
        }
        m.needsUpdate=true;
      });
    });
  }

  /* ---------- camera ---------- */
  const DEF_DIR=new T.Vector3(0.46,0.13,1).normalize();
  const UP_DIR=new T.Vector3(0.05,0.02,1).normalize();
  const tmpBox=new T.Box3(), tmpV=new T.Vector3();
  let tw=null;

  function orbitTween(endPos, endTarget, dur){
    const c0=controls.target.clone(), c1=endTarget.clone();
    const s0=new T.Spherical().setFromVector3(camera.position.clone().sub(c0));
    const s1=new T.Spherical().setFromVector3(endPos.clone().sub(c1));
    let dT=s1.theta-s0.theta;
    while(dT>Math.PI) dT-=2*Math.PI;
    while(dT<-Math.PI) dT+=2*Math.PI;
    tw={c0,c1,s0,s1,dT,st:performance.now(),dur:dur||850};
  }

  function frameBox(box,dir,visH,dur){
    visH=visH||1;
    const c=box.getCenter(new T.Vector3());
    const sph=box.getBoundingSphere(new T.Sphere());
    const fov=Math.tan(T.MathUtils.degToRad(camera.fov*0.5));
    const tanV=fov, tanH=fov*camera.aspect;
    const scrUp=new T.Vector3(0,1,0).addScaledVector(dir,-dir.y).normalize();
    const yb=1-visH, band=Math.max(visH,0.2)*0.88;
    let d=sph.radius/Math.sin(T.MathUtils.degToRad(camera.fov*0.5))*1.2;
    let tgt=c.clone();
    for(let it=0;it<5;it++){
      camera.position.copy(tgt).addScaledVector(dir,d);
      camera.lookAt(tgt); camera.updateMatrixWorld(true);
      const inv=camera.matrixWorldInverse;
      let mx=0,ymin=1e9,ymax=-1e9;
      for(let i=0;i<8;i++){
        tmpV.set(i&1?box.max.x:box.min.x, i&2?box.max.y:box.min.y, i&4?box.max.z:box.min.z).applyMatrix4(inv);
        const z=Math.max(-tmpV.z,0.05);
        const px=tmpV.x/(tanH*z), py=tmpV.y/(tanV*z);
        mx=Math.max(mx,Math.abs(px));
        ymin=Math.min(ymin,py); ymax=Math.max(ymax,py);
      }
      const pyc=(ymin+ymax)/2, half=(ymax-ymin)/2;
      const horizontalFill=window.matchMedia('(max-width:700px)').matches?0.98:0.96;
      const need=Math.max(mx/horizontalFill, half/band);
      d=Math.max(d*need,0.5);
      tgt.copy(c).addScaledVector(scrUp,(pyc-yb)*d*tanV);
    }
    d=Math.min(Math.max(d*1.06,8),220);
    orbitTween(tgt.clone().addScaledVector(dir,d),tgt,dur||850);
  }
  function fitAll(dir,dur,visH){
    pivot.updateMatrixWorld(true);
    tmpBox.setFromObject(model);
    frameBox(tmpBox,dir||DEF_DIR,visH,dur);
  }
  function defaultView(){ fitAll(DEF_DIR,850); }
  function visibleH(){ return sheetOpen?Math.max(0.3,1-sheet.offsetHeight/Math.max(host.clientHeight,1)):1; }
  function standUp(){ pivot.rotation.y=0; fitAll(UP_DIR,900,visibleH()); }

  function framePart(pi){
    const o=objs[pi];
    if(o.p.special==='pcb'){ fitAll(UP_DIR,800,visibleH()); return; }
    const box=new T.Box3().setFromObject(o.g);
    const sz=box.getSize(new T.Vector3()), ctr2=box.getCenter(new T.Vector3());
    const minY=9, minX=6;
    box.expandByVector(new T.Vector3(Math.max(0,(minX-sz.x)/2),Math.max(0,(minY-sz.y)/2),Math.max(0,(4-sz.z)/2)));
    const dir=new T.Vector3().subVectors(camera.position,controls.target);
    if(dir.lengthSq()<1e-4) dir.copy(DEF_DIR);
    dir.normalize();
    const relZ=o.p.center[2]-ctr.z;
    const side=relZ<-0.3?-1:1;
    dir.z=side*Math.max(Math.abs(dir.z),0.42);
    dir.x*=0.85; dir.y*=0.85;
    dir.normalize();
    frameBox(box,dir,visibleH(),800);
  }

  /* ---------- picking ---------- */
  const ray=new T.Raycaster();
  const ndc=new T.Vector2();
  let needPick=false, lastEv=null;
  function pickAt(cx,cy){
    const r=canvas.getBoundingClientRect();
    ndc.x=((cx-r.left)/r.width)*2-1;
    ndc.y=-((cy-r.top)/r.height)*2+1;
    ray.setFromCamera(ndc,camera);
    const hits=ray.intersectObjects(model.children,true);
    for(const h of hits){
      const pi=h.object.userData.pi;
      if(h.object.isMesh && pi!==undefined && !parts[pi].deco) return {pi,point:h.point};
    }
    return null;
  }
  function setHover(pi){
    if(pi===hover) return;
    hover=pi; refreshLook(); canvas.style.cursor=pi>=0?'pointer':'grab';
  }
  canvas.addEventListener('pointermove',e=>{
    lastEv=e; needPick=true;
    if(tip){
      const r=host.getBoundingClientRect();
      tip.style.left=(e.clientX-r.left)+'px';
      tip.style.top=(e.clientY-r.top)+'px';
    }
  });
  canvas.addEventListener('pointerleave',()=>{ setHover(-1); if(tip) tip.classList.remove('on'); });

  let down=null;
  let touchOnModel=false;
  // On phones, OrbitControls should only capture a touch that starts on hardware.
  // A touch beginning in empty canvas space remains available for native page scroll.
  canvas.addEventListener('pointerdown',e=>{
    if(e.pointerType==='touch'&&!pickAt(e.clientX,e.clientY)) e.stopImmediatePropagation();
  },true);
  canvas.addEventListener('touchstart',e=>{
    const t=e.changedTouches&&e.changedTouches[0];
    touchOnModel=!!(t&&pickAt(t.clientX,t.clientY));
    if(touchOnModel){canvas.style.touchAction='none';e.preventDefault();}
    else syncTouchAction();
  },{capture:true,passive:false});
  canvas.addEventListener('touchmove',e=>{if(touchOnModel)e.preventDefault();},{capture:true,passive:false});
  const endTouch=()=>{touchOnModel=false;syncTouchAction();};
  canvas.addEventListener('touchend',endTouch,{capture:true,passive:true});
  canvas.addEventListener('touchcancel',endTouch,{capture:true,passive:true});
  canvas.addEventListener('pointerdown',e=>{ down={x:e.clientX,y:e.clientY,t:Date.now()}; });
  canvas.addEventListener('pointerup',e=>{
    if(!down) return;
    const moved=Math.hypot(e.clientX-down.x,e.clientY-down.y);
    if(moved<8 && Date.now()-down.t<650){
      const hit=pickAt(e.clientX,e.clientY);
      if(hit) select(hit.pi); else clear();
    }
    down=null;
  });
  controls.addEventListener('start',()=>{ controls.autoRotate=false; if(tip) tip.classList.remove('on'); });

  /* ---------- inspector ---------- */
  const list=parts.filter(p=>!p.deco);
  function chipHTML(){
    return list.map(p=>`<button class="pi-chip${parts.indexOf(p)===selected?' on':''}" data-vp="part" data-i="${parts.indexOf(p)}">${p.label}</button>`).join('');
  }
  function showInfo(pi){
    const p=parts[pi];
    const idx=list.indexOf(p);
    sheet.innerHTML=`
      <div class="pi-h"><span class="pi-id">${p.id}</span><h4>${p.label}</h4>
        <button class="pi-x" data-vp="close" aria-label="Close part details">×</button></div>
      <div class="pi-body">
      <div class="pi-tags"><span>${p.cat.toUpperCase()}</span><span>${p.size[0].toFixed(1)} × ${p.size[1].toFixed(1)} × ${p.size[2].toFixed(1)} mm</span><span>${p.tris} TRI</span></div>
      <p class="pi-d">${p.desc}</p>
      <dl class="pi-kv">${p.spec.map(([k,v])=>`<dt>${k}</dt><dd>${v}</dd>`).join('')}</dl>
      </div>
      <div class="pi-chips">${chipHTML()}</div>
      <div class="pi-nav"><span>${String(idx+1).padStart(2,'0')} / ${String(list.length).padStart(2,'0')}</span>
        <button class="btn sm" data-vp="prev">◀ Prev</button>
        <button class="btn sm" data-vp="next">Next ▶</button>
        <button class="btn sm" data-vp="front">Stand up</button></div>`;
    sheet.classList.add('on'); sheetOpen=true;
    requestAnimationFrame(()=>{ const on=sheet.querySelector('.pi-chip.on'); if(on&&on.scrollIntoView) on.scrollIntoView({block:'nearest',inline:'center'}); });
  }
  function select(pi){
    if(pi==null||pi<0||pi>=parts.length||parts[pi].deco) return;
    selected=pi; refreshLook();
    showInfo(pi);
    framePart(pi);
    sheet.scrollTop=0;
  }
  function clear(){
    selected=null; refreshLook();
    sheet.classList.remove('on'); sheetOpen=false;
    standUp();
  }

  function toggleSpin(){
    spinOn=!spinOn; controls.autoRotate=false;
    const b=document.querySelector('[data-vp="spin"]');
    if(b){ b.classList.toggle('on',spinOn); b.setAttribute('aria-pressed',String(spinOn)); }
  }
  document.addEventListener('click',e=>{
    const b=e.target.closest('[data-vp]'); if(!b) return;
    const a=b.dataset.vp;
    if(a==='spin') toggleSpin();
    else if(a==='reset'){ selected=null; pivot.rotation.y=0; refreshLook(); sheet.classList.remove('on'); sheetOpen=false; defaultView(); }
    else if(a==='front'){ clear(); }
    else if(a==='close') clear();
    else if(a==='prev'||a==='next'){
      const i=list.indexOf(parts[selected==null?list[0]:selected]);
      const n=list[(i+(a==='next'?1:-1)+list.length)%list.length];
      select(parts.indexOf(n));
    }
    else if(a==='part') select(+b.dataset.i);
  });
  document.addEventListener('keydown',e=>{
    if(e.key==='Escape'&&sheetOpen) clear();
    if(sheetOpen&&(e.key==='ArrowRight'||e.key==='ArrowLeft')){
      if(document.activeElement&&/INPUT|TEXTAREA|SELECT/.test(document.activeElement.tagName)) return;
      e.preventDefault();
      const i=list.indexOf(parts[selected]);
      const n=list[(i+(e.key==='ArrowRight'?1:-1)+list.length)%list.length];
      select(parts.indexOf(n));
    }
  });

  /* ---------- resize & loop ---------- */
  function resize(){
    const w=host.clientWidth,h=host.clientHeight;
    if(!w||!h) return;
    renderer.setSize(w,h,false);
    camera.aspect=w/h; camera.updateProjectionMatrix();
  }
  if(window.ResizeObserver) new ResizeObserver(resize).observe(host);
  window.addEventListener('resize',resize);
  resize();

  const clock=new T.Clock();
  const UP_AXIS=new T.Vector3(0,1,0);
  let lastT=performance.now();
  function loop(){
    requestAnimationFrame(loop);
    const dt=Math.min(clock.getDelta(),0.05);
    if(document.hidden||!host.offsetParent) return;
    const now=performance.now();

    if(tw){
      const k=Math.min(1,(now-tw.st)/tw.dur);
      const e=k<0.5?2*k*k:1-Math.pow(-2*k+2,2)/2;
      const sp=new T.Spherical(
        tw.s0.radius+(tw.s1.radius-tw.s0.radius)*e,
        tw.s0.phi+(tw.s1.phi-tw.s0.phi)*e,
        tw.s0.theta+tw.dT*e);
      const c=tw.c0.clone().lerp(tw.c1,e);
      controls.target.copy(c);
      camera.position.copy(c).add(new T.Vector3().setFromSpherical(sp));
      if(k>=1){ tw=null; }
    }
    if(!reduced) pivot.position.y=Math.sin(now*0.0011)*0.7;
    const dtS=Math.min(now-lastT,200)/1000;
    if(spinOn){
      if(selected!==null && !tw){
        const off=new T.Vector3().subVectors(camera.position,controls.target);
        off.applyAxisAngle(UP_AXIS,dtS*0.28);
        camera.position.copy(controls.target).add(off);
      } else if(selected===null){ pivot.rotation.y+=dtS*0.33; }
    }
    lastT=now;
    base.quaternion.copy(camera.quaternion);

    if(needPick&&lastEv){
      needPick=false;
      const h=pickAt(lastEv.clientX,lastEv.clientY);
      if(h){ setHover(h.pi); if(tip){ tip.innerHTML='<i>'+parts[h.pi].id+'</i>'+parts[h.pi].label; tip.classList.add('on'); } }
      else { setHover(-1); if(tip) tip.classList.remove('on'); }
    }

    head.position.copy(camera.position); head.target.position.copy(controls.target);
    controls.update();
    renderer.render(scene,camera);
  }
  loop();
  refreshLook();
  fitAll(DEF_DIR,1100);

  function selId(id){const i=parts.findIndex(p=>p.id===id); if(i>=0) select(i);}
  return {select,clear,toggleSpin,reset:defaultView,standUp,resize,selId};
})();
