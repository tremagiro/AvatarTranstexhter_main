#include "tremagiro_avatar.h"

// コンストラクタ
avatarObjectTremagiro::avatarObjectTremagiro():
  server(80),
  webSocket(81),
  IP(192, 168, 100, 5),
  SUBNET(255, 255, 255, 0),
  htmlServer(&server, String(WEB_APPLICATION_FOLDER) + String(SETTING_HTML_NAME), htmlType),
  cssServer(&server, String(WEB_APPLICATION_FOLDER) + String(SETTING_CSS_NAME), cssType),
  scriptServer(&server, String(WEB_APPLICATION_FOLDER) + String(SETTING_SCRIPT_NAME), scriptType),
  imgServer(&server, String(WEB_APPLICATION_FOLDER) + String(SETTING_IMG_NAME), jpgType)
{
  // シリアルなど使用するのでsetup関数、もしくはloop関数内で初期化処理をする
}

//初期化
void avatarObjectTremagiro::init(){
  //アクセスポイントの準備
  WiFi.softAP(SSID, PASSWORD);
  IPAddress picoIP = WiFi.softAPIP();
  Serial.println("Access Point Started");
  Serial.print("AP IP address :");
  Serial.println(picoIP);
  //サーバーやWebScoketの開始
  server.begin();
  webSocket.begin();
  // ブラウザファイルの準備
  setSettingBrowser(SETTING_HTML_NAME, SETTING_CSS_NAME, SETTING_IMG_NAME, SETTING_SCRIPT_NAME);
  webSocket.onEvent(settingWebsocketEvent);
}

// 起動するWebアプリを選択する
void avatarObjectTremagiro::setSettingBrowser(const char *setHtmlName, const char *setCssName, const char *setImgName, const char *setScriptName){
  // モーションエディタ
  Serial.println(setHtmlName);
  htmlServer = sendServerFile(&server, String(WEB_APPLICATION_FOLDER) + String(setHtmlName), htmlType);
  cssServer = sendServerFile(&server, String(WEB_APPLICATION_FOLDER) + String(setCssName), cssType);
  scriptServer = sendServerFile(&server, String(WEB_APPLICATION_FOLDER) + String(setScriptName), scriptType);
  imgServer = sendServerFile(&server, String(WEB_APPLICATION_FOLDER) + String(setImgName), jpgType);
  htmlServer.serveOn("/");
  cssServer.serveOn(setCssName);
  imgServer.serveOn(setImgName);
  scriptServer.serveOn(setScriptName);
}

// 割り込みの有効化
void avatarObjectTremagiro::avatarLoop(){
  server.handleClient();
  webSocket.loop();
}

// モーションエディタ起動時のWeb受信時に呼び出す処理
void avatarObjectTremagiro::settingWebsocketEvent(uint8_t num, WStype_t type, uint8_t *payload, size_t length){
  switch (type) {
    case WStype_CONNECTED: //接続時の処理
      Serial.printf("[WebSocket] Client %u connected\n", num);
      // ブラウザ側へ保存している初期値を送信する

    case WStype_DISCONNECTED: //接続解除時の処理
      Serial.printf("[WebSocket] Client %u disconnected\n", num);
      break;

    case WStype_TEXT: //受信時の処理
      JsonDocument jsonText;
      Serial.printf("[WebSocket] Received data: %s\n", payload);
      // 受信JSONの解析
      DeserializationError error = deserializeJson(jsonText, payload);
      if (error) {
        // 解析不可のJSONデータを受け取ったとき
        Serial.println("JSON Parsing Failed!");
        return;
      }
      // 内容分解
      JsonPair doc = *jsonText.as<JsonObject>().begin();
      JsonObject actuator = doc.value().as<JsonArray>()[0];
      // JSONデータから値を取得
      Serial.printf("Updated id:%s, value: %d, enable: %d\n", doc.key().c_str(), actuator["value"].as<int>(), actuator["enable"].as<bool>());
      // 受信データの処理
      // switchWebsocketInfoSetting(doc.key().c_str(), actuator["value"].as<int>(), actuator["enable"].as<bool>());
      break;
  }
}
