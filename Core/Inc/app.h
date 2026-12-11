#ifndef __APP_H__
#define __APP_H__  

#include "main.h"

#define LED_1 GPIO_PIN_8
#define  HC574_PORT	 *(uint32_t *)0x60001000



void LED_RUN(void);

#endif

