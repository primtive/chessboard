#include "fonts.h"
#include "lichess.hpp"
#include "network.hpp"
#include "globals.hpp"
#include <algorithm>
#include "controller.hpp"
#include "config.h"

#include "menu.hpp"

#include <U8g2lib.h>
#include <MUIU8g2.h>
#include <WiFi.h>

static const char *TAG = "menu";

enum class Action : uint8_t
{
  Challenges = 0,
  Games = 1,
  ChessOffline = 2,
  Highlight = 3,
  StartGame = 4,
  Friends = 5,
  BotGame = 6,
  QuitGame = 7,
  Checkers = 8,
  Reconnect = 9,
  Chess960 = 10
};
enum class ActionButton : char
{
  Challenges = 'c',
  Games = 'g',
  Friends = 'f'
};

uint8_t mui_wifi_info(mui_t *ui, uint8_t msg)
{
  if (msg == MUIF_MSG_DRAW)
  {
    static const uint8_t font_size = 7;
    u8g2_DrawStr(mui_get_U8g2(ui), mui_get_x(ui), mui_get_y(ui),
                 (std::string("SSID: ") + WiFi.SSID().c_str()).c_str());

    u8g2_DrawStr(mui_get_U8g2(ui), mui_get_x(ui), mui_get_y(ui) + font_size,
                 (std::string("IP: ") + WiFi.localIP().toString().c_str()).c_str());

    u8g2_DrawStr(mui_get_U8g2(ui), mui_get_x(ui), mui_get_y(ui) + font_size * 2,
                 (std::string("MAC: ") + WiFi.macAddress().c_str()).c_str());

    u8g2_DrawStr(mui_get_U8g2(ui), mui_get_x(ui), mui_get_y(ui) + font_size * 3,
                 (std::string("Gateway: ") + WiFi.gatewayIP().toString().c_str()).c_str());

    u8g2_DrawStr(mui_get_U8g2(ui), mui_get_x(ui), mui_get_y(ui) + font_size * 4,
                 (std::string("DNS: ") + WiFi.dnsIP().toString().c_str()).c_str());

    u8g2_DrawStr(mui_get_U8g2(ui), mui_get_x(ui), mui_get_y(ui) + font_size * 5,
                 (std::string("RSSI: ") + std::to_string(WiFi.RSSI())).c_str());
  }
  return 0;
}
uint8_t mui_u8g2_btn_goto_wm_pf(mui_t *ui, uint8_t msg)
{
  switch (msg)
  {
  case MUIF_MSG_DRAW:
    mui_u8g2_draw_button_utf(ui, U8G2_BTN_HCENTER | mui_u8g2_get_pf_flags(ui), 0, 1, 1, ui->text);
    break;
  case MUIF_MSG_FORM_START:
    break;
  case MUIF_MSG_FORM_END:
    break;
  case MUIF_MSG_CURSOR_ENTER:
    break;
  case MUIF_MSG_CURSOR_SELECT:
  case MUIF_MSG_VALUE_INCREMENT:
  case MUIF_MSG_VALUE_DECREMENT:
    // return mui_GotoForm(ui, ui->arg, 0);
    mui_SaveForm(ui);
    return mui_GotoFormAutoCursorPosition(ui, ui->arg);
  case MUIF_MSG_CURSOR_LEAVE:
    break;
  case MUIF_MSG_TOUCH_DOWN:
    break;
  case MUIF_MSG_TOUCH_UP:
    break;
  }
  return 0;
}
uint8_t mui_draw_status_bar(mui_t *ui, uint8_t msg)
{
  if (msg == MUIF_MSG_DRAW)
  {
    char a = get_wifi_enabled() ? 81 : 74;
    char str[2] = {a, '\0'};
    u8g2_DrawUTF8(mui_get_U8g2(ui), mui_get_x(ui), mui_get_y(ui), str);
  }
  return 0;
}
uint8_t mui_brightness(mui_t *ui, uint8_t msg)
{
  uint8_t val = mui_u8g2_u8_bar_wm_mud_pi(ui, msg);
  if (val)
  {
    controller_ptr->matrix.setBrightness(brightness);
  }
  return val;
}
uint8_t mui_action_button(mui_t *ui, uint8_t msg)
{
  switch (msg)
  {
  case MUIF_MSG_DRAW:
    mui_u8g2_draw_button_pi(ui, 128 - mui_get_x(ui) * 2, mui_get_x(ui), ui->text);
    // mui_u8g2_draw_button_utf(ui, U8G2_BTN_HCENTER | mui_u8g2_get_fi_flags(ui), 0, 1, 1, ui->text);
    break;
  case MUIF_MSG_FORM_START:
    break;
  case MUIF_MSG_FORM_END:
    break;
  case MUIF_MSG_CURSOR_ENTER:
    break;
  case MUIF_MSG_CURSOR_SELECT:
  case MUIF_MSG_VALUE_INCREMENT:
  case MUIF_MSG_VALUE_DECREMENT:
    switch (static_cast<Action>(ui->arg))
    {
    case Action::Challenges:
      // lichess::fetch_challenges();
      return mui_GotoForm(ui, 28, 0);
      break;
    case Action::Games:
      // lichess::fetch_games();
      return mui_GotoForm(ui, 29, 0);
      break;
    case Action::Friends:
      return mui_GotoForm(ui, 30, 0);
    case Action::ChessOffline:
      controller_ptr->initChess();
      if (!(controller_ptr->game->getGameStarted()))
      {
        return mui_GotoForm(ui, 40, 0);
      }
      is_game_active = true;
      return mui_GotoForm(ui, 50, 0);
    case Action::Checkers:
      controller_ptr->initCheckers();
      if (!(controller_ptr->game->getGameStarted()))
      {
        return mui_GotoForm(ui, 40, 0);
      }
      is_game_active = true;
      return mui_GotoForm(ui, 50, 0);
    case Action::Chess960:
      controller_ptr->initChess960();
      return mui_GotoForm(ui, 40, 0);
    case Action::Highlight:
      controller_ptr->game->highlightPieces();
      break;
    case Action::StartGame:
      if (controller_ptr->game->checkPosition())
      {
        controller_ptr->startGame();
        is_game_active = true;
        return mui_GotoForm(ui, 50, 0);
      }
      break;
    case Action::QuitGame:
      controller_ptr->resetGame();
      return mui_GotoForm(ui, 1, 0);
    case Action::Reconnect:
      wifi_connect_create_task();
      break;
    case Action::BotGame:
      if (is_offline_bot)
      {
        controller_ptr->initOfflineBot();
      }
      else
      {
        // json game = apiPost("challenge/ai", cpr::Payload{{"level", std::to_string(bot_level)}});
        // controller_ptr->initLichess(Game{
        //     game["id"],
        //     "Stockfish",
        //     game["fen"],
        //     game["player"].get<std::string>() != "white"});
      }

      if (!(controller_ptr->game->getGameStarted()))
      {
        return mui_GotoForm(ui, 40, 0);
      }
      is_game_active = true;
      return mui_GotoForm(ui, 50, 0);
    }
  case MUIF_MSG_CURSOR_LEAVE:
    break;
  case MUIF_MSG_TOUCH_DOWN:
    break;
  case MUIF_MSG_TOUCH_UP:
    break;
  }
  return 0;
}
uint8_t mui_action_list_button(mui_t *ui, uint8_t msg)
{
  mui_u8g2_list_t *list = (mui_u8g2_list_t *)muif_get_data(ui->uif);
  uint16_t *selection = mui_u8g2_list_get_selection_ptr(list);
  void *data = mui_u8g2_list_get_data_ptr(list);
  mui_u8g2_get_list_element_cb element_cb = mui_u8g2_list_get_element_cb(list);

  uint16_t pos = ui->arg; // remember the arg value, because it might be overwritten
  pos += ui->form_scroll_top;
  auto target = element_cb(data, pos);
  switch (msg)
  {
  case MUIF_MSG_DRAW:
    mui_u8g2_draw_button_pi(ui, 128 - mui_get_x(ui) * 2, mui_get_x(ui), target);
    break;
  case MUIF_MSG_FORM_START:
    break;
  case MUIF_MSG_FORM_END:
    break;
  case MUIF_MSG_CURSOR_ENTER:
    break;
  case MUIF_MSG_CURSOR_LEAVE:
    break;
  case MUIF_MSG_TOUCH_DOWN:
    break;
  case MUIF_MSG_TOUCH_UP:
    break;
  case MUIF_MSG_CURSOR_SELECT:
  case MUIF_MSG_VALUE_INCREMENT:
  case MUIF_MSG_VALUE_DECREMENT:
    // Поиск элемента, где первый элемент внутреннего вектора равен target
    switch (static_cast<ActionButton>(ui->text[0]))
    {
    case ActionButton::Challenges:
      httpPOST(std::string("/api/challenge/" + lichess::challenges[*selection].id + "/accept").c_str(), "");
      return mui_GotoForm(ui, 22, 0);
      break;
    case ActionButton::Friends:
      httpPOST(std::string("challenge/" + accounts[account_selection].friends[*selection]).c_str(), "");
      return mui_GotoForm(ui, 22, 0);
      break;
    case ActionButton::Games:
      auto it = std::find_if(lichess::games.begin(),
                             lichess::games.end(),
                             [&target](const lichess::Game &game)
                             {
                               return game.name == target;
                             });
      if (it != lichess::games.end())
      {
        controller_ptr->initLichess(*it);
        if (!(controller_ptr->game->getGameStarted()))
        {
          return mui_GotoForm(ui, 40, 0);
        }
      }
      return mui_GotoForm(ui, ui->arg, 0);
      break;
    }
  }
  return 0;
}

