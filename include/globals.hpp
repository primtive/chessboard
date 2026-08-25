#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <memory>
#include "config.h"

struct Account
{
  std::string name;
  std::string authToken;
  std::vector<std::string> friends;
};
struct WifiCredentials
{
  const char *ssid;
  const char *password;
};

const Account accounts[] = {
    {
        "user",
        "lip_some_text",
        std::vector<std::string>{"friend1", "friend2"},
    }
};
const WifiCredentials wifi_credentials[] = {
    {
        "test",
        "11111111",
    },
};

class Controller;
class Menu;
inline std::shared_ptr<Controller> controller_ptr;
inline std::shared_ptr<Menu> menu;

inline bool is_menu_closed = false;
inline bool is_game_active = false;
inline bool is_offline_bot = false;
inline uint8_t wifi_selection = 0;
inline uint8_t brightness = INIT_BRIGHTNESS;

inline uint16_t account_selection = 0;
inline uint16_t challenge_selection = 0;
inline uint16_t game_selection = 0;
inline uint16_t friend_selection = 0;

inline uint8_t bot_level = 1;

inline uint16_t accounts_get_cnt(void *data)
{
  return 2;
}
inline const char *accounts_get_str(void *data, uint16_t index)
{
  return accounts[index].name.c_str();
}
