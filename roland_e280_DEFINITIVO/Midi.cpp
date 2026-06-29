#include "Midi.h"
#include <math.h>

#define MIDI_CHANNEL 0

Midi midi;

void Midi::begin()
{
    Serial.begin(115200);
}

void Midi::noteOn(byte nota, byte velocity)
{
    Serial.write(0x90 | MIDI_CHANNEL);
    Serial.write(nota & 0x7F);
    Serial.write(velocity & 0x7F);
}

void Midi::noteOff(byte nota)
{
    Serial.write(0x80 | MIDI_CHANNEL);
    Serial.write(nota & 0x7F);
    Serial.write((byte)0);
}

byte Midi::calcVelocity(unsigned long deltaUs)
{
    if(deltaUs < 2000)
        return 127;

    if(deltaUs >= 50000)
        return 1;

    float ratio = (float)(deltaUs - 2000) / 48000.0;

    int v = (int)(127.0 * (1.0 - sqrt(ratio)));

    if(v < 1) v = 1;
    if(v > 127) v = 127;

    return (byte)v;
}