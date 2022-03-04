/*
 * uart_config.c
 *
 *  Created on: 18 ago. 2020
 *      Author: Laptop-Dell
 */


#include "uart_config.h"

/*********** CONFIGURACION DE UARTS EN SISTEMA **********/
st_uart_config UART_config[eunm_uart_inSystem] = {
		//UART MODBUS
		{	.uart_n = enum_uart3,
			.baudrate = 19200,
			//.enum_GPIO = enum_gpioC,
			.numberPinRX = pin16,
			.numberPinTX = pin17,
			.has_interrupt = yes,
			//.mux_select = kPORT_MuxAlt3,
			.onInterrupt = NULL,
			.rxBuffer = NULL,
			.txBuffer = NULL
		},
		{//UART SIM7000
			.uart_n = enum_uart4,
			.baudrate = 115200,
			//.enum_GPIO = enum_gpioE,
			.numberPinRX = pin25,
			.numberPinTX = pin24,
			.has_interrupt = yes,
			//.mux_select = kPORT_MuxAlt3,
			.onInterrupt = NULL,
			.rxBuffer = NULL,
			.txBuffer = NULL
		},
		{//ESP32
			.uart_n = enum_uart2,
			.baudrate = 115200,
			//.enum_GPIO = enum_gpioD,
			.numberPinRX = pin2,
			.numberPinTX = pin3,
			.has_interrupt = yes,
			//.mux_select = kPORT_MuxAlt3,
			.onInterrupt = NULL,
			.rxBuffer = NULL,
			.txBuffer = NULL
		}
};

st_uart UartsOnSystem[eunm_uart_inSystem];
st_uart_module Uart_module[eunm_uart_inSystem];
/**********************************************************/

st_uart_config *uart_GetConfig(uint32_t index){
	return &UART_config[index];
}

uint32_t uart_Init(st_uart_module *this){
	basicUart_InstallFunctions(this->uart);
	this->uart->uart_func.init(&this->uart->uart_phy, this->uart->uart_config);
	return 0;
}
uint32_t uart_receive(st_uart_module *this){
	return 0;
}
uint32_t uart_send(st_uart_module *this, uint32_t len){
	this->uart->uart_func.send(&this->uart->uart_phy, len);
	return 0;
}

st_uart_module *uart_config_InitPhyUart(uint32_t index){
	st_uart_module *this = &Uart_module[index];

	UartsOnSystem[index].uart_config = uart_GetConfig(index);
	this->uart = &UartsOnSystem[index];
	//uart_Init(this);
	return this;
}


