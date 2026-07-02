#pragma once
#include <Arduino.h>
#include <math.h>

class Sensor
{
public:
    int pin;
    int value;

    void begin(int pin_el)
    {
        pin = pin_el;
        pinMode(pin, INPUT);
    }

    int analog()
    {
        value = (int)(round(analogRead(pin)));
        return value;
    }

    int digital()
    {
        value = digitalRead(pin);
        return value;
    }

    void debug(String message)
    {
        printf("\n| > %s: %i\n", message.c_str(), value);
    }
};