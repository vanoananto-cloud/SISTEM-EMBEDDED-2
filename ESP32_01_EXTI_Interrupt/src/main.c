#include <Arduino.h>

#define LED_PIN 2
#define BUTTON_PIN 4

#define ACTIVE_TIME 10000
#define IDLE_TIME   20000

unsigned long previousMillis = 0;

int activeMode = 1;
int ledState = LOW;
int lastButtonState = HIGH;

void setup()
{
    pinMode(LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Serial.begin(115200);

    previousMillis = millis();
}

void loop()
{
    unsigned long currentMillis = millis();

    if(activeMode == 1)
    {
        if(currentMillis - previousMillis >= ACTIVE_TIME)
        {
            activeMode = 0;
            previousMillis = currentMillis;
            Serial.println("MODE IDLE");
        }

        int buttonState = digitalRead(BUTTON_PIN);

        if(buttonState == LOW && lastButtonState == HIGH)
        {
            ledState = !ledState;
            digitalWrite(LED_PIN, ledState);
            delay(50);
        }

        lastButtonState = buttonState;
    }
    else
    {
        digitalWrite(LED_PIN, HIGH);

        if(currentMillis - previousMillis >= IDLE_TIME)
        {
            activeMode = 1;
            previousMillis = currentMillis;
            Serial.println("MODE ACTIVE");
        }
    }
}