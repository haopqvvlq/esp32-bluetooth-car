#pragma once
#include <stdio.h>
#include <stdint.h>
#include "driver/gpio.h"
#include "driver/ledc.h"

#define LEDC_TIMER LEDC_TIMER_0
#define LEDC_MODE LEDC_LOW_SPEED_MODE
#define LEDC_DUTY_RES LEDC_TIMER_10_BIT // Set duty resolution to 10 bits
#define LEDC_MAX_DUTY (1023)
#define LEDC_FREQUENCY (1000) // Frequency in Hertz. Set frequency at 1 kHz
typedef enum
{
    QUAY_TIEN = 0,
    QUAY_LUI = 1,
} state_motor_t;
typedef struct
{
    // config
    gpio_num_t ena_pin;
    gpio_num_t in1_pin;
    gpio_num_t in2_pin;
    uint8_t pwm_channel;
    // state
    state_motor_t state_motor;
    uint16_t speed;
    // internal
    uint16_t duty;
    uint16_t frequency;
} motor_t;

typedef struct
{
    // config
    motor_t *left_motor;
    motor_t *right_motor;
    // state
    char direction;
    uint16_t speed;
} three_wheeled_car_t;

void init_motor(motor_t *motor, gpio_num_t ena_gpio_num, gpio_num_t in1_gpio_num, gpio_num_t in2_gpio_num, ledc_channel_t pwm_channel);
void init_car(three_wheeled_car_t *car, motor_t *left_motor, motor_t *right_motor);

void update_speed(three_wheeled_car_t *car, char level_speed);

void move_forward(three_wheeled_car_t *car);
void move_back(three_wheeled_car_t *car);
void move_right(three_wheeled_car_t *car);
void move_left(three_wheeled_car_t *car);
void stop_car(three_wheeled_car_t *car);