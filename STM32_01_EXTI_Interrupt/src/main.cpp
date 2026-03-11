#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define LED_PIN PC13
#define BUTTON_PIN PA0

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

#define ACTIVE_TIME 10000
#define IDLE_TIME 20000

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

volatile bool ledState = false;
volatile bool buttonPressed = false;

unsigned long previousMillis = 0;

enum Mode {
  ACTIVE,
  IDLE
};

typedef enum Mode Mode;

Mode currentMode = ACTIVE;

void buttonInterrupt()
{
  if(currentMode == ACTIVE)
  {
    buttonPressed = true;
  }
}

void showMode(const char* mode)
{
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(10,20);
  display.print(mode);
  display.display();
}

void setup()
{
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonInterrupt, FALLING);

  Wire.begin();

  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  display.clearDisplay();
  display.display();

  showMode("ACTIVE");

  previousMillis = millis();
}

void loop()
{
  unsigned long currentMillis = millis();

  if(currentMode == ACTIVE)
  {
    if(buttonPressed)
    {
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
      buttonPressed = false;
    }

    if(currentMillis - previousMillis >= ACTIVE_TIME)
    {
      currentMode = IDLE;
      previousMillis = currentMillis;

      digitalWrite(LED_PIN, HIGH);
      showMode("IDLE");
    }
  }

  else if(currentMode == IDLE)
  {
    digitalWrite(LED_PIN, HIGH);

    if(currentMillis - previousMillis >= IDLE_TIME)
    {
      currentMode = ACTIVE;
      previousMillis = currentMillis;

      showMode("ACTIVE");
    }
  }
}