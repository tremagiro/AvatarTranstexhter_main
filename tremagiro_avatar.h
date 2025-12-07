#include <vector>
#include <WebSocketsServer.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <EEPROM.h>
#include <ArduinoJson.h>
#include <AvatarTranstexhter_wire_core.h>
#include <avatarTranstexhterJsonCore.h>
#include "sendServerFile.h"
#include "PCA9685_control.h"

// １アクチュエーターで必要な情報
struct avatarInfoStruct{
  String jointKey;
  int value;
  bool enable;
};

// 
class avatarObjectTremagiro{
  private:
    //サーバーのインスタンス
    WebServer server;
    WebSocketsServer webSocket;
    //アクセスポイント
    const IPAddress IP;
    const IPAddress SUBNET;
    const char *SSID = "Pico_W_SSID";
    const char *PASSWORD = "password";
    //設定用UIのグローバル変数など
    //フォルダ名
    const char *WEB_APPLICATION_FOLDER = "/web_application";
    //使用するファイル名(編集画面)
    const char *SETTING_HTML_NAME = "/setting.html";
    const char *SETTING_SCRIPT_NAME = "/setting_script.js";
    const char *SETTING_CSS_NAME = "/setting_style.css";
    const char *SETTING_IMG_NAME = "/robot.jpg";
    //表示するファイルの選択(初期値)
    sendServerFile htmlServer;
    sendServerFile cssServer;
    sendServerFile scriptServer;
    sendServerFile imgServer;
    // ロボットの現状ポジション値
    std::vector<avatarInfoStruct> tmpAvatarJointVal;
    // ロボットの更新ポジション値
    std::vector<avatarInfoStruct> goalAvatarJointVal;
    // ROOTポジション値
    std::vector<avatarInfoStruct> rootAvatarJointVal;
    // 稼働中のポーズ名
    String tmpPoseName;
    // JSON操作インスタンス
    avatarTranstexhterJsonCore jsonInfo = avatarTranstexhterJsonCore();
    //サーボモーター駆動のためのインスタンス
    PCA9685control avatarServo = PCA9685control();
    //外部コントローラー制御のためのインスタンス
    AvatarTranstexhter_wire_core myAvatar = AvatarTranstexhter_wire_core(&Wire, 115200);
  public:
    //プロトタイプ宣言
    avatarObjectTremagiro();
    void init();
    void readInfo();
    void avatarLoop();
    void setSettingBrowser(const char *setHtmlName, const char *setCssName, const char *setImgName, const char *setScriptName);
    void setBrowser();
    static void settingWebsocketEvent(uint8_t num, WStype_t type, uint8_t *payload, size_t length);
    void switchWebsocketInfoSetting(String id, long value, bool enable);
    void sendJson(String id, long value, bool enable);
    void sendJson(String id, String value);
    void updateFlagInit(JsonDocument* initJson);
    void sendMyAvatarInfoJsonMotionNames();
    void sendNowMyAvatarInfoJson();
    int selectMotionNum(String id);
    void batteryMonitor(void *param);
    void moving();

};