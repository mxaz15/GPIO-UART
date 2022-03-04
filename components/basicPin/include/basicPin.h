/*
 * basicPin.h
 *
 *  Created on: 14 jul. 2020
 *      Author: Laptop-Dell
 */

#ifndef BASICPIN_H_
#define BASICPIN_H_

/*DUBUG:
--->Belong to kinetis */
//#include "fsl_gpio.h"
//#include "fsl_port.h"
//#include "fsl_clock.h"
#include "../../components/typedef/include/typedef_lib.h"
#include <stdint.h>
#include <stdbool.h>
#include "driver/gpio.h"


/*THIS FUNCTION BELONG TO kinetis , MUST BE REDEFINE HERE*/


void GPIO_PinWrite(uint32_t pin, uint8_t output);


/*THIS FUNCTION BELONG TO kinetis , MUST BE REDEFINE HERE*/
  inline uint32_t GPIO_PinRead(uint32_t pin);


/*-THIS STRUCT BELONG TO kinetics , SO MUST BE REDIFINE HERE*/
typedef enum _port_interrupt
{


	/*NEW---> DEFINED FOR USING ESP32*/
	kPORT_InterruptLogicZero   		= 0, /*!< Interrupt when logic zero. */
    kPORT_InterruptRisingEdge  		= 1, /*!< Interrupt on rising edge. */
    kPORT_InterruptFallingEdge 		= 2, /*!< Interrupt on falling edge. */
    kPORT_InterruptEitherEdge  		= 3, /*!< Interrupt on either edge. */
    kPORT_InterruptLowLevelTrigger 	= 4, /*!< input low level trigger. */
	kPORT_InterruptHighLevelTrigger = 5, /*!< input low level trigger. */
	kPORT_InterruptGPIO_INTR_MAX

    // kPORT_InterruptLogicZero   = 0x8U, /*!< Interrupt when logic zero. */
    // kPORT_InterruptRisingEdge  = 0x9U, /*!< Interrupt on rising edge. */
    // kPORT_InterruptFallingEdge = 0xAU, /*!< Interrupt on falling edge. */
    // kPORT_InterruptEitherEdge  = 0xBU, /*!< Interrupt on either edge. */
    // kPORT_InterruptLogicOne    = 0xCU, /*!< Interrupt when logic one. */
} port_interrupt_t;

/*-THIS STRUCT BELONG TO kinetis , SO MUST BE REDIFINE HERE*/
typedef enum _gpio_pin_direction
{
    kGPIO_DigitalInput  = 0U, /*!< Set current pin as digital input*/
    kGPIO_DigitalOutput = 1U, /*!< Set current pin as digital output*/
} gpio_pin_direction_t;


/*-THIS STRUCT BELONG TO kinetis , SO MUST BE REDIFINE HERE*/
typedef struct _gpio_pin_config
{
    gpio_pin_direction_t    pinDirection; /*!< GPIO direction, input or output */
    gpio_pull_mode_t        pullMode;
    /* Output configurations; ignore if configured as an input pin */
    uint8_t outputLogic; /*!< Set a default output logic, which has no use in input */
} gpio_pin_config_t;


/* ESTRUCTURA DE IRQ DEL PIN */
typedef struct pin_phy_IRQ{
	//PORT_Type *Port_Pin;					//puerto
	//IRQn_Type IRQ_type;					//numero de interrupcion en el vector
	//port_interrupt_t interrupt_cond;		//interrupt_cond: condición que genera la interrupcion
	gpio_int_type_t interrupt_cond; 
	uint64_t counter;						//variable para contar las entradas a la interrupcion
	uint64_t timeOnInterrupt;				//toma el timepo de systema cuando interrumpe
	bool IRQflag;							//flag que indica que hay que atender información de la IRQ
}st_pin_phy_IRQ;
/*******************************/

