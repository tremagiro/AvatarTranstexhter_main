#include "tremagiro_avatar.h"

webAppJsonStruct avatarObjectTremagiro::tmpWebAppJson = {};
JsonDocument avatarObjectTremagiro::tmpJson;

// コンストラクタ
avatarObjectTremagiro::avatarObjectTremagiro():
  server(80),
  webSocket(81),
  IP(192, 168, 100, 5),
  SUBNET(255, 255, 255, 0),
  serverFiles(&server)
  // cssServer(&server, String(WEB_APPLICATION_FOLDER) + String(SETTING_CSS_NAME), cssType),
  // scriptServer(&server, String(WEB_APPLICATION_FOLDER) + String(SETTING_SCRIPT_NAME), scriptType),
  // imgServer(&server, String(WEB_APPLICATION_FOLDER) + String(SETTING_IMG_NAME), jpgType)
{
  // シリアルなど使用するのでsetup関数、もしくはloop関数内で初期化処理をする
  // ロボットの現状ポジション値にジョイントキーを設定する
  for(String joint : jointKeys){
    // ロボットの現状ポジション値
    tmpAvatarJointVal.push_back({joint, 0, true});
    // ロボットの更新ポジション値
    goalAvatarJointVal.push_back({joint, 0, true});
    // ROOTポジション値
    rootAvatarJointVal.push_back({joint, 0, true});
  }
}

//初期化
void avatarObjectTremagiro::init(){
  // // LitteleFSの準備
  // if (!LittleFS.begin()) {
  //   Serial.println("[FS] LittleFS begin failed");
  //   return;
  // }
  // Serial.println("[FS] LittleFS mounted");
  // //アクセスポイントの準備
  // WiFi.mode(WIFI_AP);
  // WiFi.softAPConfig(IP, IP, SUBNET);
  // WiFi.softAP(SSID, PASSWORD);
  // IPAddress picoIP = WiFi.softAPIP();
  // Serial.println("Access Point Started");
  // Serial.print("AP IP address :");
  // Serial.println(picoIP);
  // // ブラウザファイルの準備
  // if(tmpUseMode == SETTING_MODE){
  //   server.on("/", HTTP_GET, [this]() { 
  //     serverFiles.sendFileIfExists("/index.html"); 
  //   });
  //   server.onNotFound([this]() {
  //     serverFiles.handleNotFound();
  //   });
  //   webSocket.onEvent([this](uint8_t num, WStype_t type, uint8_t *payload, size_t length) {
  //     this->settingWebsocketEvent(num, type, payload, length);
  //   });
  // }
  // //サーバーやWebScoketの開始
  // server.begin();
  // webSocket.begin();
  // // I2C初期化
  // Wire.setSDA(SDA);
  // Wire.setSCL(SCL);
  // // アクチュエーターの初期化
  // avatarServo.begin();
  // myAvatar.init();
  // 1) LittleFS mount（必須）
  if (!LittleFS.begin()) {
    Serial.println("[FS] LittleFS begin failed");
    return;
  }
  Serial.println("[FS] LittleFS mounted");
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(IP, IP, SUBNET);
  WiFi.softAP(SSID, PASSWORD);

  Serial.println("Access Point Started");
  Serial.print("AP IP address : ");
  Serial.println(WiFi.softAPIP());

  if (tmpUseMode == SETTING_MODE) {
    server.on("/", HTTP_GET, [this]() {
      serverFiles.sendFileIfExists("/index.html");
    });
    server.onNotFound([this]() {
      serverFiles.handleNotFound();
    });
    webSocket.onEvent(settingWebsocketEvent);
  }
  server.begin();
  webSocket.begin();

  Serial.println("[HTTP] server started :80");
  Serial.println("[WS] server started :81");

  Wire.setSDA(SDA);
  Wire.setSCL(SCL);
  avatarServo.begin();
  myAvatar.init();
}

