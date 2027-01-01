#pragma once
#include <pgmspace.h>

static const char INDEX_HTML[] PROGMEM = R"rawliteral(<!doctype html>
<html>
<head>
  <meta charset="utf-8" />
  <meta name="viewport" content="width=device-width,initial-scale=1" />
  <meta name="color-scheme" content="dark light" />
  <script>if(location.hash==="#settings")document.documentElement.classList.add("route-pending");</script>
  <title>KallistiKEY</title>
  <link rel="stylesheet" href="/style.css?v=20270101-v22.6-sd-msc-only" />
</head>
<body>
  <header class="topbar">
    <div class="brand">
      <img class="brand-mark" src="/kallistikey-mark.png?v=20270101-v22.6-sd-msc-only" alt="" aria-hidden="true" />
      <div>
        <div class="title brand-title">KallistiKEY</div>
        <div class="subtitle">ΤΗΙ ΚΑΛΛΙΣΤΗΙ</div>
      </div>
    </div>
    <nav class="nav" aria-label="Primary navigation">
      <button class="navlink active" type="button" data-tab="dashboard">Home</button>
      <button class="navlink" type="button" data-tab="settings">Settings</button>
      <button class="navlink" type="button" data-tab="terminal">Terminal</button>
    </nav>
  </header>

  <div class="tabshell">
    <div class="tabbar" role="tablist" aria-label="Home sections">
      <button class="tabbtn active" type="button" role="tab" aria-selected="true" aria-controls="stage" data-tab="dashboard">Dashboard</button>
      <button class="tabbtn" type="button" role="tab" aria-selected="false" aria-controls="stage" data-tab="scripts">Scripts</button>
      <button class="tabbtn" type="button" role="tab" aria-selected="false" aria-controls="stage" data-tab="library">Library</button>
      <button class="tabbtn" type="button" role="tab" aria-selected="false" aria-controls="full" data-tab="logs">Logs</button>
    </div>

    <main class="stage" id="stage">
      <div class="gl" aria-hidden="true"><div class="gauge" style="--h:70%"><span style="--h:70%"></span><span style="--h:45%"></span></div></div>
      <div class="col left" id="colLeft"></div>
      <div class="hero" id="hero" aria-label="KallistiKEY device — interactive 3D model">
        <div class="viewport" id="viewport">
          <canvas id="glcanvas" tabindex="0" aria-label="Interactive 3D KallistiKEY model. Drag to orbit, scroll to zoom, click a component for details."></canvas>
          <div class="vp-tip" id="vpTip"></div>
          <div class="vp-sheet" id="vpSheet" aria-live="polite"></div>
          <div class="vp-tools">
            <button class="vp-btn" data-vp="front" aria-label="Stand the model upright">Stand up</button>
            <button class="vp-btn" data-vp="spin" aria-pressed="false">Spin</button>
            <button class="vp-btn" data-vp="reset">Reset</button>
          </div>
        </div>
        <div class="scan" aria-hidden="true"></div>
        <span class="tag a">USB HID / KallistiKEY</span>
        <span class="tag c" id="heroTag">SD · MSC · ch1</span>
      </div>
      <div class="col right" id="colRight"></div>
      <div class="gl" aria-hidden="true"><div class="gauge go" style="--h:55%"><span style="--h:55%"></span><span style="--h:30%"></span></div></div>
    </main>
    <div class="grid full" id="full" hidden></div>
    <div class="terminal-content" id="terminalPane" hidden>
      <section class="sec terminal-section">
        <h3>Terminal</h3>
        <div class="card terminal-card">
          <div class="terminal-screen">
            <pre id="inlineTerminalOut" class="term" aria-live="polite">KallistiKEY terminal – type help for commands
</pre>
          </div>
          <div class="terminal-command">
            <input class="input mono" id="inlineTerminalCmd" placeholder="help" autocomplete="off" aria-label="Terminal command" />
          </div>
          <div class="hint terminal-hint">Try: help, status, ls, whoami, clear</div>
        </div>
      </section>
    </div>
  </div>

  <footer class="footer"><span class="muted">KALLISTIKEY</span></footer>
  <script src="/three.min.js?v=20270101-v22.6-sd-msc-only" defer></script>
  <script src="/kallisti_model.js?v=20270101-v22.6-sd-msc-only" defer></script>
  <script src="/viewer.js?v=20270101-v22.6-sd-msc-only" defer></script>
  <script src="/index.js?v=20270101-v22.6-sd-msc-only" defer></script>
</body>
</html>
)rawliteral";

static const char SETTINGS_HTML[] PROGMEM = R"rawliteral(<!doctype html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><meta http-equiv="refresh" content="0;url=/index.html#settings"><title>KallistiKEY Settings</title></head><body><p>Opening Settings… <a href="/index.html#settings">Continue</a></p><script>location.replace('/index.html#settings');</script></body></html>
)rawliteral";

static const char TERMINAL_HTML[] PROGMEM = R"rawliteral(<!doctype html>
<html>
<head>
  <meta charset="utf-8"/>
  <meta name="viewport" content="width=device-width,initial-scale=1"/>
  <meta name="color-scheme" content="dark light" />
  <title>KallistiKEY Terminal</title>
  <link rel="stylesheet" href="/style.css?v=20261225-ui-polish-v3" />
</head>
<body class="terminal-page">
  <header class="topbar">
    <div class="brand">
      <img class="brand-mark" src="/kallistikey-mark.png?v=20261222-terminal-reference-v1" alt="" aria-hidden="true" />
      <div>
        <div class="title brand-title">KallistiKEY</div>
        <div class="subtitle">ΤΗΙ ΚΑΛΛΙΣΤΗΙ</div>
      </div>
    </div>
    <nav class="nav" aria-label="Primary navigation">
      <a class="navlink" href="/index.html#dashboard">Home</a>
      <a class="navlink" href="/index.html#settings">Settings</a>
      <span class="navlink active" aria-current="page">Terminal</span>
    </nav>
  </header>

  <div class="tabshell terminal-tabshell">
    <nav class="tabbar" aria-label="Home sections">
      <button class="tabbtn" type="button" onclick="location.href='/index.html#dashboard'">Dashboard</button>
      <button class="tabbtn" type="button" onclick="location.href='/index.html#scripts'">Scripts</button>
      <button class="tabbtn" type="button" onclick="location.href='/index.html#library'">Library</button>
      <button class="tabbtn" type="button" onclick="location.href='/index.html#logs'">Logs</button>
    </nav>
  </div>

  <main class="terminal-content">
    <section class="sec terminal-section">
      <h3>Terminal</h3>
      <div class="card terminal-card">
        <div class="terminal-screen"><pre id="out" class="term" aria-live="polite">KallistiKEY terminal – type help for commands</pre></div>
        <div class="terminal-command">
          <input class="input mono" id="cmd" placeholder="help" autocomplete="off" aria-label="Terminal command" />
        </div>
        <div class="hint terminal-hint">Try: help, status, ls, whoami, clear</div>
      </div>
    </section>
  </main>

  <footer class="footer"><span class="muted">KALLISTIKEY</span></footer>
  <script src="/terminal.js?v=20261222-terminal-reference-v1"></script>
</body>
</html>
)rawliteral";

static const char ERROR404_HTML[] PROGMEM = R"rawliteral(<!doctype html>
<html>
<head>
  <meta charset="utf-8"/>
  <meta name="viewport" content="width=device-width,initial-scale=1"/>
  <meta name="color-scheme" content="dark light" />
  <title>404</title>
  <link rel="stylesheet" href="/style.css?v=20261225-ui-polish-v3" />
</head>
<body>
  <header class="topbar">
    <div class="brand">
<div>
        <div class="title">404</div>
        <div class="subtitle">Page not found</div>
      </div>
    </div>
    <nav class="nav">
      <a class="navlink" href="/index.html">Home</a>
    </nav>
  </header>
  <main class="grid">
    <section class="card span2">
      <div class="cardhead"><h2>Oops</h2></div>
      <p class="muted">This page doesn’t exist.</p>
      <div class="actions"><a class="btn primary" href="/index.html">Go home</a></div>
    </section>
  </main>
</body>
</html>
)rawliteral";

