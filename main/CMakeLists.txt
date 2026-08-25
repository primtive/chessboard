
file(GLOB SRCS_LIST "*.cpp" "*.c")
idf_component_register(SRCS ${SRCS_LIST}
                       INCLUDE_DIRS "." "../include"
                       REQUIRES
                       arduino
                       u8g2
                       nlohmann-json
                       driver
                       freertos
                       FastLED
                       esp_wifi
                       boardgames
                       nvs_flash
                       )