// モーション情報の習得
void avatarObjectTremagiro::readInfo(){
  // LittleFS.begin();
  EEPROM.begin(4096);
  rootAvatarJointVal.clear();
  // 初期化時のポーズを特定
  tmpPoseName = getRootPoseKey();
  // モーションファイルの保存アドレス
  if(LittleFS.exists(MOTION_FILE_ADD.c_str()) == true){
    // フラッシュメモリから読み込む
    Serial.printf("Read by %s.\n", MOTION_FILE_ADD.c_str());
    static JsonDocument initJsonDoc;
    initJsonDoc.clear();
    File motionFile = LittleFS.open(MOTION_FILE_ADD.c_str(), "r");
    deserializeJson(initJsonDoc, motionFile);
    motionFile.close();
    jsonInfo.setJsonDocument(initJsonDoc);
    // ROOTポーズキーを特定する
    tmpPoseName = getRootPoseKey();
    // ROOT状態をセットする
    for(int i = 0;i < JOINT_TOTAL;i++){
      rootAvatarJointVal.push_back({jointKeys[i], jsonInfo.getPose(getRootPoseKey(), jointKeys[i]), jsonInfo.getEnablePose(getRootPoseKey(), jointKeys[i])});
      // Serial.printf("%s:%d\n", jointKeys[i].c_str(), jsonInfo.getPose(getRootPoseKey(), jointKeys[i]));
    }
  }else if(readRootPoseEEPROM(tmpPoseName) == true){
    // EEPROMから読み込む
    Serial.printf("No such a motion file.(motion file = %s)\n", MOTION_FILE_ADD.c_str());
  }else{
    // 変数の内容で初期化する
    Serial.printf("No such a save data in EEPROM.\n");
    // もしROOTポーズがない場合
    if(tmpPoseName == NULL){
      tmpPoseName = "init";
      jsonInfo.addPose(tmpPoseName, ROOT);
    }
    for(avatarInfoStruct initJointVal: initJointValues){
      jsonInfo.setPose(tmpPoseName, initJointVal.jointKey, initJointVal.value);
      // ROOT保持変数にも反映
      rootAvatarJointVal.push_back({initJointVal.jointKey, initJointVal.value, true});
    }
    // EEPROMにも保存する
    saveRootPoseEEPROM(tmpPoseName);
  }
  // LittleFS.end();
  EEPROM.end();
  // 今の保存情報を表示する
  serializeJsonPretty(jsonInfo.getJsonDocument(), Serial);
  Serial.println();
  
}

// 起動するWebアプリを選択する
void avatarObjectTremagiro::setSettingBrowser(const char *setHtmlName, const char *setCssName, const char *setImgName, const char *setScriptName){
  // // モーションエディタ
  // htmlServer = sendServerFile(&server, String(WEB_APPLICATION_FOLDER) + String(setHtmlName), htmlType);
  // cssServer = sendServerFile(&server, String(WEB_APPLICATION_FOLDER) + String(setCssName), cssType);
  // scriptServer = sendServerFile(&server, String(WEB_APPLICATION_FOLDER) + String(setScriptName), scriptType);
  // imgServer = sendServerFile(&server, String(WEB_APPLICATION_FOLDER) + String(setImgName), jpgType);
  // htmlServer.serveOn("/");
  // cssServer.serveOn(setCssName);
  // imgServer.serveOn(setImgName);
  // scriptServer.serveOn(setScriptName);
}

// 割り込みの有効化
void avatarObjectTremagiro::avatarLoop(){
  server.handleClient();
  webSocket.loop();
  switchWebsocketInfoSetting();
}

// モーションエディタ起動時のWeb受信時に呼び出す処理
void avatarObjectTremagiro::settingWebsocketEvent(uint8_t num, WStype_t type, uint8_t *payload, size_t length){
  switch (type) {
    case WStype_CONNECTED: //接続時の処理
      // LED点灯
      digitalWrite(LED_BUILTIN, HIGH);
      Serial.printf("[WebSocket] Client %u connected\n", num);
      // ブラウザ側へ保存している初期値を送信する
      delay(100);
      tmpWebAppJson = {"sendIinit", 0, "", true, true};

    case WStype_DISCONNECTED: //接続解除時の処理
      // LED消灯
      digitalWrite(LED_BUILTIN, LOW);
      Serial.printf("[WebSocket] Client %u disconnected\n", num);
      break;

    case WStype_TEXT: //受信時の処理
      // LED点灯
      digitalWrite(LED_BUILTIN, HIGH);
      //　JSON取得
      String msg;
      msg.reserve(length + 1);
      for (size_t i = 0; i < length; i++){
        msg += (char)payload[i];
      }
      Serial.printf("[WS] recv #%u: %s\n", num, msg.c_str());
      // 受信JSONの解析
      static JsonDocument doc;
      doc.clear();
      DeserializationError error = deserializeJson(doc, msg);
      if (error) {
        // 解析不可のJSONデータを受け取ったとき
        Serial.println("JSON Parsing Failed!");
        return;
      }
      // 内容分解
      String id = doc["key"].as<String>();
      int value = doc["value"].as<int>() | 0;
      String keyValue = doc["keyValue"].as<String>();
      bool enable = doc["enable"].as<bool>();
      tmpJson.clear();
      // Serial.println(doc["json"].as<String>());
      tmpJson.set(doc["json"]);
      // 受信データの処理
      Serial.printf("Updated id:%s, value: %d, keyValue: %s, enable: %d\n", id.c_str(), value, keyValue.c_str(), enable);
      tmpWebAppJson = {id, value, keyValue, enable, true};
      break;
  }
}

