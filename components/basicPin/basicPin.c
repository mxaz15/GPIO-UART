// /*
//  * basicPin.c
//  *
//  *  Created on: 14 jul. 2020
//  *      Author: Laptop-Dell
//  */

 #include "basicPin.h"


st_portInfoList PortList[enum_gpioE + 1]; //Arreglo de lista de informacion para interrupciones

uint64_t *SysTime;

void basicPin_SetSysTime(uint64_t *sysTime){
	SysTime = sysTime;
}

/* HANDLERS DE INTERRUPCION DE PUERTOS */
/* Lo que se hace en estos handles es detectar cual es el pin de la interrupcion y sumar en
 * el contador y actualizar el flag para procesar luego con mayor tiempo en el proceso principal
 *
 * */


// void PORTA_IRQHandler (void){
// 	uint32_t interruptFlag, i=0;

// 	interruptFlag = GPIO_PortGetInterruptFlags(GPIOA);//busca los flags de interrupcion del puerto
// 	while(PortList[enum_gpioA].pin_list[i].this){	//busca elemento por elemento hasta llegar el final de la lista (NULL)
// 		if(PortList[enum_gpioA].pin_list[i].this->IRQ_pin.Port_Pin == PORTA){//se aseura que sea el puerto correcto
// 			if(interruptFlag & (1U << PortList[enum_gpioA].pin_list[i].this->numberPin)){//verifica que el pin de la lista sea el causante de la IRQ
// 				if(GPIO_PinRead(PortList[enum_gpioA].pin_list[i].this->GPIO_Pin, PortList[enum_gpioA].pin_list[i].this->numberPin)){
// 					PortList[enum_gpioA].pin_list[i].this->IRQ_pin.counter++;
// 					if(PortList[enum_gpioA].pin_list[i].this->logic){
// 						PortList[enum_gpioA].pin_list[i].this->actualState = on_state;
// 						PortList[enum_gpioA].pin_list[i].this->lowTimePulse = *SysTime - PortList[enum_gpioA].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}else{
// 						PortList[enum_gpioA].pin_list[i].this->actualState = off_state;
// 						PortList[enum_gpioA].pin_list[i].this->highTimePulse = *SysTime - PortList[enum_gpioA].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}
// 				}else{
// 					PortList[enum_gpioA].pin_list[i].this->IRQ_pin.counter++;
// 					if(PortList[enum_gpioA].pin_list[i].this->logic){
// 						PortList[enum_gpioA].pin_list[i].this->actualState = off_state;
// 						PortList[enum_gpioA].pin_list[i].this->highTimePulse = *SysTime - PortList[enum_gpioA].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}else{
// 						PortList[enum_gpioA].pin_list[i].this->actualState = on_state;
// 						PortList[enum_gpioA].pin_list[i].this->lowTimePulse = *SysTime - PortList[enum_gpioA].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}
// 				}
// 				PortList[enum_gpioA].pin_list[i].this->IRQ_pin.IRQflag = true;
// 				PortList[enum_gpioA].pin_list[i].this->IRQ_pin.timeOnInterrupt = *SysTime;//tomo el tiempo de systema
// 				GPIO_PortClearInterruptFlags(PortList[enum_gpioA].pin_list[i].this->GPIO_Pin, 1U << PortList[enum_gpioA].pin_list[i].this->numberPin);
// 				break;
// 			}
// 		}
// 		i++;//aumente el indice de recorrido por la lista
// 	}
// }

// void PORTB_IRQHandler (void){
// 	uint32_t interruptFlag, i=0;

