#pragma once

void line_noti_init();
void line_noti_update();
void line_noti_set(const char* message);
bool line_noti_is_active();
void line_noti_clear();
const char* line_noti_get_message();
