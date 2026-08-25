#pragma once

#include "U8g2lib.h"
#include "MUIU8g2.h"

class Menu
{
private:
  U8G2_ST7565_EA_DOGM128_1_4W_SW_SPI u8g2;
  MUIU8G2 mui;
  SemaphoreHandle_t menu_mutex;

  void initMutex();

public:
  Menu();
  void draw();
  void select();
  void next();
  void prev();
};