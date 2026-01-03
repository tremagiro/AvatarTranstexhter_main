#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <VFS.h>
#include <LittleFS.h>

// static const char *htmlType = "text/html";
// static const char *cssType = "text/css";
// static const char *jpgType = "img/jpeg";
// static const char *pngType = "img/png";
// static const char *scriptType = "text/javascript";

// class sendServerFile{
//   private:
//     String sendFileName;
//     String sendFileType;
//     WebServer* serverPointor;
//   public:
//     sendServerFile(WebServer* server, String fileName, String fileType){
//       serverPointor = server;
//       sendFileName = fileName;
//       sendFileType = fileType;
//     }
//     void serveOn(String uri);
//     void sendFile();
// };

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
