#include <stdio.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nimBLE.h"
#include "common.h"
#include "gap.h"
#include "gatt_svc.h"
#include "car.h"

motor_t left1_motor;
motor_t right1_motor;
three_wheeled_car_t car1;
QueueHandle_t cmd_queue;

void motor_task(void *arg)
{
    char cmd;
    while (1)
    {
        if (xQueueReceive(cmd_queue, &cmd, portMAX_DELAY))
            switch (cmd)
            {
            case 'F': // Tiến
                move_forward(&car1);
                break;
            case 'B': // Tiến
                move_back(&car1);
                break;
            case 'L': // Tiến
                move_left(&car1);
                break;
            case 'R': // Tiến
                move_right(&car1);
                break;
            case 'S':
                stop_car(&car1);
                break;
            default:
                break;
            }
        vTaskDelay(20 / portTICK_PERIOD_MS);
    }
}

void app_main(void)
{
    init_motor(&left1_motor, 18, 19, 21, 0);
    init_motor(&right1_motor, 25, 26, 27, 1);
    init_car(&car1, &left1_motor, &right1_motor);
    cmd_queue = xQueueCreate(
        10,          // số phần tử tối đa
        sizeof(char) // kích thước mỗi phần tử
    );
    nimBLE();
    xTaskCreate(motor_task, "MOTOR_TASK", 2048, NULL, 5, NULL);
}