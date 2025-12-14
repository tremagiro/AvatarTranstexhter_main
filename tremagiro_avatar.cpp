#include "tremagiro_avatar.h"

webAppJsonStruct avatarObjectTremagiro::tmpWebAppJson = {};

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
  // tmpWebAppJson = {"none", 0, false, false};
}

//初期化
void avatarObjectTremagiro::init(){
  //アクセスポイントの準備
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(IP, IP, SUBNET);
  WiFi.softAP(SSID, PASSWORD);
  IPAddress picoIP = WiFi.softAPIP();
  Serial.println("Access Point Started");
  Serial.print("AP IP address :");
  Serial.println(picoIP);
  //サーバーやWebScoketの開始
  server.begin();
  webSocket.begin();
  // ブラウザファイルの準備
  if(tmpUseMode == SETTING_MODE){
    setSettingBrowser(SETTING_HTML_NAME, SETTING_CSS_NAME, SETTING_IMG_NAME, SETTING_SCRIPT_NAME);
    webSocket.onEvent(settingWebsocketEvent);
  }
}

// モーション情報の習得
void avatarObjectTremagiro::readInfo(){
  // フラッシュメモリから読み込む
  // EEPROMから読み込む
  // 変数の内容で初期化する
  // 初期化時のポーズを特定
  std::vector<String> initPoseKeys;
  jsonInfo.wholePose(initPoseKeys);
  // ROOTに指定されているポーズキーを特定
  for(String key : initPoseKeys){
    if(jsonInfo.getPoseType(key) == ROOT){
      tmpPoseName = key;
      break;
    }
  }
  // もしROOTポーズがない場合
  if(tmpPoseName == NULL){
    tmpPoseName = "init";
    jsonInfo.addPose(tmpPoseName, ROOT);
  }
  for(avatarInfoStruct initJointVal : initJointValues){
    jsonInfo.setPose(tmpPoseName, initJointVal.jointKey, initJointVal.value);
  }
  // 今の保存情報を表示する
  serializeJsonPretty(jsonInfo.getJsonDocument(), Serial);
  Serial.println();
  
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
      // switchWebsocketInfoSetting(String(doc.key().c_str()), actuator["value"].as<int>(), actuator["enable"].as<bool>());
      tmpWebAppJson = {String(doc.key().c_str()), actuator["value"].as<int>(), actuator["enable"].as<bool>(), true};
      break;
  }
}

// モーションエディタ用受信データの処理
void avatarObjectTremagiro::switchWebsocketInfoSetting(){
  if(tmpWebAppJson.isUpdate == true){
    if(tmpWebAppJson.id.equals("save")){ //現在保持している値を本体に保存する
      Serial.println("Do save info");
      // setAvatarInfoLittleFS(myAvatarInfoJson);
    }
    // else if(id.equals("read")){ //設定ファイルが送信される準備を実施する
    //   myAvatarInfoJson.clear();
    //   jsonFlag = true;
    // }
    else if(tmpWebAppJson.id.equals("download")){ //現在保持している値をブラウザへ送信する
      String stringJson;
      //モーションデータ数
      serializeJson(jsonInfo.getJsonDocument(), stringJson);
      serializeJsonPretty(jsonInfo.getJsonDocument(), Serial);
      Serial.println();

      // webSocket.broadcastTXT(stringJson);
    }
    // else if(id.equals("ssid-info")){
    //   ssid_process = 1;
    // }
    else if(tmpWebAppJson.id.equals("move-enable")){
      // moveEnabel = value;
    }else{ //idと一致する要素の値を更新する
      // bool update = setAvatarInfo(&myAvatarInfoJson, nowMoveNum, id, value, enable);
      // if(update == true){
      //   // updateDriveUnits[id] = true;

      // }
      // jsonInfo.setPose(jsonInfo);
    }
    tmpWebAppJson.isUpdate = false;
  }
}
