/*
for 3 nuts the pwm is fixed from 250 up to  1050
for 4 nuts the pwm is fixed from 250 up to 580


 */



#include "servo.h"

void  servo_init(servo_t *s){
	HAL_TIM_PWM_Start(s->htim, s->channel);
}

// this function is for positional rotation servos
void servo_set_angle(servo_t *s,float angle){// you select the angle from 0 to 90 and select the direction
	uint16_t duty_cycle;
	// if (angle > 90) angle = 90;
	// if (angle < -90) angle = -90;

	//duty_cycle = 750 + 2*(250 * angle)/90 ;
	duty_cycle = angle ;


	s->current_angle= duty_cycle;
	 __HAL_TIM_SET_COMPARE(s->htim, s->channel, duty_cycle);
}
// this function for the servos smoothly with speed you control it
/*
void servo_move_smooth(servo_t *s, float angle, float speed) {


    if (s->current_angle < angle)  {
        s->current_angle += speed;
        if (s->current_angle > angle) s->current_angle = angle;
    } else if (s->current_angle > angle) {
        s->current_angle -= speed;
        if (s->current_angle < angle) s->current_angle = angle;
    }


    servo_set_angle(s, s->current_angle);
}*/
void servo_move_smooth(servo_t *s, float angle, float speed)
{
    s->target_angle = angle;
    s->speed = speed;
    s->flag =1;

}
void servo_update(servo_t *s)
{

    if (s->current_angle < s->target_angle)
    {
        s->current_angle += s->speed;

        if (s->current_angle > s->target_angle){
            s->current_angle = s->target_angle;
            s->flag =0;
        }
    }
    else if (s->current_angle > s->target_angle)
    {
        s->current_angle -= s->speed;

        if (s->current_angle < s->target_angle){
            s->current_angle = s->target_angle;
            s->flag=0;
        }
    }

    servo_set_angle(s, s->current_angle);
}


// this functions are for continuous rotation servos
void servo_set_speed(servo_t *s,int16_t speed){// you select speed from 0 to 90 and select the direction
	uint16_t pwm_speed;

		pwm_speed = 250 + (1000 * speed)/180;


		 __HAL_TIM_SET_COMPARE(s->htim, s->channel, pwm_speed);
}
// function to stop the servos or put in 0 position

void  servo_stop(servo_t *s){
	 __HAL_TIM_SET_COMPARE(s->htim, s->channel, 750);

}
