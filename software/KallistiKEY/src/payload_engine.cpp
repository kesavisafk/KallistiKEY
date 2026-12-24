#include "payload_engine.h"
#include "command_dispatch.h"
#include "diagnostics.h"
#include "board_config.h"
#include "file_storage.h"
#include "execution_history.h"
#include "script_variables.h"
#include "status_indicator.h"
#include "device_settings.h"

static File scriptFile;
static file_storage::Ref scriptRef;
static bool active = false;
static uint32_t lineNumber = 0;
static String lastErr;

static bool skipBlock = false;
static bool ifBranchTaken = false;
static uint32_t whileStartPos = 0;
static uint32_t whileStartLine = 0;
static String whileKey;
static bool inWhile = false;

static void loadNextLine();
static void comDone();
static void comRepeat();
static void comError();

namespace {

String trimLine(const String &s) {
  String t = s;
  t.trim();
  return t;
}

bool startsWithNoCase(const String &s, const char *pfx) {
  String a = s; a.toLowerCase();
  String b = String(pfx); b.toLowerCase();
  return a.startsWith(b);
}

void setStatusColor(int r, int g, int b) {
  if (!device_settings::getDisableLed()) status_indicator::setColor(r, g, b);
}

void setIdleColor() {
  if (device_settings::getDisableLed()) {
    status_indicator::setColor(0, 0, 0);
    return;
  }
  uint32_t color = device_settings::getLedColor();
  status_indicator::setColor((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
}

bool evalCondition(const String &expr) {
  String e = script_variables::expand(trimLine(expr));
  e.trim();
  int eq = e.indexOf("==");
  if (eq > 0) {
    String left = e.substring(0, eq); left.trim();
    String right = e.substring(eq + 2); right.trim();
    return left == right;
  }
  if (e.startsWith("$")) return script_variables::truthy(e);
  return e.length() > 0 && e != "0" && e != "false";
}

bool isControlLine(const String &line, bool &execute) {
  execute = false;
  String l = trimLine(line);
  if (!l.length()) return true;

  if (startsWithNoCase(l, "ENDIF") || startsWithNoCase(l, "END IF")) {
    skipBlock = false;
    ifBranchTaken = false;
    return true;
  }
  if (startsWithNoCase(l, "ENDWHILE") || startsWithNoCase(l, "END WHILE")) {
    if (inWhile && scriptFile && whileKey.length()) {
      if (script_variables::truthy(whileKey)) {
        scriptFile.seek(whileStartPos);
        lineNumber = whileStartLine;
        execute = false;
        return true;
      }
    }
    inWhile = false;
    whileKey = "";
    return true;
  }
  if (startsWithNoCase(l, "ELSE")) {
    skipBlock = ifBranchTaken;
    return true;
  }
  if (startsWithNoCase(l, "IF ")) {
    bool cond = evalCondition(l.substring(3));
    ifBranchTaken = cond;
    skipBlock = !cond;
    return true;
  }
  if (startsWithNoCase(l, "WHILE ")) {
    whileKey = trimLine(l.substring(6));
    whileStartPos = scriptFile.position();
    whileStartLine = lineNumber;
    inWhile = true;
    if (!script_variables::truthy(whileKey)) skipBlock = true;
    else skipBlock = false;
    return true;
  }

  if (skipBlock) return true;
  execute = true;
  return false;
}

}

namespace payload_engine {

bool run(const String &filename) {
  if (active) return false;

  if (!file_storage::resolveScript(filename, scriptRef)) {
    lastErr = "Cannot open script: " + filename;
    diagnostics::error(lastErr);
    execution_history::error(lastErr);
    setStatusColor(50, 0, 0);
    return false;
  }

  scriptFile = file_storage::openRead(scriptRef);
  if (!scriptFile) {
    lastErr = "Open failed: " + scriptRef.display;
    execution_history::error(lastErr);
    setStatusColor(50, 0, 0);
    return false;
  }

  active = true;
  lineNumber = 0;
  skipBlock = false;
  inWhile = false;
  script_variables::clear();
  execution_history::clear();
  execution_history::info("Started " + scriptRef.display);
  setStatusColor(35, 0, 45);

  command_dispatch::onDone(comDone);
  command_dispatch::onRepeat(comRepeat);
  command_dispatch::onError(comError);

  loadNextLine();
  return true;
}

void stop() {
  active = false;
  if (scriptFile) scriptFile.close();
  execution_history::info("Stopped");
  setIdleColor();
}

void update() {}

bool running() { return active; }
String runningScript() { return active ? scriptRef.display : String(); }
uint32_t currentLine() { return lineNumber; }
String lastError() { return lastErr; }

}

static void loadNextLine() {
  if (!active) return;

  bool queuedCommand = false;
  while (scriptFile.available()) {
    String line = scriptFile.readStringUntil('\n');
    line.replace("\r", "");
    ++lineNumber;
    execution_history::setLine(lineNumber, scriptRef.display);

    bool execute = false;
    if (isControlLine(line, execute)) {
      if (execute) {
        if (!command_dispatch::executeNow(line)) {
          lastErr = "Error at line " + String(lineNumber);
          execution_history::error(lastErr);
          payload_engine::stop();
          setStatusColor(50, 0, 0);
          return;
        }
        break;
      }
      continue;
    }

    command_dispatch::send(line);
    queuedCommand = true;
    break;
  }

  if (!active) return;
  if (!queuedCommand && !scriptFile.available()) {
    execution_history::info("Finished");
    payload_engine::stop();
    return;
  }
}

static void comDone() {
  loadNextLine();
}

static void comRepeat() {}

static void comError() {
  payload_engine::stop();
  setStatusColor(50, 0, 0);
}
