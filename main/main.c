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
 #include "../components/UTILITIES/include/utilities.h"
#include "../components/basicPin/include/basicPin.h"
#include "../components/basicUART/include/basicUART.h"
#include "esp_int_wdt.h"

#define BLINK_GPIO GPIO_NUM_12
static void task_blink(void* arg);
static void Task_Uart(void *arg);

void uartOnInterrupt(uint8_t arg);
uint8_t charFromIsr[10];
uint8_t ix=0;
uint8_t rx_buffer[200];
uint8_t tx_buffer[200];
//Esta funcion la declara y define bibl superiores, esta es de prueba, borrar una vez testeado.
void uartOnInterrupt(uint8_t arg)
{
	charFromIsr[ix++]= arg;
	if(ix>9)
	{
		ix=0;
	}

}

uint8_t SINCRONIZADO=0;



st_uart_config stUartConfig= {
	.uart_n         = UART_NUM_0,
	.baudrate       = 115200,
	.numberPinRX    = 26,
	.numberPinTX    = 27,
	.has_interrupt  = yes,
	.onInterrupt    = uartOnInterrupt,
	.rxBuffer       = rx_buffer,
	.txBuffer       = tx_buffer,
};

 	st_uart laUart;



void app_main(void)
{

/*
HERE CODE FOR TURNING ON SIM7000
*/
    st_pin_config  pinConfig_st= {
        .pin_direction  = kGPIO_DigitalOutput,	//as Output
        .pullMode       = GPIO_PULLUP_ONLY,     //GPIO_FLOATING,
        .numberPin      = 4,        			// io4 es PWRKEY del sim7000g
        .hasIRQ         = no,				
        .logic          = positiva,
        .initState      = off_state,
    };

    st_pin espPin;
    basicPin_installFunctions(&espPin);
    espPin.pin_func.init(&espPin.pin_phy, &pinConfig_st);

    //Invierte el estado de encendido del sim7000G: (si estaba on:->off. si estaba off:->on)
    espPin.pin_func.write(&espPin.pin_phy, 1);
    vTaskDelay(7000 / portTICK_RATE_MS);
    espPin.pin_func.write(&espPin.pin_phy, 0);
    vTaskDelay(7000 / portTICK_RATE_MS);
	espPin.pin_func.write(&espPin.pin_phy, 1);






// /*
// HERE:
// Code to check uart by using SIM7000 libraries
// */
//     st_uart_config stUartConfig= {
//         .uart_n         = UART_NUM_0,
//         .baudrate       = 115200,
//         .numberPinRX    = 26,
//         .numberPinTX    = 27,
//         .has_interrupt  = yes,
//         .onInterrupt    = uartOnInterrupt,
//         .rxBuffer       = rx_buffer,
//         .txBuffer       = tx_buffer,
//     };
//  	st_uart laUart;
//     basicUart_InstallFunctions(&laUart);
//     laUart.uart_func.init(&laUart.uart_phy, &stUartConfig);

// 	ESP_ERROR_CHECK(uart_flush(UART_NUM_0));
//     uint8_t data[128];
//     int length = 0;
//     laUart.uart_phy.buffer.tx_buff= (uint8_t*)"AT";
// 	uint8_t inSync= false;
//     while(!inSync){
//         //Envio comando AT y leo SIN interrupcion:
//         laUart.uart_func.send(&laUart.uart_phy, strlen((const char*)laUart.uart_phy.buffer.tx_buff));
//         //delay para leer cadena de largo razonable y no leer de a fragmentos cortos
//         vTaskDelay(1000/portTICK_RATE_MS);
//         // //obtener cantidad de bytes en el buffer
//         // ESP_ERROR_CHECK(uart_get_buffered_data_len(UART_NUM_0, (size_t*)&length));
//         // //leer, retorna cantidad leida
//         // length = uart_read_bytes(UART_NUM_0, data, length, 100);
//         // data[length]= '\0';
//         // printf("\nrecibido: %s\n", data);
//         // if(strstr( (const char*)data, "AT") )
//         //     inSync= true;
    


// 	}




//     printf("Sincronizado correctamente.\n");
//     //fin autoaudrate.

//     //borro flags de interrupcion antes de habilitarlas
//     ESP_ERROR_CHECK(uart_clear_intr_status( UART_NUM_0, UART_RXFIFO_FULL_INT_CLR));
//     ESP_ERROR_CHECK(uart_enable_intr_mask(UART_NUM_0, UART_RXFIFO_FULL_INT_ENA_M));




//xTaskCreate(task_blink, "task_example", 2048, NULL, 10, NULL);
xTaskCreate(Task_Uart, "task_uart", 2048, NULL, 10, NULL);
while(1) 
	{
		vTaskDelay(1000 / portTICK_PERIOD_MS);
		//printf("CONFIG SIM7000 DONE\n");

    }








/*This is used to check the GPIO and UART periferic with ESP libraries*/
	// //Initialize perisferics
	// init_uart();		//Init uart
	 //init_gpio();		//Init GPIO

	//Make a new task
	// gpio_lunch_task();	
	//Turn on SIM7000
	// gpio_set_level(GPIO_OUTPUT_IO_4, 1);
	// vTaskDelay(2000/portTICK_RATE_MS);
	// gpio_set_level(GPIO_OUTPUT_IO_4,0);
	// vTaskDelay(5000/portTICK_PERIOD_MS);
	// gpio_set_level(GPIO_OUTPUT_IO_4, 1);
	// vTaskDelay(5000/portTICK_PERIOD_MS);



	// //Start the comunication by using AT command
	// char* test_AT = "AT\r\n";
    // while(!SINCRONIZADO) 
	// {
	// 	vTaskDelay(2000/portTICK_PERIOD_MS);
	// 	uart_write_bytes(EX_UART_NUM, (const char*)test_AT, strlen(test_AT));

	// 	//Write read data to UART
	// 	if(strstr( (const char*)rxbuf, "AT"))
	// 	{
	// 	SINCRONIZADO=1;
	// 	printf("\n-SINCRONIZADO-\n");
	// 	}
	// }




}





