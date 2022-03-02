/* GPIO Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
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


/*_________UART DECLARATIONS_________*/



#define EX_UART_NUM UART_NUM_0
#define EX_UART_NUM_1 UART_NUM_1
#define PATTERN_CHR_NUM    (3)         /*!< Set the number of consecutive and identical characters received by receiver which defines a UART pattern*/

#define BUF_SIZE (1024)
#define RD_BUF_SIZE (BUF_SIZE)

#define GPIO_UART_RX    26
#define GPIO_UART_TX	27

static const char *TAG = "uart_events";

// Both definition are same and valid
//static uart_isr_handle_t *handle_console;
static intr_handle_t handle_console;

// Receive buffer to collect incoming data
uint8_t rxbuf[256];
// Register to collect data length
uint16_t urxlen;
uint8_t SALIR = 0;


static void IRAM_ATTR uart_intr_handle(void *arg)
{

  uint16_t rx_fifo_len, status;
  uint16_t i=0;
  
  status = UART0.int_st.val; // read UART interrupt Status
  rx_fifo_len = UART0.status.rxfifo_cnt; // read number of bytes in UART buffer
  
	while(rx_fifo_len)
	{
	rxbuf[i++] = UART0.fifo.rw_byte; // read all bytes
	rx_fifo_len--;
	}

  
 // after reading bytes from buffer clear UART interrupt status
 uart_clear_intr_status(EX_UART_NUM, UART_RXFIFO_FULL_INT_CLR | UART_RXFIFO_TOUT_INT_CLR);
 //uart_clear_intr_status(EX_UART_NUM_1, UART_RXFIFO_FULL_INT_CLR | UART_RXFIFO_TOUT_INT_CLR);


// a test code or debug code to indicate UART receives successfully,
// you can redirect received byte as echo also
// uart_write_bytes(EX_UART_NUM, (const char*) "RX Done", 7);
 

//Clear the buffer
uart_flush(EX_UART_NUM);
//uart_flush(EX_UART_NUM_1);



}



/*____GPIO DECLARATIONS______*/

#define GPIO_OUTPUT_IO_4    4
#define GPIO_OUTPUT_PIN_SEL  ((1ULL<<GPIO_OUTPUT_IO_4))

static void gpio_task_example(void* arg)
{

	gpio_pad_select_gpio(BLINK_GPIO);
    
    /* Set the GPIO as a push/pull output */
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);
    
    while(1) 
	{
        /* Blink off (output low) */
        gpio_set_level(BLINK_GPIO, 0);
        vTaskDelay(1000 / portTICK_PERIOD_MS);
        /* Blink on (output high) */
        gpio_set_level(BLINK_GPIO, 1);
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
   
}



void app_main(void)
{
/*________ UART CONFIG __________*/

	esp_log_level_set(TAG, ESP_LOG_INFO);

	/* Configure parameters of an UART driver,
	* communication pins and install the driver */
	uart_config_t uart_config = {
		.baud_rate = 115200,
		.data_bits = UART_DATA_8_BITS,
		.parity = UART_PARITY_DISABLE,
		.stop_bits = UART_STOP_BITS_1,
		.flow_ctrl = UART_HW_FLOWCTRL_DISABLE
	};

	ESP_ERROR_CHECK(uart_param_config(EX_UART_NUM, &uart_config));
	//ESP_ERROR_CHECK(uart_param_config(EX_UART_NUM_1, &uart_config));


	//Set UART log level
	esp_log_level_set(TAG, ESP_LOG_INFO);

	//Set UART pins (using UART0 default pins ie no changes.)
	ESP_ERROR_CHECK(uart_set_pin(EX_UART_NUM, GPIO_UART_TX, GPIO_UART_RX, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
	//ESP_ERROR_CHECK(uart_set_pin(EX_UART_NUM, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));

	//ESP_ERROR_CHECK(uart_set_pin(EX_UART_NUM_1, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));


	//Install UART driver, and get the queue.
	ESP_ERROR_CHECK(uart_driver_install(EX_UART_NUM, BUF_SIZE * 2, 0, 0, NULL, 0));
		//ESP_ERROR_CHECK(uart_driver_install(EX_UART_NUM_1, BUF_SIZE * 2, 0, 0, NULL, 0));


	// release the pre registered UART handler/subroutine
	ESP_ERROR_CHECK(uart_isr_free(EX_UART_NUM));
		//ESP_ERROR_CHECK(uart_isr_free(EX_UART_NUM_1));


	// register new UART subroutine
	ESP_ERROR_CHECK(uart_isr_register(EX_UART_NUM,uart_intr_handle, NULL, ESP_INTR_FLAG_IRAM, &handle_console));
	

	// enable RX interrupt
	ESP_ERROR_CHECK(uart_enable_rx_intr(EX_UART_NUM));

	//make string to send
	char* test_str = "This is a test string.\n";


/*__________GPIO CONFIGU_________*/
    //zero-initialize the config structure.
    gpio_config_t io_conf = {};
    //disable interrupt
    io_conf.intr_type = GPIO_INTR_DISABLE;
    //set as output mode
    io_conf.mode = GPIO_MODE_OUTPUT;
    //bit mask of the pins that you want to set,e.g.GPIO4
    io_conf.pin_bit_mask = GPIO_OUTPUT_PIN_SEL;
    //disable pull-down mode
    io_conf.pull_down_en = 0;
    //disable pull-up mode
    io_conf.pull_up_en = 0;
    //configure GPIO with the given settings
    gpio_config(&io_conf);
	//start gpio task
    xTaskCreate(gpio_task_example, "gpio_task_example", 2048, NULL, 10, NULL);
    //printf("Minimum free heap size: %d bytes\n", esp_get_minimum_free_heap_size());

	//Turn ond SIM7000
	gpio_set_level(GPIO_OUTPUT_IO_4, 1);
	vTaskDelay(2000/portTICK_RATE_MS);
	gpio_set_level(GPIO_OUTPUT_IO_4,0);
	vTaskDelay(5000/portTICK_PERIOD_MS);
	gpio_set_level(GPIO_OUTPUT_IO_4, 1);
	vTaskDelay(5000/portTICK_PERIOD_MS);


	
	char* test_AT = "ATI\r\n";
    while(!SALIR) 
	{


		vTaskDelay(2000/portTICK_PERIOD_MS);
		// Write data to UART.
		//uart_write_bytes(EX_UART_NUM, (const char*)test_str, strlen(test_str));
		
		//Write read data to UART
		// if(strstr( (const char*)rxbuf, "AT"))
		// {
		// SALIR=1;
		
		//  printf("\nRecibi:\n");
		// uart_write_bytes(EX_UART_NUM_1, (const char*)rxbuf, strlen(test_AT));

		// }

		
		uart_write_bytes(EX_UART_NUM, (const char*)test_AT, strlen(test_AT));
		//vTaskDelay(1000/portTICK_RATE_MS);

	}
}
