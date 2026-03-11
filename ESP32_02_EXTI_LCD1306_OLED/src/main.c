#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define LED_PIN 2
#define BUTTON_PIN 4

#define ACTIVE_TIME 10000
#define IDLE_TIME   20000

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

unsigned long previousMillis = 0;

int activeMode = 1;
int ledState = LOW;
int lastButtonState = HIGH;

void showActive()
{
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(10,20);
    display.print("ACTIVE");
    display.display();
}

void showIdle()
{
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(20,20);
    display.print("IDLE");
    display.display();
}

void setup()
{
    pinMode(LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Serial.begin(115200);

    if(!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR))
    {
        Serial.println("OLED gagal");
        while(1);
    }

    display.clearDisplay();
    display.display();

    showActive();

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

            showIdle();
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

            showActive();
            Serial.println("MODE ACTIVE");
        }
    }
}