muif_t muif_list[] = {
    /* latin + cyrillic text style */
    MUIF_U8G2_FONT_STYLE(0, u8g2_font_6x12_t_cyrillic),
    /* micro font */
    MUIF_U8G2_FONT_STYLE(2, u8g2_font_spleen5x8_mf),
    /* games font */
    MUIF_U8G2_FONT_STYLE(3, games_font),
    /* status bar fonts */
    MUIF_U8G2_FONT_STYLE(4, u8g2_font_open_iconic_www_1x_t),
    /* label */
    MUIF_U8G2_LABEL(),
    /* horizontal line */
    MUIF_RO("HR", mui_hline),
    /* main menu */
    MUIF_RO("GP", mui_u8g2_goto_data),
    MUIF_BUTTON("GC", mui_u8g2_goto_form_w1_pi),
    /* buttons */
    MUIF_BUTTON("GL", mui_u8g2_btn_goto_w1_pi), // goto button line
    MUIF_BUTTON("GT", mui_u8g2_btn_goto_wm_fi), // goto button
    MUIF_BUTTON("PB", mui_u8g2_btn_goto_wm_pf), // play button (without borders)
    MUIF_BUTTON("EX", mui_u8g2_btn_exit_wm_fi), // exit button
    MUIF_BUTTON("AB", mui_action_button),       // action button
    /* lichess */
    MUIF_U8G2_U16_LIST("LC", &challenge_selection, NULL, lichess::challenges_get_str, lichess::challenges_get_cnt, mui_action_list_button),
    MUIF_U8G2_U16_LIST("LG", &game_selection, NULL, lichess::games_get_str, lichess::games_get_cnt, mui_action_list_button),
    MUIF_U8G2_U16_LIST("LF", &friend_selection, NULL, lichess::friends_get_str, lichess::friends_get_cnt, mui_action_list_button),
    /* lichess bot */
    MUIF_VARIABLE("CB", &is_offline_bot, mui_u8g2_u8_chkbox_wm_pi),
    MUIF_U8G2_U8_MIN_MAX_STEP("LB", &bot_level, 1, 8, 1, MUI_MMS_4X_BAR | MUI_MMS_SHOW_VALUE, mui_u8g2_u8_bar_wm_mud_pi),
    /* status bar */
    MUIF_RO("SB", mui_draw_status_bar),
    /* wifi info */
    MUIF_RO("WI", mui_wifi_info),
    /* wi-fi select */
    MUIF_VARIABLE("IC", &wifi_selection, mui_u8g2_u8_opt_parent_wm_pi),
    MUIF_VARIABLE("OC", &wifi_selection, mui_u8g2_u8_opt_radio_child_w1_pi),
    /* lichess acc select */
    MUIF_U8G2_U16_LIST("AL", &account_selection, NULL, accounts_get_str, accounts_get_cnt, mui_u8g2_u16_list_line_wa_mud_pi),
    /* brightness bar */
    MUIF_U8G2_U8_MIN_MAX_STEP("B0", &brightness, 1, 20, 1, MUI_MMS_2X_BAR | MUI_MMS_SHOW_VALUE, mui_brightness),
};

