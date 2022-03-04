// /*
//  * basicPin.c
//  *
//  *  Created on: 14 jul. 2020
//  *      Author: Laptop-Dell
//  */

 #include "basicPin.h"


// st_portInfoList PortList[enum_gpioE + 1]; //Arreglo de lista de informacion para interrupciones
st_portInfoList PortList;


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
  inline uint32_t GPIO_PinRead(uint32_t pin){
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

/********************************************************************************************
 * funcion: basicPin_installFunctions
 * param:
 * 			-st_pin_phy *this: puntero a estructura fisica del pin
 * Descripcion:
 * 			Esta funcion instala las funciones báscias del pin
 * Devuelve:
 * 			Nada
 *
 * ******************************************************************************************/
void basicPin_installFunctions(st_pin *this){
	this->pin_func.init = basicPin_Init;
	this->pin_func.read = basicPin_Read;
	this->pin_func.write = basicPin_Write;
	// this->pin_func.irqCfg = basicPin_InterruptConfig;
}

/********************************************************************************************
 * funcion: basicPin_ParamsInstall
 * param:
 * 			-st_pin_phy *this: puntero a estructura fisica del pin
 * 			-st_pin_config *config: puntero a configuración basica del pin
 * Descripcion:
 * 			Esta funcion instala los parametros configurados en *config en las estructuras
 * 			internas de *this
 * Devuelve:
 * 			devuelve el estado de la operación. En general es 0
 *
 * ******************************************************************************************/
uint32_t basicPin_ParamsInstall(st_pin_phy *this, st_pin_config *config){
	this->actualState = config->initState;
	this->logic = config->logic;
	this->hasIRQ = config->hasIRQ;
	this->numberPin = config->numberPin;
	this->IRQ_pin.interrupt_cond = config->interrupt_cond;
	this->listPlace = 0;
	this->highTimePulse = 0;
	this->lowTimePulse = 0;
	this->IRQ_pin.counter = 0;
	this->IRQ_pin.timeOnInterrupt = 0;
	this->IRQ_pin.IRQflag = false;
	this->pinConfig.pinDirection = config->pin_direction;
	this->pinConfig.pullMode = config->pullMode;
	if(!this->logic){
		this->pinConfig.outputLogic = !config->initState;
	}else{
		this->pinConfig.outputLogic = config->initState;
	}
	// switch(config->enum_GPIO){

	// case enum_gpioA:
	// 	this->GPIO_Pin = GPIOA;
	// 	this->IRQ_pin.Port_Pin = PORTA;
	// 	this->IRQ_pin.IRQ_type = PORTA_IRQn;
	// 	this->clockName = kCLOCK_PortA;
	// 	break;
	// case enum_gpioB:
	// 	this->GPIO_Pin = GPIOB;
	// 	this->IRQ_pin.Port_Pin = PORTB;
	// 	this->IRQ_pin.IRQ_type = PORTB_IRQn;
	// 	this->clockName = kCLOCK_PortB;
	// 	break;
	// case enum_gpioC:
	// 	this->GPIO_Pin = GPIOC;
	// 	this->IRQ_pin.Port_Pin = PORTC;
	// 	this->IRQ_pin.IRQ_type = PORTC_IRQn;
	// 	this->clockName = kCLOCK_PortC;
	// 	break;
	// case enum_gpioD:
	// 	this->GPIO_Pin = GPIOD;
	// 	this->IRQ_pin.Port_Pin = PORTD;
	// 	this->IRQ_pin.IRQ_type = PORTD_IRQn;
	// 	this->clockName = kCLOCK_PortD;
	// 	break;
	// case enum_gpioE:
	// 	this->GPIO_Pin = GPIOE;
	// 	this->IRQ_pin.Port_Pin = PORTE;
	// 	this->IRQ_pin.IRQ_type = PORTE_IRQn;
	// 	this->clockName = kCLOCK_PortE;
	// 	break;
	// default:
	// 	break;
	// }
	return 0;
}

/********************************************************************************************
 * funcion: basicPin_ListInstall
 * param:
 * 			-st_pin_phy *this: puntero a estructura fisica del pin
 * 			-st_pin_config *config: puntero a configuración basica del pin
 * Descripcion:
 * 			Esta funcion installa el pin en una lista para poder procesar la interrupción de forma
 * 			eficiente. Hay una lista por cada puerto que el micro tiene. La funcion instala
 * 			segun la configuración *config
 * Devuelve:
 * 			Estado de la funcion. En general es 0.
 *
 * ******************************************************************************************/
uint32_t basicPin_ListInstall(st_pin_phy *this, st_pin_config *config){
	/*
	if(PortList[config->enum_GPIO].index){
		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index - 1].next = this;
		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index].prev = PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index - 1].next;
		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index].this = this;
		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index].next = NULL;
		this->listPlace = PortList[config->enum_GPIO].index;
		PortList[config->enum_GPIO].index++;
	}else{
		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index].prev = NULL;
		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index].this = this;
		PortList[config->enum_GPIO].pin_list[PortList[config->enum_GPIO].index].next = NULL;
		this->listPlace = PortList[config->enum_GPIO].index;
		PortList[config->enum_GPIO].index++;
	}
	*/

	//___________________ESP32_IDF__COMENTAR_LO_DE_ARRIBA_UNA_VEZ_TERMINADO________
	if(PortList.index)
	{
		PortList.pin_list[PortList.index - 1].next = this;
		PortList.pin_list[PortList.index].prev = PortList.pin_list[PortList.index - 1].next;
		PortList.pin_list[PortList.index].this = this;
		PortList.pin_list[PortList.index].next = NULL;
		this->listPlace = PortList.index;
		PortList.index++;
	}else{
		PortList.pin_list[PortList.index].prev = NULL;
		PortList.pin_list[PortList.index].this = this;
		PortList.pin_list[PortList.index].next = NULL;
		this->listPlace = PortList.index;
		PortList.index++;
	}
	//___________________ESP32_IDF_________________________________________________

	return 0;
}

/********************************************************************************************
 * funcion: basicPin_Init
 * param:
 * 			-st_pin_phy *this: puntero a estructura fÍsica del pin
 * 			-st_pin_config *config: puntero a configuración basica del pin
 * Descripcion:
 * 			Instala la configuración del pin *config en el pin fisico *this
 * Devuelve:
 * 			Estado actual del pin.
 *
 * ******************************************************************************************/
state basicPin_Init(st_pin_phy *this, st_pin_config *config)
{
	basicPin_ParamsInstall(this, config);	//instala los parametros del pin fisico
	basicPin_ListInstall(this, config);		//instala el pin en la lista
	//CLOCK_EnableClock(this->clockName);		//habilita el clock al puerto
	//PORT_SetPinMux(this->IRQ_pin.Port_Pin, this->numberPin, kPORT_MuxAsGpio); //configura el pin como GPIO
	// if(config->hasIRQ){	//intala la interrupcion si fue configurada en *config
	// 	basicPin_InterruptConfig(this);//se instala la interrupcion
	// }
	// GPIO_PinInit(this->GPIO_Pin, this->numberPin, &this->pinConfig);//inicia el pin
	// GPIO_PinInit(this->numberPin, &this->pinConfig);//inicia el pin

	
	//GPIO_PinInit(this->numberPin, &this,&this->pinConfig );//inicia el pin

	/*new 3*/
	GPIO_PinInit(this->numberPin, this->IRQ_pin.interrupt_cond, &this->pinConfig );//inicia el pin


	return basicPin_Read(this);//devuelve el estado del pin
}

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





/*NEW----> GPIO_init*/

// void GPIO_PinInit(uint32_t pin, const gpio_pin_config_t *config)
// {
//     assert(NULL != config);

//     if (config->pinDirection == kGPIO_DigitalInput)
//     {
//         //base->PDDR &= ~(u32flag << pin);                          		kinetics
//         // gpio_set_direction( (gpio_num_t)pin, GPIO_MODE_DEF_INPUT);          //ESP32
//         // gpio_set_pull_mode( (gpio_num_t)pin, config->pullMode);             //ESP32


// 	/*__________GPIO CONFIGU_________*/
//     //zero-initialize the config structure.
//     gpio_config_t io_conf = {};
//     //disable interrupt
//     // io_conf.intr_type = GPIO_INTR_DISABLE;
//     //set as output mode
//     io_conf.mode = GPIO_MODE_INPUT;
//     //bit mask of the pins that you want to set,e.g.GPIO4
//     io_conf.pin_bit_mask =  ((1ULL<<pin));
//     //disable pull-down mode
//     io_conf.pull_down_en = 1; 
//     //disable pull-up mode
//     io_conf.pull_up_en = (config->pullMode);
//     //configure GPIO with the given settings
//     gpio_config(&io_conf);
// 	//start gpio task
// 	printf("configure como salida\n");
//     }
//     }
//     else
//     {
//         //GPIO_PinWrite(base, pin, config->outputLogic);            kinetics
//         //base->PDDR |= (u32flag << pin);                           kinetics
// 		// gpio_set_direction( (gpio_num_t)pin, GPIO_MODE_DEF_OUTPUT);         //ESP32
//         // gpio_set_level( (gpio_num_t)pin, config->outputLogic);              //ESP32


// 	/*__________GPIO CONFIGU_________*/
//     //zero-initialize the config structure.
//     gpio_config_t io_conf = {};
//     //disable interrupt
//     // io_conf.intr_type = GPIO_INTR_DISABLE;
//     //set as output mode
//     io_conf.mode = GPIO_MODE_OUTPUT;
//     //bit mask of the pins that you want to set,e.g.GPIO4
//     io_conf.pin_bit_mask =  ((1ULL<<pin));
//     //disable pull-down mode due is an output
//     io_conf.pull_down_en = 0; 
//     //disable pull-up mode
//     io_conf.pull_up_en = (config->pullMode);
//     //configure GPIO with the given settings
//     gpio_config(&io_conf);
// 	//start gpio task
// 	printf("configure como salida\n");
//     }
// }



// /*newnew*/
// void GPIO_PinInit(uint32_t pin,  st_pin_phy *this, const gpio_pin_config_t *config )
// {
//     assert(NULL != config);

//     if (config->pinDirection == kGPIO_DigitalInput)
//     {
//         //base->PDDR &= ~(u32flag << pin);                          		kinetics
//         // gpio_set_direction( (gpio_num_t)pin, GPIO_MODE_DEF_INPUT);          //ESP32
//         // gpio_set_pull_mode( (gpio_num_t)pin, config->pullMode);             //ESP32


// 		/*__________GPIO CONFIGU_________*/
// 		//zero-initialize the config structure.
// 		gpio_config_t io_conf = {};
// 		//anable or disable interrupt
// 		if(this->hasIRQ)
// 			{
// 			io_conf.intr_type = (this->IRQ_pin.interrupt_cond);
// 			printf("configure con interrup\nTipo %d\n",(this->IRQ_pin.interrupt_cond));
// 			}
// 			else
// 			{
// 				io_conf.intr_type =GPIO_INTR_DISABLE;
// 				printf("configure SIN interrup\n");
// 			}
// 		//set as output mode
// 		io_conf.mode = GPIO_MODE_INPUT;
// 		//bit mask of the pins that you want to set,e.g.GPIO4
// 		io_conf.pin_bit_mask =  ((1ULL<<pin));
// 		//disable pull-down mode
// 		io_conf.pull_down_en = 1; 
// 		//disable pull-up mode
// 		io_conf.pull_up_en = (config->pullMode);
// 		//configure GPIO with the given settings
// 		gpio_config(&io_conf);
// 		//start gpio task

// 		printf("configure como entrada\n");
//     }

    
//     else
//     {
//         //GPIO_PinWrite(base, pin, config->outputLogic);            kinetics
//         //base->PDDR |= (u32flag << pin);                           kinetics
// 		// gpio_set_direction( (gpio_num_t)pin, GPIO_MODE_DEF_OUTPUT);         //ESP32
//         // gpio_set_level( (gpio_num_t)pin, config->outputLogic);              //ESP32


// 	/*__________GPIO CONFIGU_________*/
//     //zero-initialize the config structure.
//     gpio_config_t io_conf = {};
//     //disable interrupt
//     // io_conf.intr_type = GPIO_INTR_DISABLE;
//     //set as output mode
//     io_conf.mode = GPIO_MODE_OUTPUT;
//     //bit mask of the pins that you want to set,e.g.GPIO4
//     io_conf.pin_bit_mask =  ((1ULL<<pin));
//     //disable pull-down mode due is an output
//     io_conf.pull_down_en = 0; 
//     //disable pull-up mode
//     io_conf.pull_up_en = (config->pullMode);
//     //configure GPIO with the given settings
//     gpio_config(&io_conf);
// 	//start gpio task
// 	printf("configure como salida\n");
//     }
// }


/*new 3*/
void GPIO_PinInit(uint32_t pin,  uint32_t interrupt_cond, const gpio_pin_config_t *config )
{
    assert(NULL != config);

    if (config->pinDirection == kGPIO_DigitalInput)
    {

		/*__________GPIO CONFIGU input_________*/
		//zero-initialize the config structure.
		gpio_config_t io_conf = {};
		io_conf.mode = GPIO_MODE_INPUT;

		//anable or disable interrupt
		if(interrupt_cond)
			{

				io_conf.intr_type = interrupt_cond;
			
			}
			else
			{
				io_conf.intr_type =GPIO_INTR_DISABLE;
			
			}
		//set as output mode
		io_conf.mode = GPIO_MODE_INPUT;
		//bit mask of the pins that you want to set,e.g.GPIO4
		io_conf.pin_bit_mask =  ((1ULL<<pin));
		switch (config->pullMode)
		{
		case GPIO_PULLDOWN_ONLY:
		//Set pulldown
		io_conf.pull_down_en = GPIO_PULLDOWN_ENABLE; 
		break;
		//Set pullup
		case GPIO_PULLUP_ONLY:

		io_conf.pull_up_en = GPIO_PULLUP_ENABLE;
		break;
		//no set
		case GPIO_PULLUP_PULLDOWN:
		break;
		//no set
		case GPIO_FLOATING:
		break;

		default:
			break;
		}
		gpio_config(&io_conf);


    }

    
    else
    {
    	/*__________GPIO CONFIGU output_________*/
    //zero-initialize the config structure.
    gpio_config_t io_conf = {};
    //disable interrupt
     io_conf.intr_type = GPIO_INTR_DISABLE;
    //set as output mode
    io_conf.mode = GPIO_MODE_OUTPUT;
    //bit mask of the pins that you want to set,e.g.GPIO4
    io_conf.pin_bit_mask =  ((1ULL<<pin));
    //disable pull-down mode due is an output
    //io_conf.pull_down_en = 0; 
    //disable pull-up mode
    //io_conf.pull_up_en = (config->pullMode);
    //configure GPIO with the given settings
    gpio_config(&io_conf);
	//start gpio task
    }
}

