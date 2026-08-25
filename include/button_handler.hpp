#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"

enum ButtonEvent {
    BTN_UP,
    BTN_SELECT,
    BTN_DOWN
};

struct BtnData {
    gpio_num_t pin;
    ButtonEvent event;
    uint32_t lastPressTick;
};

// ===== Глобальные переменные (в RAM) =====
static BtnData buttons[3];
static QueueHandle_t buttonQueue = nullptr;
static constexpr uint32_t debounceTicks = DEBOUNCE / portTICK_PERIOD_MS;

// ===== Чистая C ISR =====
extern "C" void IRAM_ATTR button_isr_handler(void* arg) {
    int index = (int)(intptr_t)arg;
    uint32_t now = xTaskGetTickCountFromISR();
    BtnData& btn = buttons[index];
    if (now - btn.lastPressTick > debounceTicks) {
        btn.lastPressTick = now;
        ButtonEvent evt = btn.event;
        xQueueSendFromISR(buttonQueue, &evt, nullptr);
    }
}

// ===== Класс-обёртка =====
class ButtonHandler {
public:
    ButtonHandler(const BtnData* defs, int count) {
        buttonQueue = xQueueCreate(10, sizeof(ButtonEvent));

        gpio_install_isr_service(0);

        for (int i = 0; i < count; i++) {
            buttons[i] = defs[i];
            buttons[i].lastPressTick = 0;

            gpio_config_t io_conf = {};
            io_conf.pin_bit_mask = (1ULL << buttons[i].pin);
            io_conf.mode = GPIO_MODE_INPUT;
            io_conf.pull_up_en = GPIO_PULLUP_ENABLE;
            io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
            io_conf.intr_type = GPIO_INTR_NEGEDGE;
            gpio_config(&io_conf);

            gpio_isr_handler_add(buttons[i].pin, button_isr_handler, (void*)(intptr_t)i);
        }
    }

    bool waitEvent(ButtonEvent& evt, TickType_t ticksToWait = portMAX_DELAY) {
        return xQueueReceive(buttonQueue, &evt, ticksToWait) == pdTRUE;
    }
};