#include "network.hpp"
#include "esp_log.h"
#include "WiFi.h"
#include "globals.hpp"
#include "menu.hpp"

static const char *HOST = "https://lichess.org";
static const char *TAG = "network";

std::string getAuthStr()
{
    return "Bearer " + accounts[account_selection].authToken;
}

static void wifi_event_handler(void *arg, esp_event_base_t event_base,
                               int32_t event_id, void *event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED)
    {
        ESP_LOGW(TAG, "WiFi disconnected!");
        menu->draw();
        wifi_connect_create_task();
    }
}

bool is_wifi_handler_registered = false;
void wifi_connect(void *)
{
    WiFi.disconnect();
    WifiCredentials wifi = wifi_credentials[wifi_selection];
    WiFi.begin(wifi.ssid, wifi.password);
    ESP_LOGI(TAG, "Connecting to WiFi...");
    ESP_LOGI(TAG, "SSID: %s", wifi.ssid);
    ESP_LOGI(TAG, "Password: %s", wifi.password);
    while (WiFi.status() != WL_CONNECTED)
    {
        vTaskDelay(500 / portTICK_PERIOD_MS);
        ESP_LOGI(TAG, "Connecting...");
    }

    if (!is_wifi_handler_registered)
    {
        is_wifi_handler_registered = true;
    // Регистрируем обработчик отключения
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT,
                                               WIFI_EVENT_STA_DISCONNECTED,
                                               &wifi_event_handler,
                                               NULL));
    }

    menu->draw();
    ESP_LOGI(TAG, "WiFi connected!, %s", WiFi.localIP().toString().c_str());
    vTaskDelete(NULL);
}

bool get_wifi_enabled()
{
    return WiFi.status() == WL_CONNECTED;
}

void wifi_connect_create_task()
{
    xTaskCreatePinnedToCore(
        wifi_connect,
        "wifi_connect",
        4096, // больше стека, т.к. WiFi кушает много
        NULL,
        1,
        NULL,
        1 // запустить на Core 1, чтобы не мешать WiFi-стеку на Core 0
    );
}

WiFiClient client;

std::string processResponse()
{
    String response;
    while (client.connected() || client.available())
    {
        if (client.available())
        {
            response += client.readStringUntil('\n');
        }
    }
    ESP_LOGI(TAG, "%s", response);
    client.stop();
    return response.c_str();
}

// ===== GET =====
std::string httpGET(const char *path, int port)
{
    if (!client.connect(HOST, port))
    {
        return "Connection failed";
    }

    client.print(String("GET ") + path + " HTTP/1.1\r\n" +
                 "Host: " + HOST + "\r\n" +
                 "Connection: close\r\n\r\n");

    return processResponse();
}

// ===== POST =====
std::string httpPOST(const char *path, const String &body, int port)
{
    if (!client.connect(HOST, port))
    {
        return "Connection failed";
    }

    client.print(String("POST ") + path + " HTTP/1.1\r\n" +
                 "Host: " + HOST + "\r\n" +
                 "Content-Type: application/x-www-form-urlencoded\r\n" +
                 "Content-Length: " + body.length() + "\r\n" +
                 "Connection: close\r\n\r\n" +
                 body);

    return processResponse();
}