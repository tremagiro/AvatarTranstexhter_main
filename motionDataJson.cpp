#include "motionDataJson.h"

motionDataJson::motionDataJson(String fileName, String filePath){
  // Save tremagiro's actuator name
  for(int i = 0;i< actuatorNum; i++){
    actuatorsNames[i] = actuators[i];
  }
  // Read Raspberry Pi Pico to Json File 
  while (!readJsonFile());
  // Setting save file information
  jsonFileName = fileName;
  jsonFilePath = filePath;
}

bool motionDataJson::initFile(){
  return true;
}

bool motionDataJson::addMotion(actuatorsStruct *datas, String motionName, int index){
  return true;
}

bool motionDataJson::setMotion(actuatorsStruct *datas, String motionName, int index){
  return true;
}

bool motionDataJson::removeMotion(String motionName, int index){
  return true;
}

void motionDataJson::getMotions(String motionName, int index, actuatorsStruct *resultStruct){

}

int motionDataJson::getMotionNum(String motionName){
  return 0;
}

void motionDataJson::printMotion(String motionName, int index){
  
}

bool motionDataJson::isMotion(String motionName, JsonArray *result, bool update){
  return true;
}

bool motionDataJson::saveJsonFile(){
  return true;
}

bool motionDataJson::readJsonFile(){
  return true;
}