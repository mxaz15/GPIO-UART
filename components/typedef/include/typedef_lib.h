/*
 * typedef_lib.h
 *
 *  Created on: 14 ago. 2020
 *      Author: Laptop-Dell
 */
#include <stdint.h>
#ifndef FDX_LIBS_TYPEDEF_LIB_H_
#define FDX_LIBS_TYPEDEF_LIB_H_

typedef enum{
	negativa,
	positiva
}enum_logica;

typedef enum{
	no,
	yes
}enum_no_yes_q;

typedef enum{
	off_state,
	on_state,
}enum_states;

typedef enum{
	off,
	on,
	disable,
}enum_extended_state;

typedef enum {
	enum_gpioA,
	enum_gpioB,
	enum_gpioC,
	enum_gpioD,
	enum_gpioE
}enum_gpio;

typedef enum {
	enum_uart0,
	enum_uart1,
	enum_uart2,
	enum_uart3,
	enum_uart4,
#ifdef UART5
	enum_uart5,
#endif
	enum_uarts_onChip
}enum_uarts;

typedef enum{
	enum_i2c_0,
	enum_i2c_1,
	enum_i2c_2,
	enum_i2c_3,
	enum_i2c_onchip
}enum_i2c;

typedef enum{
	adcDefaultConfig,
	adcCustomConfig
}enum_adc_config;

typedef enum{
	adcPortA,
	adcPortB,
	adcPortC,
	adcPortD,
	adcPortE,
	dedicated
}enum_adc_port;

typedef enum{
	adc0,
	adc1
}enum_ADCn;

typedef enum{
	pin0,
	pin1,
	pin2,
	pin3,
	pin4,
	pin5,
	pin6,
	pin7,
	pin8,
	pin9,
	pin10,
	pin11,
	pin12,
	pin13,
	pin14,
	pin15,
	pin16,
	pin17,
	pin18,
	pin19,
	pin20,
	pin21,
	pin22,
	pin23,
	pin24,
	pin25,
	pin26,
	pin27,
	pin28,
	pin29,
	pin30,
	pin31,
	dontCare,
}enum_pinNumber;

typedef enum{
	typeof_uint32_t,
	typeof_float,
	typeof_string,
	typeof_uint8_t,
	typeof_int32_t,
}enum_typeof;

typedef enum_ADCn ADCn;
typedef enum_adc_config ADC_Config;
typedef enum_adc_port ADC_Port;
typedef enum_states state;
typedef enum_extended_state extState;
typedef enum_no_yes_q hasInterrupt;
typedef enum_no_yes_q resourceUsed;
typedef enum_logica logica;
typedef enum_pinNumber pinNumber;
typedef enum_typeof typeOf;
typedef int32_t status_t;


#endif /* FDX_LIBS_TYPEDEF_LIB_H_ */
