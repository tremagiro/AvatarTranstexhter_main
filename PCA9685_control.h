
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

//サーボモーターの設定値
struct ServoInfo{
  int maxValue;
  int miniValue;
};
//種類ごとの設定値
const ServoInfo MG996R = {102, 482};
const ServoInfo SPT4412V = {102, 482};
const ServoInfo MG92B = {102, 482};

class PCA9685control{
  private:
    const static int SERVO_NUM = 12;
    const static int FREQ = 50; //50Hz
    struct ServoInfoID{
      String id;
      int ch;
      ServoInfo servoInfo;
    };
    ServoInfoID info[SERVO_NUM]{
      {"right-shoulder-roll", 15, MG92B},
      {"right-sholder-pitch", 14, MG92B},
      {"right-elbow-pitch", 13,MG92B},
      {"right-foot-yaw", 12, SPT4412V},
      {"right-foot-roll", 5, MG996R},
      {"body-pitch", 4, SPT4412V},
      {"left-foot-roll", 9, MG996R},
      {"left-foot-yaw", 8, SPT4412V},
      {"backpack-pitch", 7, MG996R},
      {"left-elbow-pitch", 11, MG92B},
      {"left-sholder-pitch", 10, MG92B},
      {"left-sholder-roll", 3, MG92B}
    };
    Adafruit_PWMServoDriver servo = Adafruit_PWMServoDriver();
    bool getIndex(String id, int *ch, int *index);
  public:
    PCA9685control();
    void begin(int address = 0x40, TwoWire &i2c = Wire);
    void write(String id, int angle);
};