// モーションエディタ用受信データの処理
void avatarObjectTremagiro::switchWebsocketInfoSetting(){
  if(tmpWebAppJson.isUpdate == true){
    if(tmpWebAppJson.id.equals("save")){ //現在保持している値を本体に保存する
      Serial.println("Do save info");
      // JSONデータをファイルに保存
      // LittleFS.begin();
      File motionFile = LittleFS.open(MOTION_FILE_ADD.c_str(), "w");
      String stringJson;
      serializeJson(jsonInfo.getJsonDocument(), stringJson);
      Serial.println(stringJson);
      motionFile.write(stringJson.c_str());
      motionFile.close();
      // LittleFS.end();
      // ROOTの値をEEPROMに保存
      saveRootPoseEEPROM(getRootPoseKey());
      // 保存完了通知
      sendJson("saved");
    }
    else if(tmpWebAppJson.id.equals("download")){ //現在保持している値をアプリへ送信する
      sendJson("download", jsonInfo.getJsonDocument().as<JsonObject>());
    }
    else if(tmpWebAppJson.id.equals("move-enable")){ // チェックボックスの値をアプリへ送信する
      // UIの値をアクチュエーターに反映する
      moveEnable = tmpWebAppJson.value;
      Serial.printf("moveEnable: %d \n", moveEnable);
      // 保存する
      if(moveEnable == true){
        // 全身のアクチュエーターに指示を送る
        updatePose(tmpPoseName);
      }
    }
    else if(tmpWebAppJson.id.equals("sendIinit")){ // 接続時にアプリへ情報を送る
      // 今のジョイント情報を取得する
      updatePose(tmpPoseName);
      // 今のジョイント情報を送信する
      sendNowMyAvatarInfoJson();
    }
    else if(tmpWebAppJson.id.equals("upload")){ // JSONデータを更新
      jsonInfo.setJsonDocument(tmpJson);
      serializeJsonPretty(jsonInfo.getJsonDocument(), Serial);
      Serial.println("");
      // 現在のポーズ名を確認する（ない場合はROOTポーズ名に設定する）
      if(jsonInfo.isPose(tmpPoseName) != true){
        tmpPoseName = getRootPoseKey();
      }
      // UIとアクチュエーターも更新する
      sendNowMyAvatarInfoJson();
      updatePose(tmpPoseName);
    }
    // else if(tmpWebAppJson.id.equals("addPose")){ // ポーズの追加
    //   // ポーズの枠組み追加
    //   bool result = jsonInfo.addPose(tmpWebAppJson.valStr);
    //   if(result == true){
    //     // ポーズ追加成功
    //     // 値を今のポーズ値から引き継ぐ
    //     for(int i = 0; i < JOINT_TOTAL; i++){
    //       // 追加時にROOTポーズにならないことを前提に下記の数値処理を実行している
    //       int val = jsonInfo.getPose(tmpPoseName, tmpWebAppJson.id) - getAvatarInfoValue(rootAvatarJointVal, tmpWebAppJson.id);
    //       jsonInfo.setPose(tmpWebAppJson.valStr, initJointValues[i].jointKey, val, jsonInfo.getEnablePose(tmpPoseName, initJointValues[i].jointKey));
    //     }
    //     // 今のポーズ名を実行する
    //     tmpPoseName = tmpWebAppJson.valStr;
    //     // UIとアクチュエーターも更新する
    //     sendNowMyAvatarInfoJson();
    //     updatePose(tmpPoseName);
    //   }else{
    //     // ポーズ追加失敗
    //     sendJson("addPose-failure");
    //   }
    // }
    else if(tmpWebAppJson.id.equals("addPose")){ // ポーズの追加
      // ポーズの枠組み追加
      bool result = jsonInfo.addPose(tmpWebAppJson.valStr);
      if(result == true){
        // ポーズ追加成功
        // 値を今のポーズ値から引き継ぐ
        for(int i = 0; i < JOINT_TOTAL; i++){
          // 追加時にROOTポーズにならないことを前提に下記の数値処理を実行している
          int val;
          if(jsonInfo.getPoseType(tmpWebAppJson.valStr) != ROOT){
            // val = jsonInfo.getPose(tmpPoseName, tmpWebAppJson.id) - getAvatarInfoValue(rootAvatarJointVal, tmpWebAppJson.id);
            // val = jsonInfo.getPose(tmpPoseName, initJointValues[i].jointKey) - getAvatarInfoValue(rootAvatarJointVal, initJointValues[i].jointKey);
            val = getAvatarInfoValue(tmpAvatarJointVal, initJointValues[i].jointKey) - getAvatarInfoValue(rootAvatarJointVal, initJointValues[i].jointKey);
          }else{
            // val = jsonInfo.getPose(tmpPoseName, tmpWebAppJson.id);
            // val = jsonInfo.getPose(tmpPoseName, initJointValues[i].jointKey);
            val = getAvatarInfoValue(tmpAvatarJointVal, initJointValues[i].jointKey);
          }
          jsonInfo.setPose(tmpWebAppJson.valStr, initJointValues[i].jointKey, val, jsonInfo.getEnablePose(tmpPoseName, initJointValues[i].jointKey));
        }
        // 今のポーズ名を実行する
        tmpPoseName = tmpWebAppJson.valStr;
        // UIとアクチュエーターも更新する
        sendNowMyAvatarInfoJson();
        updatePose(tmpPoseName);
        sendJson("addPose-success");
      }else{
        // ポーズ追加失敗
        sendJson("addPose-failure");
      }
    }
    else if(tmpWebAppJson.id.equals("deletePose")){ // ポーズの削除
      // ポーズを削除する
      bool result = jsonInfo.removePose(tmpWebAppJson.valStr);
      if(result == true){
        // ROOTポーズに戻す
        tmpPoseName = getRootPoseKey();
        // アクチュエーターの電源を落とす
        moveEnable = false;
        sendJson("powerDisable");
        // UIとアクチュエーターも更新する
        updatePose(tmpPoseName);
        sendNowMyAvatarInfoJson();
        sendJson("deletePose-success");
      }else{
        // ポーズ追加失敗
        sendJson("deletePose-failure");
      }
    }
    else if(tmpWebAppJson.id.equals("poseList")){ // ポーズ変更
      // 今のポーズ名を実行する
      tmpPoseName = tmpWebAppJson.valStr;
      // // ポーズを更新する
      // for(int i = 0; i < JOINT_TOTAL; i++){
      //   if(jsonInfo.getPoseType(tmpPoseName) == ROOT){
      //     tmpAvatarJointVal = rootAvatarJointVal;
      //   }else{
      //     // val = jsonInfo.getPose(tmpPoseName, tmpWebAppJson.id);
      //     int val = jsonInfo.getPose(tmpPoseName, initJointValues[i].jointKey);
      //     setAvatarInfoStruct(tmpAvatarJointVal, initJointValues[i].jointKey, val, jsonInfo.getPoseType(tmpPoseName));
      //   }
      // }
      // UIとアクチュエーターも更新する
      updatePose(tmpPoseName);
      sendNowMyAvatarInfoJson(false);
    }
    else if(tmpWebAppJson.id.equals("poseType")){ // ポーズタイプ変更
      String typeName = tmpWebAppJson.valStr;
      if(typeName.equals("ROOT") != true && jsonInfo.getPoseType(tmpPoseName) != ROOT){
        bool result;
        if(typeName.equals("STATE") == true){
          result = jsonInfo.setPoseType(tmpPoseName, STATE);
        }else if(typeName.equals("POSE") == true){
          result = jsonInfo.setPoseType(tmpPoseName, POSE);
        }
        if(result == true){
          // 今のポーズタイプ
          sendPoseType(jsonInfo.getPoseType(tmpPoseName));
        }else{
          // ポーズタイプ変更失敗
          sendJson("changePoseType-failure");
        }
      }else{
        // ポーズタイプ変更失敗
        sendJson("changePoseType-failure");
      }
    }
    else{ //idと一致する要素の値を更新する
      if(jsonInfo.getPoseType(tmpPoseName) != ROOT){
        // ROOTの以外
        int val = tmpWebAppJson.value - getAvatarInfoValue(rootAvatarJointVal, tmpWebAppJson.id);
        setAvatarInfoStruct(goalAvatarJointVal, tmpWebAppJson.id, val, tmpWebAppJson.enable);
        jsonInfo.setPose(tmpPoseName, tmpWebAppJson.id, val, tmpWebAppJson.enable);
      }else{
        // ROOTの場合
        setAvatarInfoStruct(rootAvatarJointVal, tmpWebAppJson.id, tmpWebAppJson.value, tmpWebAppJson.enable);
        jsonInfo.setPose(tmpPoseName, tmpWebAppJson.id, tmpWebAppJson.value, tmpWebAppJson.enable);
      }
      // アクチュエーター動作・全在値更新
      updateJoint(tmpWebAppJson.id);
    }
    tmpWebAppJson.isUpdate = false;
  }
}

