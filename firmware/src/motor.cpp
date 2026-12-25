#include <Arduino.h>
#include "config.h"
#include "motor.h"

int motorPower = 128;
bool stopped = false;

void startMotor()
{
    pinMode(motor2, OUTPUT);
    digitalWrite(motor2, LOW);

    ledcAttach(motor1, 20000, 8);

    setMotor(255);
    delay(200);
    setMotor(motorPower);

}

void setMotor(int power)
{
    ledcWrite(motor1, power);
}

void stopMotor()
{
    stopped = true;
    setMotor(0);
}

void fixSpeed(int turnTime){
    if(stopped){
        return;
    }

    if(turnTime > 1050){
        motorPower = motorPower + 3;
    }

    if(turnTime < 950){
        motorPower = motorPower - 3;
    }

    if (motorPower > 255){
        motorPower = 255;
    }
    if(motorPower < 60){
        motorPower = 60;
    }

    setMotor(motorPower);
}
