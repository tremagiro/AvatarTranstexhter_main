// Tremagiro's actuators
const String actuators[] = {
  "right-shoulder-roll",
  "right-sholder-pitch",
  "right-elbow-pitch",
  "body-lift",
  "right-foot-yaw",
  "right-foot-roll",
  "body-pitch",
  "left-foot-roll",
  "left-foot-yaw",
  "backpack-pitch",
  "left-elbow-pitch",
  "left-sholder-pitch",
  "left-sholder-roll"
};

// Stores Tremagiro's actuator values
struct actuatorsStruct{
  String actuator;
  int value;
};