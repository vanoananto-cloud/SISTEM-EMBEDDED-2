#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

#define BUTTON_PIN PA0

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// posisi burung
int birdX = 20;
int birdY = 30;
int velocity = 0;

// pipa
int pipeX = 120;
int gapY = 25;
int gapSize = 25;

bool jump = false;
bool gameOver = false;

void buttonISR()
{
  jump = true;
}

void setup()
{
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);

  Wire.begin();

  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  display.clearDisplay();
}

void drawBird()
{
  display.fillCircle(birdX, birdY, 3, WHITE);
}

void drawPipe()
{
  display.fillRect(pipeX, 0, 10, gapY, WHITE);
  display.fillRect(pipeX, gapY + gapSize, 10, 64, WHITE);
}

void checkCollision()
{
  if(birdY <= 0 || birdY >= 64)
  gameOver = true;

  if(birdX + 3 > pipeX && birdX - 3 < pipeX + 10)
  {
    if(birdY < gapY || birdY > gapY + gapSize)
    gameOver = true;
  }
}

void loop()
{
  if(gameOver)
  {
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(15,25);
    display.print("GAME OVER");
    display.display();
    return;
  }

  if(jump)
  {
    velocity = -5;
    jump = false;
  }

  velocity += 1;
  birdY += velocity;

  pipeX -= 2;

  if(pipeX < 0)
  {
    pipeX = 128;
    gapY = random(10,40);
  }

  checkCollision();

  display.clearDisplay();
  drawBird();
  drawPipe();
  display.display();

  delay(40);
}