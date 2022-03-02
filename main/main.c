/* GPIO Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#include "mygpio.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "driver/uart.h"
#include "esp_log.h"
#include "sdkconfig.h"
#include "esp_intr_alloc.h"
#include "esp32/rom/uart.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "myuart.h"














uint8_t SINCRONIZADO=0;;

void app_main(void)
{


//Initialize perisferics

	init_uart();		//Init uart
	init_gpio();		//Init GPIO


	//Make a new task
	gpio_lunch_task();	


	//Turn on SIM7000
	gpio_set_level(GPIO_OUTPUT_IO_4, 1);
	vTaskDelay(2000/portTICK_RATE_MS);
	gpio_set_level(GPIO_OUTPUT_IO_4,0);
	vTaskDelay(5000/portTICK_PERIOD_MS);
	gpio_set_level(GPIO_OUTPUT_IO_4, 1);
	vTaskDelay(5000/portTICK_PERIOD_MS);



	//Start the comunication by using AT command
	char* test_AT = "AT\r\n";
    while(!SINCRONIZADO) 
	{
		vTaskDelay(2000/portTICK_PERIOD_MS);
		uart_write_bytes(EX_UART_NUM, (const char*)test_AT, strlen(test_AT));

		//Write read data to UART
		if(strstr( (const char*)rxbuf, "AT"))
		{
		SINCRONIZADO=1;
		printf("\n-SINCRONIZADO-\n");
		}
	}




}