#define STATUS_PANEL MUI_STYLE(4) MUI_XY("SB", 100, 11) MUI_STYLE(0)

fds_t fds_data[] =

    MUI_FORM(0)

    /* main menu */
    MUI_FORM(1)                          //
    STATUS_PANEL                         //
        MUI_STYLE(0)                     //
    MUI_LABEL(5, 10, "Меню")             //
    MUI_XY("HR", 0, 13)                  //
    MUI_DATA("GP",                       //
             MUI_2 "Играть|"             //
             MUI_3 "Настройки|"          //
             )                           //
    MUI_XYA("GC", 5, 25, 0)              //
    MUI_XYA("GC", 5, 37, 1)              //
    MUI_XYAT("EX", 64, 55, 1, "Закрыть") //
    // MUI_XYA("GC", 5, 49, 2)     //

    /* chessboard play */
    MUI_FORM(2)                          //
    MUI_STYLE(0)                         //
    MUI_LABEL(50, 8, "Играть")           //
    MUI_STYLE(3)                         //
    MUI_XYAT("PB", 22, 46, 20, "A")      //
    MUI_XYAT("PB", 64, 46, 61, "B")      //
    MUI_XYAT("PB", 106, 46, 60, "C")     //
    MUI_STYLE(0)                         //
    MUI_XYAT("GT", 64, 59, 1, " Назад ") //

    /* settings */
    MUI_FORM(3)                        //
    MUI_LABEL(5, 10, "Настройки")      //
    MUI_XY("HR", 0, 13)                //
    MUI_LABEL(5, 25, "Lichess:")       //
    MUI_XYA("AL", 64, 25, 50)          //
    MUI_XYAT("GL", 5, 37, 13, "Wi-Fi") //
    MUI_XYAT("GL", 5, 49, 14, "Доска") //
    MUI_XYAT("GL", 5, 63, 1, "Назад")  //

    /* Wi-Fi select */
    MUI_FORM(12)                        //
    MUI_LABEL(5, 10, "Wi-Fi Selection") //
    MUI_XY("HR", 0, 13)                 //
    MUI_XYA("OC", 5, 30, 0)             //
    MUI_XYA("OC", 5, 42, 1)             //
    MUI_XYA("OC", 5, 54, 2)             //

    /* Wi-Fi settings */
    MUI_FORM(13)                                  //
    MUI_LABEL(5, 10, "Настройки Wi-Fi")           //
    MUI_XY("HR", 0, 13)                           //
    MUI_LABEL(5, 24, "Сеть:")                     //
    MUI_XYAT("IC", 64, 24, 12, "Ufanet-55|test")  //
    MUI_XYAT("AB", 17, 40, 9, "Переподключиться") // Action::Reconnect
    MUI_XYAT("GT", 37, 55, 15, " Инфо ")          //
    MUI_XYAT("GT", 90, 55, 3, " Назад ")          //

    /* board settings */
    MUI_FORM(14)                         //
    MUI_LABEL(5, 10, "Настройки доски")  //
    MUI_XY("HR", 0, 13)                  //
    MUI_LABEL(5, 24, "Яркость:")         //
    MUI_XY("B0", 64, 24)                 //
    MUI_XYAT("GT", 90, 55, 3, " Назад ") //

    /* Wi-Fi info */
    MUI_FORM(15)                           //
    MUI_XY("HR", 0, 13)                    //
    MUI_LABEL(5, 10, "Информация о Wi-Fi") //
    MUI_STYLE(2)                           //
    MUI_XY("WI", 5, 24)                    //
    MUI_STYLE(0)                           //
    MUI_XYAT("GT", 100, 58, 13, " Назад ") //

    /* play chess */
    MUI_FORM(20)                                //
    MUI_LABEL(5, 10, "Шахматы")                 //
    MUI_XY("HR", 0, 13)                         //
    MUI_XYAT("AB", 5, 25, 2, "Вдвоем на доске") // Action::ChessOffline
    MUI_XYAT("GL", 5, 37, 22, "Играть онлайн")  // online
    MUI_XYAT("GL", 5, 49, 23, "Играть с ботом") // bot
    MUI_XYAT("GL", 5, 61, 2, "Назад")           // go back

    /* play offline */
    /*
     *   Перед игрой:
     * - Use clock + время
     * - Allow back
     * - Disable move highlighting
     */
    MUI_FORM(21)                       //
    MUI_LABEL(5, 10, "Играть оффлайн") //

    /* play lichess */
    MUI_FORM(22)                                //
    MUI_LABEL(5, 10, "Lichess")                 //
    MUI_XY("HR", 0, 13)                         //
    MUI_XYAT("AB", 5, 25, 0, "Вызовы")          // Action::Challenges
    MUI_XYAT("AB", 5, 37, 1, "Активные игры")   // Action::Games
    MUI_XYAT("AB", 5, 49, 5, "Играть с другом") // Action::Friends
    MUI_XYAT("GL", 5, 61, 20, "Назад")          // go back

    /* play bot */
    MUI_FORM(23)                       //
    MUI_LABEL(5, 10, "Игра с ботом:")  //
    MUI_XY("HR", 0, 13)                //
    MUI_LABEL(5, 24, "Сложность:")     //
    MUI_XY("LB", 70, 25)               //
    MUI_LABEL(5, 36, "Оффлайн: ")      //
    MUI_XY("CB", 70, 37)               //
    MUI_XYAT("AB", 5, 48, 6, "Начать") // Action::BotGame
    MUI_XYAT("GL", 5, 60, 20, "Назад") // go back

    /* lichess challenges */
    MUI_FORM(28)                       //
    MUI_LABEL(5, 10, "Вызовы:")        //
    MUI_XY("HR", 0, 13)                //
    MUI_XYAT("LC", 5, 25, 0, "c")      //
    MUI_XYAT("LC", 5, 37, 1, "c")      //
    MUI_XYAT("LC", 5, 49, 2, "c")      //
    MUI_XYAT("GL", 5, 61, 22, "Назад") // go back

    /* lichess active games */
    MUI_FORM(29)                       //
    MUI_LABEL(5, 10, "Текущие игры:")  //
    MUI_XY("HR", 0, 13)                //
    MUI_XYAT("LG", 5, 25, 0, "g")      //
    MUI_XYAT("LG", 5, 37, 1, "g")      //
    MUI_XYAT("LG", 5, 49, 2, "g")      //
    MUI_XYAT("GL", 5, 61, 22, "Назад") // go back

    /* lichess friends */
    MUI_FORM(30)                       //
    MUI_LABEL(5, 10, "Друзья:")        //
    MUI_XY("HR", 0, 13)                //
    MUI_XYAT("LF", 5, 25, 0, "f")      //
    MUI_XYAT("LF", 5, 37, 1, "f")      //
    MUI_XYAT("LF", 5, 49, 2, "f")      //
    MUI_XYAT("GL", 5, 61, 22, "Назад") // go back

    /* prepare game */
    MUI_FORM(40)                            //
    MUI_LABEL(5, 10, "Подготовка игры:")    //
    MUI_XY("HR", 0, 13)                     //
    MUI_XYAT("AB", 5, 25, 3, "Показать")    // Action::Highlight
    MUI_XYAT("AB", 5, 37, 4, "Начать игру") // Action::StartGame
    // MUI_XYAT("GL", 5, 49, 2, "d")        //
    MUI_XYAT("GL", 5, 61, 2, "Назад") // go back

    /* ingame menu */
    MUI_FORM(50)              //
    MUI_LABEL(5, 10, "Меню:") //
    MUI_XY("HR", 0, 13)       //

    MUI_XYAT("AB", 5, 61, 1, "Выйти из игры") // Action::QuitGame

    /* play checkers */
    MUI_FORM(60)                                //
    MUI_LABEL(5, 10, "Шашки")                   //
    MUI_XY("HR", 0, 13)                         //
    MUI_XYAT("AB", 5, 25, 8, "Вдвоем на доске") // Action::Checkers
    MUI_XYAT("GL", 5, 61, 2, "Назад")           // go back

    /* play chess 960 */
    MUI_FORM(61)                                 //
    MUI_LABEL(5, 10, "Шахматы Фишера")           //
    MUI_XY("HR", 0, 13)                          //
    MUI_XYAT("AB", 5, 25, 10, "Вдвоем на доске") // Action::Chess960
    MUI_XYAT("GL", 5, 61, 2, "Назад")            // go back
    ;

