#include <Arduino.h>
#include "config.h"
#include "hall.h"
#include "motor.h"

int lastTime = 0;
int turnTime = 0;
int passes = 0;
int oldHall = HIGH;

void startHall(){
    pinMode(hall, INPUT);
    lastTime = millis();
}

void checkHall(){
    int hallD = digitalRead(hall);
    int gap = millis() - lastTime;

    if(hallD == LOW && oldHall == HIGH && gap > 200)
    {
        turnTime = gap;
        lastTime = millis();
        passes = passes + 1;

        if (passes >= 2){
            fixSpeed(turnTime);
        }
    }
    oldHall = hallD;
}

int getAngle(){
    if(passes < 2){
        return -1;
    }

    int gap = millis() - lastTime;
    int angle = 360 * gap / turnTime;

    if(angle > 359){
        angle = 359;
    }

    return angle;
}

bool isStuck(){
    int gap = millis() - lastTime;
    return gap > 2000;
}
