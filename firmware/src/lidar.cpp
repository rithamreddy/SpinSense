#include <Arduino.h>
#include "config.h"
#include "lidar.h"

void startLidar()
{
    Serial1.begin(115200, SERIAL_8N1, lidarRx, lidarTx);
}

int readLidar()
{
    if (Serial1.available() < 9) {
        return -1;
    }
    
    if (Serial.read1() != 0x59) {
        return -1;
    }
    if (Serial.read1() != 0x59) {
        return -1;
    }

    uint8_t data[7];
    Serial1.readBytes(data, 7);

    int sum = 0x59 + 0x59;

    for (int i = 0; i<6; i++) 
    {
        sum = sum + data[i];
    }
    if ((sum & 0xFF) != data[6]){
        return -1;
    }
    
    int dist = data[0] + data[1] * 256;
    int str = data[2] + data[3] * 256;

    if (str < 100 || str == 65535) {
        return -1;
    }

    return dist;

}



