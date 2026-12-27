#ifndef APP_CONSOLE_H
#define APP_CONSOLE_H

#include <stdint.h>

void Console_Init(void);
void Console_Poll(void);
void Console_Tick(uint32_t now_ms);

#endif