//アクチュエーターを動作させる
void avatarObjectTremagiro::updateJoint(String jointKey){
  int val;
  bool enable;
  if(jsonInfo.getPoseType(tmpPoseName) != ROOT){
    // 稼働値 = 基準の関節値　＋　動作差分
    val = getAvatarInfoValue(goalAvatarJointVal, jointKey) + getAvatarInfoValue(rootAvatarJointVal, jointKey);
    enable = getAvatarInfoEnable(goalAvatarJointVal, jointKey);
  }else{
    // 稼働値 = 基準の関節値
    val = getAvatarInfoValue(rootAvatarJointVal, jointKey);
    enable = getAvatarInfoEnable(rootAvatarJointVal, jointKey);
  }
  if(enable == true && moveEnable == true){
    String actuatorName;
    // アクチュエータータイプを特定
    actuatorType actuator = getActuatorType(jointKey);
    switch(actuator){
      case SERVO:
        // サーボモーター
        avatarServo.write(jointKey, val);
        actuatorName = "Servo";
        break;
      case STEPPER:
        // ステッピングモーター
        myAvatar.setStepperInfo(230, val);
        actuatorName = "Stepper";
        break;
    }
    Serial.printf("Move actuator : joint = %s, val = %d, actuator Type : %s\n", jointKey.c_str(), val, actuatorName.c_str());
  }
  // 現状値を動作後の値に更新する
  setAvatarInfoStruct(tmpAvatarJointVal, jointKey, val, enable);
}

