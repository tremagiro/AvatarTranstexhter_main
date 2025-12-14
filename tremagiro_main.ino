#include "configuration.h"

avatarObjectTremagiro avatar = avatarObjectTremagiro();

void setup(){
  //　シリアルコンソールの準備
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  // シリアルコンソール検出もしくはタイムアウトまで待機
  while(Serial.rts() == false && millis() < SERIAL_TIMEOUT){
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    delay(500);
  }
  digitalWrite(LED_BUILTIN, LOW);
  // 起動処理(安定稼働のため起動開始時から５秒ほど待機)
  int baseTime = millis();
  while (millis() < 5000){
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    delay(500);
  }
  digitalWrite(LED_BUILTIN, LOW);
  // // 初期化
  avatar.init();
  //アバタートランステクター情報読み込み
  // // EEPROMの内容を矯正初期化
  // EEPROM.begin(4096);
  // EEPROM.write(0, 0);
  // EEPROM.commit();
  // EEPROM.end();
  // Serial.println("Force init EEPROM");
  avatar.readInfo();
  //アクセスポイントの準備

}

void loop(){
  avatar.avatarLoop();
  avatar.switchWebsocketInfoSetting();
}