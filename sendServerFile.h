#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <VFS.h>
#include <LittleFS.h>

class sendServerFile{
  private:
    // String sendFileName;
    // String sendFileType;
    WebServer* serverPointor;
  public:
    sendServerFile(WebServer* server){
      serverPointor = server;
      // sendFileName = fileName;
      // sendFileType = fileType;
    }
    String contentTypeFromPath(const String& path);
    bool sendFileIfExists(String path);
    void handleNotFound();
};