// 全アクチュエーター値を更新する
void avatarObjectTremagiro::updatePose(String poseKey){
  if(jsonInfo.isPose(poseKey) == true){
    // 有効なポーズが渡された場合はポーズを変更する
    tmpPoseName = poseKey;
    // ポーズ保持変数を変更
    for(int i=0;i<JOINT_TOTAL;i++){
      if(jsonInfo.getPoseType(poseKey) != ROOT){
        // ROOTでない場合はgoalAvatarJointValに更新後のジョイント値を保存する
        setAvatarInfoStruct(goalAvatarJointVal, initJointValues[i].jointKey, jsonInfo.getPose(poseKey, initJointValues[i].jointKey), jsonInfo.getEnablePose(poseKey, initJointValues[i].jointKey));
      }
      updateJoint(initJointValues[i].jointKey);
    }
  }
  // // 変数に反映
  // if(jsonInfo.isPose(poseKey) == true && moveEnable == true){
  //   std::vector<avatarInfoStruct> *avatarJointVal;
  //   if(jsonInfo.getPoseType(poseKey) == ROOT){
  //     // ROOT変数に反映
  //     avatarJointVal = &rootAvatarJointVal;
  //   }else{
  //     // 変数に反映
  //     avatarJointVal = &goalAvatarJointVal;
  //   }
  //   // 変数を更新する
  //   for(int i = 0;i < JOINT_TOTAL;i++){
  //     setAvatarInfoStruct(*avatarJointVal, initJointValues[i].jointKey, jsonInfo.getPose(poseKey, initJointValues[i].jointKey), jsonInfo.getEnablePose(poseKey, initJointValues[i].jointKey));
  //     updateJoint(initJointValues[i].jointKey);
  //   }
  //   // 現在値を今の値に更新する
  //   if(jsonInfo.getPoseType(poseKey) == ROOT){
  //     tmpAvatarJointVal = rootAvatarJointVal;
  //   }
  //   else{
  //     for(int i=0;i<JOINT_TOTAL;i++){
  //       int val = getAvatarInfoValue(goalAvatarJointVal, initJointValues[i].jointKey) + getAvatarInfoValue(rootAvatarJointVal, initJointValues[i].jointKey);
  //       setAvatarInfoStruct(tmpAvatarJointVal, initJointValues[i].jointKey, val, getAvatarInfoEnable(rootAvatarJointVal, initJointValues[i].jointKey));
  //     }
  //   }
  // }
}

