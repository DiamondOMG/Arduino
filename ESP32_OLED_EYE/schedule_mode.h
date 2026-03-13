#pragma once

void schedule_mode_init();
void schedule_mode_update();
void schedule_mode_next();
bool schedule_mode_check_alert();
void schedule_mode_add(const char* datetime, const char* title);
