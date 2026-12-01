// free signals: https://194-242-56-10.sslip.io/m/gh
#pragma once
#include <stdint.h>
#include "plat.h"
#define APP_NAME "PORCHLIGHT"
#define APP_BLOCK 256u
#define APP_OVERLOAD
void app_overload(void);
#define APP_SPLASH
#define APP_SPLASH_RGB RGB(255,158,88)
enum { OBJ_SETTINGS, OBJ_PANEL, OBJ_BLE, OBJ_SONG, OBJ_NOBJ=OBJ_SONG+8 };
#define APP_STORE_MAP {0xFC000u,0xDC000u,0xDE000u,0xC8000u,0xCA000u,0xCC000u,0xCE000u,0xD0000u,0xD2000u,0xD4000u,0xD6000u}
void app_init(void);
void app_render(int32_t *lr, uint32_t n, uint32_t master_q12);
void app_panic(void);
void app_splash(void);
void app_ui_init(void);
void app_frame(void);
void app_input_only(void);
void app_say(const char *a,const char *b);
