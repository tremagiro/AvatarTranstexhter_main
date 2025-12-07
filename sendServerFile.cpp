#include <functional>
#include "sendServerFile.h"

void sendServerFile::serveOn(String uri){
  serverPointor->on(uri, std::bind(&sendServerFile::sendFile, this));
}

void sendServerFile::sendFile(){
  LittleFS.begin();
  VFS.root(LittleFS);
  File file = LittleFS.open(sendFileName, "r");
  if (!file) {
      serverPointor->send(404, "text/plain", "File not found");
      return;
  }
  serverPointor->streamFile(file, sendFileType);
  file.close();
  LittleFS.end();
}