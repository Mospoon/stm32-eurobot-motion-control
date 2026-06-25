#ifndef VENTOUSE_H
#define VENTOUSE_H

#include "main.h"




typedef struct {
	GPIO_TypeDef* GPIO_pump;
	uint16_t GPIO_Pin_pump;

	uint8_t set;

	uint8_t state;
} ventouse;


void set_pump (ventouse *v,uint8_t state);



#endif
