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

// Webアプリから受信時のJSONコマンド
struct webAppJsonStruct{
  String id;
  int value;
  bool enable;
  bool isUpdate;
};

// 動作モード
enum useMode{SETTING_MODE, BUTTON_CONTROL_MODE};

// 何も情報が保存されていない時に使用する初期値
static const avatarInfoStruct initJointValues[JOINT_TOTAL] {
  {"right-shoulder-roll", 90, true},
  {"right-shoulder-pitch", 90, true},
  {"right-elbow-pitch", 90, true},
  {"body-lift", 4000, true},
  {"right-foot-yaw", 90, true},
  {"right-foot-roll", 90, true},
  {"body-pitch", 90, true},
  {"left-foot-roll", 90, true},
  {"left-foot-yaw", 90, true},
  {"backpack-pitch", 90, true},
  {"left-elbow-pitch", 90, true},
  {"left-shoulder-pitch", 90, true},
  {"left-shoulder-roll", 90, true},
  {"right-motor-speed", 90, true},
  {"left-motor-speed", 90, true}
};

// サーボモーターで駆動する関節ID
const String servoId[14]{
  "right-shoulder-roll",
  "right-shoulder-pitch",
  "right-elbow-pitch",
  "right-foot-yaw",
  "right-foot-roll",
  "body-pitch",
  "left-foot-roll",
  "left-foot-yaw",
  "backpack-pitch",
  "left-elbow-pitch",
  "left-shoulder-pitch",
  "left-shoulder-roll",
  "right-motor-speed",
  "left-motor-speed"
};

// ステッピングモーターで駆動する関節ID
const String stepperId[1] = {
  "body-lift"
};

// アクチュエーターの分類
enum actuatorType{SERVO, STEPPER, ERROR};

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
    const char *SAVE_FOLDER = "/json";
    //使用するファイル名(モーション)
    const char *MOTION_FILE = "/motion.json";
    String MOTION_FILE_ADD = String(SAVE_FOLDER) + String(MOTION_FILE);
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
    // 動作モード
    useMode tmpUseMode = SETTING_MODE;
    // Webブラウザから受信したJSONコマンド
    static webAppJsonStruct tmpWebAppJson;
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
    void switchWebsocketInfoSetting();
    void moveBody(String jointKey);
    void sendJson(String id, long value, bool enable);
    void sendJson(String id, String value);
    void updateFlagInit(JsonDocument* initJson);
    void sendMyAvatarInfoJsonMotionNames();
    void sendNowMyAvatarInfoJson();
    int selectMotionNum(String id);
    void batteryMonitor(void *param);
    // void moving(String jointKey);
    bool saveRootPoseEEPROM(String poseKey);
    bool readRootPoseEEPROM(String rootPoseKey);
    void intWriteEEPROM(int startAddress, int value);
    int intReadEEPROM(int startAddress);
    String getRootPoseKey();
    bool setAvatarInfoStruct(std::vector<avatarInfoStruct> &infoStruct, String jointKey, int value, bool enable);
    int getAvatarInfoValue(std::vector<avatarInfoStruct> &infoStruct, String jointKey);
    bool getAvatarInfoEnable(std::vector<avatarInfoStruct> &infoStruct, String jointKey);
    actuatorType getActuatorType(String jointKey);
};