Menu::Menu() : u8g2(DISPLAY_ROTATE, /* scl=*/GPIO_SCL, /* si=*/GPIO_SI, /* cs=*/GPIO_CS, /* rs=*/GPIO_RS, /* rse=*/GPIO_RSE),
               menu_mutex(nullptr)
{
  u8g2.begin();
  u8g2.setContrast(50);

  mui.begin(u8g2, fds_data, muif_list, sizeof(muif_list) / sizeof(muif_t));
  mui.gotoForm(1, 0);

  if (menu_mutex == nullptr)
  {
    menu_mutex = xSemaphoreCreateMutex();
  }

  draw();
}
void Menu::initMutex()
{
  if (menu_mutex == nullptr)
  {
    menu_mutex = xSemaphoreCreateMutex();
  }
}
void Menu::draw()
{
  if (menu_mutex == nullptr)
  {
    initMutex();
  }

  // Захватываем мьютекс перед рисованием
  if (xSemaphoreTake(menu_mutex, portMAX_DELAY) == pdTRUE)
  {
    if (mui.isFormActive())
    {
      u8g2.firstPage();
      do
      {
        mui.draw();
      } while (u8g2.nextPage());
    }
    else
    {
      if (is_menu_closed)
      {
        if (is_game_active)
        {
          mui.gotoForm(50, 1);
        }
        else
        {
          mui.gotoForm(1, 1);
        }
        draw();
        is_menu_closed = false;
      }
      else
      {
        u8g2.clearDisplay();
        is_menu_closed = true;
      }
    }
    // Освобождаем мьютекс
    xSemaphoreGive(menu_mutex);
  }
}
void Menu::select()
{
  mui.sendSelect();
  draw();
  ESP_LOGI(TAG, "select");
}
void Menu::next()
{
  mui.nextField();
  draw();
  ESP_LOGI(TAG, "next");
}
void Menu::prev()
{
  mui.prevField();
  draw();
  ESP_LOGI(TAG, "prev");
}
