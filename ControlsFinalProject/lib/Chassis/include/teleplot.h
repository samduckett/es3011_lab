#pragma once
#include <Arduino.h>
#include <avr/pgmspace.h>

namespace tp
{
    inline void plot(const __FlashStringHelper *name, float value, uint8_t digits = 2)
    {
        Serial.print('>');
        Serial.print(name);
        Serial.print(':');
        Serial.println(value, digits);
    }

    inline void logChar(char c) { Serial.print(c == ':' || c == '|' ? '-' : c); }

    inline void log(const char *msg)
    {
        Serial.print(F(">log:"));
        for (; *msg; msg++)
            logChar(*msg);
        Serial.println(F("|log"));
    }

    inline void logBody(const __FlashStringHelper *msg)
    {
        const char *p = reinterpret_cast<const char *>(msg);
        for (char c; (c = pgm_read_byte(p)); p++)
            logChar(c);
    }

    inline void log(const __FlashStringHelper *msg)
    {
        Serial.print(F(">log:"));
        logBody(msg);
        Serial.println(F("|log"));
    }

    inline void log(const __FlashStringHelper *msg, float value)
    {
        Serial.print(F(">log:"));
        logBody(msg);
        Serial.print(' ');
        Serial.print(value);
        Serial.println(F("|log"));
    }
}