static void task_blink(void* arg){
//Struct of pins
st_pin digital_io[dig_pins]; 
//Struct of configurations
st_pin_config esp_DigitalPins[dig_pins] = 
{		//enum_gpioX are not used
		{kGPIO_DigitalInput,enum_gpioB,pin19,kPORT_InterruptEitherEdge,yes,positiva,off_state},
		{kGPIO_DigitalOutput,enum_gpioB,pin4,kPORT_InterruptEitherEdge,yes,positiva,off_state},
		{kGPIO_DigitalOutput,enum_gpioB,pin5,kPORT_InterruptEitherEdge,yes,positiva,off_state}
};
//Set I/O atributes for each I/O which will be used.
for(uint8_t p=0; p< dig_pins; p++)
{	
	basicPin_installFunctions(&esp_DigitalPins[p]);								//Install function for each pin
	digital_io[p].pin_func.init(&digital_io[p].pin_phy, &esp_DigitalPins[p]);	//Initialize all pin
}
printf("configuracion hecha\n");
		
		while (1)
		{
		digital_io[dig_pwrkey].pin_func.write(&digital_io[dig_pwrkey].pin_phy, 1);
		vTaskDelay(1000 / portTICK_PERIOD_MS);
		printf("**\n");
		digital_io[dig_pwrkey].pin_func.write(&digital_io[dig_pwrkey].pin_phy, 1);
		vTaskDelay(1000 / portTICK_PERIOD_MS);

		}
		




}

int mensaje;




static void Task_Uart(void *arg)
{


/*
HERE:
Code to check uart by using SIM7000 libraries
*/

	mensaje=1;

    basicUart_InstallFunctions(&laUart);
    laUart.uart_func.init(&laUart.uart_phy, &stUartConfig);

    uint8_t data[128];
    int length = 0;
    laUart.uart_phy.buffer.tx_buff= (uint8_t*)"AT\r\n";
	 uint8_t inSync= false;
	 //init_uart();
	laUart.uart_func.send(NULL, 4);


    while(!inSync){
        //Envio comando AT y leo SIN interrupcion:
        ////delay para leer cadena de largo razonable y no leer de a fragmentos cortos
		
		
		// laUart.uart_func.send(&laUart.uart_phy, strlen(laUart.uart_phy.buffer.tx_buff));
		// laUart.uart_func.send(&laUart.uart_phy, 4);

		
		
		// /*FUNCIONA JUNTO CCON LO QUE ESTA COMENTADO QUE FUNCIONA EN BASICUART*/
		 laUart.uart_func.send(NULL, 4);
		// /*___________________*/
		//myuart_enviar();
        vTaskDelay(1000/portTICK_RATE_MS);
        // //obtener cantidad de bytes en el buffer
        // ESP_ERROR_CHECK(uart_get_buffered_data_len(UART_NUM_0, (size_t*)&length));
        // //leer, retorna cantidad leida
        // length = uart_read_bytes(UART_NUM_0, data, length, 100);
        // data[length]= '\0';
        // printf("\nrecibido: %s\n", data);
        // if(strstr( (const char*)data, "AT") )
        //     inSync= true;
	   


	}

    //borro flags de interrupcion antes de habilitarlas
    // ESP_ERROR_CHECK(uart_clear_intr_status( UART_NUM_0, UART_RXFIFO_FULL_INT_CLR));
    // ESP_ERROR_CHECK(uart_enable_intr_mask(UART_NUM_0, UART_RXFIFO_FULL_INT_ENA_M));


}
