#ifndef CALIBRATION_H
#define CALIBRATION_H

#include <Arduino.h>

class Calibration
{
public:

    Calibration();

    byte velocity(byte key, unsigned long delta);

private:

    unsigned long minDelta[61];
    unsigned long maxDelta[61];
};

extern Calibration calibration;

#endif