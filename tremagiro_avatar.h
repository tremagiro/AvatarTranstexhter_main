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

// I2C
#define SDA 16
#define SCL 17

#define DELAY_WEBSOCKET 1

// Webアプリから受信時のJSONコマンド
struct webAppJsonStruct{
  String id;
  int value;
  String valStr;
  bool enable;
  bool isUpdate;
};

// 動作モード
enum useMode{SETTING_MODE, BUTTON_CONTROL_MODE};

// アクチュエーターの分類
enum actuatorType{SERVO, STEPPER, ERROR};

// １アクチュエーターで必要な情報
struct avatarInfoStruct{
  String jointKey;
  int value;
  bool enable;
  actuatorType actuator;
};

// 何も情報が保存されていない時に使用する初期値
static const avatarInfoStruct initJointValues[JOINT_TOTAL] {
  {"right-shoulder-roll", 90, true, SERVO},
  {"right-shoulder-pitch", 90, true, SERVO},
  {"right-elbow-pitch", 90, true, SERVO},
  {"body-lift", 4000, true, STEPPER},
  {"right-foot-yaw", 90, true, SERVO},
  {"right-foot-roll", 90, true, SERVO},
  {"body-pitch", 90, true, SERVO},
  {"left-foot-roll", 90, true, SERVO},
  {"left-foot-yaw", 90, true, SERVO},
  {"backpack-pitch", 90, true, SERVO},
  {"left-elbow-pitch", 90, true, SERVO},
  {"left-shoulder-pitch", 90, true, SERVO},
  {"left-shoulder-roll", 90, true, SERVO},
  {"right-motor-speed", 90, true, SERVO},
  {"left-motor-speed", 90, true, SERVO}
};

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
    sendServerFile serverFiles;
    // sendServerFile cssServer;
    // sendServerFile scriptServer;
    // sendServerFile imgServer;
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
    // Webブラウザから受信したJSON
    static JsonDocument tmpJson;
    // JSON操作インスタンス
    avatarTranstexhterJsonCore jsonInfo = avatarTranstexhterJsonCore();
    //サーボモーター駆動のためのインスタンス
    PCA9685control avatarServo = PCA9685control();
    //外部コントローラー制御のためのインスタンス
    AvatarTranstexhter_wire_core myAvatar = AvatarTranstexhter_wire_core(&Wire, 115200);
    // 動作させるか
    bool moveEnable = false;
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
    void updateJoint(String jointKey);
    void updatePose(String poseKey);
    void sendJson(String id);
    void sendJson(String id, JsonObject value);
    void sendJointJson(String poseKey, String jointKey);
    void sendPoseName(String poseKey);
    void sendPoseType(poseType type);
    void sendMotionName(String motionKey);
    void updateFlagInit(JsonDocument* initJson);
    void sendMyAvatarInfoJsonPoseNames();
    void sendMyAvatarInfoJsonMotionNames();
    void sendNowMyAvatarInfoJson(bool sendList = true);
    int selectMotionNum(String id);
    void batteryMonitor(void *param);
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