// 	interruptFlag = GPIO_PortGetInterruptFlags(GPIOB);
// 	while(PortList[enum_gpioB].pin_list[i].this){
// 		if(PortList[enum_gpioB].pin_list[i].this->IRQ_pin.Port_Pin == PORTB){
// 			if(interruptFlag & (1U << PortList[enum_gpioB].pin_list[i].this->numberPin)){
// 				if(GPIO_PinRead(PortList[enum_gpioB].pin_list[i].this->GPIO_Pin, PortList[enum_gpioB].pin_list[i].this->numberPin)){
// 					PortList[enum_gpioB].pin_list[i].this->IRQ_pin.counter++;
// 					if(PortList[enum_gpioB].pin_list[i].this->logic){
// 						PortList[enum_gpioB].pin_list[i].this->actualState = on_state;
// 						PortList[enum_gpioB].pin_list[i].this->lowTimePulse = *SysTime - PortList[enum_gpioB].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}else{
// 						PortList[enum_gpioB].pin_list[i].this->actualState = off_state;
// 						PortList[enum_gpioB].pin_list[i].this->highTimePulse = *SysTime - PortList[enum_gpioB].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}
// 				}else{
// 					PortList[enum_gpioB].pin_list[i].this->IRQ_pin.counter++;
// 					if(PortList[enum_gpioB].pin_list[i].this->logic){
// 						PortList[enum_gpioB].pin_list[i].this->actualState = off_state;
// 						PortList[enum_gpioB].pin_list[i].this->highTimePulse = *SysTime - PortList[enum_gpioB].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}else{
// 						PortList[enum_gpioB].pin_list[i].this->actualState = on_state;
// 						PortList[enum_gpioB].pin_list[i].this->lowTimePulse = *SysTime - PortList[enum_gpioB].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}
// 				}
// 				PortList[enum_gpioB].pin_list[i].this->IRQ_pin.IRQflag = true;
// 				PortList[enum_gpioB].pin_list[i].this->IRQ_pin.timeOnInterrupt = *SysTime;//tomo el tiempo de systema
// 				GPIO_PortClearInterruptFlags(PortList[enum_gpioB].pin_list[i].this->GPIO_Pin, 1U << PortList[enum_gpioB].pin_list[i].this->numberPin);
// 				break;
// 			}
// 		}
// 		i++;
// 	}
// }

// void PORTC_IRQHandler (void){
// 	uint32_t interruptFlag, i=0;

// 	interruptFlag = GPIO_PortGetInterruptFlags(GPIOC);
// 	while(PortList[enum_gpioC].pin_list[i].this){
// 		if(PortList[enum_gpioC].pin_list[i].this->IRQ_pin.Port_Pin == PORTC){
// 			if(interruptFlag & (1U << PortList[enum_gpioC].pin_list[i].this->numberPin)){
// 				if(GPIO_PinRead(PortList[enum_gpioC].pin_list[i].this->GPIO_Pin, PortList[enum_gpioC].pin_list[i].this->numberPin)){
// 					PortList[enum_gpioC].pin_list[i].this->IRQ_pin.counter++;
// 					if(PortList[enum_gpioC].pin_list[i].this->logic){
// 						PortList[enum_gpioC].pin_list[i].this->actualState = on_state;
// 						PortList[enum_gpioC].pin_list[i].this->lowTimePulse = *SysTime - PortList[enum_gpioC].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}else{
// 						PortList[enum_gpioC].pin_list[i].this->actualState = off_state;
// 						PortList[enum_gpioC].pin_list[i].this->highTimePulse = *SysTime - PortList[enum_gpioC].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}
// 				}else{
// 					PortList[enum_gpioC].pin_list[i].this->IRQ_pin.counter++;
// 					if(PortList[enum_gpioC].pin_list[i].this->logic){
// 						PortList[enum_gpioC].pin_list[i].this->actualState = off_state;
// 						PortList[enum_gpioC].pin_list[i].this->highTimePulse = *SysTime - PortList[enum_gpioC].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}else{
// 						PortList[enum_gpioC].pin_list[i].this->actualState = on_state;
// 						PortList[enum_gpioC].pin_list[i].this->lowTimePulse = *SysTime - PortList[enum_gpioC].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}
// 				}
// 				PortList[enum_gpioC].pin_list[i].this->IRQ_pin.IRQflag = true;
// 				PortList[enum_gpioC].pin_list[i].this->IRQ_pin.timeOnInterrupt = *SysTime;//tomo el tiempo de systema
// 				GPIO_PortClearInterruptFlags(PortList[enum_gpioC].pin_list[i].this->GPIO_Pin, 1U << PortList[enum_gpioC].pin_list[i].this->numberPin);
// 				break;
// 			}
// 		}
// 		i++;
// 	}

// }

// void PORTD_IRQHandler (void){
// 	uint32_t interruptFlag, i=0;

