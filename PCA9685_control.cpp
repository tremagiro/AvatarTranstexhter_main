#include <sys/_intsup.h>
#include "PCA9685_control.h"

PCA9685control::PCA9685control(){
}

// void PCA9685control::begin(int address, TwoWire &i2c){
//   servo = Adafruit_PWMServoDriver(address, i2c);
//   servo.begin();
//   servo.setPWMFreq(50);
// }

// void PCA9685control::write(String id, int angle){
//   int ch, index;
//   if(getIndex(id, &ch, &index)){
//     int value = map(angle, 0, 180, info[index].servoInfo.miniValue, info[index].servoInfo.maxValue);
//     servo.setPWM(ch, 0, value);
//     Serial.printf("Servo move, id : %s, vla: %d\n", id.c_str(), angle);
//   }
// }

// bool PCA9685control::getIndex(String id, int *ch, int *index){
//   for(int i = 0;i < SERVO_NUM;i++){
//     if(info[i].id.equals(id)){
//       *ch = info[i].ch;
//       *index = i;
//       return true;
//     }
//   }
//   //該当するIDがなければfalseを返す
//   return false;
// }