static const char STYLE_CSS[] PROGMEM = R"rawliteral(html.route-pending body{visibility:hidden}
:root{
  --bg0:#07090A; --bg1:#0B1010; --card:#0D1112; --cardb:rgba(92,255,177,.16);
  --orange:#5CFFB1; --orange-d:#2FBF83; --cyan:#5CFFB1; --red:#FF5A5A; --gold:#E6F2EE;
  --text:#E6F2EE; --muted:#78868A; --mutedl:#9FB0B6;
  --sans:'Inter',system-ui,sans-serif; --head:'Rajdhani',sans-serif; --mono:'IBM Plex Mono',ui-monospace,Menlo,monospace;
  color-scheme:dark; box-sizing:border-box;
  padding-top:env(safe-area-inset-top,0px); padding-bottom:env(safe-area-inset-bottom,0px);
}
html{scroll-padding-top:env(safe-area-inset-top,0px)}
*{box-sizing:border-box}
body{margin:0;background:radial-gradient(ellipse 90% 60% at 50% 0%,var(--bg1) 0,var(--bg0) 60%);color:var(--text);font:15px/1.5 var(--sans);min-height:100vh;overflow-x:hidden}
.wrap{max-width:1500px;margin:0 auto;padding:22px 28px 32px}
.top{display:flex;align-items:flex-start;justify-content:space-between;gap:16px;flex-wrap:wrap}
.brand h1{font:700 22px var(--sans);margin:0;color:var(--text)}
.brand p{margin:1px 0 0;color:var(--muted);font-size:13px}
.toplinks{display:flex;gap:26px;padding-top:4px}
.toplinks button{background:none;border:none;color:var(--text);font:500 15px var(--sans);cursor:pointer;padding:2px 0;border-bottom:2px solid transparent}
.toplinks button:hover,.toplinks button.on{color:var(--orange);border-color:var(--orange)}
.pills{display:flex;gap:10px;flex-wrap:wrap;margin:22px 0 4px}
.pill{background:#241a19;border:1px solid var(--cardb);color:var(--mutedl);font:600 14px var(--sans);padding:9px 20px;border-radius:999px;cursor:pointer}
.pill:hover{color:var(--text)}
.pill.on{background:var(--orange);border-color:var(--orange);color:#1b0c04}
.stage{display:grid;grid-template-columns:30px minmax(0,1fr) minmax(380px,470px) minmax(0,1fr) 30px;gap:18px;margin-top:18px;align-items:start}
.col{display:flex;flex-direction:column;gap:20px;min-width:0}
.sec h3{font:700 17px var(--sans);margin:0 0 12px;color:var(--text);display:flex;align-items:center;gap:10px;flex-wrap:wrap}
.sec h3 .opt{margin-left:auto;display:flex;gap:8px}
.card{background:var(--card);border:1px solid var(--cardb);border-radius:16px;padding:18px 20px}
.p{color:var(--muted);margin:0 0 10px;font-size:13px}
.chips{display:flex;flex-wrap:wrap;gap:8px;margin-bottom:14px}
.chip{border:1px solid var(--cyan);color:var(--cyan);background:rgba(48,217,200,.08);padding:4px 13px;border-radius:999px;font-size:12.5px;cursor:pointer;font-family:var(--sans)}
.chip.off{border-color:var(--cardb);color:var(--muted);background:transparent}
.chip.idle{border-color:var(--cardb);color:var(--mutedl);background:transparent}
.kv{display:grid;grid-template-columns:120px 1fr;row-gap:8px;margin:0 0 14px}
.kv dt{color:var(--muted)} .kv dd{margin:0;overflow-wrap:anywhere;font-family:var(--mono);font-weight:600}
label.l{display:block;color:var(--muted);margin-bottom:8px;font-size:13px}
.row{display:flex;gap:10px;flex-wrap:wrap}
input,select,textarea{flex:1;min-width:0;background:#120c0b;border:1px solid var(--cardb);color:var(--text);font:14px var(--mono);padding:11px 14px;border-radius:10px;outline:none}
textarea{width:100%;min-height:150px;resize:vertical;font-size:13px;border-radius:10px}
input::placeholder{color:#6b5c58;font-family:var(--sans)}
input:focus,select:focus,textarea:focus{border-color:var(--orange);box-shadow:0 0 0 3px rgba(226,103,43,.18)}
button.btn{background:#2a201e;border:1px solid var(--cardb);color:var(--text);font:600 14px var(--sans);padding:11px 18px;border-radius:999px;cursor:pointer}
button.btn.primary{background:var(--orange);border-color:var(--orange);color:#1b0c04}
button.btn.danger{background:transparent;border-color:var(--red);color:var(--red)}
button.btn.sm{padding:6px 14px;font-size:12.5px}
button.btn:hover{filter:brightness(1.12)}
button:focus-visible,[tabindex]:focus-visible{outline:2px solid var(--gold);outline-offset:2px}
.full-btn{width:100%;margin-top:14px}
.hint{color:var(--muted);font-size:12.5px;margin:10px 0 0}
.hint a{color:var(--orange);cursor:pointer;background:none;border:none;font:inherit;padding:0}
.btnrow{display:flex;gap:8px;flex-wrap:wrap;margin-bottom:14px}
.scrbox{max-height:260px;overflow:auto;padding-right:2px}
.srow{display:flex;justify-content:space-between;align-items:center;gap:8px;background:#1f1513;border:1px solid var(--cardb);border-radius:10px;padding:9px 13px;margin-bottom:8px;font-size:13px;font-family:var(--mono)}
.srow span{overflow-wrap:anywhere}
.srow .btns{display:flex;gap:6px;flex-shrink:0}
.gl{display:flex;flex-direction:column;align-items:center;gap:8px}
.gauge{height:100%;min-height:380px;display:flex;justify-content:center;gap:5px;opacity:.85}
.gauge span{width:9px;background:repeating-linear-gradient(0deg,var(--cyan) 0 3px,transparent 3px 7px);align-self:stretch;mask:linear-gradient(0deg,#000 var(--h),transparent var(--h))}
.gauge.go span{background:repeating-linear-gradient(0deg,var(--gold) 0 3px,transparent 3px 7px)}
.gl small{color:var(--muted);writing-mode:vertical-rl;font-size:10px;letter-spacing:.2em}

.hero{position:relative;height:720px;display:flex;justify-content:center;align-items:center;overflow:hidden}
.viewport{position:absolute;inset:0;border-radius:20px;isolation:isolate;z-index:1}
.viewport::before{content:'';position:absolute;inset:0;border-radius:inherit;pointer-events:none;z-index:0;
  background:radial-gradient(ellipse 62% 50% at 50% 42%,rgba(232,72,58,.13),rgba(48,217,200,.07) 46%,transparent 72%)}
#glcanvas{position:absolute;inset:0;width:100%;height:100%;display:block;z-index:1;cursor:grab;outline:none;touch-action:none;overscroll-behavior:contain}
#glcanvas:active{cursor:grabbing}
.pad{position:absolute;bottom:8px;left:50%;width:200px;height:40px;margin-left:-100px;border-radius:50%;border:1px solid var(--cyan);box-shadow:0 0 30px rgba(48,217,200,.35),inset 0 0 22px rgba(232,72,58,.25);transform:scaleY(.4);z-index:0;pointer-events:none}
.pad.b{width:250px;margin-left:-125px;bottom:0;opacity:.35}
.scan{position:absolute;left:8%;right:8%;height:2px;background:var(--cyan);box-shadow:0 0 14px var(--cyan);opacity:.22;animation:sc 5.5s linear infinite;z-index:0;pointer-events:none}
@keyframes sc{0%{top:8%}100%{top:84%}}
.tag{position:absolute;font-size:10px;color:var(--muted);border-top:1px solid var(--cardb);padding-top:3px;white-space:nowrap;font-family:var(--mono);z-index:3;pointer-events:none;letter-spacing:.06em}
.tag.a{top:15px;left:15px}.tag.c{top:15px;right:15px;border-top:none;border-bottom:1px solid var(--cardb);padding:0 0 3px}
.vp-tip{position:absolute;z-index:7;pointer-events:none;transform:translate(-50%,-150%);background:rgba(12,8,8,.94);border:1px solid rgba(48,217,200,.45);color:var(--text);font:600 11px var(--mono);letter-spacing:.03em;padding:5px 9px;border-radius:8px;white-space:nowrap;opacity:0;transition:opacity .12s;box-shadow:0 6px 20px rgba(0,0,0,.5)}
.vp-tip.on{opacity:1}
.vp-tip i{font-style:normal;color:var(--cyan);margin-right:6px}
.vp-tools{position:absolute;right:15px;top:46px;z-index:4;display:flex;flex-direction:column;align-items:flex-end;gap:6px;pointer-events:none}
.vp-btn{pointer-events:auto;background:rgba(30,20,19,.82);border:1px solid var(--cardb);color:var(--mutedl);font:600 10.5px var(--sans);letter-spacing:.08em;padding:6px 12px;border-radius:999px;cursor:pointer;backdrop-filter:blur(6px)}
.vp-btn:hover{color:var(--text);border-color:var(--cyan)}
.vp-btn.on{border-color:var(--cyan);color:var(--cyan);box-shadow:0 0 16px rgba(48,217,200,.22)}
.vp-hint{position:absolute;bottom:10px;left:0;right:0;text-align:center;font:500 9.5px var(--mono);letter-spacing:.1em;color:#7b6d69;z-index:3;pointer-events:none;text-transform:uppercase}
.vp-sheet{position:absolute;left:0;right:0;bottom:0;z-index:5;max-height:49%;
  background:linear-gradient(180deg,rgba(31,20,19,.97),rgba(14,9,9,.99));border:1px solid rgba(48,217,200,.3);border-radius:16px;
  padding:0;display:flex;flex-direction:column;overflow:hidden;box-shadow:0 -12px 40px rgba(0,0,0,.55),inset 0 1px 0 rgba(255,255,255,.05);
  transform:translateY(calc(100% + 16px));opacity:0;pointer-events:none;transition:transform .4s cubic-bezier(.2,.85,.2,1),opacity .28s}
.vp-sheet.on{transform:none;opacity:1;pointer-events:auto}
.pi-h{display:flex;align-items:center;gap:9px;margin:0;padding:15px 20px 0 18px}
.pi-h h4{font:700 15.5px var(--head);margin:0;letter-spacing:.04em;text-transform:uppercase}
.pi-id{font:600 10px var(--mono);color:#07110f;background:var(--cyan);padding:2px 6px;border-radius:5px;letter-spacing:.08em}
.pi-x{margin-left:auto;background:none;border:1px solid var(--cardb);color:var(--mutedl);width:26px;height:26px;border-radius:8px;cursor:pointer;font-size:15px;line-height:1;flex-shrink:0}
.pi-x:hover{color:var(--red);border-color:var(--red)}
.pi-tags{display:flex;flex-wrap:wrap;gap:4px;margin-bottom:7px}
.pi-tags span{font:600 10px var(--mono);letter-spacing:.04em;color:var(--cyan);border:1px solid rgba(48,217,200,.35);padding:2px 7px;border-radius:999px;background:rgba(48,217,200,.06)}
.pi-d{color:var(--mutedl);font-size:12px;line-height:1.46;margin:0 0 8px}
.pi-kv{display:grid;grid-template-columns:auto 1fr;gap:3px 10px;margin:0 0 8px;font-size:11.5px}
.pi-kv dt{color:var(--muted)}
.pi-kv dd{margin:0;font-family:var(--mono);color:var(--text);font-size:11.5px}
.pi-chips{display:flex;flex-wrap:wrap;gap:6px;flex:0 0 auto;margin:0;padding:10px 18px 6px;border-top:1px solid var(--cardb);background:rgba(14,9,9,.98);scrollbar-width:thin}
.pi-chip{flex:0 0 auto;font:500 10.5px var(--sans);padding:3px 8px;border-radius:999px;border:1px solid var(--cardb);background:#1d1413;color:var(--mutedl);cursor:pointer;white-space:nowrap}
.pi-chip:hover{color:var(--text)}
.pi-chip.on{border-color:var(--orange);color:var(--orange);background:rgba(226,103,43,.12)}
.pi-body{overflow:auto;overscroll-behavior:contain;padding:12px 14px 4px;min-height:0;flex:1 1 auto;scrollbar-width:thin}
.pi-nav{display:flex;align-items:center;gap:8px;font:600 11px var(--mono);color:var(--muted);flex:0 0 auto;padding:13px 18px 18px;background:rgba(14,9,9,.98);border-top:1px solid var(--cardb);border-radius:0 0 16px 16px}
.vp-err{position:absolute;inset:0;display:flex;align-items:center;justify-content:center;text-align:center;padding:24px;color:var(--muted);font-size:13px;z-index:6}

.full{margin-top:22px;display:flex;flex-direction:column;gap:18px}
.logbox{min-height:110px}
.termout{min-height:300px;max-height:420px;overflow:auto;font-size:13px;font-family:var(--mono)}
.termout p{margin:0 0 4px}
.foot{margin-top:20px;text-align:right;font-size:11px;color:var(--muted)}
[hidden]{display:none!important}
@media(max-width:1250px){.stage{grid-template-columns:minmax(0,1fr) minmax(340px,420px) minmax(0,1fr)}.gl{display:none}.hero{height:600px}}
@media(max-width:1100px){.stage{grid-template-columns:1fr 1fr}.hero{grid-column:1/-1;order:-1;height:620px}}
@media(max-width:640px){.stage{grid-template-columns:1fr}.wrap{padding:16px}.hero{height:520px}.vp-tools{bottom:34px}.vp-hint{font-size:9px}.pills{flex-wrap:nowrap;overflow-x:auto;scrollbar-width:none;gap:8px;margin:16px 0 2px}.pills::-webkit-scrollbar{display:none}.pill{flex:0 0 auto;font-size:13px;padding:8px 16px}.pi-h{padding:13px 15px 0 14px}.pi-body{padding:10px 15px 8px 14px}.pi-chips{padding:8px 15px 5px;flex-wrap:nowrap;overflow-x:auto;scrollbar-width:none}.pi-chips::-webkit-scrollbar{display:none}.pi-nav{padding:12px 15px 17px}}
@media(prefers-reduced-motion:reduce){*{animation:none!important;transition:none!important}}

:root{
  --bg0:#0a0506; --bg1:#1d0f0f; --card:#17100f; --card2:#120b0b; --cardb:rgba(255,255,255,.07);
  --cyan:#30d9c8; --magenta:#e8483a; --acid:#f2c94c;
  --orange:#e2672b; --orange-d:#c04f1d; --red:#e8483a; --gold:#f2c94c;
  --text:#f3efec; --muted:#9a8f8c; --mutedl:#c7bcb8;
  --sans:'Inter',system-ui,sans-serif; --head:'Rajdhani',sans-serif; --mono:'IBM Plex Mono',ui-monospace,monospace;
  --disp:'Orbitron',var(--head),sans-serif;
  --cut:14px;
}
body{
  background:
    radial-gradient(ellipse 70% 45% at 12% -8%,rgba(48,217,200,.10),transparent 60%),
    radial-gradient(ellipse 60% 40% at 92% 4%,rgba(232,72,58,.09),transparent 62%),
    linear-gradient(180deg,#0a0506 0%,#0d0807 100%);
  background-attachment:fixed;
  color:var(--text);
}
body::before{
  content:'';position:fixed;inset:0;z-index:0;pointer-events:none;
  background-image:linear-gradient(rgba(48,217,200,.045) 1px,transparent 1px),linear-gradient(90deg,rgba(48,217,200,.045) 1px,transparent 1px);
  background-size:56px 56px;mask-image:radial-gradient(ellipse 85% 70% at 50% 0%,#000 0%,transparent 78%);
}
body::after{
  content:'';position:fixed;inset:0;z-index:60;pointer-events:none;opacity:.05;
  background:repeating-linear-gradient(0deg,rgba(255,255,255,.5) 0 1px,transparent 1px 3px);
  mix-blend-mode:overlay;
}
.wrap{position:relative;z-index:1}

.brand h1{font:700 20px var(--disp);letter-spacing:.16em;text-transform:uppercase;color:#fff;
  text-shadow:0 0 18px rgba(48,217,200,.45),0 0 2px rgba(48,217,200,.9)}
.brand h1::after{content:'';display:inline-block;width:7px;height:7px;margin-left:9px;background:var(--magenta);
  box-shadow:0 0 10px var(--magenta);vertical-align:middle;transform:translateY(-2px)}
.brand p{font:600 10.5px var(--mono);letter-spacing:.34em;text-transform:uppercase;color:var(--cyan);opacity:.85;margin-top:6px}
.toplinks{gap:6px;padding-top:2px}
.toplinks button{
  font:600 12px var(--head);letter-spacing:.18em;text-transform:uppercase;color:var(--mutedl);
  padding:9px 14px;border:1px solid transparent;border-radius:0;position:relative;background:rgba(255,255,255,.015)}
.toplinks button:hover{color:var(--orange);border-color:rgba(226,103,43,.35);background:rgba(226,103,43,.08)}
.toplinks button.on{color:var(--orange);border-color:rgba(226,103,43,.6);background:linear-gradient(180deg,rgba(226,103,43,.2),rgba(226,103,43,.03));
  box-shadow:inset 0 -2px 0 var(--orange),0 0 18px rgba(226,103,43,.2)}
.toplinks button.on::before{content:'';position:absolute;left:-1px;top:-1px;width:6px;height:6px;background:var(--magenta);box-shadow:0 0 8px var(--magenta)}

.pills{gap:8px;margin:20px 0 6px;border-bottom:1px solid rgba(48,217,200,.12);padding-bottom:10px}
.pill{
  font:600 12px var(--head);letter-spacing:.2em;text-transform:uppercase;color:var(--mutedl);
  background:linear-gradient(180deg,#17100f,#140d0c);border:1px solid rgba(48,217,200,.16);
  border-radius:0;padding:9px 18px;position:relative;
  clip-path:polygon(0 0,calc(100% - 10px) 0,100% 10px,100% 100%,10px 100%,0 calc(100% - 10px));
}
.pill:hover{color:var(--text);border-color:rgba(226,103,43,.5);background:linear-gradient(180deg,#241817,#180f0e)}
.pill.on{color:#1b0c04;background:linear-gradient(180deg,var(--orange),#c04f1d);border-color:var(--orange);
  box-shadow:0 0 22px rgba(226,103,43,.4);font-weight:700}
.pill.on:hover{color:#1b0c04}

.sec h3{
  font:600 11.5px var(--disp);letter-spacing:.22em;text-transform:uppercase;color:var(--text);
  margin:0 0 10px;gap:9px;display:flex;align-items:center;flex-wrap:wrap;
}
.sec h3::before{content:'';width:3px;height:13px;background:var(--orange);box-shadow:0 0 9px var(--orange);flex:0 0 auto}
.sec h3::after{content:'';flex:1 1 auto;height:1px;min-width:20px;
  background:linear-gradient(90deg,rgba(48,217,200,.45),transparent);order:1}
.sec h3 .opt{order:2;margin-left:0}
.card{
  position:relative;background:linear-gradient(180deg,rgba(21,21,29,.96),rgba(14,14,21,.96));
  border:1px solid rgba(48,217,200,.16);border-radius:0;padding:18px 20px;
  clip-path:polygon(0 0,calc(100% - var(--cut)) 0,100% var(--cut),100% 100%,var(--cut) 100%,0 calc(100% - var(--cut)));
  box-shadow:inset 0 1px 0 rgba(48,217,200,.08),0 10px 30px rgba(0,0,0,.35);
}
.card::before{content:'';position:absolute;top:0;right:0;width:calc(var(--cut) + 4px);height:calc(var(--cut) + 4px);
  background:linear-gradient(135deg,transparent calc(50% - 1px),rgba(48,217,200,.75) calc(50% - 1px),rgba(48,217,200,.75) calc(50% + .5px),transparent calc(50% + .5px));
  pointer-events:none}
.card::after{content:'';position:absolute;bottom:0;left:0;width:calc(var(--cut) + 4px);height:calc(var(--cut) + 4px);
  background:linear-gradient(135deg,transparent calc(50% - 1px),rgba(232,72,58,.6) calc(50% - 1px),rgba(232,72,58,.6) calc(50% + .5px),transparent calc(50% + .5px));
  pointer-events:none}
.p{color:var(--mutedl);font-size:12.5px;line-height:1.55}
.kv dt{color:var(--muted);font:600 10px var(--mono);letter-spacing:.14em;text-transform:uppercase;align-self:center}
.kv dd{color:var(--text);font-family:var(--mono);font-size:13px}
.kv{border-top:1px solid rgba(255,255,255,.05);padding-top:12px}
label.l{font:600 10px var(--mono);letter-spacing:.16em;text-transform:uppercase;color:var(--muted)}

.chip{
  font:600 10.5px var(--mono);letter-spacing:.1em;text-transform:uppercase;border-radius:0;
  padding:5px 10px;border:1px solid rgba(48,217,200,.45);color:var(--cyan);background:rgba(48,217,200,.07);
  clip-path:polygon(0 0,calc(100% - 7px) 0,100% 7px,100% 100%,7px 100%,0 calc(100% - 7px));
}
.chip.off{border-color:rgba(255,255,255,.14);color:var(--muted);background:transparent}
.chip.idle{border-color:rgba(255,255,255,.14);color:var(--mutedl);background:rgba(255,255,255,.03)}
.chip.on{border-color:var(--acid);color:var(--acid);background:rgba(252,238,10,.08)}

input,select,textarea{
  background:#120c0b;border:1px solid rgba(255,255,255,.12);border-radius:0;color:var(--text);
  font:13px var(--mono);padding:10px 12px;
}
input:focus,select:focus,textarea:focus{border-color:var(--cyan);box-shadow:0 0 0 1px rgba(48,217,200,.5),0 0 18px rgba(48,217,200,.18);outline:none}
input::placeholder,textarea::placeholder{color:#6b5c58}
select{appearance:none;background-image:linear-gradient(45deg,transparent 50%,var(--cyan) 50%),linear-gradient(135deg,var(--cyan) 50%,transparent 50%);
  background-position:calc(100% - 16px) 50%,calc(100% - 11px) 50%;background-size:5px 5px,5px 5px;background-repeat:no-repeat;padding-right:32px}
button.btn{
  font:700 11px var(--head);letter-spacing:.16em;text-transform:uppercase;border-radius:0;padding:11px 16px;
  background:linear-gradient(180deg,#2a201e,#180f0e);border:1px solid rgba(48,217,200,.35);color:var(--text);
  clip-path:polygon(0 0,calc(100% - 9px) 0,100% 9px,100% 100%,9px 100%,0 calc(100% - 9px));
  transition:background .16s,color .16s,box-shadow .16s;
}
button.btn:hover{background:rgba(48,217,200,.14);border-color:var(--cyan);color:#fff;box-shadow:0 0 20px rgba(48,217,200,.22);filter:none}
button.btn.primary{background:linear-gradient(180deg,var(--orange),#c04f1d);border-color:var(--orange);color:#1b0c04;box-shadow:0 0 18px rgba(226,103,43,.3)}
button.btn.primary:hover{background:linear-gradient(180deg,#f08a52,#d05a22);color:#1b0c04}
button.btn.danger{border-color:var(--magenta);color:var(--magenta);background:rgba(232,72,58,.07)}
button.btn.danger:hover{background:rgba(232,72,58,.18);color:#fff;box-shadow:0 0 20px rgba(232,72,58,.25)}
button.btn.sm{padding:7px 12px;font-size:10px;letter-spacing:.12em}
button:focus-visible,[tabindex]:focus-visible{outline:2px solid var(--acid);outline-offset:2px}
.hint a{color:var(--cyan)}
.hint{font:500 11px var(--mono);letter-spacing:.04em;color:var(--muted)}

.srow{background:linear-gradient(90deg,rgba(48,217,200,.06),rgba(21,21,29,.9) 40%);border:1px solid rgba(255,255,255,.08);
  border-left:2px solid rgba(48,217,200,.55);border-radius:0;padding:9px 12px;font-size:12px}
.srow:hover{border-color:rgba(48,217,200,.35);border-left-color:var(--cyan);background:linear-gradient(90deg,rgba(48,217,200,.12),rgba(21,21,29,.95) 55%)}

.gl small{font:600 9px var(--mono);letter-spacing:.28em;color:rgba(48,217,200,.6)}
.gauge{opacity:.9}
.gauge span{width:7px;background:repeating-linear-gradient(0deg,var(--cyan) 0 2px,transparent 2px 6px);filter:drop-shadow(0 0 4px rgba(48,217,200,.55))}
.gauge.go span{background:repeating-linear-gradient(0deg,var(--acid) 0 2px,transparent 2px 6px);filter:drop-shadow(0 0 4px rgba(252,238,10,.45))}

.viewport::before{
  background:
    radial-gradient(ellipse 55% 42% at 50% 40%,rgba(48,217,200,.10),transparent 70%),
    radial-gradient(ellipse 34% 26% at 50% 58%,rgba(232,72,58,.07),transparent 72%)}
.viewport::after{
  content:'';position:absolute;inset:0;z-index:0;pointer-events:none;
  background-image:linear-gradient(rgba(48,217,200,.05) 1px,transparent 1px),linear-gradient(90deg,rgba(48,217,200,.05) 1px,transparent 1px);
  background-size:38px 38px;
  mask-image:radial-gradient(ellipse 70% 55% at 50% 52%,#000 0%,transparent 75%)}
.scan{background:var(--cyan);box-shadow:0 0 16px rgba(48,217,200,.8);opacity:.16;left:0;right:0;height:1px}
.tag{font:600 9px var(--mono);letter-spacing:.2em;text-transform:uppercase;color:rgba(48,217,200,.72);border-color:rgba(48,217,200,.22)}
.tag::before{content:'[ ';color:var(--magenta)}
.tag::after{content:' ]';color:var(--magenta)}
.vp-btn{
  font:700 10px var(--head);letter-spacing:.18em;text-transform:uppercase;border-radius:0;padding:8px 13px;
  background:rgba(10,10,15,.82);border:1px solid rgba(48,217,200,.28);color:var(--mutedl);
  clip-path:polygon(0 0,calc(100% - 8px) 0,100% 8px,100% 100%,8px 100%,0 calc(100% - 8px));
}
.vp-btn:hover{color:var(--cyan);border-color:var(--cyan);background:rgba(48,217,200,.12);box-shadow:0 0 18px rgba(48,217,200,.2)}
.vp-btn.on{color:#1b0c04;background:linear-gradient(180deg,var(--orange),#c04f1d);border-color:var(--orange);box-shadow:0 0 22px rgba(226,103,43,.45)}
.vp-tip{background:rgba(8,8,13,.96);border:1px solid rgba(48,217,200,.5);border-radius:0;font:600 10px var(--mono);
  letter-spacing:.12em;text-transform:uppercase;box-shadow:0 0 22px rgba(48,217,200,.18)}
.vp-tip i{color:var(--magenta);margin-right:7px}
.vp-hint{font:500 9px var(--mono);letter-spacing:.2em;color:rgba(119,119,130,.9)}

.vp-sheet{
  background:linear-gradient(180deg,rgba(16,16,23,.98),rgba(8,8,12,.99));
  border:1px solid rgba(48,217,200,.35);border-bottom:none;border-radius:0;
  clip-path:polygon(0 0,calc(100% - 18px) 0,100% 18px,100% 100%,0 100%);
  box-shadow:0 -10px 40px rgba(0,0,0,.6),inset 0 1px 0 rgba(48,217,200,.25);
}
.vp-sheet.on{box-shadow:0 -10px 40px rgba(0,0,0,.6),inset 0 1px 0 rgba(48,217,200,.35),0 0 30px rgba(48,217,200,.08)}
.pi-h h4{font:600 15px var(--disp);letter-spacing:.1em;text-transform:uppercase;color:#fff}
.pi-id{font:700 9.5px var(--mono);letter-spacing:.12em;color:#1b0c04;background:var(--cyan);border-radius:0;padding:3px 7px;
  clip-path:polygon(0 0,calc(100% - 5px) 0,100% 5px,100% 100%,5px 100%,0 calc(100% - 5px))}
.pi-x{border-radius:0;border:1px solid rgba(255,255,255,.16);color:var(--mutedl);background:rgba(255,255,255,.03)}
.pi-x:hover{color:var(--magenta);border-color:var(--magenta)}
.pi-tags span{font:600 9px var(--mono);letter-spacing:.12em;text-transform:uppercase;color:var(--cyan);
  border:1px solid rgba(48,217,200,.35);background:rgba(48,217,200,.06);border-radius:0;padding:3px 7px}
.pi-d{color:var(--mutedl);font-size:12px;line-height:1.55}
.pi-kv dt{font:600 9.5px var(--mono);letter-spacing:.12em;text-transform:uppercase;color:var(--muted)}
.pi-kv dd{font:600 11.5px var(--mono);color:var(--cyan)}
.pi-chips{border-top:1px solid rgba(48,217,200,.14);background:rgba(8,8,12,.98)}
.pi-chip{font:600 9.5px var(--mono);letter-spacing:.08em;text-transform:uppercase;border-radius:0;padding:4px 8px;
  background:#180f0e;border:1px solid rgba(255,255,255,.12);color:var(--mutedl)}
.pi-chip:hover{color:var(--text);border-color:rgba(48,217,200,.4)}
.pi-chip.on{border-color:var(--orange);color:var(--orange);background:rgba(226,103,43,.14);box-shadow:0 0 12px rgba(226,103,43,.2)}
.pi-nav{background:rgba(8,8,12,.99);border-top:1px solid rgba(48,217,200,.16);border-radius:0;
  font:600 10px var(--mono);letter-spacing:.14em;color:var(--muted)}

.foot{font:500 9.5px var(--mono);letter-spacing:.2em;text-transform:uppercase;color:rgba(119,119,130,.85)}
.termout,.logbox{background:#0d0807;border-color:rgba(48,217,200,.14)!important}
.termout p{font-size:12px}

*::-webkit-scrollbar{width:8px;height:8px}
*::-webkit-scrollbar-track{background:#0a0506}
*::-webkit-scrollbar-thumb{background:linear-gradient(180deg,rgba(48,217,200,.55),rgba(232,72,58,.4));border-radius:0}

@media(max-width:640px){
  .brand h1{font-size:17px;letter-spacing:.12em}
  .brand p{letter-spacing:.24em;font-size:9px}
  .toplinks button{padding:7px 10px;font-size:10.5px;letter-spacing:.12em}
  .pill{padding:8px 13px;font-size:10.5px;letter-spacing:.14em}
  .sec h3{font-size:10.5px;letter-spacing:.16em}
  .card{padding:15px 15px}
}
@media(prefers-reduced-motion:reduce){body::after{display:none}}

button.hint,button.hint:hover{background:none;border:none;border-bottom:1px dashed rgba(48,217,200,.55);color:var(--cyan);
  cursor:pointer;padding:0 1px;font:inherit;letter-spacing:.04em}
button.hint:hover{color:#fff;border-bottom-color:var(--magenta)}

input,select,textarea{background:#110b0a;border-color:rgba(48,217,200,.18);box-shadow:inset 0 0 12px rgba(48,217,200,.04)}
input:hover,select:hover,textarea:hover{border-color:rgba(48,217,200,.32)}
input[type=file]{padding:8px 10px;font-size:11px}
input[type=file]::file-selector-button{background:rgba(48,217,200,.14);border:1px solid rgba(48,217,200,.4);color:var(--cyan);
  font:700 10px var(--head);letter-spacing:.12em;text-transform:uppercase;padding:7px 10px;margin-right:10px;cursor:pointer}

:root{
  --bg0:#070809; --bg1:#0C0F11; --card:#0F1214; --card2:#0B0E10; --cardb:rgba(255,255,255,.08);
  --cyan:#5CFFB1; --magenta:#8FA3AD; --acid:#FFB000; --orange:#5CFFB1; --orange-d:#2FBF83; --red:#FF5A5A; --gold:#FFB000;
  --text:#E6F2EE; --muted:#6C7A80; --mutedl:#9FB0B6; --disp:'IBM Plex Mono',monospace;
}
body{background:radial-gradient(ellipse 70% 45% at 15% -10%,rgba(92,255,177,.07),transparent 60%),linear-gradient(180deg,#070809,#050607);background-attachment:fixed}
body::before{background-image:linear-gradient(rgba(255,255,255,.03) 1px,transparent 1px),linear-gradient(90deg,rgba(255,255,255,.03) 1px,transparent 1px);background-size:44px 44px}
.card{border-color:rgba(255,255,255,.09);background:linear-gradient(180deg,rgba(17,20,22,.97),rgba(9,11,12,.97));box-shadow:inset 0 1px 0 rgba(92,255,177,.07)}
.card::before{background:linear-gradient(135deg,transparent calc(50% - 1px),rgba(92,255,177,.6) calc(50% - 1px),rgba(92,255,177,.6) calc(50% + .5px),transparent calc(50% + .5px))}
.card::after{background:linear-gradient(135deg,transparent calc(50% - 1px),rgba(255,255,255,.25) calc(50% - 1px),rgba(255,255,255,.25) calc(50% + .5px),transparent calc(50% + .5px))}
.brand h1{text-shadow:0 0 18px rgba(92,255,177,.4)}
.brand h1::after{background:var(--cyan);box-shadow:0 0 10px var(--cyan)}
.brand p{color:var(--mutedl)}
.toplinks button.on{color:var(--cyan);border-color:rgba(92,255,177,.5);background:linear-gradient(180deg,rgba(92,255,177,.14),transparent);box-shadow:inset 0 -2px 0 var(--cyan)}
.toplinks button.on::before{background:var(--cyan);box-shadow:0 0 8px var(--cyan)}
.pill.on{background:linear-gradient(180deg,var(--cyan),#2FBF83);color:#04140D;box-shadow:0 0 18px rgba(92,255,177,.28)}
.pill:hover{border-color:rgba(92,255,177,.45)}
button.btn{border-color:rgba(92,255,177,.28)}
button.btn:hover{background:rgba(92,255,177,.12);border-color:var(--cyan);box-shadow:0 0 16px rgba(92,255,177,.18)}
button.btn.primary{background:linear-gradient(180deg,var(--cyan),#2FBF83);color:#04140D;box-shadow:0 0 16px rgba(92,255,177,.25)}
button.btn.danger{color:#FF5A5A;border-color:#FF5A5A;background:rgba(255,90,90,.06)}
.chip{border-color:rgba(92,255,177,.4);color:var(--cyan);background:rgba(92,255,177,.06)}
input,select,textarea{border-color:rgba(255,255,255,.13);background:#080A0B}
input:focus,select:focus,textarea:focus{border-color:var(--cyan);box-shadow:0 0 0 1px rgba(92,255,177,.45),0 0 16px rgba(92,255,177,.14)}
.srow{border-left-color:rgba(92,255,177,.5);background:linear-gradient(90deg,rgba(92,255,177,.05),rgba(15,18,20,.9) 40%)}
.sec h3::before{background:var(--cyan);box-shadow:0 0 9px var(--cyan)}
.viewport::before{background:radial-gradient(ellipse 55% 42% at 50% 40%,rgba(92,255,177,.08),transparent 70%)}
.viewport::after{background-image:linear-gradient(rgba(92,255,177,.04) 1px,transparent 1px),linear-gradient(90deg,rgba(92,255,177,.04) 1px,transparent 1px)}
.vp-btn.on{background:linear-gradient(180deg,var(--cyan),#2FBF83);color:#04140D}
.pi-id{background:var(--cyan);color:#04140D}
.pi-kv dd{color:var(--cyan)}
.vp-sheet{border-color:rgba(92,255,177,.3)}
.gauge span{background:repeating-linear-gradient(0deg,var(--cyan) 0 2px,transparent 2px 6px);filter:drop-shadow(0 0 4px rgba(92,255,177,.45))}

html,body{min-height:100%;overflow-x:hidden}
body{font-family:var(--sans,system-ui,-apple-system,"Segoe UI",sans-serif);color:var(--text,#E6F2EE)}
.topbar{position:sticky;top:0;z-index:10;display:flex;align-items:center;justify-content:space-between;gap:14px;flex-wrap:wrap;padding:13px clamp(14px,2vw,28px);border-bottom:1px solid rgba(92,255,177,.14);background:rgba(7,9,10,.91);backdrop-filter:blur(14px)}
.brand{display:flex;align-items:center;gap:12px}.title{font:700 22px var(--head,'Rajdhani',sans-serif);letter-spacing:.05em;margin:0;color:var(--text,#E6F2EE)}
.brand-mark{display:block;width:35px;height:37px;object-fit:contain;filter:brightness(0) invert(1);opacity:.94;flex:0 0 auto}
.subtitle{margin:4px 0 0;color:var(--mutedl,#9FB0B6);font:600 10px var(--mono,ui-monospace,monospace);letter-spacing:.16em;text-transform:uppercase}.nav{display:flex;align-items:center;gap:20px;flex-wrap:wrap}
.navlink{color:var(--mutedl,#9FB0B6);text-decoration:none;font-weight:600;font-size:13px;padding:5px 0;border-bottom:2px solid transparent}
button.navlink{appearance:none;background:none;border:0;border-bottom:2px solid transparent;cursor:pointer;font-family:inherit}
.navlink:hover,.navlink[href="/index.html"],.navlink.active{color:var(--cyan,#5CFFB1);border-color:rgba(92,255,177,.5);text-decoration:none}
.tabshell{max-width:1500px;margin:0 auto}.tabbar{display:flex;gap:8px;flex-wrap:wrap;padding:16px clamp(14px,2vw,28px) 0;border-bottom:1px solid rgba(255,255,255,.07)}
.tabbtn{appearance:none;border:1px solid var(--cardb,rgba(255,255,255,.08));border-radius:999px;background:rgba(255,255,255,.025);color:var(--mutedl,#9FB0B6);font:600 12px var(--sans,system-ui,sans-serif);padding:8px 16px;margin:0 0 10px;cursor:pointer;transition:all .18s}
.tabbtn:hover{border-color:rgba(92,255,177,.4);color:var(--text,#E6F2EE)}.tabbtn.active{background:linear-gradient(180deg,#5CFFB1,#2FBF83);border-color:#5CFFB1;color:#04140D;box-shadow:0 0 16px rgba(92,255,177,.18)}
.tabpanel[hidden],[hidden]{display:none!important}
.stage{max-width:1500px;margin:18px auto 0;padding:0 clamp(14px,2vw,28px) 28px;display:grid;grid-template-columns:30px minmax(0,1fr) minmax(360px,460px) minmax(0,1fr) 30px;gap:18px;align-items:start}
.col{display:flex;flex-direction:column;gap:18px;min-width:0}.sec h3{font:700 16px var(--head,'Rajdhani',sans-serif);letter-spacing:.04em;margin:0 0 10px;color:var(--text,#E6F2EE);display:flex;align-items:center;gap:9px}
.sec h3::before{content:"";width:6px;height:6px;border-radius:50%;background:var(--cyan,#5CFFB1);box-shadow:0 0 8px var(--cyan,#5CFFB1)}
.card{min-width:0;overflow:hidden;padding:16px 18px;background:linear-gradient(180deg,rgba(17,20,22,.97),rgba(9,11,12,.97));border:1px solid rgba(255,255,255,.09);border-radius:16px;box-shadow:inset 0 1px 0 rgba(92,255,177,.07),0 12px 30px rgba(0,0,0,.24);clip-path:none}
.cardhead{display:flex;align-items:center;justify-content:space-between;gap:10px;flex-wrap:wrap;margin:0 0 12px}.cardhead h2,h2{font:700 15px var(--head,'Rajdhani',sans-serif);letter-spacing:.04em;margin:0;color:var(--text,#E6F2EE)}
.chips{display:flex;flex-wrap:wrap;gap:6px;margin:0 0 12px}.chip{display:inline-flex;align-items:center;justify-content:center;padding:5px 9px;border:1px solid rgba(92,255,177,.34);border-radius:999px;background:rgba(92,255,177,.06);color:var(--cyan,#5CFFB1);font:600 10px var(--mono,ui-monospace,monospace);letter-spacing:.04em;white-space:nowrap}
.chip.good{color:#5CFFB1;border-color:rgba(92,255,177,.4);background:rgba(92,255,177,.08)}.chip.off,.chip.subtle,.chip.idle{color:var(--mutedl,#9FB0B6);border-color:rgba(255,255,255,.12);background:rgba(255,255,255,.025)}.chip.warn{color:#FFB000}.chip.bad{color:#FF5A5A;border-color:rgba(255,90,90,.4)}
.kv{display:grid;grid-template-columns:minmax(90px,112px) minmax(0,1fr);gap:7px 10px;margin:0 0 12px;padding:0;border:0;font-size:12px}.kv dt{color:var(--mutedl,#9FB0B6);font-size:12px}.kv dd{margin:0;min-width:0;overflow-wrap:anywhere;color:var(--text,#E6F2EE);font:500 12px var(--mono,ui-monospace,monospace)}
.l,.label{display:block;color:var(--mutedl,#9FB0B6);margin:0 0 6px;font-size:12px}.stack{display:flex;flex-direction:column;gap:11px}.field{display:flex;flex-direction:column;gap:6px;min-width:0}
.input,select,textarea,input{min-width:0;background:#080A0B;border:1px solid rgba(255,255,255,.13);color:var(--text,#E6F2EE);font:13px var(--mono,ui-monospace,monospace);padding:10px 12px;border-radius:9px;outline:none;max-width:100%}
input:focus,select:focus,textarea:focus{border-color:var(--cyan,#5CFFB1);box-shadow:0 0 0 1px rgba(92,255,177,.35),0 0 14px rgba(92,255,177,.12)}
input::placeholder,textarea::placeholder{color:#6c7a80}input[type="checkbox"]{accent-color:var(--cyan,#5CFFB1);width:auto}input[type="color"]{height:40px;padding:4px}input[type="file"]{font:12px var(--sans,system-ui,sans-serif)}
.btnrow,.actions{display:flex;align-items:center;gap:8px;flex-wrap:wrap;margin-top:10px}.full-btn{width:100%;margin-top:13px}
button.btn,.btn{appearance:none;display:inline-flex;justify-content:center;align-items:center;min-height:36px;padding:8px 14px;border:1px solid rgba(92,255,177,.28);border-radius:999px;background:#14191a;color:var(--text,#E6F2EE);font:600 12px var(--sans,system-ui,sans-serif);cursor:pointer;user-select:none;transition:filter .15s,border-color .15s,transform .15s}
button.btn:hover,.btn:hover{filter:brightness(1.15);border-color:var(--cyan,#5CFFB1)}button.btn:active,.btn:active{transform:translateY(1px)}button.btn.primary,.btn.primary{background:linear-gradient(180deg,#5CFFB1,#2FBF83);border-color:#5CFFB1;color:#04140D;font-weight:700}
button.btn.ghost,.btn.ghost{background:transparent;border-color:rgba(255,255,255,.15)}button.btn.small,.btn.small,button.btn.sm,.btn.sm{min-height:29px;padding:5px 10px;font-size:11px;white-space:nowrap}
.hint,.p{color:var(--mutedl,#9FB0B6);font-size:12px;line-height:1.5;margin:9px 0 0}.hint a{color:var(--cyan,#5CFFB1)}.muted{color:var(--mutedl,#9FB0B6)}
.grid{max-width:1400px;margin:0 auto;padding:18px clamp(14px,2vw,28px) 28px;display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:16px;align-items:start}.span2{grid-column:span 2}
.list{list-style:none;margin:0;padding:0;display:flex;flex-direction:column;gap:8px;min-width:0}.li,.list .row{display:flex;align-items:center;justify-content:space-between;gap:9px;padding:9px 11px;border:1px solid rgba(255,255,255,.09);border-left:2px solid rgba(92,255,177,.5);border-radius:9px;background:linear-gradient(90deg,rgba(92,255,177,.05),rgba(15,18,20,.9) 40%);min-width:0}.li-name,.li code,.list .row code{flex:1 1 auto;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;display:block;color:var(--text,#E6F2EE);cursor:pointer}.li .right,.list .row .actions{flex:0 0 auto;display:flex;gap:6px;align-items:center}
.log{margin:0;padding:12px;border:1px solid rgba(92,255,177,.18);border-radius:10px;background:#060809;min-height:120px;white-space:pre-wrap;overflow:auto;color:#c9d7d1;font:12px/1.5 var(--mono,ui-monospace,monospace)}.term{height:65vh;min-height:320px;overflow:auto;white-space:pre-wrap;padding:12px;border:1px solid rgba(92,255,177,.2);border-radius:10px;background:#060809;color:#d7e5df;font:12px/1.5 var(--mono,ui-monospace,monospace)}.editor{width:100%;min-height:220px;padding:12px;border:1px solid rgba(92,255,177,.2);border-radius:10px;background:#060809;color:var(--text);font:12px/1.5 var(--mono,ui-monospace,monospace);resize:vertical}
.footer{max-width:1500px;margin:0 auto;padding:0 clamp(14px,2vw,28px) 22px;display:flex;gap:10px;flex-wrap:wrap;color:var(--mutedl,#9FB0B6);font:11px var(--mono,ui-monospace,monospace)}
.hero{position:relative;height:680px;display:flex;justify-content:center;align-items:center;overflow:hidden;min-width:0}.viewport{position:absolute;inset:0;border-radius:20px;isolation:isolate;z-index:1;overflow:hidden;background:radial-gradient(ellipse 60% 45% at 50% 48%,rgba(92,255,177,.045),transparent 72%)}
.viewport::before{content:"";position:absolute;inset:0;border-radius:inherit;pointer-events:none;z-index:0;background:radial-gradient(ellipse 55% 42% at 50% 40%,rgba(92,255,177,.08),transparent 70%)}
.viewport::after{content:"";position:absolute;inset:0;pointer-events:none;z-index:0;background-image:linear-gradient(rgba(92,255,177,.035) 1px,transparent 1px),linear-gradient(90deg,rgba(92,255,177,.035) 1px,transparent 1px);background-size:36px 36px;mask-image:radial-gradient(ellipse at center,black,transparent 80%)}
#glcanvas{position:absolute;inset:0;width:100%;height:100%;display:block;z-index:1;cursor:grab;outline:none;touch-action:none;overscroll-behavior:contain}#glcanvas:active{cursor:grabbing}
.pad{position:absolute;bottom:8px;left:50%;width:200px;height:40px;margin-left:-100px;border-radius:50%;border:1px solid var(--cyan,#5CFFB1);box-shadow:0 0 30px rgba(92,255,177,.28),inset 0 0 22px rgba(92,255,177,.12);transform:scaleY(.4);z-index:0;pointer-events:none}.pad.b{width:250px;margin-left:-125px;bottom:0;opacity:.3}
.scan{position:absolute;left:8%;right:8%;height:1px;background:var(--cyan,#5CFFB1);box-shadow:0 0 14px var(--cyan,#5CFFB1);opacity:.15;animation:sc 6s linear infinite;z-index:0;pointer-events:none}@keyframes sc{0%{top:8%}100%{top:84%}}
.tag{position:absolute;font:10px var(--mono,ui-monospace,monospace);color:var(--mutedl,#9FB0B6);border-top:1px solid rgba(92,255,177,.28);padding-top:3px;white-space:nowrap;z-index:3;pointer-events:none;letter-spacing:.06em}.tag.a{top:6px;left:4px}.tag.c{top:6px;right:4px;border-top:1px solid rgba(92,255,177,.28);border-bottom:0;padding:3px 0 0}
.vp-tip{position:absolute;z-index:7;pointer-events:none;transform:translate(-50%,-150%);background:rgba(8,11,12,.96);border:1px solid rgba(92,255,177,.45);color:var(--text,#E6F2EE);font:600 11px var(--mono,ui-monospace,monospace);padding:5px 9px;border-radius:8px;white-space:nowrap;opacity:0;transition:opacity .12s;box-shadow:0 6px 20px rgba(0,0,0,.5)}.vp-tip.on{opacity:1}.vp-tip i{font-style:normal;color:var(--cyan,#5CFFB1);margin-right:6px}
.vp-tools{position:absolute;top:40px;right:26px;left:auto;bottom:auto;z-index:4;display:flex;flex-direction:column;align-items:stretch;gap:8px;pointer-events:none}.vp-btn{pointer-events:auto;min-width:102px;background:rgba(14,18,19,.88);border:1px solid rgba(255,255,255,.13);color:var(--mutedl,#9FB0B6);font:600 11px var(--sans,system-ui,sans-serif);letter-spacing:.14em;text-transform:uppercase;padding:10px 13px;border-radius:0;cursor:pointer;backdrop-filter:blur(6px)}.vp-btn:hover{color:var(--text,#E6F2EE);border-color:var(--cyan,#5CFFB1)}.vp-btn.on{border-color:var(--cyan,#5CFFB1);color:#04140D;background:linear-gradient(180deg,#5CFFB1,#2FBF83);box-shadow:0 0 16px rgba(92,255,177,.2)}
.vp-sheet{position:absolute;left:0;right:0;bottom:0;z-index:5;max-height:56%;background:linear-gradient(180deg,rgba(17,21,22,.98),rgba(8,10,11,.99));border:1px solid rgba(92,255,177,.3);border-radius:16px;padding:0;display:flex;flex-direction:column;overflow:hidden;box-shadow:0 -12px 40px rgba(0,0,0,.55),inset 0 1px 0 rgba(255,255,255,.05);transform:translateY(calc(100% + 16px));opacity:0;pointer-events:none;transition:transform .4s cubic-bezier(.2,.85,.2,1),opacity .28s}.vp-sheet.on{transform:none;opacity:1;pointer-events:auto}
.pi-h{display:flex;align-items:center;gap:8px;margin:0;padding:12px 14px 2px}.pi-h h4{font:700 17px var(--head,'Rajdhani',sans-serif);margin:0;letter-spacing:.04em;text-transform:uppercase}.pi-id{font:600 10px var(--mono,ui-monospace,monospace);color:#04140D;background:var(--cyan,#5CFFB1);padding:2px 6px;border-radius:5px;letter-spacing:.08em}.pi-x{margin-left:auto;background:none;border:1px solid rgba(255,255,255,.15);color:var(--mutedl,#9FB0B6);width:26px;height:26px;border-radius:8px;cursor:pointer;font-size:15px;line-height:1;flex-shrink:0}.pi-x:hover{color:#FF5A5A;border-color:#FF5A5A}
.pi-tags{display:flex;flex-wrap:wrap;gap:5px;margin:0 0 9px}.pi-tags span{font:600 10px var(--mono,ui-monospace,monospace);color:var(--cyan,#5CFFB1);border:1px solid rgba(92,255,177,.35);padding:2px 7px;border-radius:999px;background:rgba(92,255,177,.06)}.pi-d{color:var(--mutedl,#9FB0B6);font-size:12px;line-height:1.52;margin:0 0 10px}.pi-kv{display:grid;grid-template-columns:auto 1fr;gap:5px 12px;margin:0 0 11px;font-size:12px}.pi-kv dt{color:var(--mutedl,#9FB0B6)}.pi-kv dd{margin:0;font-family:var(--mono,ui-monospace,monospace);color:var(--cyan,#5CFFB1);font-size:11.5px}.pi-chips{display:flex;flex-wrap:nowrap;gap:5px;margin:0 12px 8px;padding:9px 0 2px;border-top:1px solid rgba(255,255,255,.09);overflow-x:auto;scrollbar-width:thin}.pi-chip{flex:0 0 auto;font:500 10.5px var(--sans,system-ui,sans-serif);padding:4px 9px;border-radius:999px;border:1px solid rgba(255,255,255,.12);background:#121718;color:var(--mutedl,#9FB0B6);cursor:pointer;white-space:nowrap}.pi-chip:hover{color:var(--text,#E6F2EE)}.pi-chip.on{border-color:var(--cyan,#5CFFB1);color:var(--cyan,#5CFFB1);background:rgba(92,255,177,.1)}.pi-body{overflow:auto;overscroll-behavior:contain;padding:8px 14px 4px;min-height:0;flex:1 1 auto;scrollbar-width:thin}.pi-nav{display:flex;align-items:center;gap:7px;font:600 11px var(--mono,ui-monospace,monospace);color:var(--mutedl,#9FB0B6);flex:0 0 auto;padding:8px 12px 11px;background:rgba(8,10,11,.98);border-top:1px solid rgba(255,255,255,.09);border-radius:0 0 16px 16px}.pi-nav span{margin-right:auto;white-space:nowrap}.vp-err{position:absolute;inset:0;display:flex;align-items:center;justify-content:center;text-align:center;padding:24px;color:var(--mutedl,#9FB0B6);font-size:13px;z-index:6}
.gl{display:flex;flex-direction:column;align-items:center;gap:8px}.gauge{height:100%;min-height:380px;display:flex;justify-content:center;gap:5px;opacity:.82}.gauge span{width:8px;background:repeating-linear-gradient(0deg,var(--cyan,#5CFFB1) 0 2px,transparent 2px 6px);align-self:stretch;mask:linear-gradient(0deg,#000 var(--h),transparent var(--h));filter:drop-shadow(0 0 4px rgba(92,255,177,.4))}.gauge.go span{background:repeating-linear-gradient(0deg,#9FB0B6 0 2px,transparent 2px 6px)}.gl small{color:var(--mutedl,#9FB0B6);writing-mode:vertical-rl;font-size:9px;letter-spacing:.18em}
@media(max-width:1250px){.stage{grid-template-columns:minmax(0,1fr) minmax(340px,420px) minmax(0,1fr)}.gl{display:none}.hero{height:600px}}
@media(max-width:1100px){.stage{grid-template-columns:repeat(2,minmax(0,1fr))}.hero{grid-column:1/-1;order:-1;height:540px}}
@media(max-width:700px){.topbar{align-items:flex-start;padding:12px 14px}.nav{gap:12px}.navlink{font-size:12px}.tabbar{padding:12px 14px 0;gap:6px}.tabbtn{padding:8px 13px;font-size:11px}.stage{grid-template-columns:1fr;padding:14px;gap:14px}.hero{height:520px;order:-1;grid-column:auto}.col{gap:13px}.grid{grid-template-columns:1fr;padding:14px;gap:12px}.span2{grid-column:auto}.card{padding:14px}.kv{grid-template-columns:88px minmax(0,1fr);gap:7px 9px}.footer{padding:0 14px 18px}.vp-tools{bottom:32px}.vp-sheet{max-height:61%}.pi-nav{gap:5px;padding-left:8px;padding-right:8px}.pi-nav .btn{padding:5px 8px}}
@media(max-width:380px){.title{font-size:20px}.tabbtn{padding:7px 10px}.hero{height:480px}.pi-nav{font-size:10px}}
@media(prefers-reduced-motion:reduce){.scan{animation:none}}
button:focus-visible,a:focus-visible,input:focus-visible,select:focus-visible,textarea:focus-visible,[tabindex]:focus-visible{outline:2px solid var(--cyan,#5CFFB1);outline-offset:2px}

#out.term{padding:20px 22px;line-height:1.65;border-radius:12px;}
@media(max-width:700px){#glcanvas{touch-action:pan-y}#out.term{padding:18px 18px}}

.lib-folder{margin:0;padding:0;border:1px solid rgba(92,255,177,.16);border-left:2px solid rgba(92,255,177,.42);border-radius:9px;background:linear-gradient(135deg,rgba(92,255,177,.035),rgba(15,18,20,.88));overflow:hidden}
.lib-folder summary{list-style:none;display:flex;align-items:center;gap:10px;padding:11px 13px;color:var(--text,#E6F2EE);font:600 12px var(--mono,ui-monospace,monospace);cursor:pointer;user-select:none}
.lib-folder summary::-webkit-details-marker{display:none}
.lib-folder summary::after{content:'+';margin-left:8px;color:var(--cyan,#5CFFB1);font:700 16px var(--mono,ui-monospace,monospace)}
.lib-folder details[open]>summary::after{content:'−';color:var(--cyan,#5CFFB1)}
.folder-count{margin-left:auto;color:var(--mutedl,#9FB0B6);font:11px var(--mono,ui-monospace,monospace)}
.lib-items{margin:0;padding:8px;border-top:1px solid rgba(92,255,177,.12);gap:8px;background:rgba(0,0,0,.12)}
.lib-items .li{margin:0}
@media(max-width:700px){.vp-tools{top:40px;right:12px;left:auto;bottom:auto}}

.brand h1,.brand-stack h1,.title{color:#E6F2EE;letter-spacing:.18em;text-transform:uppercase}
.brand h1::after{background:var(--cyan,#5CFFB1);box-shadow:0 0 10px var(--cyan,#5CFFB1)}
.toplinks button,.navlink{position:relative;border-radius:0;font:600 11px var(--mono,ui-monospace,monospace);letter-spacing:.16em;text-transform:uppercase;color:var(--mutedl,#9FB0B6)}
.toplinks button:hover,.navlink:hover{color:var(--cyan,#5CFFB1);border-color:rgba(92,255,177,.45);background:rgba(92,255,177,.06)}
.toplinks button.on,.navlink.active,.navlink[href="/index.html"]{color:var(--cyan,#5CFFB1);border-color:rgba(92,255,177,.5);background:linear-gradient(180deg,rgba(92,255,177,.14),transparent);box-shadow:inset 0 -2px 0 var(--cyan,#5CFFB1)}
.toplinks button.on::before,.navlink.active::before{content:"";position:absolute;left:-1px;top:-1px;width:6px;height:6px;background:var(--cyan,#5CFFB1);box-shadow:0 0 8px var(--cyan,#5CFFB1)}
.pills,.tabbar{gap:8px;border-bottom:1px solid rgba(92,255,177,.16);padding-bottom:10px}
.pill,.tabbtn{border-radius:0;border:1px solid rgba(92,255,177,.2);background:linear-gradient(180deg,#111416,#090b0c);color:var(--mutedl,#9FB0B6);font:600 11px var(--mono,ui-monospace,monospace);letter-spacing:.18em;text-transform:uppercase;clip-path:polygon(0 0,calc(100% - 10px) 0,100% 10px,100% 100%,10px 100%,0 calc(100% - 10px))}
.pill:hover,.tabbtn:hover{color:var(--text,#E6F2EE);border-color:rgba(92,255,177,.48);background:rgba(92,255,177,.08)}
.pill.on,.tabbtn.active{color:#04140D;background:linear-gradient(180deg,#5CFFB1,#2FBF83);border-color:#5CFFB1;box-shadow:0 0 18px rgba(92,255,177,.28);font-weight:700}
.sec h3{font:600 11px var(--mono,ui-monospace,monospace);letter-spacing:.2em;text-transform:uppercase;color:var(--text,#E6F2EE);gap:9px}
.sec h3::before{content:"";width:5px;height:22px;border-radius:0;background:var(--cyan,#5CFFB1);box-shadow:0 0 9px var(--cyan,#5CFFB1);flex:0 0 auto}
.sec h3::after{content:"";height:1px;min-width:20px;flex:1 1 auto;background:linear-gradient(90deg,rgba(92,255,177,.42),transparent);order:1}
.card{position:relative;border:1px solid rgba(92,255,177,.16);border-radius:0;background:linear-gradient(180deg,rgba(17,20,22,.97),rgba(9,11,12,.97));clip-path:polygon(0 0,calc(100% - 14px) 0,100% 14px,100% 100%,14px 100%,0 calc(100% - 14px));box-shadow:inset 0 1px 0 rgba(92,255,177,.08),0 10px 30px rgba(0,0,0,.32)}
.card::before,.card::after{content:"";position:absolute;width:18px;height:18px;pointer-events:none;z-index:1;background:linear-gradient(135deg,transparent calc(50% - 1px),rgba(92,255,177,.76) calc(50% - 1px),rgba(92,255,177,.76) calc(50% + .5px),transparent calc(50% + .5px))}
.card::before{top:0;right:0}.card::after{bottom:0;left:0;transform:rotate(180deg)}
.chip{border-radius:0;border-color:rgba(92,255,177,.4);color:var(--cyan,#5CFFB1);background:rgba(92,255,177,.06);font:600 10px var(--mono,ui-monospace,monospace);letter-spacing:.1em;text-transform:uppercase;clip-path:polygon(0 0,calc(100% - 7px) 0,100% 7px,100% 100%,7px 100%,0 calc(100% - 7px))}
.chip.good,.chip.on{border-color:rgba(92,255,177,.48);color:var(--cyan,#5CFFB1);background:rgba(92,255,177,.08)}
.chip.idle,.chip.off,.chip.subtle{border-color:rgba(255,255,255,.14);color:var(--mutedl,#9FB0B6);background:rgba(255,255,255,.025)}
.kv dt,label.l,.l,.label,.field label{font:600 10px var(--mono,ui-monospace,monospace);letter-spacing:.15em;text-transform:uppercase;color:var(--mutedl,#9FB0B6)}
.kv dd{color:var(--text,#E6F2EE);font:500 13px var(--mono,ui-monospace,monospace)}
input,select,textarea,.input{border:1px solid rgba(92,255,177,.2);border-radius:0;background:#080A0B;color:var(--text,#E6F2EE);font:13px var(--mono,ui-monospace,monospace);letter-spacing:.02em}
input::placeholder,textarea::placeholder{color:#6C7A80}
input:focus,select:focus,textarea:focus,.input:focus{border-color:var(--cyan,#5CFFB1);box-shadow:0 0 0 1px rgba(92,255,177,.42),0 0 16px rgba(92,255,177,.14);outline:none}
button.btn,.btn,.vp-btn{border-radius:0;font:700 10px var(--mono,ui-monospace,monospace);letter-spacing:.16em;text-transform:uppercase;clip-path:polygon(0 0,calc(100% - 9px) 0,100% 9px,100% 100%,9px 100%,0 calc(100% - 9px))}
button.btn,.btn{border:1px solid rgba(92,255,177,.34);background:linear-gradient(180deg,#14191a,#080A0B);color:var(--text,#E6F2EE)}
button.btn:hover,.btn:hover{border-color:var(--cyan,#5CFFB1);background:rgba(92,255,177,.12);color:#fff;box-shadow:0 0 16px rgba(92,255,177,.18);filter:none}
button.btn.primary,.btn.primary{border-color:#5CFFB1;background:linear-gradient(180deg,#5CFFB1,#2FBF83);color:#04140D;box-shadow:0 0 16px rgba(92,255,177,.25)}
button.btn.danger,.btn.danger{border-color:#FF5A5A;color:#FF5A5A;background:rgba(255,90,90,.06)}
.vp-btn{border:1px solid rgba(92,255,177,.3);background:rgba(7,9,10,.86);color:var(--mutedl,#9FB0B6)}
.vp-btn:hover,.vp-btn.on{border-color:var(--cyan,#5CFFB1);color:var(--cyan,#5CFFB1);background:rgba(92,255,177,.12);box-shadow:0 0 16px rgba(92,255,177,.18)}
.vp-btn.on{color:#04140D;background:linear-gradient(180deg,#5CFFB1,#2FBF83)}
.tag{color:rgba(92,255,177,.76);border-top-color:rgba(92,255,177,.32)}
.tag.a{border-top:1px solid rgba(92,255,177,.32)}.tag.c{border-top:1px solid rgba(92,255,177,.32);border-bottom:0;padding:3px 0 0}
.tag::before,.tag::after{color:var(--mutedl,#9FB0B6)}
.srow,.li,.list .row{border-radius:0;border-left-color:rgba(92,255,177,.55);background:linear-gradient(90deg,rgba(92,255,177,.06),rgba(15,18,20,.94) 45%)}
.lib-folder,details.lib-folder{border:1px solid rgba(92,255,177,.2);border-left:2px solid rgba(92,255,177,.48);border-radius:0;background:linear-gradient(135deg,rgba(92,255,177,.045),rgba(15,18,20,.92));clip-path:polygon(0 0,calc(100% - 12px) 0,100% 12px,100% 100%,12px 100%,0 calc(100% - 12px))}
.lib-folder summary{font:600 11px var(--mono,ui-monospace,monospace);letter-spacing:.12em;text-transform:uppercase}
.vp-sheet{border-radius:0;border-color:rgba(92,255,177,.34);clip-path:polygon(0 0,calc(100% - 18px) 0,100% 18px,100% 100%,0 100%)}
.termout,.term,.log,.logbox,.editor{border-radius:0;border-color:rgba(92,255,177,.22);background:#07090A;color:#D7E5DF}
.foot,.footer{color:rgba(159,176,182,.78);font:500 9px var(--mono,ui-monospace,monospace);letter-spacing:.2em;text-transform:uppercase}
button:focus-visible,a:focus-visible,input:focus-visible,select:focus-visible,textarea:focus-visible,[tabindex]:focus-visible{outline:2px solid var(--cyan,#5CFFB1);outline-offset:2px}
@media(max-width:640px){.sec h3{font-size:10.5px;letter-spacing:.16em}.sec h3::before{height:19px}.card{padding:15px 15px}.pill,.tabbtn{font-size:10.5px;letter-spacing:.14em}.btnrow{gap:8px}}

:root{
  color-scheme:dark;
  --bg0:#07090A;
  --bg1:#0B0E0F;
  --card:#0C0F10;
  --cardb:rgba(92,255,177,.16);
  --cyan:#5CFFB1;
  --orange:#5CFFB1;
  --orange-d:#2FBF83;
  --text:#E6F2EE;
  --muted:#78868A;
  --mutedl:#9FB0B6;
}
html,body{background:#07090A;color:var(--text)}
body{
  background:
    radial-gradient(ellipse 58% 42% at 50% 30%,rgba(92,255,177,.025),transparent 72%),
    #07090A;
}
.topbar{
  min-height:64px;
  padding:10px clamp(18px,2.75vw,48px);
  border-bottom:1px solid rgba(92,255,177,.12);
  background:rgba(7,9,10,.97);
}
.brand{gap:12px}
.brand-mark{width:42px;height:42px;object-fit:contain}
.title{font-size:21px;letter-spacing:.17em}
.subtitle{font:500 9px var(--mono);letter-spacing:.27em;color:#9FB0B6}
.nav{gap:18px}
.navlink{padding:12px 15px;font-size:10px;letter-spacing:.2em}
.tabshell{max-width:1760px;margin:0 auto}
.tabbar{
  padding:16px clamp(18px,2.75vw,48px) 0;
  gap:9px;
  border-bottom:1px solid rgba(92,255,177,.12);
}
.tabbtn{padding:10px 20px;margin-bottom:10px;font-size:10px;letter-spacing:.2em}
.tabbtn.active{
  background:linear-gradient(180deg,#5CFFB1,#2FBF83);
  color:#04140D;
  box-shadow:0 0 15px rgba(92,255,177,.16);
}
.stage{
  max-width:1760px;
  margin:18px auto 0;
  padding:0 clamp(28px,3vw,54px) 28px;
  grid-template-columns:30px minmax(0,1fr) minmax(340px, min(30vw,500px)) minmax(0,1fr) 30px;
  gap:18px;
}
.sec h3{margin-bottom:10px}
.card{
  padding:18px 22px;
  background:linear-gradient(180deg,#101314 0%,#0A0C0D 100%);
  border-color:rgba(92,255,177,.17);
  box-shadow:inset 0 1px 0 rgba(92,255,177,.035),0 12px 28px rgba(0,0,0,.25);
}
.card::before,.card::after{opacity:.85}
.hero{height:660px}
.viewport{border-radius:0;background:transparent}
.viewport::before{
  background:radial-gradient(ellipse 52% 45% at 50% 46%,rgba(92,255,177,.065),rgba(92,255,177,.012) 55%,transparent 76%);
}
.tag{font-size:9px;letter-spacing:.16em;color:rgba(92,255,177,.72)}
.vp-btn{padding:7px 13px;font-size:9px;letter-spacing:.16em}
.chips{gap:7px}
.chip{padding:5px 11px}
.kv{grid-template-columns:128px minmax(0,1fr);row-gap:9px}
input,select,textarea,.input{background:#080A0B;border-color:rgba(92,255,177,.17)}
button.btn.primary,.btn.primary{background:linear-gradient(180deg,#5CFFB1,#2FBF83);color:#04140D}
.srow,.li{background:linear-gradient(90deg,rgba(92,255,177,.055),rgba(12,15,16,.96) 48%)}
.footer{padding-top:4px}
@media(max-width:1250px){
  .stage{grid-template-columns:minmax(0,1fr) minmax(320px,420px) minmax(0,1fr);padding-left:24px;padding-right:24px}
  .hero{height:600px}
}
@media(max-width:1100px){
  .stage{grid-template-columns:repeat(2,minmax(0,1fr))}
  .hero{grid-column:1/-1;order:-1;height:560px}
}
@media(max-width:700px){
  .topbar{padding:12px 14px}
  .brand-mark{width:34px;height:34px}
  .title{font-size:18px}
  .nav{gap:6px}
  .navlink{padding:9px 8px;font-size:9px}
  .tabbar{padding:12px 14px 0;gap:6px}
  .tabbtn{padding:8px 12px;font-size:9px}
  .stage{grid-template-columns:1fr;padding:14px;gap:14px}
  .hero{height:500px;order:-1;grid-column:auto}
  .card{padding:15px}
}

:root{--amber:#E7A326;--amber-glow:rgba(231,163,38,.48)}

.brand-title::after{
  content:"";display:inline-block;width:7px;height:7px;margin-left:10px;
  vertical-align:middle;transform:translateY(-2px);
  background:#5CFFB1;box-shadow:0 0 5px #5CFFB1,0 0 12px rgba(92,255,177,.75);
}

.gauge.go span{
  background:repeating-linear-gradient(0deg,var(--amber) 0 2px,transparent 2px 6px);
  filter:drop-shadow(0 0 4px var(--amber-glow));
}

.hero{height:680px}

.pad,.pad.b{display:none!important}

.vp-tools{align-items:flex-end;gap:6px;right:26px;top:40px}
.vp-btn{
  width:auto;min-width:0;height:35px;padding:0 13px;font-size:10px;line-height:1.5;
  letter-spacing:.18em;border-radius:0;white-space:nowrap;display:flex;align-items:center;justify-content:center;
}
.vp-btn[data-vp="front"]{min-width:93px}
.vp-btn[data-vp="spin"]{min-width:62px}
.vp-btn[data-vp="reset"]{min-width:69px}
@media(max-width:700px){.vp-tools{right:12px;top:40px;align-items:flex-end}.vp-btn{height:32px;padding:0 11px;font-size:9px;line-height:1.4}.vp-btn[data-vp="front"]{min-width:84px}.vp-btn[data-vp="spin"]{min-width:56px}.vp-btn[data-vp="reset"]{min-width:62px}}

.footer{justify-content:flex-end;text-align:right;width:100%;}
.brand-title{display:inline-block;text-shadow:0 0 18px rgba(92,255,177,.32)}
.brand-title::after{background:#5CFFB1;box-shadow:0 0 5px #5CFFB1,0 0 12px rgba(92,255,177,.75)}

.settings-card .stack{gap:14px}
.settings-card .field{display:block;max-width:300px}
.settings-card .field .label{display:block;margin:0 0 7px;color:#77858A;font:600 10px var(--mono);letter-spacing:.17em;text-transform:uppercase}
.settings-card input:not([type=checkbox]){width:100%;max-width:220px;min-height:42px}
.settings-card input[type=number]{max-width:72px}
.settings-card .actions{margin-top:2px}
.settings-card .hint{line-height:1.5}
.device-intro{margin:0 0 12px;color:#9FB0B6;font:13px var(--sans)}
.interface-toggles{display:flex;flex-wrap:wrap;gap:8px;margin:0 0 18px}
.interface-btn{min-height:31px;padding:6px 12px;background:rgba(92,255,177,.035);border:1px solid rgba(92,255,177,.42);color:#5CFFB1;font:700 10px var(--head);letter-spacing:.12em;text-transform:uppercase;cursor:pointer;transition:background .15s,border-color .15s,color .15s,box-shadow .15s}
.interface-btn:hover:not(:disabled){background:rgba(92,255,177,.12);box-shadow:0 0 12px rgba(92,255,177,.12)}
.interface-btn.off{border-color:rgba(159,176,182,.25);color:#839096;background:rgba(255,255,255,.02)}
.interface-btn:disabled{opacity:.45;cursor:not-allowed}
.firmware-label{margin:6px 0 14px;color:#9FB0B6;font:13px var(--sans)}
.reset-divider{height:1px;background:rgba(255,255,255,.07);margin:12px 0 14px}
button.btn.factory-reset,button.btn.danger{background:rgba(255,90,90,.035);border:1px solid rgba(255,90,90,.65);color:#FF6868;box-shadow:none}
button.btn.factory-reset:hover,button.btn.danger:hover{background:rgba(255,90,90,.14);border-color:#FF5A5A;color:#fff;box-shadow:0 0 16px rgba(255,90,90,.16)}
#deviceMessage,#settingsMessage{min-height:16px}
#deviceMessage:empty,#settingsMessage:empty{display:none}
.settings-card .actions{width:100%}
.settings-card .actions .btn{width:100%;max-width:440px;min-height:42px}
.interface-btn{min-width:75px;min-height:30px}
button.btn.factory-reset{min-width:145px;min-height:43px;padding:9px 16px}

#uploadForm input[type=file]{width:100%;max-width:330px;min-height:43px}
#uploadForm input[type=file]::file-selector-button{background:rgba(92,255,177,.10);border:1px solid rgba(92,255,177,.48);color:#5CFFB1}
#uploadForm .btn{width:100%;min-height:42px}
#editorName{width:100%;max-width:220px}
#editorBody{min-height:160px;height:160px;max-height:280px}
.scripts-head{display:block;width:100%}.scripts-head .row{display:flex;flex-wrap:nowrap;width:100%;gap:10px}.scripts-head #filter{flex:1 1 0;width:auto;max-width:none;min-width:0}.editor-actions{display:block;width:100%}.editor-actions .row{display:flex;flex-wrap:nowrap;justify-content:flex-start;gap:8px;width:100%}
.btn.small{padding:7px 11px;font-size:10px;letter-spacing:.11em}
.li .right{display:flex;gap:6px;flex-shrink:0}
.btn.small.danger{border-color:rgba(255,90,90,.7);color:#FF6868;background:rgba(255,90,90,.04)}
.btn.small.danger:hover{background:rgba(255,90,90,.16);color:#fff}
#uploadMessage,#editorMessage{min-height:15px}
#uploadMessage.success,#editorMessage.success{color:#5CFFB1}
#uploadMessage.error,#editorMessage.error{color:#FF6868}
button.btn.primary:hover,.btn.primary:hover{background:linear-gradient(180deg,#7AFFC2,#38D797);border-color:#7AFFC2;color:#04140D;box-shadow:0 0 18px rgba(92,255,177,.28);filter:none}
.terminal-page .navlink[href="/index.html"]{color:var(--mutedl,#9FB0B6);border-color:transparent;background:transparent;box-shadow:none}
.terminal-page #out.term{height:34vh;min-height:240px;max-height:360px}

@media(max-width:700px){
  .settings-card .field{max-width:none}
  .settings-card input:not([type=checkbox]){max-width:none}
  .interface-toggles{gap:6px}
  .interface-btn{flex:1 1 auto}
}

.topbar>.nav{flex-wrap:nowrap;white-space:nowrap;flex:0 0 auto}
.topbar .navlink, .topbar button.navlink{flex:0 0 auto;width:auto;min-width:0}
.logs-view .tabshell{width:100%;max-width:none;margin:0}
.logs-view .tabbar{padding-left:clamp(18px,2.75vw,48px);padding-right:clamp(18px,2.75vw,48px)}
.logs-view .tabbar>.tabbtn[data-tab="logs"].active{background:linear-gradient(180deg,#5CFFB1,#2FBF83);border-color:#5CFFB1;color:#04140D;box-shadow:0 0 18px rgba(92,255,177,.28)}
.topbar{height:80px;min-height:80px;padding-top:8px;padding-bottom:8px;padding-left:58px;padding-right:54px;flex-wrap:nowrap}
.tabshell{height:auto}
.tabbar{height:79px;box-sizing:border-box;align-items:flex-start;padding-top:23px}
.tabbar>.tabbtn{flex:0 0 auto;display:flex;align-items:center;justify-content:center;box-sizing:border-box;height:43px}
.tabbar>.tabbtn:nth-child(1){width:148px}
.tabbar>.tabbtn:nth-child(2){width:112px}
.tabbar>.tabbtn:nth-child(3){width:120px}
.tabbar>.tabbtn:nth-child(4){width:88px}

.footer{
  box-sizing:border-box;
  width:100%;max-width:none;margin:0;
  padding:4px 48px 22px; padding-left:58px;
  display:flex;justify-content:flex-end;text-align:right;
}
.footer .muted{
  font:500 10px var(--mono,ui-monospace,monospace);
  letter-spacing:.35em;
}

.grid.full{
  box-sizing:border-box;width:100%;max-width:none;margin:0;
  padding:28px 54px 28px; padding-left:58px;
  display:flex;flex-direction:column;gap:20px;align-items:stretch;
}
.grid.full[hidden]{display:none!important}
.log-section{width:100%;margin:0}
.log-section h3{align-items:center}
.log-section .section-action{order:2;flex:0 0 auto;margin-left:auto;margin-right:-11px;display:flex;align-items:center}
.log-panel{width:100%;padding:16px 22px}
.log-panel pre.log{
  width:100%;margin:0;padding:0;min-height:0;height:100%;
  border:0;background:transparent;border-radius:0;
  color:#9FB0B6;font:500 16px/1.5 var(--mono,ui-monospace,monospace);
  white-space:pre-wrap;overflow:auto;
}
.runlog-panel{height:140px}
.activity-panel{height:140px}
.log-section .section-action .btn{box-sizing:border-box;width:82px;max-width:82px;min-width:82px;flex:0 0 82px;min-height:35px;padding:7px 12px;background:linear-gradient(180deg,rgba(92,255,177,.12),rgba(92,255,177,.025));border-color:rgba(92,255,177,.62);color:#E6F2EE;box-shadow:inset 0 0 10px rgba(92,255,177,.035)}

.terminal-page .tabshell.terminal-tabshell{width:100%;max-width:none;margin:0;height:79px}
.terminal-page .terminal-tabshell .tabbar{
  height:79px;padding:23px 54px 0 58px;
  gap:9px;
}
.terminal-page .terminal-tabshell .tabbtn{white-space:nowrap}
.terminal-content{
  box-sizing:border-box;width:100%;max-width:none;margin:0;
  padding:29px 54px 21px 58px;
}
.terminal-section{width:100%;margin:0}
.terminal-section h3{margin-bottom:8px}
.terminal-card{
  width:100%;height:515px;min-height:420px;
  padding:20px 25px 23px 25px;display:flex;flex-direction:column;gap:16px;
}
.terminal-screen{
  flex:1 1 auto;min-height:0;width:100%;overflow:hidden;
  background:#100908;
}
.terminal-card pre.term{
  width:100%;height:100%;min-height:0;max-height:none;
  margin:0!important;padding:4px 0 0!important;border:0;border-radius:0;
  background:transparent;color:#E6F2EE;
  font:500 14px/1.55 var(--mono,ui-monospace,monospace);
  white-space:pre-wrap;overflow:auto;
}
.terminal-command{flex:0 0 auto;display:block;margin:0}
.terminal-command #cmd{
  display:block;flex:none;width:220px;max-width:100%;height:45px;min-height:45px;
  padding:10px 13px;border-radius:0;
}
.terminal-hint{flex:0 0 auto;margin:0;line-height:16px;font-size:12px;letter-spacing:.04em}
.terminal-page .footer{padding-right:clamp(28px,2.8vw,53px);padding-top:0;padding-bottom:22px;transform:translateY(-4px)}

@media(max-width:700px){
  .topbar{height:auto;min-height:64px;flex-wrap:wrap;padding:12px 14px}
  .topbar>.nav{flex:1 0 100%;flex-wrap:wrap;white-space:normal;justify-content:flex-end}
  .tabshell{height:auto}
  .grid.full{padding:16px 14px 22px;gap:16px}
  .runlog-panel{height:120px}
  .activity-panel{height:260px}
  .log-panel{padding:14px}
  .log-panel pre.log{font-size:12px}
  .tabbar{height:auto;padding:12px 14px 0}
  .tabbar>.tabbtn{width:auto!important;flex:0 0 auto;height:36px}
  .terminal-page .terminal-tabshell{height:auto}
  .terminal-page .terminal-tabshell .tabbar{height:auto;padding:12px 14px 0;gap:6px}
  .terminal-content{padding:16px 14px 22px}
  .terminal-card{height:62vh;min-height:380px;padding:15px;gap:10px}
  .terminal-card pre.term{font-size:12px}
  .terminal-command #cmd{width:220px;height:45px;min-height:45px}
  .footer{padding:4px 14px 18px}
}

.tabshell.terminal-inline{height:auto;max-width:1760px}
.tabshell.terminal-inline .tabbar{padding:16px clamp(18px,2.75vw,48px) 0}
#terminalPane.terminal-content{box-sizing:border-box;width:100%;max-width:none;margin:0;padding:29px clamp(18px,2.75vw,48px) 21px}
#terminalPane .terminal-section{width:100%;margin:0}
#terminalPane .terminal-section h3{margin-bottom:8px}
#terminalPane .terminal-card{width:100%;height:515px;min-height:420px;padding:20px 25px 23px;display:flex;flex-direction:column;gap:16px}
#terminalPane .terminal-screen{flex:1 1 auto;min-height:0;width:100%;overflow:hidden;background:#100908}
#terminalPane pre.term{width:100%;height:100%;min-height:0;max-height:none;margin:0!important;padding:4px 0 0!important;border:0;border-radius:0;background:transparent;color:#E6F2EE;font:500 14px/1.55 var(--mono,ui-monospace,monospace);white-space:pre-wrap;overflow:auto}
#terminalPane .terminal-command{flex:0 0 auto;display:block;margin:0}
#terminalPane .terminal-command input{display:block;width:220px;max-width:100%;height:45px;min-height:45px}
#terminalPane .terminal-hint{flex:0 0 auto;margin:0;line-height:16px;font-size:12px;letter-spacing:.04em}

@media(max-width:700px){
  html,body{width:100%;max-width:100%;overflow-x:hidden}
  body{font-size:14px;line-height:1.48}

  .topbar{
    display:flex;flex-direction:column;align-items:stretch;justify-content:flex-start;
    gap:9px;width:100%;height:auto;min-height:0;flex-wrap:nowrap;
    padding:calc(10px + env(safe-area-inset-top,0px)) 14px 9px;
  }
  .topbar>.brand{order:0;display:flex;align-items:center;gap:9px;width:100%;min-width:0}
  .topbar .brand-mark{width:34px;height:34px}
  .topbar .title{font-size:17px;line-height:1.2;letter-spacing:.145em}
  .topbar .subtitle{margin-top:3px;font-size:8px;letter-spacing:.22em}
  .topbar>.nav{
    order:1;display:flex;flex:0 0 auto;width:100%;min-width:0;
    flex-flow:row nowrap;justify-content:flex-start;align-items:center;
    gap:6px;margin:0;padding:0 0 1px;white-space:nowrap;
    overflow-x:auto;overflow-y:hidden;overscroll-behavior-x:contain;
    scrollbar-width:none;-webkit-overflow-scrolling:touch;
  }
  .topbar>.nav::-webkit-scrollbar{display:none}
  .topbar>.nav .navlink,
  .topbar>.nav button.navlink{
    flex:0 0 auto;display:inline-flex;align-items:center;justify-content:center;
    min-height:36px;height:36px;padding:0 12px;margin:0;
    border:1px solid rgba(92,255,177,.18);border-bottom:1px solid rgba(92,255,177,.18);
    font-size:9px;line-height:1;letter-spacing:.14em;white-space:nowrap;
    touch-action:manipulation;
  }
  .topbar>.nav .navlink.active,
  .topbar>.nav button.navlink.active{
    border-color:rgba(92,255,177,.55);
    box-shadow:inset 0 -2px 0 #5CFFB1,0 0 12px rgba(92,255,177,.08);
  }

  .tabshell{width:100%;max-width:none;height:auto;margin:0}
  .tabbar,.terminal-page .terminal-tabshell .tabbar{
    display:flex;flex-flow:row nowrap;align-items:center;justify-content:flex-start;
    width:100%;height:auto;min-height:0;gap:6px;
    padding:10px 14px 9px;margin:0;
    overflow-x:auto;overflow-y:hidden;white-space:nowrap;
    scrollbar-width:none;-webkit-overflow-scrolling:touch;
  }
  .tabbar::-webkit-scrollbar{display:none}
  .tabbar>.tabbtn{
    display:inline-flex;align-items:center;justify-content:center;
    flex:0 0 auto;width:auto!important;min-width:0;height:35px;min-height:35px;
    padding:0 11px;margin:0;font-size:9px;letter-spacing:.13em;
    white-space:nowrap;touch-action:manipulation;
  }

  .stage{grid-template-columns:minmax(0,1fr);width:100%;padding:12px 12px 20px;gap:12px;margin-top:0}
  .stage>.gl{display:none}
  .col{width:100%;min-width:0;gap:12px}

  .hero{height:500px;min-height:500px;max-height:none;order:-1;grid-column:auto;width:100%;margin:0}
  .viewport{inset:0}
  .tag{top:10px;font-size:8px;letter-spacing:.1em}
  .tag.a{left:9px}.tag.c{right:9px}
  .vp-tools{top:35px;right:9px;left:auto;bottom:auto;gap:5px}
  .vp-btn{height:30px;padding:0 9px;font-size:8px;letter-spacing:.12em}
  .vp-btn[data-vp="front"]{min-width:74px}
  .vp-btn[data-vp="spin"]{min-width:51px}
  .vp-btn[data-vp="reset"]{min-width:56px}
  .vp-hint{font-size:8px;letter-spacing:.06em;bottom:7px}
  .vp-sheet{max-height:66%;}
  .sec h3{font-size:10px;letter-spacing:.15em;margin-bottom:8px}
  .sec h3::before{height:18px}
  .card{width:100%;min-width:0;padding:14px}
  .kv{grid-template-columns:86px minmax(0,1fr);gap:6px 8px}
  .kv dd{min-width:0;overflow-wrap:anywhere}
  input,select,textarea,.input{max-width:100%;min-height:40px;font-size:12px}
  button.btn,.btn{min-height:36px;padding:8px 11px;font-size:9px;letter-spacing:.12em}
  .actions,.btnrow{gap:7px;flex-wrap:wrap}
  .li,.srow{gap:7px;padding:9px}
  .li .right,.srow .btns{gap:4px;flex:0 0 auto}
  .btn.small{min-height:30px;padding:6px 7px;font-size:8px;letter-spacing:.07em}
  .settings-card .field,.settings-card input:not([type=checkbox]){width:100%;max-width:none}
  .settings-card input[type=number]{max-width:84px}
  .interface-toggles{display:flex;flex-wrap:wrap;gap:6px}
  .interface-btn{min-height:34px;flex:0 0 auto;padding:7px 9px;font-size:9px}
  .scripts-head .row{display:flex;flex-wrap:nowrap;align-items:center;gap:7px;width:100%}
  .scripts-head #filter{flex:1 1 0;width:auto;min-width:0;max-width:none}
  .scripts-head .row > .btn{flex:0 0 auto;white-space:nowrap}
  .editor-actions .row{flex-wrap:wrap}
  #uploadForm input[type=file]{max-width:100%;font-size:11px}
  #editorName{max-width:100%;width:100%}
  #editorBody{height:190px;min-height:150px}
  .footer{
    width:100%;max-width:none;margin:0;transform:none!important;
    justify-content:flex-end;text-align:right;
    padding:8px 14px calc(16px + env(safe-area-inset-bottom,0px));
    font-size:9px;
  }

  .grid.full{display:flex;width:100%;max-width:none;padding:16px 18px 18px;gap:17px}
  .log-section{width:100%;min-width:0}
  .log-panel{padding:15px 17px;min-width:0}
  .runlog-panel{height:130px}
  .activity-panel{height:130px}
  .log-panel pre.log{font-size:13px;line-height:1.5;overflow-wrap:anywhere}
  .log-section .section-action{margin-right:0}
  .log-section .section-action .btn{min-height:35px;padding:6px 9px;font-size:9px}
  .log-section .section-action .btn.refresh-action{width:90px;max-width:90px;min-width:90px;flex-basis:90px}
  .log-section .section-action .btn.clear-action{width:74px;max-width:74px;min-width:74px;flex-basis:74px}

  #terminalPane.terminal-content{width:100%;max-width:none;padding:14px 12px 18px}
  #terminalPane .terminal-section{width:100%;min-width:0}
  #terminalPane .terminal-card{width:100%;height:clamp(420px,62svh,560px);min-height:420px;padding:13px;gap:10px}
  #terminalPane .terminal-screen{min-height:0;overflow:hidden}
  #terminalPane pre.term{font-size:11px;line-height:1.5;overflow-wrap:anywhere}
  #terminalPane .terminal-command{width:100%}
  #terminalPane .terminal-command input{width:100%;max-width:none;height:42px;min-height:42px;font-size:12px}
  #terminalPane .terminal-hint{font-size:10px;line-height:1.45}
  .terminal-page .terminal-tabshell{width:100%;height:auto}
  .terminal-content{width:100%;max-width:none;padding:14px 12px 18px}
  .terminal-section{width:100%;min-width:0}
  .terminal-card{width:100%;height:clamp(420px,62svh,560px);min-height:420px;padding:13px;gap:10px}
  .terminal-screen{min-height:0;overflow:hidden}
  .terminal-card pre.term{font-size:11px;line-height:1.5;overflow-wrap:anywhere}
  .terminal-command{width:100%}
  .terminal-command #cmd{width:100%;max-width:none;height:42px;min-height:42px;font-size:12px}
  .terminal-hint{font-size:10px;line-height:1.45}
  .terminal-page .footer{padding:8px 14px calc(16px + env(safe-area-inset-bottom,0px));transform:none}
}

@media(max-width:380px){
  .topbar{padding-left:12px;padding-right:12px}
  .topbar .brand-mark{width:31px;height:31px}
  .topbar .title{font-size:15px;letter-spacing:.13em}
  .topbar>.nav .navlink,.topbar>.nav button.navlink{padding:0 9px;font-size:8px}
  .tabbar,.terminal-page .terminal-tabshell .tabbar{padding-left:12px;padding-right:12px;gap:5px}
  .tabbar>.tabbtn{padding:0 9px;font-size:8px}
  .stage{padding-left:10px;padding-right:10px}
  .hero{height:480px;min-height:480px}
  .grid.full{padding-left:10px;padding-right:10px}
  .terminal-content{padding-left:10px;padding-right:10px}
  .footer,.terminal-page .footer{padding-left:12px;padding-right:12px}
}

html{overflow-y:scroll;scrollbar-gutter:stable}
.tabshell,.logs-view .tabshell{width:100%;max-width:1760px;margin:0 auto}
.tabbar,.logs-view .tabbar{padding-left:clamp(18px,2.75vw,48px);padding-right:clamp(18px,2.75vw,48px)}

.topbar>.nav .navlink,
.topbar>.nav button.navlink{
  border:1px solid transparent!important;
  border-bottom:1px solid transparent!important;
  background:transparent!important;
  box-shadow:none;
}
.topbar>.nav .navlink:hover:not(.active),
.topbar>.nav button.navlink:hover:not(.active){
  color:#E6F2EE;border-color:transparent!important;
  background:transparent!important;box-shadow:none!important;
}
.topbar>.nav .navlink.active,
.topbar>.nav button.navlink.active{
  color:#5CFFB1;border:1px solid rgba(92,255,177,.68)!important;
  border-bottom:2px solid #5CFFB1!important;
  background:linear-gradient(180deg,rgba(92,255,177,.13),rgba(92,255,177,.015))!important;
  box-shadow:inset 0 -2px 0 rgba(92,255,177,.72),0 0 12px rgba(92,255,177,.08);
}

.library-note{
  display:block;box-sizing:border-box;width:100%;margin:12px 0 18px;padding:13px 15px 14px;
  border-left:2px solid rgba(92,255,177,.42);
  background:rgba(92,255,177,.035);line-height:1.6;
}
.btn.small.danger.confirming{
  color:#fff;border-color:#FF5A5A;background:rgba(255,90,90,.2);
  box-shadow:0 0 12px rgba(255,90,90,.15);
}
.btn.small.danger{min-width:54px;text-align:center}
)rawliteral";

static const char INDEX_JS[] PROGMEM = R"rawliteral(const SCRIPT_PANEL_ORDER = [
    'payload.txt',
    'disable_windows_defender.txt',
    'enable_windows_defender.txt',
    'attackmode.txt'
];
const SCRIPT_PANEL_ALLOWLIST = new Set(SCRIPT_PANEL_ORDER.map(name => name.toLowerCase()));
const ACTIVITY_STORAGE_KEY = 'kallistikey.activity.session.v2';
const LEGACY_ACTIVITY_STORAGE_KEY = 'kallistikey.activity.v1';
let activitySessionId = '';
let scriptsCache = [];
let libraryCache = [];
let activeTab = 'dashboard';
let activityMessages = [];
let autorunDirty = false;
const deleteButtonTimers = new WeakMap();
let inlineTerminalSocket = null;
let activitySessionCheckBusy = false;
function renderActivityLog() {
    const el = document.getElementById('log');
    if (!el)
        return;
    el.textContent = activityMessages.length ? activityMessages.join('\n') + '\n' : 'No activity yet.';
    el.scrollTop = el.scrollHeight;
}
function persistActivityMessages() {
    if (!activitySessionId)
        return;
    try {
        localStorage.setItem(ACTIVITY_STORAGE_KEY, JSON.stringify({
            bootSession: activitySessionId,
            messages: activityMessages.slice(-250)
        }));
    }
    catch (_) { }
}
async function initialiseActivitySession() {
    const pendingMessages = activityMessages.slice();
    try {
        const response = await fetch('/session', { cache: 'no-store' });
        if (!response.ok)
            throw new Error('Session endpoint unavailable');
        const session = await response.json();
        const bootSession = String(session.bootSession || '');
        if (!bootSession)
            throw new Error('Missing device session token');
        let saved = null;
        try {
            saved = JSON.parse(localStorage.getItem(ACTIVITY_STORAGE_KEY) || 'null');
        }
        catch (_) { }
        const previous = (saved && saved.bootSession === bootSession && Array.isArray(saved.messages))
            ? saved.messages.filter(v => typeof v === 'string').slice(-250) : [];
        activitySessionId = bootSession;
        activityMessages = [...previous, ...pendingMessages].slice(-250);
        try {
            localStorage.removeItem(LEGACY_ACTIVITY_STORAGE_KEY);
        }
        catch (_) { }
        persistActivityMessages();
    }
    catch (_) {
        activitySessionId = '';
        activityMessages = pendingMessages.slice(-250);
        try {
            localStorage.removeItem(ACTIVITY_STORAGE_KEY);
            localStorage.removeItem(LEGACY_ACTIVITY_STORAGE_KEY);
        }
        catch (__) { }
    }
    renderActivityLog();
}
async function checkActivitySession() {
    if (activitySessionCheckBusy)
        return;
    activitySessionCheckBusy = true;
    try {
        const response = await fetch('/session', { cache: 'no-store' });
        if (!response.ok)
            return;
        const session = await response.json();
        const bootSession = String(session.bootSession || '');
        if (!bootSession)
            return;
        if (!activitySessionId) {
            activitySessionId = bootSession;
            activityMessages = [];
            persistActivityMessages();
            renderActivityLog();
            return;
        }
        if (bootSession !== activitySessionId) {
            activitySessionId = bootSession;
            activityMessages = [];
            try {
                localStorage.removeItem(LEGACY_ACTIVITY_STORAGE_KEY);
            }
            catch (_) { }
            persistActivityMessages();
            renderActivityLog();
            if (activeTab === 'logs')
                refreshExecLog();
        }
    }
    catch (_) {
    }
    finally {
        activitySessionCheckBusy = false;
    }
}
function log(message) {
    const now = new Date();
    const stamp = [now.getHours(), now.getMinutes(), now.getSeconds()].map(v => String(v).padStart(2, '0')).join(':');
    const text = `[${stamp}] ${String(message ?? '')}`;
    activityMessages.push(text);
    if (activityMessages.length > 250)
        activityMessages = activityMessages.slice(-250);
    persistActivityMessages();
    renderActivityLog();
}
function clearLog() {
    activityMessages = [];
    try {
        localStorage.removeItem(ACTIVITY_STORAGE_KEY);
    }
    catch (_) { }
    renderActivityLog();
}
function esc(s) { return String(s ?? '').replace(/[&<>\"]/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '\"': '&quot;' }[c])); }
function scriptShortName(name) { return String(name ?? '').split('/').pop(); }
function libraryDisplayName(path) { return scriptShortName(path).replace(/^\d+_/, ''); }
function libraryRelativePath(path) { return scriptReferencePath(path); }
function libraryFolderName(path) { return libraryRelativePath(path).split('/')[0] || 'Root scripts'; }
function isLibraryEntry(path) {
    const rel = libraryRelativePath(path), parts = rel.split('/');
    return parts.length === 2 && ['examples', 'advanced', 'demos', 'windows'].includes(parts[0].toLowerCase()) && /\.(txt|duck)$/i.test(parts[1]);
}
function scriptReferencePath(value) {
    return String(value ?? '').trim().replace(/^\/+/, '').replace(/\\/g, '/');
}
function isScriptsTabEntry(value) {
    const name = scriptReferencePath(value);
    if (!name || name.includes('..') || !/\.(txt|duck)$/i.test(name))
        return false;
    if (name.startsWith('examples/')) {
        const child = name.slice('examples/'.length);
        return !!child && !/[\\/]/.test(child);
    }
    return !/[\\/]/.test(name) && SCRIPT_PANEL_ALLOWLIST.has(name.toLowerCase());
}
function markAutorunDirty() { autorunDirty = true; }
const panels = {
    dashboard: { left: () => `
    <section class="sec"><h3>Status</h3><div class="card">
      <div class="chips"><span id="chipRunning" class="chip idle">Checking…</span><span id="chipHID" class="chip off">HID</span><span id="chipSD" class="chip off">SD</span><span id="chipStorage" class="chip off">MSC</span><span id="chipAP" class="chip idle">AP</span></div>
      <dl class="kv"><dt>SSID</dt><dd class="mono" id="ssidVal">—</dd><dt>Channel</dt><dd class="mono" id="chVal">—</dd><dt>Autorun</dt><dd class="mono" id="autorunVal">—</dd><dt>Running</dt><dd class="mono" id="runLineVal">—</dd><dt>Web UI password</dt><dd><input class="input mono" id="duckPw" type="password" placeholder="(if set in Settings)" onchange="saveDuckPw()" /></dd></dl>
      <div class="btnrow"><button class="btn" onclick="refreshStatus()">Refresh</button><button class="btn" onclick="loadList()">Refresh scripts</button></div>
    </div></section>
    <section class="sec"><h3>Quick command</h3><div class="card"><label class="l" for="line">Send one line</label><input class="input mono" id="line" placeholder="e.g. GUI r" autocomplete="off" /><button class="btn primary full-btn" onclick="sendLine()">Send</button><p class="hint">For interactive CLI, use the <a href="#terminal" data-tab="terminal">Terminal</a>.</p></div></section>`,
        right: () => `<section class="sec"><h3>Autorun</h3><div class="card"><label class="l" for="autorun">Script name</label><input class="input mono" id="autorun" placeholder="payload.txt (or empty to disable)" autocomplete="off" oninput="markAutorunDirty()" /><button class="btn primary full-btn" onclick="saveAutorun()">Save</button><p class="hint">Use the Library name shown (the leading number may be omitted), or enter the full path such as advanced/01_variables.txt. Leave blank to disable autorun.</p></div></section>` },
    scripts: { left: () => `
    <section class="sec"><h3>Upload payload</h3><div class="card"><form id="uploadForm" class="stack">
      <label class="field"><span class="label">Script file</span><input class="input" type="file" id="file" name="file" accept=".txt,.duck" required /></label>
      <button class="btn primary" type="submit">Upload</button><div class="hint" id="uploadMessage" aria-live="polite">Uploads are saved to internal SPIFFS /examples/. Use .txt or .duck.</div>
    </form></div></section>
    <section class="sec"><h3>Scripts</h3><div class="card"><div class="cardhead scripts-head"><div class="row gap"><input class="input" id="filter" placeholder="Filter scripts…" oninput="renderList()" /><button class="btn" onclick="loadList()">Reload</button></div></div><ul id="scripts" class="list"></ul></div></section>`,
        right: () => `<section class="sec"><h3>Script editor</h3><div class="card"><div class="cardhead editor-actions"><div class="row gap"><button class="btn ghost" onclick="newScript()">New</button><button class="btn" onclick="loadScript()">Load</button><button class="btn primary" onclick="saveScript()">Save</button><button class="btn" onclick="runEditorScript()">Run</button></div></div><div class="stack">
      <label class="field"><span class="label">Filename</span><input class="input mono" id="editorName" placeholder="demos/01_hello_windows.txt" autocomplete="off" /><span class="hint">Click a script in the list to load it into the editor.</span></label>
      <textarea class="editor mono" id="editorBody" rows="9" placeholder="Select a script from the list to edit it here."></textarea>
      <p class="hint" id="editorMessage" aria-live="polite">Choose a payload, edit it, then save or run it.</p>
    </div></div></section>` },
    library: { left: () => `<section class="sec"><h3>Script library</h3><div class="card"><div class="cardhead"><h2>Bundled examples</h2><button class="btn" onclick="loadLibraryList()">Refresh</button></div><p class="hint muted library-note">Bundled and uploaded scripts in examples/, advanced/, demos/, and windows/. Expand a folder to browse.</p><ul id="libraryLeft" class="list"></ul></div></section>`,
        right: () => `<section class="sec"><h3>Library folders</h3><div class="card"><div class="cardhead"><h2>More examples</h2></div><ul id="libraryRight" class="list"></ul></div></section>` },
    settings: { left: () => `<section class="sec"><h3>Network</h3><div class="card settings-card"><div class="stack">
      <label class="field"><span class="label">AP SSID</span><input class="input" id="ssid" maxlength="32" autocomplete="off" /></label>
      <label class="field"><span class="label">AP Channel</span><input class="input mono" id="channel" type="number" min="1" max="13" /></label>
      <label class="field"><span class="label">Web UI Password</span><input class="input" id="web_password" type="password" autocomplete="new-password" placeholder="leave blank for none" /></label>
      <div class="actions"><button class="btn primary" onclick="saveSettings()">Save settings</button></div>
      <p class="hint" id="settingsMessage" aria-live="polite">Loading device settings…</p>
    </div></div></section>`,
        right: () => `<section class="sec"><h3>Device</h3><div class="card settings-card">
      <p class="device-intro">Toggle exposed interfaces.</p>
      <div class="interface-toggles" aria-label="Exposed device interfaces">
        <button type="button" id="toggleHid" class="interface-btn" onclick="toggleInterface('hid')">HID …</button>
        <button type="button" id="toggleSd" class="interface-btn" onclick="toggleInterface('sd')">SD …</button>
        <button type="button" id="toggleMsc" class="interface-btn" onclick="toggleInterface('msc')">MSC …</button>
      </div>
      <p class="firmware-label">Firmware: KallistiKEY v1.4.2 · ESP32</p>
      <div class="reset-divider"></div>
      <button type="button" class="btn danger factory-reset" id="factoryResetButton" onclick="factoryReset()">Factory Reset</button>
      <p class="hint" id="deviceMessage" aria-live="polite">Erases internal SPIFFS and NVS only; firmware and SD card are retained. Bundled assets are restored on reboot.</p>
    </div></section>` }
};
function activateTab(name) {
    if (!['dashboard', 'scripts', 'library', 'settings', 'logs', 'terminal'].includes(name))
        name = 'dashboard';
    if (activeTab === 'settings' && name !== 'settings')
        settingsLoadToken++;
    activeTab = name;
    document.querySelectorAll('[data-tab]').forEach(el => {
        const isHomeNav = el.classList.contains('navlink') && el.dataset.tab === 'dashboard' && ['dashboard', 'scripts', 'library', 'logs'].includes(name);
        const active = el.dataset.tab === name || isHomeNav;
        el.classList.toggle('active', active);
        if (el.matches('[role="tab"]'))
            el.setAttribute('aria-selected', el.dataset.tab === name ? 'true' : 'false');
    });
    const stage = document.getElementById('stage'), full = document.getElementById('full');
    const terminalPane = document.getElementById('terminalPane');
    const isLogs = name === 'logs', isTerminal = name === 'terminal';
    document.body.classList.toggle('logs-view', isLogs);
    document.body.classList.toggle('terminal-view', isTerminal);
    document.querySelector('.tabshell')?.classList.toggle('terminal-inline', isTerminal);
    stage.hidden = isLogs || isTerminal;
    full.hidden = !isLogs;
    if (terminalPane)
        terminalPane.hidden = !isTerminal;
    if (isLogs) {
        full.innerHTML = `<section class="sec log-section"><h3>Run log <span class="section-action"><button class="btn refresh-action" onclick="refreshExecLog()">Refresh</button></span></h3><div class="card log-panel runlog-panel"><pre id="execLog" class="log mono"></pre></div></section><section class="sec log-section"><h3>Activity <span class="section-action"><button class="btn clear-action" onclick="clearLog()">Clear</button></span></h3><div class="card log-panel activity-panel"><pre id="log" class="log" aria-live="polite"></pre></div></section>`;
        renderActivityLog();
        refreshExecLog();
    }
    else if (isTerminal) {
        initialiseInlineTerminal();
    }
    else {
        document.getElementById('colLeft').innerHTML = panels[name].left();
        document.getElementById('colRight').innerHTML = panels[name].right();
        if (name === 'dashboard') {
            const p = document.getElementById('duckPw');
            if (p)
                p.value = sessionStorage.getItem('duckPw') || '';
            refreshStatus();
        }
        if (name === 'scripts') {
            renderList();
            const en = document.getElementById('editorName');
            if (en)
                en.addEventListener('keydown', e => { if (e.key === 'Enter') {
                    e.preventDefault();
                    loadScript();
                } });
            loadList();
        }
        if (name === 'library')
            loadLibraryList();
        if (name === 'settings')
            loadSettings();
        requestAnimationFrame(() => window.dispatchEvent(new Event('resize')));
    }
    if (location.hash !== '#' + name)
        history.replaceState(null, '', '#' + name);
}
function appendInlineTerminalOutput(text) {
    const out = document.getElementById('inlineTerminalOut');
    if (!out)
        return;
    out.textContent += String(text ?? '') + '\n';
    out.scrollTop = out.scrollHeight;
}
function initialiseInlineTerminal() {
    const input = document.getElementById('inlineTerminalCmd');
    if (input && !input.dataset.bound) {
        input.dataset.bound = '1';
        input.addEventListener('keydown', event => {
            if (event.key === 'Enter') {
                event.preventDefault();
                sendInlineTerminalCommand();
            }
        });
    }
    if (inlineTerminalSocket && (inlineTerminalSocket.readyState === WebSocket.OPEN || inlineTerminalSocket.readyState === WebSocket.CONNECTING))
        return;
    const protocol = location.protocol === 'https:' ? 'wss' : 'ws';
    const socket = new WebSocket(`${protocol}://${location.host}/ws`);
    inlineTerminalSocket = socket;
    socket.onmessage = event => appendInlineTerminalOutput(event.data);
    socket.onopen = () => appendInlineTerminalOutput('[terminal] Connected.');
    socket.onerror = () => appendInlineTerminalOutput('[terminal] Connection error.');
    socket.onclose = () => { if (inlineTerminalSocket === socket)
        inlineTerminalSocket = null; };
}
function sendInlineTerminalCommand() {
    const input = document.getElementById('inlineTerminalCmd');
    if (!input || !input.value.trim())
        return;
    if (!inlineTerminalSocket || inlineTerminalSocket.readyState !== WebSocket.OPEN) {
        appendInlineTerminalOutput('[terminal] Connection is not ready yet.');
        return;
    }
    inlineTerminalSocket.send(input.value);
    input.value = '';
}
function appendScriptRow(ul, name, { showRun = true, showDelete = true, displayName = null } = {}) {
    const li = document.createElement('li');
    li.className = 'li';
    const code = document.createElement('code');
    code.className = 'mono li-name';
    code.title = name;
    code.textContent = displayName || scriptShortName(name);
    code.onclick = () => openEditor(name);
    const right = document.createElement('div');
    right.className = 'right';
    const edit = document.createElement('button');
    edit.className = 'btn small';
    edit.textContent = 'Edit';
    edit.onclick = () => openEditor(name);
    right.appendChild(edit);
    if (showRun) {
        const run = document.createElement('button');
        run.className = 'btn small primary';
        run.textContent = 'Run';
        run.onclick = () => runScript(name);
        right.appendChild(run);
    }
    if (showDelete) {
        const del = document.createElement('button');
        del.className = 'btn small danger';
        del.textContent = 'Del';
        del.setAttribute('aria-label', 'Delete ' + name);
        del.onclick = () => delScript(name, del);
        right.appendChild(del);
    }
    li.append(code, right);
    ul.appendChild(li);
}
function renderList() {
    const ul = document.getElementById('scripts');
    if (!ul)
        return;
    const q = (document.getElementById('filter')?.value || '').trim().toLowerCase();
    ul.innerHTML = '';
    const preferred = SCRIPT_PANEL_ORDER;
    const list = scriptsCache.filter(isScriptsTabEntry).filter(s => !q || scriptShortName(s).toLowerCase().includes(q)).sort((a, b) => {
        const apath = scriptReferencePath(a), bpath = scriptReferencePath(b);
        const ai = apath.includes('/') ? 999 : preferred.indexOf(apath), bi = bpath.includes('/') ? 999 : preferred.indexOf(bpath);
        const ar = ai < 0 ? 998 : ai, br = bi < 0 ? 998 : bi;
        return ar - br || apath.localeCompare(bpath);
    });
    if (!list.length) {
        const empty = document.createElement('li');
        empty.className = 'muted';
        empty.textContent = q ? 'No matches.' : 'No scripts found. Upload a .txt or .duck payload to get started.';
        ul.appendChild(empty);
        return;
    }
    list.forEach(s => appendScriptRow(ul, s));
}
async function loadList() {
    try {
        const r = await fetch('/list', { headers: duckHeaders(), cache: 'no-store' });
        const text = await r.text();
        if (!r.ok)
            throw new Error(text || ('HTTP ' + r.status));
        const data = JSON.parse(text);
        scriptsCache = Array.isArray(data) ? [...new Set(data)].filter(isScriptsTabEntry) : [];
    }
    catch (e) {
        log('Script list error: ' + (e?.message || String(e)));
        scriptsCache = [];
    }
    renderList();
}
function newScript() { document.getElementById('editorName').value = 'payload.txt'; document.getElementById('editorBody').value = 'REM New script\\nDEFAULTDELAY 50\\n'; document.getElementById('editorBody').focus(); }
async function fetchScriptContent(name) {
    const fd = new FormData();
    fd.append('name', name);
    const r = await fetch('/script/load', { method: 'POST', body: fd, headers: duckHeaders() });
    const text = await r.text();
    if (r.ok)
        return text;
    throw new Error(text || ('HTTP ' + r.status));
}
async function loadScript(forcedName) {
    const raw = (forcedName || document.getElementById('editorName').value).trim();
    const name = raw, body = document.getElementById('editorBody');
    if (!name) {
        const m = document.getElementById('editorMessage');
        if (m)
            m.textContent = 'Enter a filename first.';
        log('Enter a filename');
        return false;
    }
    const editorMessage = document.getElementById('editorMessage');
    if (editorMessage)
        editorMessage.textContent = 'Loading ' + name + '…';
    document.getElementById('editorName').value = name;
    body.value = 'Loading…';
    try {
        const text = await fetchScriptContent(name);
        body.value = text;
        if (editorMessage)
            editorMessage.textContent = 'Loaded ' + name + '. Editor saves go to internal SPIFFS.';
        log('Loaded: ' + name);
        return true;
    }
    catch (e) {
        body.value = '';
        if (editorMessage)
            editorMessage.textContent = 'Load failed: ' + e.message;
        log('Load failed: ' + e.message);
        return false;
    }
}
async function openEditor(name) {
    activateTab('scripts');
    await loadScript(name);
    document.getElementById('editorBody')?.scrollIntoView({ behavior: 'smooth', block: 'center' });
}
async function saveScript() {
    const raw = document.getElementById('editorName').value.trim();
    const name = raw;
    const content = document.getElementById('editorBody').value;
    if (!name || /(^|\/)\.\.(\/|$)/.test(name)) {
        const m = document.getElementById('editorMessage');
        if (m)
            m.textContent = 'Enter a valid SPIFFS filename first.';
        log('Enter a valid SPIFFS filename');
        return false;
    }
    const m = document.getElementById('editorMessage');
    if (m)
        m.textContent = 'Saving ' + name + ' to internal flash…';
    const fd = new FormData();
    fd.append('name', name);
    fd.append('content', content);
    try {
        const r = await fetch('/script', { method: 'POST', body: fd, headers: duckHeaders() });
        const text = await r.text();
        if (!r.ok)
            throw new Error(text || ('HTTP ' + r.status));
        document.getElementById('editorName').value = name;
        log(text);
        if (m)
            m.textContent = 'Saved to internal SPIFFS: ' + name + '.';
        await loadList();
        return true;
    }
    catch (e) {
        if (m)
            m.textContent = 'Save failed: ' + e.message;
        log('Save failed: ' + e.message);
        return false;
    }
}
async function runEditorScript() {
    const name = document.getElementById('editorName').value.trim();
    if (!name) {
        const m = document.getElementById('editorMessage');
        if (m)
            m.textContent = 'Enter a filename first.';
        log('Enter a filename');
        return;
    }
    const m = document.getElementById('editorMessage');
    if (m)
        m.textContent = 'Saving to internal flash before execution…';
    if (await saveScript()) {
        if (m)
            m.textContent = 'Saved to SPIFFS. Starting ' + name + '…';
        await runScript(name);
    }
}
function setChip(el, text, cls) { if (!el)
    return; el.className = 'chip ' + (cls || ''); el.textContent = text; }
function saveDuckPw() { sessionStorage.setItem('duckPw', document.getElementById('duckPw')?.value || ''); }
function duckHeaders() { const pw = sessionStorage.getItem('duckPw') || ''; const h = {}; if (pw)
    h['X-Duck-Password'] = pw; return h; }
let latestDeviceStatus = null;
async function fetchDeviceStatus() {
    const r = await fetch('/status', { headers: duckHeaders(), cache: 'no-store' });
    const text = await r.text();
    if (!r.ok)
        throw new Error(text || ('HTTP ' + r.status));
    return JSON.parse(text);
}
function renderInterfaceButtons(s) {
    const config = [
        ['toggleHid', 'HID', !!s.hid, false],
        ['toggleSd', 'SD', !!s.sdEnabled, !s.sdPresent],
        ['toggleMsc', 'MSC', !!s.storage, (!s.sdReady || s.mscAvailable === false)]
    ];
    config.forEach(([id, label, on, disabled]) => {
        const el = document.getElementById(id);
        if (!el)
            return;
        el.textContent = disabled ? (label + (label === 'MSC' ? ' N/A' : ' MISSING')) : (label + ' ' + (on ? 'ON' : 'OFF'));
        el.classList.toggle('on', on && !disabled);
        el.classList.toggle('off', !on || disabled);
        el.disabled = disabled;
        el.setAttribute('aria-pressed', String(on));
    });
}
async function refreshDeviceControls() {
    const s = await fetchDeviceStatus();
    latestDeviceStatus = s;
    renderInterfaceButtons(s);
    return s;
}
async function refreshStatus() {
    try {
        const s = await fetchDeviceStatus();
        latestDeviceStatus = s;
        const set = (id, v) => { const e = document.getElementById(id); if (e)
            e.textContent = v; };
        set('ssidVal', s.ssid || '—');
        set('chVal', s.channel ?? '—');
        set('autorunVal', s.autorunEnabled ? (s.autorunScript || '') : 'disabled');
        const autorun = document.getElementById('autorun');
        if (autorun && !autorunDirty && document.activeElement !== autorun)
            autorun.value = s.autorunScript || '';
        setChip(document.getElementById('chipRunning'), s.running ? 'Running' : 'Idle', s.running ? 'good' : 'subtle');
        setChip(document.getElementById('chipAP'), 'AP', 'good');
        setChip(document.getElementById('chipSD'), s.sdReady ? 'SD OK' : 'No SD', s.sdReady ? 'good' : 'subtle');
        setChip(document.getElementById('chipHID'), s.hid ? 'HID on' : 'HID off', s.hid ? 'good' : 'subtle');
        set('runLineVal', s.running ? ((s.script || '?') + ' @ line ' + s.line) : '—');
        setChip(document.getElementById('chipStorage'), s.storage ? 'MSC on' : 'MSC off', s.storage ? 'good' : 'subtle');
        const heroTag = document.getElementById('heroTag');
        if (heroTag)
            heroTag.textContent = `${s.sdReady ? 'SD' : 'No SD'} · ${s.storage ? 'MSC' : 'MSC off'} · ch${s.channel ?? '—'}`;
        renderInterfaceButtons(s);
    }
    catch (e) {
        setChip(document.getElementById('chipRunning'), 'Offline', 'bad');
    }
}
function renderLibrary() {
    const left = document.getElementById('libraryLeft'), right = document.getElementById('libraryRight');
    if (!left || !right)
        return;
    left.innerHTML = '';
    right.innerHTML = '';
    if (!libraryCache.length) {
        const empty = document.createElement('li');
        empty.className = 'muted';
        empty.textContent = 'No bundled scripts available in internal SPIFFS.';
        left.appendChild(empty);
        return;
    }
    const groups = new Map();
    libraryCache.forEach(p => { const folder = libraryFolderName(p); if (!groups.has(folder))
        groups.set(folder, []); groups.get(folder).push(p); });
    const folderOrder = ['examples', 'advanced', 'demos', 'windows'];
    [...groups.entries()].sort((a, b) => folderOrder.indexOf(a[0]) - folderOrder.indexOf(b[0])).forEach(([folder, files], index) => { const li = document.createElement('li'); li.className = 'lib-folder'; const details = document.createElement('details'); const summary = document.createElement('summary'); const label = document.createElement('span'); label.textContent = folder; const count = document.createElement('span'); count.className = 'folder-count'; count.textContent = String(files.length); summary.append(label, count); details.appendChild(summary); const nested = document.createElement('ul'); nested.className = 'list lib-items'; const displayCounts = new Map(); files.forEach(p => { const key = libraryDisplayName(p).toLowerCase(); displayCounts.set(key, (displayCounts.get(key) || 0) + 1); }); files.forEach(p => { const display = libraryDisplayName(p); const uniqueDisplay = displayCounts.get(display.toLowerCase()) > 1 ? scriptShortName(p) : display; appendScriptRow(nested, p, { showRun: true, showDelete: false, displayName: uniqueDisplay }); }); details.appendChild(nested); li.appendChild(details); (index % 2 === 0 ? left : right).appendChild(li); });
}
async function loadLibraryList() { try {
    const r = await fetch('/list', { headers: duckHeaders(), cache: 'no-store' });
    if (!r.ok) {
        log('Library: ' + await r.text());
        return;
    }
    const j = await r.json();
    libraryCache = [...new Set(Array.isArray(j) ? j : [])].filter(isLibraryEntry).sort((a, b) => libraryFolderName(a).localeCompare(libraryFolderName(b)) || libraryRelativePath(a).localeCompare(libraryRelativePath(b)));
    renderLibrary();
}
catch (e) {
    log('Library: ' + e);
} }
async function refreshExecLog() { const el = document.getElementById('execLog'); if (!el)
    return; try {
    const r = await fetch('/exec/log?format=text', { headers: duckHeaders(), cache: 'no-store' });
    const text = await r.text();
    if (!r.ok)
        throw new Error(text || ('HTTP ' + r.status));
    el.textContent = text.trim() ? text.trimEnd() : 'No activity yet.';
    el.scrollTop = el.scrollHeight;
}
catch (_) {
    el.textContent = 'No activity yet.';
} }
async function runScript(s) { try {
    const r = await fetch('/run?s=' + encodeURIComponent(s), { headers: duckHeaders(), cache: 'no-store' });
    const t = await r.text();
    if (!r.ok) {
        log(`Run failed (${r.status}): ${t}`);
        return;
    }
    log('Ran ' + scriptShortName(s));
    refreshStatus();
}
catch (e) {
    log('Run error: ' + (e?.message || String(e)));
} }
async function delScript(s, button) {
    if (!button)
        return;
    if (button.dataset.confirmDelete !== '1') {
        button.dataset.confirmDelete = '1';
        button.textContent = 'Sure?';
        button.setAttribute('aria-label', 'Click again to delete ' + s);
        button.classList.add('confirming');
        const timer = setTimeout(() => { button.dataset.confirmDelete = '0'; button.textContent = 'Del'; button.setAttribute('aria-label', 'Delete ' + s); button.classList.remove('confirming'); deleteButtonTimers.delete(button); }, 4000);
        deleteButtonTimers.set(button, timer);
        return;
    }
    const timer = deleteButtonTimers.get(button);
    if (timer)
        clearTimeout(timer);
    deleteButtonTimers.delete(button);
    button.disabled = true;
    button.textContent = 'Deleting…';
    try {
        const r = await fetch('/delete?s=' + encodeURIComponent(s), { method: 'POST', headers: duckHeaders(), cache: 'no-store' });
        const text = await r.text();
        if (!r.ok)
            throw new Error(text || ('HTTP ' + r.status));
        log('Deleted ' + scriptShortName(s));
        await loadList();
        await refreshStatus();
    }
    catch (e) {
        log('Delete failed: ' + (e?.message || String(e)));
        button.disabled = false;
        button.dataset.confirmDelete = '0';
        button.textContent = 'Del';
        button.setAttribute('aria-label', 'Delete ' + s);
        button.classList.remove('confirming');
    }
}
async function saveAutorun() {
    const input = document.getElementById('autorun');
    if (!input)
        return;
    const value = input.value.trim(), fd = new FormData();
    fd.append('autorun_script', value);
    try {
        const r = await fetch('/settings', { method: 'POST', body: fd, headers: duckHeaders(), cache: 'no-store' });
        const text = await r.text();
        if (!r.ok)
            throw new Error(text || ('HTTP ' + r.status));
        autorunDirty = false;
        log(value ? 'Autorun set: ' + scriptShortName(value) : 'Autorun disabled');
        const label = document.getElementById('autorunVal');
        if (label)
            label.textContent = value || 'disabled';
        await refreshStatus();
    }
    catch (e) {
        log('Autorun save failed: ' + (e?.message || String(e)));
    }
}
async function sendLine() { const el = document.getElementById('line'); if (!el)
    return; const line = el.value.trim(); if (!line)
    return; const fd = new FormData(); fd.append('line', line); const r = await fetch('/send', { method: 'POST', body: fd, headers: duckHeaders() }); log(await r.text()); el.value = ''; }
let settingsLoadToken = 0;
async function loadSettings() {
    const token = ++settingsLoadToken;
    const message = document.getElementById('settingsMessage');
    const deviceMessage = document.getElementById('deviceMessage');
    if (message)
        message.textContent = 'Loading network settings…';
    if (deviceMessage)
        deviceMessage.textContent = 'Checking exposed interfaces…';
    const stillCurrent = () => token === settingsLoadToken && activeTab === 'settings';
    const fetchQuick = (url) => {
        const controller = new AbortController();
        const timer = setTimeout(() => controller.abort(), 5500);
        return fetch(url, { headers: duckHeaders(), cache: 'no-store', signal: controller.signal })
            .finally(() => clearTimeout(timer));
    };
    const settingsTask = (async () => {
        try {
            const r = await fetchQuick('/settings');
            const body = await r.text();
            if (!r.ok)
                throw new Error(body || ('HTTP ' + r.status));
            const s = JSON.parse(body);
            if (!stillCurrent())
                return;
            const put = (id, v) => { const e = document.getElementById(id); if (e)
                e.value = v; };
            put('ssid', s.ssid || '');
            put('channel', s.channel || 1);
            put('web_password', s.web_password || '');
            if (message)
                message.textContent = '';
        }
        catch (e) {
            if (stillCurrent() && message)
                message.textContent = 'Could not load network settings: ' + (e.name === 'AbortError' ? 'request timed out' : e.message);
        }
    })();
    const statusTask = (async () => {
        try {
            const r = await fetchQuick('/status');
            const body = await r.text();
            if (!r.ok)
                throw new Error(body || ('HTTP ' + r.status));
            const status = JSON.parse(body);
            if (!stillCurrent())
                return;
            latestDeviceStatus = status;
            renderInterfaceButtons(status);
            if (deviceMessage)
                deviceMessage.textContent = '';
        }
        catch (e) {
            if (stillCurrent() && deviceMessage)
                deviceMessage.textContent = 'Could not read interface status: ' + (e.name === 'AbortError' ? 'request timed out' : e.message);
        }
    })();
    await Promise.all([settingsTask, statusTask]);
}
async function saveSettings() {
    const ssid = document.getElementById('ssid')?.value.trim() || '';
    const channel = Number(document.getElementById('channel')?.value || 0);
    const newPassword = document.getElementById('web_password')?.value ?? '';
    const message = document.getElementById('settingsMessage');
    if (!ssid || ssid.length > 32) {
        if (message)
            message.textContent = 'SSID must contain 1–32 characters.';
        return;
    }
    if (!Number.isInteger(channel) || channel < 1 || channel > 13) {
        if (message)
            message.textContent = 'Channel must be between 1 and 13.';
        return;
    }
    const fd = new FormData();
    fd.append('ssid', ssid);
    fd.append('channel', String(channel));
    fd.append('web_password', newPassword);
    try {
        if (message)
            message.textContent = 'Saving settings…';
        const r = await fetch('/settings', { method: 'POST', body: fd, headers: duckHeaders() });
        const text = await r.text();
        if (!r.ok)
            throw new Error(text || ('HTTP ' + r.status));
        if (newPassword)
            sessionStorage.setItem('duckPw', newPassword);
        else
            sessionStorage.removeItem('duckPw');
        if (message)
            message.textContent = 'Settings saved. Reconnect to the updated AP after changing SSID/channel.';
        log(text);
        await refreshDeviceControls();
    }
    catch (e) {
        if (message)
            message.textContent = 'Save failed: ' + e.message;
        log('Settings error: ' + e.message);
    }
}
let modeChangeInProgress = false;
async function toggleInterface(which) {
    if (modeChangeInProgress)
        return;
    modeChangeInProgress = true;
    const message = document.getElementById('deviceMessage');
    document.querySelectorAll('.interface-btn').forEach(el => el.disabled = true);
    try {
        const current = await fetchDeviceStatus();
        let hid = !!current.hid, sd = !!current.sdEnabled, msc = !!current.storage;
        if (which === 'hid')
            hid = !hid;
        else if (which === 'sd') {
            sd = !sd;
            if (!sd)
                msc = false;
        }
        else if (which === 'msc')
            msc = !msc;
        else
            return;
        if (which === 'msc' && msc && !current.sdReady)
            throw new Error('Insert and enable an SD card before exposing MSC.');
        if (msc && !sd)
            throw new Error('Enable SD before enabling MSC.');
        const fd = new FormData();
        fd.append('hid', hid ? '1' : '0');
        fd.append('sd', sd ? '1' : '0');
        fd.append('storage', msc ? '1' : '0');
        const r = await fetch('/mode', { method: 'POST', body: fd, headers: duckHeaders() });
        const text = await r.text();
        if (!r.ok)
            throw new Error(text || ('HTTP ' + r.status));
        if (message)
            message.textContent = '';
        await refreshDeviceControls();
    }
    catch (e) {
        if (message)
            message.textContent = 'Interface update failed: ' + e.message;
        log('Mode error: ' + e.message);
    }
    finally {
        modeChangeInProgress = false;
        try {
            await refreshDeviceControls();
        }
        catch (e) {
            if (message)
                message.textContent = 'Interface status unavailable: ' + e.message;
        }
    }
}
async function factoryReset() {
    if (!window.confirm('confirm reset?'))
        return;
    const button = document.getElementById('factoryResetButton');
    const message = document.getElementById('deviceMessage');
    if (button) {
        button.disabled = true;
        button.textContent = 'Resetting…';
    }
    try {
        const r = await fetch('/factory-reset', { method: 'POST', headers: duckHeaders() });
        const text = await r.text();
        if (!r.ok)
            throw new Error(text || ('HTTP ' + r.status));
        if (message)
            message.textContent = 'Reset accepted. Internal SPIFFS and NVS will be erased; firmware and SD card are retained.';
        setTimeout(() => { location.href = '/index.html#dashboard'; }, 4500);
    }
    catch (e) {
        if (message)
            message.textContent = 'Factory reset failed: ' + e.message;
        if (button) {
            button.disabled = false;
            button.textContent = 'Factory Reset';
        }
    }
}
(function () {
    initialiseActivitySession();
    window.addEventListener('online', checkActivitySession);
    window.addEventListener('focus', checkActivitySession);
    document.querySelectorAll('[data-tab]').forEach(el => el.addEventListener('click', e => { if (el.tagName === 'A')
        e.preventDefault(); activateTab(el.dataset.tab); }));
    document.addEventListener('submit', async (e) => {
        if (e.target.id !== 'uploadForm')
            return;
        e.preventDefault();
        const form = e.target, file = document.getElementById('file')?.files[0];
        const message = document.getElementById('uploadMessage'), button = form.querySelector('button[type="submit"]');
        if (!file) {
            if (message)
                message.textContent = 'Choose a .txt or .duck file first.';
            return;
        }
        const safeFileName = file.name.trim().replace(/\s+/g, '_');
        const ext = (safeFileName.split('.').pop() || '').toLowerCase();
        if (!['txt', 'duck'].includes(ext)) {
            if (message)
                message.textContent = 'Only .txt and .duck files are supported.';
            return;
        }
        const fd = new FormData();
        fd.append('file', file, safeFileName);
        if (button) {
            button.disabled = true;
            button.textContent = 'Uploading…';
        }
        if (message) {
            message.textContent = 'Uploading ' + safeFileName + '…';
            message.classList.remove('success', 'error');
        }
        try {
            const r = await fetch('/upload', { method: 'POST', body: fd, headers: duckHeaders() });
            const text = await r.text();
            if (!r.ok)
                throw new Error(text || ('HTTP ' + r.status));
            if (message) {
                message.textContent = 'Uploaded examples/' + safeFileName + ' to internal SPIFFS.';
                message.classList.add('success');
                message.classList.remove('error');
            }
            log('Uploaded ' + safeFileName + ' to examples/');
            form.reset();
            await Promise.all([loadList(), loadLibraryList()]);
        }
        catch (err) {
            if (message) {
                message.textContent = 'Upload failed: ' + err.message;
                message.classList.add('error');
                message.classList.remove('success');
            }
            log('Upload error: ' + err.message);
        }
        finally {
            if (button) {
                button.disabled = false;
                button.textContent = 'Upload';
            }
        }
    });
    const initial = (location.hash || '').slice(1);
    activateTab(['dashboard', 'scripts', 'library', 'settings', 'logs', 'terminal'].includes(initial) ? initial : 'dashboard');
    document.documentElement.classList.remove('route-pending');
})();
setInterval(() => { if (activeTab === 'dashboard')
    refreshStatus(); }, 4000);
setInterval(() => { if (activeTab === 'logs')
    refreshExecLog(); }, 2500);
setInterval(checkActivitySession, 5000);)rawliteral";

static const char SETTINGS_JS[] PROGMEM = R"rawliteral(const log = (m) => { const e = document.getElementById('log'); e.textContent += m + "\n"; e.scrollTop = e.scrollHeight; };
const clearLog = () => { document.getElementById('log').textContent = ''; };
function duckHeaders() {
    const pw = sessionStorage.getItem('duckPw') || '';
    const h = {};
    if (pw)
        h['X-Duck-Password'] = pw;
    return h;
}
async function loadSettings() {
    const r = await fetch('/settings', { headers: duckHeaders() });
    const s = await r.json();
    document.getElementById('ssid').value = s.ssid || '';
    document.getElementById('password').value = s.password || '';
    document.getElementById('channel').value = s.channel || 1;
    if (document.getElementById('stealth'))
        document.getElementById('stealth').checked = !!s.stealth;
    if (document.getElementById('hidden_ap'))
        document.getElementById('hidden_ap').checked = !!s.hidden_ap;
    if (document.getElementById('disable_led'))
        document.getElementById('disable_led').checked = !!s.disable_led;
    if (document.getElementById('led_color'))
        document.getElementById('led_color').value = s.led_color || '#000028';
    if (document.getElementById('web_password'))
        document.getElementById('web_password').value = s.web_password || '';
    if (document.getElementById('autorun_delay_min'))
        document.getElementById('autorun_delay_min').value = s.autorun_delay_min || 0;
    if (document.getElementById('autorun_delay_max'))
        document.getElementById('autorun_delay_max').value = s.autorun_delay_max || 0;
}
async function saveSettings() {
    const fd = new FormData();
    fd.append('ssid', document.getElementById('ssid').value.trim());
    fd.append('password', document.getElementById('password').value);
    fd.append('channel', document.getElementById('channel').value);
    if (document.getElementById('stealth'))
        fd.append('stealth', document.getElementById('stealth').checked ? '1' : '0');
    if (document.getElementById('hidden_ap'))
        fd.append('hidden_ap', document.getElementById('hidden_ap').checked ? '1' : '0');
    if (document.getElementById('disable_led'))
        fd.append('disable_led', document.getElementById('disable_led').checked ? '1' : '0');
    if (document.getElementById('led_color'))
        fd.append('led_color', document.getElementById('led_color').value);
    if (document.getElementById('web_password'))
        fd.append('web_password', document.getElementById('web_password').value);
    if (document.getElementById('autorun_delay_min'))
        fd.append('autorun_delay_min', document.getElementById('autorun_delay_min').value);
    if (document.getElementById('autorun_delay_max'))
        fd.append('autorun_delay_max', document.getElementById('autorun_delay_max').value);
    const r = await fetch('/settings', { method: 'POST', body: fd, headers: duckHeaders() });
    log(await r.text());
}
let ledColorTimer = null;
function scheduleLedColorApply() {
    const el = document.getElementById('led_color');
    if (!el)
        return;
    clearTimeout(ledColorTimer);
    ledColorTimer = setTimeout(applyLedColor, 150);
}
async function applyLedColor() {
    const el = document.getElementById('led_color');
    if (!el)
        return;
    const fd = new FormData();
    fd.append('color', el.value);
    try {
        const r = await fetch('/led', { method: 'POST', body: fd, headers: duckHeaders() });
        log(await r.text());
    }
    catch (e) {
        log('LED color error: ' + (e?.message || String(e)));
    }
}
loadSettings();
const ledColorEl = document.getElementById('led_color');
if (ledColorEl) {
    ledColorEl.addEventListener('input', scheduleLedColorApply);
    ledColorEl.addEventListener('change', applyLedColor);
})rawliteral";

static const char TERMINAL_JS[] PROGMEM = R"rawliteral(const out = document.getElementById('out');
const cmd = document.getElementById('cmd');
const ws = new WebSocket(`ws://${location.host}/ws`);
ws.onmessage = e => { out.textContent += e.data + "\n"; out.scrollTop = out.scrollHeight; };
const hostEl = document.getElementById('host');
if (hostEl)
    hostEl.textContent = location.host;
function clearOut() { out.textContent = ''; }
function sendCmd() { if (!cmd.value.trim())
    return; if (ws.readyState !== WebSocket.OPEN) {
    out.textContent += '\n[terminal] Connection is not ready yet.\n';
    out.scrollTop = out.scrollHeight;
    return;
} ws.send(cmd.value); cmd.value = ''; }
cmd.addEventListener('keydown', e => { if (e.key === 'Enter')
    sendCmd(); });)rawliteral";