// 	interruptFlag = GPIO_PortGetInterruptFlags(GPIOD);
// 	while(PortList[enum_gpioD].pin_list[i].this){
// 		if(PortList[enum_gpioD].pin_list[i].this->IRQ_pin.Port_Pin == PORTD){
// 			if(interruptFlag & (1U << PortList[enum_gpioD].pin_list[i].this->numberPin)){
// 				if(GPIO_PinRead(PortList[enum_gpioD].pin_list[i].this->GPIO_Pin, PortList[enum_gpioD].pin_list[i].this->numberPin)){
// 					PortList[enum_gpioD].pin_list[i].this->IRQ_pin.counter++;
// 					if(PortList[enum_gpioD].pin_list[i].this->logic){
// 						PortList[enum_gpioD].pin_list[i].this->actualState = on_state;
// 						PortList[enum_gpioD].pin_list[i].this->lowTimePulse = *SysTime - PortList[enum_gpioD].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}else{
// 						PortList[enum_gpioD].pin_list[i].this->actualState = off_state;
// 						PortList[enum_gpioD].pin_list[i].this->highTimePulse = *SysTime - PortList[enum_gpioD].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}
// 				}else{
// 					PortList[enum_gpioD].pin_list[i].this->IRQ_pin.counter++;
// 					if(PortList[enum_gpioD].pin_list[i].this->logic){
// 						PortList[enum_gpioD].pin_list[i].this->actualState = off_state;
// 						PortList[enum_gpioD].pin_list[i].this->highTimePulse = *SysTime - PortList[enum_gpioD].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}else{
// 						PortList[enum_gpioD].pin_list[i].this->actualState = on_state;
// 						PortList[enum_gpioD].pin_list[i].this->lowTimePulse = *SysTime - PortList[enum_gpioD].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}
// 				}
// 				PortList[enum_gpioD].pin_list[i].this->IRQ_pin.IRQflag = true;
// 				PortList[enum_gpioD].pin_list[i].this->IRQ_pin.timeOnInterrupt = *SysTime;//tomo el tiempo de systema
// 				GPIO_PortClearInterruptFlags(PortList[enum_gpioD].pin_list[i].this->GPIO_Pin, 1U << PortList[enum_gpioD].pin_list[i].this->numberPin);
// 				break;
// 			}
// 		}
// 		i++;
// 	}
// }
// #ifdef GPIOE
// void PORTE_IRQHandler (void){
// 	uint32_t interruptFlag, i=0;

// 	interruptFlag = GPIO_PortGetInterruptFlags(GPIOE);
// 	while(PortList[enum_gpioE].pin_list[i].this){
// 		if(PortList[enum_gpioE].pin_list[i].this->IRQ_pin.Port_Pin == PORTE){
// 			if(interruptFlag & (1U << PortList[enum_gpioE].pin_list[i].this->numberPin)){
// 				if(GPIO_PinRead(PortList[enum_gpioE].pin_list[i].this->GPIO_Pin, PortList[enum_gpioE].pin_list[i].this->numberPin)){
// 					PortList[enum_gpioE].pin_list[i].this->IRQ_pin.counter++;
// 					if(PortList[enum_gpioE].pin_list[i].this->logic){
// 						PortList[enum_gpioE].pin_list[i].this->actualState = on_state;
// 						PortList[enum_gpioE].pin_list[i].this->lowTimePulse = *SysTime - PortList[enum_gpioE].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}else{
// 						PortList[enum_gpioE].pin_list[i].this->actualState = off_state;
// 						PortList[enum_gpioE].pin_list[i].this->highTimePulse = *SysTime - PortList[enum_gpioE].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}
// 				}else{
// 					PortList[enum_gpioE].pin_list[i].this->IRQ_pin.counter++;
// 					if(PortList[enum_gpioE].pin_list[i].this->logic){
// 						PortList[enum_gpioE].pin_list[i].this->actualState = off_state;
// 						PortList[enum_gpioE].pin_list[i].this->highTimePulse = *SysTime - PortList[enum_gpioE].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}else{
// 						PortList[enum_gpioE].pin_list[i].this->actualState = on_state;
// 						PortList[enum_gpioE].pin_list[i].this->lowTimePulse = *SysTime - PortList[enum_gpioE].pin_list[i].this->IRQ_pin.timeOnInterrupt;
// 					}
// 				}
// 				PortList[enum_gpioE].pin_list[i].this->IRQ_pin.IRQflag = true;
// 				PortList[enum_gpioE].pin_list[i].this->IRQ_pin.timeOnInterrupt = *SysTime;//tomo el tiempo de systema
// 				GPIO_PortClearInterruptFlags(PortList[enum_gpioE].pin_list[i].this->GPIO_Pin, 1U << PortList[enum_gpioE].pin_list[i].this->numberPin);
// 				break;
// 			}
// 		}
// 		i++;
// 	}
// }
// #endif






// uint32_t basicPin_InterruptConfig(st_pin_phy *this){
// 	DisableIRQ(this->IRQ_pin.IRQ_type);
// 	PORT_SetPinInterruptConfig(this->IRQ_pin.Port_Pin, this->numberPin, this->IRQ_pin.interrupt_cond);
// 	EnableIRQ(this->IRQ_pin.IRQ_type);
// 	return 0;
// }



