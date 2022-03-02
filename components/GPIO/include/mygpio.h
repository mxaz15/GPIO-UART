#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define GPIO_OUTPUT_IO_4    4
#define GPIO_OUTPUT_PIN_SEL  ((1ULL<<GPIO_OUTPUT_IO_4))
#define BLINK_GPIO GPIO_NUM_12


void init_gpio(void);
static void gpio_task_blink(void* arg);
void gpio_lunch_task(void);