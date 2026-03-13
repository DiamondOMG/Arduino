#pragma once

// Pins
#define PUMP_PIN PA13

// Pump
#define PUMP_DURATION_MS 5000

// PVD — highest internal threshold (~2.6-2.9V, see datasheet)
// ถ้าต้องการ 3V แม่นยำ ใช้ PWR_PVDLEVEL_7 + external ref ผ่าน PVD_IN
#define PVD_LEVEL PWR_PVDLEVEL_6
