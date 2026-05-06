#include <stdio.h>
#include "esp_err.h"
#include "car.h"

static uint16_t map_speed(uint8_t level)
{
    if (level < 1)
    {
        level = 1;
    }
    if (level > 9)
    {
        level = 9;
    }

    return 600 + level * 44;
}
static void motor_forward(motor_t *motor, uint16_t speed)
{
    gpio_set_level(motor->in1_pin, 1);
    gpio_set_level(motor->in2_pin, 0);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, motor->pwm_channel, speed);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, motor->pwm_channel);
}
static void motor_backward(motor_t *motor, uint16_t speed)
{
    gpio_set_level(motor->in1_pin, 0);
    gpio_set_level(motor->in2_pin, 1);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, motor->pwm_channel, speed);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, motor->pwm_channel);
}

void init_motor(motor_t *motor, gpio_num_t ena_gpio_num, gpio_num_t in1_gpio_num, gpio_num_t in2_gpio_num, ledc_channel_t pwm_channel)
{
    motor->ena_pin = ena_gpio_num;
    motor->in1_pin = in1_gpio_num;
    motor->in2_pin = in2_gpio_num;
    motor->pwm_channel = pwm_channel;
    motor->duty = LEDC_DUTY_RES;
    motor->frequency = LEDC_FREQUENCY;

    ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_MODE,
        .duty_resolution = LEDC_DUTY_RES,
        .timer_num = LEDC_TIMER,
        .freq_hz = LEDC_FREQUENCY, // Set output frequency at 4 kHz
        .clk_cfg = LEDC_AUTO_CLK};
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    // Prepare and then apply the LEDC PWM channel configuration
    ledc_channel_config_t ledc_channel = {
        .speed_mode = LEDC_MODE,
        .channel = pwm_channel,
        .timer_sel = LEDC_TIMER,
        .intr_type = LEDC_INTR_DISABLE,
        .gpio_num = ena_gpio_num,
        .duty = 0, // Set duty to 0%
        .hpoint = 0};
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));

    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_DISABLE,
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = (1ULL << in1_gpio_num) | (1ULL << in2_gpio_num),
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_DISABLE,
    };
    gpio_config(&io_conf);
}
void init_car(three_wheeled_car_t *car, motor_t *left_motor, motor_t *right_motor)
{
    car->left_motor = left_motor;
    car->right_motor = right_motor;
    car->direction = 'S';
    car->speed = 0;
}

void update_speed(three_wheeled_car_t *car, char level_speed)
{
    uint8_t level = (uint8_t)(level_speed - '0');
    car->speed = map_speed(level);
}

void move_forward(three_wheeled_car_t *car)
{
    car->direction = 'F';
    motor_forward(car->left_motor, car->speed);
    motor_backward(car->right_motor, car->speed); // đảo ở đây
}

void move_back(three_wheeled_car_t *car)
{
    car->direction = 'B';
    motor_backward(car->left_motor, car->speed);
    motor_forward(car->right_motor, car->speed); // đảo ở đây
}

void move_right(three_wheeled_car_t *car)
{
    car->direction = 'R';
    motor_forward(car->left_motor, car->speed);
    motor_backward(car->right_motor, car->speed / 4);
}

void move_left(three_wheeled_car_t *car)
{
    car->direction = 'L';
    motor_forward(car->left_motor, car->speed / 4);
    motor_backward(car->right_motor, car->speed);
}
void stop_car(three_wheeled_car_t *car)
{
    motor_forward(car->left_motor, 0);
    motor_forward(car->right_motor, 0);
}