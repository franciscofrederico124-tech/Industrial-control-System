#pragma once
#include <Arduino.h>
#include <TCS3200.h>

#define PIN_S0 23
#define PIN_S1 17
#define PIN_S2 19
#define PIN_S3 18
#define PIN_OUT 5

TCS3200 colorSensor(PIN_S0, PIN_S1, PIN_S2, PIN_S3, PIN_OUT);

String read_color()
{
    static bool inicializado = false;
    if (!inicializado) {
        colorSensor.begin();
        inicializado = true;
    }

    long sum_r = 0, sum_g = 0, sum_b = 0;
    int amostras = 5;

    for (int i = 0; i < amostras; i++) {
        sum_r += colorSensor.read_red();
        delay(5);
        sum_g += colorSensor.read_green();
        delay(5);
        sum_b += colorSensor.read_blue();
        delay(5);
    }

    int r = sum_r / amostras;
    int g = sum_g / amostras;
    int b = sum_b / amostras;

    Serial.printf("Valores -> R: %d | G: %d | B: %d\n", r, g, b);

    if (r < g && r < b)
    {
        return "RED";
    }
    else if (g < r && g < b)
    {
        return "GREEN";
    }
    else if (b < r && b < g)
    {
        return "BLUE";
    }
    
    return "UNKNOWN";
}
