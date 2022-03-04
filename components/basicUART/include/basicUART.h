/*
 * basicUART.h
 *
 *  Created on: 14 ago. 2020
 *      Author: Laptop-Dell
 */

#ifndef FDX_LIBS_BASICUART_H_
#define FDX_LIBS_BASICUART_H_

// #include "fsl_gpio.h"
// #include "fsl_port.h"
// #include "fsl_clock.h"

// #include "fsl_uart.h"
// #include "clock_config.h"
#include <stdlib.h>
#include <stdint.h>
#include "../../components/typedef/include/typedef_lib.h"
#include "hal/uart_hal.h"
#include "esp32/rom/uart.h"
#include "esp_intr_alloc.h"
#include "sdkconfig.h"
#include "driver/uart.h"


/*NEW--> CHOOSE WHERE CAN IT PLACED*/
static intr_handle_t handle_console;
static void IRAM_ATTR uart_intr_handle(void *arg);
// Receive buffer to collect incoming data
uint8_t rxbuf[256];
// Register to collect data length
uint16_t urxlen;


/*NEW---> CHOOSE WHERE CAN IT PLACED*/
#define BUF_SIZE 100
#define RX_TX_BUFF_SIZE	500

// /*NEW DECLARATION---temporal code*/
typedef struct basicConfig st_uart_configuration;
status_t UART_Init (st_uart_configuration* uartConfig);



typedef struct  basicConfig{
	enum_uarts uart_n;                  //Numero de UART--->
	uint32_t baudrate;                  //Configuracion de la taza de bits
	//enum_gpio enum_GPIO;				//enumaracion del gpio donde esta el pin---> belong to kinetis
	pinNumber numberPinRX;				//nuemro de pin dentro del puerto para recepcion
	pinNumber numberPinTX;              //numero del pin dentro del puerto para transmision
	hasInterrupt has_interrupt;         //Si tiene interrupcion
	//port_mux_t mux_select;            //
	void (*onInterrupt)(uint8_t);       //Ptr funcion que se ejecuta si hay interrupcion
	uint8_t *rxBuffer;                  //Buffer de datos de entrada
	uint8_t *txBuffer;                  //Buffer de datos de salida
}st_uart_config;

typedef struct uart_buffer{
	uint8_t *rx_buff;
	uint8_t *tx_buff;
//	uint32_t readIndex;
//	uint32_t writeIndex;
//	enum_no_yes_q overflow;
}st_uart_buffer;

typedef struct uart_phy{
	uart_config_t uartConfig;
	// PORT_Type *Port_Pin;            	//Belong to kinetis 
	// port_mux_t portmux_select;      	//Belong to kinetis 
	// GPIO_Type *GPIO_Pin;				//puerto del pin---> Belong to kinetis 
	pinNumber numberPinRX;				//numero del pin
	pinNumber numberPinTX;				//numero del pin
	// clock_ip_name_t clockName;
	//UART_Type *UART;
	// uint32_t srcClock_Hz;
	// IRQn_Type IRQn;
	hasInterrupt hasIRQ;
	st_uart_buffer buffer;
}st_uart_phy;

typedef struct uart_functions{
	uint32_t (*init)(st_uart_phy *, st_uart_config *);
	uint32_t (*receive)(st_uart_phy *);
	uint32_t (*send)(st_uart_phy *, uint32_t);
}st_uart_functions;

typedef struct basicUART
{
	st_uart_configuration *uart_config;
	st_uart_phy uart_phy;
	st_uart_functions uart_func;
}st_uart;

uint32_t basicUart_InstallFunctions(st_uart *);

#endif /* FDX_LIBS_BASICUART_H_ */
