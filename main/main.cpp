#include <Arduino.h>
#include "esp_log.h"
#include "esp_netif.h"
#include "nvs_flash.h"
#include "driver/gpio.h"
#include "menu.hpp"
#include "controller.hpp"
#include "button_handler.hpp"
#include "network.hpp"

static const char *TAG = "main";

// ====== Serial Task ======
void serial_task(void *pvParameters)
{
    static std::string input;
    while (true)
    {
        while (Serial.available() > 0)
        {
            char c = Serial.read();
            ESP_LOGI(TAG, "char: %c", c);
            if (c == 'q')
            { // Команда завершена

                ESP_LOGI(TAG, "cmd: %s", input.c_str());
                // process
                while (!input.empty() && (input.back() == '\n' || input.back() == '\r' || input.back() == ' '))
                {
                    input.pop_back();
                }

                if (input.rfind("S ", 0) == 0)
                { // Команда начинается с "S "
                    size_t space1 = input.find(' ', 2);
                    if (space1 != std::string::npos)
                    {
                        int x = std::stoi(input.substr(2, space1 - 2));
                        int y = std::stoi(input.substr(space1 + 1));
                        ESP_LOGI(TAG, "activate xy: %d, %d", x, y);
                        controller_ptr->sensors.triggerSensor(x, y, !controller_ptr->sensors.state[y][x]);
                    }
                }
                else if (input == "A")
                    menu->prev();
                else if (input == "B")
                    menu->select();
                else if (input == "C")
                    menu->next();
                else
                    Serial.println("Unknown command");

                input.clear();
                // process
            }
            else
            {
                input.push_back(c);
            }
        }
    }
}

// ====== Button Task ======
void button_task(void *pvParameters)
{
    ESP_LOGI("BUTTON", "initializing buttons...");

    BtnData defs[] = {
        {GPIO_BTN_UP, BTN_UP, 0},
        {GPIO_BTN_SELECT, BTN_SELECT, 0},
        {GPIO_BTN_DOWN, BTN_DOWN, 0}};

    ButtonHandler buttons(defs, 3);
    ButtonEvent evt;

    while (true)
    {
        if (buttons.waitEvent(evt))
        {
            switch (evt)
            {
            case BTN_UP:
                menu->prev();
                break;
            case BTN_SELECT:
                menu->select();
                break;
            case BTN_DOWN:
                menu->next();
                break;
            }
        }
        vTaskDelay(10 / portTICK_PERIOD_MS); // на всякий случай
    }
}

extern "C" void app_main()
{
    initArduino();

    // Инициализируем NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ESP_ERROR_CHECK(nvs_flash_init());
    }

#ifdef SERIAL_DEBUG
    Serial.begin(115200);
#endif

    wifi_connect_create_task();

    controller_ptr = std::make_shared<Controller>();
    menu = std::make_shared<Menu>();
    controller_ptr->init();

    xTaskCreate(serial_task, "Serial Task", 4096, NULL, 1, NULL);
#ifdef SERIAL_DEBUG
    xTaskCreate(button_task, "Button Task", 4096, NULL, 1, NULL);
#endif
}
