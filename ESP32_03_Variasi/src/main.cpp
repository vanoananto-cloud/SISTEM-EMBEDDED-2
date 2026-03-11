/**
 * ============================================================
 *  ESP32 Flappy Bird Game
 * ============================================================
 *  Modul   : Game Flappy Bird dengan OLED SSD1306
 *  Board   : ESP32
 *  Framework: ESP-IDF
 *
 *  Deskripsi:
 *    Game Flappy Bird sederhana ditampilkan di OLED 1306.
 *    Pushbutton untuk melompat.
 *
 *  Koneksi Hardware:
 *    - GPIO4  -> Pushbutton (pull-up, active low)
 *    - GPIO21 -> OLED SDA
 *    - GPIO22 -> OLED SCL
 * ============================================================
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <stdlib.h>

#include "config.h"

static const char *TAG = "FLAPPY_BIRD";

// OLED display
Adafruit_SSD1306 display(128, 64, &Wire, -1);

// Game variables
static volatile float bird_y = 32.0;  // Bird position (center screen)
static volatile float bird_velocity = 0.0;
static volatile int pipe_x = 128;  // Pipe position
static volatile int pipe_gap_y = 32;  // Gap center
static volatile int score = 0;
static volatile bool game_over = false;
static volatile bool jump_pressed = false;

unsigned long last_update = 0;

/**
 * GPIO ISR for button press
 */
void IRAM_ATTR button_isr() {
    jump_pressed = true;
}

/**
 * Update game logic
 */
void update_game() {
    if (game_over) return;

    // Handle jump
    if (jump_pressed) {
        bird_velocity = BIRD_JUMP_FORCE;
        jump_pressed = false;
    }

    // Update bird physics
    bird_velocity += GRAVITY;
    bird_y += bird_velocity;

    // Update pipe
    pipe_x -= 2;
    if (pipe_x < -PIPE_WIDTH) {
        pipe_x = 128;
        pipe_gap_y = 16 + (rand() % 32);  // Random gap position
        score++;
    }

    // Check collision
    if (bird_y < 0 || bird_y > 64) {
        game_over = true;
    }
    if (pipe_x < 16 + BIRD_SIZE && pipe_x + PIPE_WIDTH > 16) {
        if (bird_y < pipe_gap_y - PIPE_GAP/2 || bird_y > pipe_gap_y + PIPE_GAP/2) {
            game_over = true;
        }
    }
}

/**
 * Draw game on OLED
 */
void draw_game() {
    display.clearDisplay();

    if (game_over) {
        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(20, 20);
        display.println("Game Over!");
        display.setCursor(20, 40);
        display.printf("Score: %d", score);
        display.setCursor(10, 60);
        display.println("Press button to restart");
    } else {
        // Draw bird
        display.drawCircle(16, (int)bird_y, BIRD_SIZE, SSD1306_WHITE);

        // Draw pipes
        display.fillRect(pipe_x, 0, PIPE_WIDTH, pipe_gap_y - PIPE_GAP/2, SSD1306_WHITE);
        display.fillRect(pipe_x, pipe_gap_y + PIPE_GAP/2, PIPE_WIDTH, 64 - (pipe_gap_y + PIPE_GAP/2), SSD1306_WHITE);

        // Draw score
        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(0, 10);
        display.printf("%d", score);
    }

    display.display();
}

/**
 * Reset game
 */
void reset_game() {
    bird_y = 32.0;
    bird_velocity = 0.0;
    pipe_x = 128;
    pipe_gap_y = 32;
    score = 0;
    game_over = false;
}

void setup() {
    Serial.begin(115200);
    Serial.println("Starting Flappy Bird Game");

    // Initialize OLED
    Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("SSD1306 allocation failed");
        for (;;);
    }
    display.clearDisplay();
    display.display();

    // Configure button
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), button_isr, FALLING);

    reset_game();
}

void loop() {
    unsigned long now = millis();
    if (now - last_update >= GAME_UPDATE_MS) {
        last_update = now;
        update_game();
    }

    draw_game();
    delay(50);  // Update display every 50ms

    if (game_over && jump_pressed) {
        reset_game();
        jump_pressed = false;
    }
}
