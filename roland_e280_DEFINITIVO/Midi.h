#ifndef MIDI_H
#define MIDI_H

#include <Arduino.h>

class Midi
{
public:

    void begin();

    void noteOn(byte nota, byte velocity);

    void noteOff(byte nota);

    byte calcVelocity(unsigned long deltaUs);
};

extern Midi midi;

#endif