/********************************************************************************************
 * funcion: basicPin_Read
 * param:
 * 			-st_pin_phy *this: puntero a estructura fisica del pin
 * Descripcion:
 * 			Esta funcion lee el estado del pin apuntado por *this.
 * Devuelve:
 * 			Estado actual del pin teniendo en cuenta la logica instalada
 *
 * ******************************************************************************************/
state basicPin_Read(st_pin_phy *this){
	//state actualState = GPIO_PinRead(this->GPIO_Pin, this->numberPin);
	state actualState = GPIO_PinRead(this->numberPin);
	if(!this->logic){
		actualState = !actualState;
	}
	return actualState;//lee directo el valor del pin
	}

//New_define
static inline uint32_t GPIO_PinRead(uint32_t pin){
    return (uint32_t)gpio_get_level( (gpio_num_t)pin);
}

/********************************************************************************************
 * funcion: basicPin_Write
 * param:
 * 			-st_pin_phy *this: puntero a estructura fisica del pin
 * 			-uint8_t NewState: nuevo estado del pin
 * Descripcion:
 * 			Esta funcion escribe el pin con el estado NewState. Tiene en cuenta la logica del
 * 			fisica del pin.
 * Devuelve:
 * 			Estado actual del pin teniendo en cuenta la logica instalada.
 *
 * ******************************************************************************************/
state basicPin_Write(st_pin_phy *this, uint8_t newState){
	if(!this->logic){
		newState = !newState;
	}
	GPIO_PinWrite(this->numberPin, newState);//coloca el estado en el pin
	return basicPin_Read(this);//actualiza y confirma el estado del pin con una lectura
}


//NEW_DEFINITION
void GPIO_PinWrite(uint32_t pin, uint8_t output)
{
    gpio_set_level( (uint32_t)pin, output);
}

// /********************************************************************************************
//  * funcion: basicPin_installFunctions
//  * param:
//  * 			-st_pin_phy *this: puntero a estructura fisica del pin
//  * Descripcion:
//  * 			Esta funcion instala las funciones báscias del pin
//  * Devuelve:
//  * 			Nada
//  *
//  * ******************************************************************************************/
// void basicPin_installFunctions(st_pin *this){
// 	this->pin_func.init = basicPin_Init;
// 	this->pin_func.read = basicPin_Read;
// 	this->pin_func.write = basicPin_Write;
// 	this->pin_func.irqCfg = basicPin_InterruptConfig;
// }

// /********************************************************************************************
//  * funcion: basicPin_ParamsInstall
//  * param:
//  * 			-st_pin_phy *this: puntero a estructura fisica del pin
//  * 			-st_pin_config *config: puntero a configuración basica del pin
//  * Descripcion:
//  * 			Esta funcion instala los parametros configurados en *config en las estructuras
//  * 			internas de *this
//  * Devuelve:
//  * 			devuelve el estado de la operación. En general es 0
//  *
//  * ******************************************************************************************/
// uint32_t basicPin_ParamsInstall(st_pin_phy *this, st_pin_config *config){
// 	this->actualState = config->initState;
// 	this->logic = config->logic;
// 	this->hasIRQ = config->hasIRQ;
// 	this->pinConfig.pinDirection = config->pin_direction;
// 	this->numberPin = config->numberPin;
// 	this->IRQ_pin.interrupt_cond = config->interrupt_cond;
// 	this->listPlace = 0;
// 	this->highTimePulse = 0;
// 	this->lowTimePulse = 0;
// 	this->IRQ_pin.counter = 0;
// 	this->IRQ_pin.timeOnInterrupt = 0;
// 	this->IRQ_pin.IRQflag = false;
// 	if(!this->logic){
// 		this->pinConfig.outputLogic = !config->initState;
// 	}else{
// 		this->pinConfig.outputLogic = config->initState;
// 	}
// 	switch(config->enum_GPIO){

