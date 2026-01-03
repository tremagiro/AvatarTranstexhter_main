#include <functional>
#include "sendServerFile.h"

String sendServerFile::contentTypeFromPath(const String& path) {
  if (path.endsWith(".html")) return "text/html; charset=utf-8";
  if (path.endsWith(".css"))  return "text/css; charset=utf-8";
  if (path.endsWith(".js"))   return "application/javascript; charset=utf-8";
  if (path.endsWith(".png"))  return "image/png";
  if (path.endsWith(".ico"))  return "image/x-icon";
  if (path.endsWith(".svg"))  return "image/svg+xml";
  if (path.endsWith(".json")) return "application/json; charset=utf-8";
  return "application/octet-stream";
}

bool sendServerFile::sendFileIfExists(String path) {
  if (path == "/") path = "/index.html";

  // クエリストリング除去（/assets/app.js?v=1 みたいな時）
  int q = path.indexOf('?');
  if (q >= 0) path = path.substring(0, q);

  if (!LittleFS.exists(path)) return false;

  File f = LittleFS.open(path, "r");
  if (!f) return false;

  serverPointor->streamFile(f, contentTypeFromPath(path));
  f.close();
  return true;
}

void sendServerFile::handleNotFound() {
  // LittleFSにファイルがあれば返す
  if (sendFileIfExists(serverPointor->uri())) return;

  serverPointor->send(404, "text/plain; charset=utf-8", "Not Found");
}