#include <ArduinoJson.h>
#include "configuration.h" 

class motionDataJson{
  private:
    JsonDocument motionJsonFile;
    static const int actuatorNum = sizeof(actuators) / sizeof(actuators[0]);
    String actuatorsNames[actuatorNum];
    String jsonFileName;
    String jsonFilePath;
  public:
    motionDataJson(String fileName, String filePath);
    bool initFile();
    bool addMotion(actuatorsStruct *datas, String motionName, int index);
    bool setMotion(actuatorsStruct *datas, String motionName, int index);
    bool removeMotion(String motionName, int index = -1);
    void getMotions(String motionName, int index, actuatorsStruct *resultStruct);
    int getMotionNum(String motionName = "");
    void printMotion(String motionName = "", int index = -1);
    bool isMotion(String motionName, JsonArray *result, bool update = true);
    bool saveJsonFile();
    bool readJsonFile();
};