// 	case enum_gpioA:
// 		this->GPIO_Pin = GPIOA;
// 		this->IRQ_pin.Port_Pin = PORTA;
// 		this->IRQ_pin.IRQ_type = PORTA_IRQn;
// 		this->clockName = kCLOCK_PortA;
// 		break;
// 	case enum_gpioB:
// 		this->GPIO_Pin = GPIOB;
// 		this->IRQ_pin.Port_Pin = PORTB;
// 		this->IRQ_pin.IRQ_type = PORTB_IRQn;
// 		this->clockName = kCLOCK_PortB;
// 		break;
// 	case enum_gpioC:
// 		this->GPIO_Pin = GPIOC;
// 		this->IRQ_pin.Port_Pin = PORTC;
// 		this->IRQ_pin.IRQ_type = PORTC_IRQn;
// 		this->clockName = kCLOCK_PortC;
// 		break;
// 	case enum_gpioD:
// 		this->GPIO_Pin = GPIOD;
// 		this->IRQ_pin.Port_Pin = PORTD;
// 		this->IRQ_pin.IRQ_type = PORTD_IRQn;
// 		this->clockName = kCLOCK_PortD;
// 		break;
// 	case enum_gpioE:
// 		this->GPIO_Pin = GPIOE;
// 		this->IRQ_pin.Port_Pin = PORTE;
// 		this->IRQ_pin.IRQ_type = PORTE_IRQn;
// 		this->clockName = kCLOCK_PortE;
// 		break;
// 	default:
// 		break;
// 	}
// 	return 0;
// }

// /********************************************************************************************
//  * funcion: basicPin_ListInstall
//  * param:
//  * 			-st_pin_phy *this: puntero a estructura fisica del pin
//  * 			-st_pin_config *config: puntero a configuración basica del pin
//  * Descripcion:
//  * 			Esta funcion installa el pin en una lista para poder procesar la interrupción de forma
//  * 			eficiente. Hay una lista por cada puerto que el micro tiene. La funcion instala
//  * 			segun la configuración *config
//  * Devuelve:
//  * 			Estado de la funcion. En general es 0.
//  *
//  * ******************************************************************************************/
// uint32_t basicPin_ListInstall(st_pin_phy *this, st_pin_config *config){
// 	if(PortList[config->enum_GPIO].index){
// 		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index - 1].next = this;
// 		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index].prev = PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index - 1].next;
// 		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index].this = this;
// 		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index].next = NULL;
// 		this->listPlace = PortList[config->enum_GPIO].index;
// 		PortList[config->enum_GPIO].index++;
// 	}else{
// 		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index].prev = NULL;
// 		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index].this = this;
// 		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index].next = NULL;
// 		this->listPlace = PortList[config->enum_GPIO].index;
// 		PortList[config->enum_GPIO].index++;
// 	}
// 	return 0;
// }

// /********************************************************************************************
//  * funcion: basicPin_Init
//  * param:
//  * 			-st_pin_phy *this: puntero a estructura fÍsica del pin
//  * 			-st_pin_config *config: puntero a configuración basica del pin
//  * Descripcion:
//  * 			Instala la configuración del pin *config en el pin fisico *this
//  * Devuelve:
//  * 			Estado actual del pin.
//  *
//  * ******************************************************************************************/
// state basicPin_Init(st_pin_phy *this, st_pin_config *config){
// 	basicPin_ParamsInstall(this, config);	//instala los parametros del pin fisico
// 	basicPin_ListInstall(this, config);		//instala el pin en la lista
// 	CLOCK_EnableClock(this->clockName);		//habilita el clock al puerto
// 	PORT_SetPinMux(this->IRQ_pin.Port_Pin, this->numberPin, kPORT_MuxAsGpio); //configura el pin como GPIO
// 	if(config->hasIRQ){	//intala la interrupcion si fue configurada en *config
// 		basicPin_InterruptConfig(this);//se instala la interrupcion
// 	}
// 	GPIO_PinInit(this->GPIO_Pin, this->numberPin, &this->pinConfig);//inicia el pin
// 	return basicPin_Read(this);//devuelve el estado del pin
// }

// state basicPin_Init2(st_pin *this){
// 	basicPin_installFunctions(this);
// 	basicPin_ParamsInstall(&this->pin_phy, this->pin_config);	//instala los parametros del pin fisico
// 	basicPin_ListInstall(&this->pin_phy, this->pin_config);		//instala el pin en la lista
// 	CLOCK_EnableClock(this->pin_phy.clockName);		//habilita el clock al puerto
// 	PORT_SetPinMux(this->pin_phy.IRQ_pin.Port_Pin, this->pin_phy.numberPin, kPORT_MuxAsGpio); //configura el pin como GPIO
// 	if(this->pin_config->hasIRQ){	//intala la interrupcion si fue configurada en *config
// 		basicPin_InterruptConfig(&this->pin_phy);//se instala la interrupcion
// 	}
// 	GPIO_PinInit(this->pin_phy.GPIO_Pin, this->pin_phy.numberPin, &this->pin_phy.pinConfig);//inicia el pin
// 	return this->pin_phy.actualState = basicPin_Read(&this->pin_phy);//devuelve el estado del pin
// }



