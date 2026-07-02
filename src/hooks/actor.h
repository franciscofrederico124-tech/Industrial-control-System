#pragma once
#include <Arduino.h>
#include <math.h>

class Actor
{
public:
    int pin;
    int value;

    void begin(int pin_el)
    {
        pin = pin_el;
        pinMode(pin, OUTPUT);
    }

    void high()
    {
        digitalWrite(pin, HIGH);
    }

    void low()
    {
        digitalWrite(pin, LOW);
    }

    void write(int val)
    {
        value = val;
        digitalWrite(pin, value);
    }
};