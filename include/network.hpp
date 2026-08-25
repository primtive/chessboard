#pragma once

#include "globals.hpp"
#include <string>

std::string getAuthStr();

void wifi_connect_create_task();
bool get_wifi_enabled();
std::string httpGET(const char *path, int port = 80);
std::string httpPOST(const char *path, const String &body, int port = 80);