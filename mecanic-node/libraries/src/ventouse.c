#include "ventouse.h"

void set_pump(ventouse* v,uint8_t state){

	HAL_GPIO_WritePin(v->GPIO_pump, v->GPIO_Pin_pump, !state);



	v->state=state;

}