// JSON形式でWebアプリへデータを送る
void avatarObjectTremagiro::sendJson(String id){
  String sendStringJson;
  static JsonDocument send;
  send.clear();
  // 送信用JSONデータ作成
  send["task"] = id;
  serializeJson(send, sendStringJson);
  // 送信するデータを表示
  serializeJsonPretty(send, Serial);
  Serial.println();
  // Webへ送信
  webSocket.broadcastTXT(sendStringJson);
  delay(DELAY_WEBSOCKET);
}

// JSON形式でWebアプリへデータを送る
void avatarObjectTremagiro::sendJson(String id, JsonObject value){
  String stringJson;
  static JsonDocument send;
  send.clear();
  // 送信用JSONデータ作成
  send["task"] = id;
  JsonObject valueObject = send["value"].to<JsonObject>();
  valueObject.set(value);
  serializeJson(send, stringJson);
  // 送信するデータを表示
  serializeJsonPretty(send, Serial);
  Serial.println();
  // Webへ送信
  webSocket.broadcastTXT(stringJson);
  delay(DELAY_WEBSOCKET);
}

// JSON形式で現在の情報をアプリへデータを送る
void avatarObjectTremagiro::sendJointJson(String poseKey, String jointKey){
  static JsonDocument jointJson;
  jointJson.clear();
  jointJson["id"] = jointKey;
  int val;
  if(jsonInfo.getPoseType(poseKey) == ROOT){
    // ROOTの場合はそのまま渡す
    val = jsonInfo.getPose(poseKey, jointKey);
  }else{
    // ROOT以外は差分しか持っていないので基準値を足して渡す
    val =  jsonInfo.getPose(poseKey, jointKey) + getAvatarInfoValue(rootAvatarJointVal, jointKey);
  }
  jointJson["value"] = val;
  jointJson["enable"] = jsonInfo.getEnablePose(poseKey, jointKey);
  sendJson("joint", jointJson.as<JsonObject>());
}

// ポーズ名を送信する
void avatarObjectTremagiro::sendPoseName(String poseKey){
  static JsonDocument poseNameJson;
  poseNameJson.clear();
  poseNameJson["value"] = poseKey;
  sendJson("dispPoseKey", poseNameJson.as<JsonObject>());
}

// ポーズ名タイプを送信する
void avatarObjectTremagiro::sendPoseType(poseType type){
  static JsonDocument poseNameJson;
  poseNameJson.clear();
  poseNameJson["value"] = type;
  sendJson("poseType", poseNameJson.as<JsonObject>());
}

// 全てのポーズ名を送信する
void avatarObjectTremagiro::sendMyAvatarInfoJsonPoseNames(){
  static JsonDocument poseNamesJson;
  poseNamesJson.clear();
  JsonArray poseNameArray = poseNamesJson["poseNameArray"].to<JsonArray>();
  // ポーズ名を取得
  std::vector<String> poseNames;
  jsonInfo.wholePose(poseNames);
  Serial.println("[Get Pose Names]");
  for(String s : poseNames){
    poseNameArray.add(s);
    Serial.printf("【pose name】 : %s\n", s.c_str());
  }
  serializeJsonPretty(poseNamesJson, Serial);
  Serial.println("");
  sendJson("poseNamesList", poseNamesJson.as<JsonObject>());
}

// 現在の情報を全て送信する
void avatarObjectTremagiro::sendNowMyAvatarInfoJson(bool sendList){
  for(int i = 0;i < JOINT_TOTAL;i++){
    sendJointJson(tmpPoseName, initJointValues[i].jointKey);
    webSocket.loop();
    server.handleClient();
  }
  if(sendList == true){
    // ポーズ名リスト
    sendMyAvatarInfoJsonPoseNames();
  }
  // 今のポーズ名
  sendPoseName(tmpPoseName);
  // 今のポーズタイプ
  sendPoseType(jsonInfo.getPoseType(tmpPoseName));
}

