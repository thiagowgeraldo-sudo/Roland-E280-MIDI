#include "Calibration.h"

Calibration calibration;

Calibration::Calibration()
{
    for(byte i=0;i<61;i++)
    {
        minDelta[i]=3000;
        maxDelta[i]=22000;
    }
}

byte Calibration::velocity(byte key,unsigned long delta)
{
    if(delta<minDelta[key]) delta=minDelta[key];
    if(delta>maxDelta[key]) delta=maxDelta[key];

    long vel=map(delta,
                 minDelta[key],
                 maxDelta[key],
                 127,
                 1);

    if(vel<1) vel=1;
    if(vel>127) vel=127;

    return (byte)vel;
}