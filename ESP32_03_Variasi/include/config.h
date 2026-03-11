/**
 * ============================================================
 *  ESP32_FlappyBird - Konfigurasi
 * ============================================================
 *  Modul   : Game Flappy Bird
 *  Board   : ESP32
 *  Framework: ESP-IDF
 *
 *  Koneksi Hardware:
 *    - GPIO4  -> Pushbutton (pull-up, active low)
 *    - GPIO21 -> OLED SDA
 *    - GPIO22 -> OLED SCL
 * ============================================================
 */

#ifndef CONFIG_H
#define CONFIG_H

/* ---- Pin Assignment ---- */
#define BUTTON_PIN          4       // GPIO4 - Input, Pushbutton
#define OLED_SDA_PIN        21      // GPIO21 - I2C SDA
#define OLED_SCL_PIN        22      // GPIO22 - I2C SCL

/* ---- Game Settings ---- */
#define GAME_UPDATE_MS      50      // Game update interval (ms)
#define BIRD_JUMP_FORCE     -3      // Jump velocity
#define GRAVITY             0.5     // Gravity acceleration
#define PIPE_WIDTH          10      // Pipe width
#define PIPE_GAP            30      // Gap between pipes
#define BIRD_SIZE           4       // Bird size

#endif /* CONFIG_H */
