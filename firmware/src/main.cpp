#include <Arduino.h>
#include "config.h"
#include "lidar.h"
#include "motor.h"
#include "hall.h"

void setup() {
  Serial.begin(115200);
  startLidar();
  startMotor();
  startHall();
}

void loop() {
  checkHall();

  if(isStuck()){
    stopMotor();
    delay(1000);
    return;
  }

  int dist = readLidar();
  int angle = getAngle();

  if(dist != -1 && angle != -1)
  {
    Serial.print(angle);
    Serial.print(", ");
    Serial.println(dist);
  }
}
