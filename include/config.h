#include "U8g2lib.h"
#include "driver/gpio.h"

// Начальная яркотсть (1-10)
#define INIT_BRIGHTNESS 1

// Все кнопки должны быть подтянуты к земле !!!
#define GPIO_BTN_UP GPIO_NUM_25
#define GPIO_BTN_SELECT GPIO_NUM_33
#define GPIO_BTN_DOWN GPIO_NUM_32
#define DEBOUNCE 500 // мс  большая для отладки

// Дисплей
#define DISPLAY_ROTATE U8G2_R0 // Повот дисплея
#define GPIO_CS 5              // Chip Select (CS)
#define GPIO_RSE 21            // Reset (RSE)
#define GPIO_RS 19             // Register Select (RS / DC)
#define GPIO_SCL 18            // Serial Clock (SCL / CLK)
#define GPIO_SI 23             // Serial Input (SI / MOSI)

/*
 * Для отладки через монитор
 */
#define SERIAL_DEBUG