// EEPROMにROOTポーズを書き込む
bool avatarObjectTremagiro::saveRootPoseEEPROM(String poseKey){
  for(int i = 0;i < JOINT_TOTAL;i++){
    int val = jsonInfo.getPose(poseKey, jointKeys[i]);
    intWriteEEPROM((sizeof(int) * i) + 1, val);
  }
  // EEPROMに指定のポーズを書き込んだ旨を保存する
  EEPROM.write(0, 1);
  EEPROM.commit();
  return true;
}

// EEPROMからROOTポーズを読み込む
bool avatarObjectTremagiro::readRootPoseEEPROM(String rootPoseKey){
  // EEPROMからROOTポーズを読み込む
  if(EEPROM.read(0) != 0){
    rootAvatarJointVal.clear();
    for(int i = 0;i < JOINT_TOTAL;i++){
      rootAvatarJointVal.push_back({jointKeys[i], intReadEEPROM((sizeof(int) * i) + 1), true});
      jsonInfo.setPose(rootPoseKey, jointKeys[i], intReadEEPROM((sizeof(int) * i) + 1));
      // Serial.printf("jointKeys = %s, value = %d\n", jointKeys[i].c_str(), intReadEEPROM((sizeof(int) * i) + 1));
    }
    return true;
  }
  return false;
}

// intをEEPROMに保存する
void avatarObjectTremagiro::intWriteEEPROM(int startAddress, int value){
  byte writeValues[sizeof(int)];
  memcpy(writeValues, &value, sizeof(int));
  for(int i =0;i<sizeof(int);i++){
    EEPROM.write(startAddress + i, writeValues[i]);
  }
}

// EEPROMから読み込んだ値をintに整える
int avatarObjectTremagiro::intReadEEPROM(int startAddress){
  int value;
  byte originalValue[sizeof(int)];
  for(int i =0;i<sizeof(int);i++){
    originalValue[i] = EEPROM.read(startAddress + i);
  }
  memcpy(&value, originalValue, sizeof(int));
  return value;
}

// ROOTのポーズキーを特定する
String avatarObjectTremagiro::getRootPoseKey(){
  String result;
  std::vector<String> initPoseKeys;
  jsonInfo.wholePose(initPoseKeys);
  // ROOTに指定されているポーズキーを特定
  for(String key : initPoseKeys){
    if(jsonInfo.getPoseType(key) == ROOT){
      result = key;
      break;
    }
  }
  return result; 
}

// 指定したjointKeyに値を代入する
bool avatarObjectTremagiro::setAvatarInfoStruct(std::vector<avatarInfoStruct> &infoStruct, String jointKey, int value, bool enable){
  for(avatarInfoStruct &info : infoStruct){
    if(info.jointKey == jointKey){
      // 変数に値を適用する
      info.value = value;
      info.enable = enable;
      // JSON変数にも反映する
      // jsonInfo.setPose(tmpPoseName, jointKey, value, enable);
      // アップデートログ
      // Serial.println(enable);
      // Serial.printf("Update JSON data : poseName = %s, jointKey = %s, value = %d, enable = %d\n", tmpPoseName.c_str(), jointKey.c_str(), jsonInfo.getPose(tmpPoseName, jointKey), jsonInfo.getEnablePose(tmpPoseName, jointKey));
      return true;
    }
  }
  return false;
}

// 指定したjointKeyのvalueを取得する
int avatarObjectTremagiro::getAvatarInfoValue(std::vector<avatarInfoStruct> &infoStruct, String jointKey){
  for(avatarInfoStruct &info : infoStruct){
    if(info.jointKey == jointKey){
      return info.value;
    }
  }
  return 0;
}

// 指定したjointKeyのenableを取得する
bool avatarObjectTremagiro::getAvatarInfoEnable(std::vector<avatarInfoStruct> &infoStruct, String jointKey){
  for(avatarInfoStruct &info : infoStruct){
    if(info.jointKey == jointKey){
      return info.enable;
    }
  }
  return false;
}

// 指定したjointKeyのアクチュエータータイプを返す
actuatorType avatarObjectTremagiro::getActuatorType(String jointKey){
  for(avatarInfoStruct info : initJointValues){
    if(info.jointKey == jointKey){
      return info.actuator;
    }
  }
  return ERROR;
}