/* ESTRUCTURA FISICA DEL PIN */
typedef struct pin_phy{
	gpio_pin_config_t pinConfig;	//estructura de pin
	//GPIO_Type *GPIO_Pin;			//puerto del pin----> Belong to kinetis 
	pinNumber numberPin;			//numero del pin
	uint32_t listPlace;				//lugar en la lista enlazada de pines
	st_pin_phy_IRQ IRQ_pin;			//interrupcion del pin
	state actualState;				//estado actual del pin, teniendo en cuenta la logica que tiene
	uint32_t highTime;				//cuenta el tiempo de alto del pin
	uint32_t lowTime;				//cuenta el tiempo de bajo del pin
	uint32_t highTimePulse;			//variable que guarda el tiempo en alto del pin
	uint32_t lowTimePulse;			//variable que guarda el tiempo en bajo del pin
	hasInterrupt hasIRQ;			//tiene interrupcion o no
	logica	logic;					//logica del pin, positiva o negativa
	//clock_ip_name_t clockName;		//clock name del puerto para activar el clock---> belong to kinetis 
}st_pin_phy;
/*****************************/

/* ESTRUCTURA DE CONFIGRUACION BASICA DEL PIN  */
/* Debe llamarse desde digital_inputs_config.c */
typedef struct pin_config{
	gpio_pin_direction_t pin_direction;	//direccion del pin, input u output
	enum_gpio enum_GPIO;				//enumaracion del gpio donde esta el pin
	pinNumber numberPin;				//nuemro de pin dentro del puerto
	//port_interrupt_t interrupt_cond;	//condicion del la interupcion, si no tiene hay una condicion para eso
	gpio_int_type_t interrupt_cond;

	hasInterrupt hasIRQ;				//tiene interrupcion o no
	logica	logic;						//logica del pin
	state initState;					//estado inicial como arranca el pin
	gpio_pull_mode_t pullMode;

}st_pin_config;
/**********************************************/

/* FUNCIONES BASICAS DEL PIN */
typedef struct pin_functions{
	state (*init)(st_pin_phy *, st_pin_config *); 	//funcion de inicializacion
	state (*read)(st_pin_phy *);					//funcion para leer el estado del pin
	uint32_t (*irqCfg)(st_pin_phy *);
	state (*write)(st_pin_phy *, uint8_t);			//funcion para escribir el estado del pin
}st_pin_functions;
/**************************/

/* ESTRUCTURA DE LISTA PARA PUERTOS */
typedef struct pinInfoList{
	st_pin_phy *prev;	//puntero al pin previo instalado en la lista
	st_pin_phy *this;	//puntero a este pin
	st_pin_phy *next;	//puntero al proximo pin instalado en la lista
}st_pin_list;
/***********************************/
/* ESTRUCTURA DE LISTA POR PUERTO */
typedef struct portInfoList{
	st_pin_list pin_list[32];	//array con 32 listas (uno por cada pin posibles)
	uint32_t index;				//indice de ocupacion
}st_portInfoList;

/* ESTRUCTURA DE PIN */
typedef struct pin{
	st_pin_config *pin_config;	//puntero a configuracion basica del pin. Debe ser instalada en digital_inputs_config.c
	st_pin_phy pin_phy;			//estructuta fisica del pin
	st_pin_functions pin_func;	//estructura de funciones basicas de pines. deben ser instaladas dentro de una funcion init
}st_pin;
/***********************/

typedef struct dig_input{
	st_pin *pin;
}st_dig_input;

state basicPin_Init2(st_pin *this);
void basicPin_SetSysTime(uint64_t *);
void basicPin_installFunctions(st_pin *);
uint32_t basicPin_InterruptConfig(st_pin_phy *);
state basicPin_Read(st_pin_phy *);
state basicPin_Write(st_pin_phy *, uint8_t);
state basicPin_Init(st_pin_phy *, st_pin_config *);
uint32_t basicPin_ListInstall(st_pin_phy *, st_pin_config *);



/*NEW----*/
//void GPIO_PinInit(uint32_t pin, const gpio_pin_config_t *config);

/*newnew*/
// GPIO_PinInit(uint32_t pin, st_pin_phy *this, const gpio_pin_config_t *config );
/*new 3*/
void GPIO_PinInit(uint32_t pin,  uint32_t interrupt_cond, const gpio_pin_config_t *config );


#endif /* BASICPIN_H_ */
