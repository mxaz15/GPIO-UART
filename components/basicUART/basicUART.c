/*
 * basicUART.c
 *
 *  Created on: 14 ago. 2020
 *      Author: Laptop-Dell
 */
#include "basicUART.h"



//st_uart_buffer UartBuffers[enum_uarts_onChip];

void (*uart0_onInterrupt)(uint8_t data);
void (*uart1_onInterrupt)(uint8_t data);
void (*uart2_onInterrupt)(uint8_t data);
void (*uart3_onInterrupt)(uint8_t data);
void (*uart4_onInterrupt)(uint8_t data);
void (*uart5_onInterrupt)(uint8_t data);

uart_config_t esp_uart_config = {};
// {
//     // .baud_rate      = uartConfig->baudrate,
//     // .data_bits      = UART_DATA_8_BITS,
//     // .parity         = UART_PARITY_DISABLE,  //uartPhy->uartConfig.parityMode,
//     // .stop_bits      = UART_STOP_BITS_1,     //uartPhy->uartConfig.stopBitCount,
//     // .flow_ctrl      = hw_flowcontrol_mode,
//     // .rx_flow_ctrl_thresh = 122,             //importa si se usa flow control rts.
// };


	uart_config_t espNew_uart_config = {
		.baud_rate = 115200,
		.data_bits = UART_DATA_8_BITS,
		.parity = UART_PARITY_DISABLE,
		.stop_bits = UART_STOP_BITS_1,
		.flow_ctrl = UART_HW_FLOWCTRL_DISABLE
	};








/**************BELONG TO KINETIS, INTERRUPT FUNCTIONS ARE COMMENTED NOW ***********/
/************** SELECT AND PRESS CTR+K+U TO UNCOMMENT******************************/

// void UART0_RX_TX_IRQHandler(void){
// 	uint32_t flags;
// 	uint8_t data;

// 	flags = UART_GetStatusFlags(UART0);
// 	if((kUART_FramingErrorFlag | kUART_NoiseErrorFlag) & flags){
// 		UART_ReadByte(UART0);//lectura para borrar los flags de error
// 	}
// 	else if((kUART_RxDataRegFullFlag | kUART_RxOverrunFlag) & flags){
// 		data = UART_ReadByte(UART0);
// 		uart0_onInterrupt(data);

// 	}
// 	    /* Add for ARM errata 838869, affects Cortex-M4, Cortex-M4F Store immediate overlapping
// 	      exception return operation might vector to incorrect interrupt */
// #if defined __CORTEX_M && (__CORTEX_M == 4U)
// 	__DSB();
// #endif
// }

// void UART1_RX_TX_IRQHandler(void){
// 	uint32_t flags;
// 	uint8_t data;

// 	flags = UART_GetStatusFlags(UART1);
// 	if((kUART_FramingErrorFlag | kUART_NoiseErrorFlag) & flags){
// 		UART_ReadByte(UART1);//lectura para borrar los flags de error
// 	}
// 	else if((kUART_RxDataRegFullFlag | kUART_RxOverrunFlag) & flags){
// 		data = UART_ReadByte(UART1);
// 		uart1_onInterrupt(data);

// 	}
// 	    /* Add for ARM errata 838869, affects Cortex-M4, Cortex-M4F Store immediate overlapping
// 	      exception return operation might vector to incorrect interrupt */
// #if defined __CORTEX_M && (__CORTEX_M == 4U)
// 	__DSB();
// #endif
// }

// void UART2_RX_TX_IRQHandler(void){
// 	uint32_t flags;
// 	uint8_t data;

// 	flags = UART_GetStatusFlags(UART2);
// 	if((kUART_FramingErrorFlag | kUART_NoiseErrorFlag) & flags){
// 		UART_ReadByte(UART2);//lectura para borrar los flags de error
// 	}
// 	else if((kUART_RxDataRegFullFlag | kUART_RxOverrunFlag) & flags){
// 		data = UART_ReadByte(UART2);
// 		uart2_onInterrupt(data);
// 	}
// 	    /* Add for ARM errata 838869, affects Cortex-M4, Cortex-M4F Store immediate overlapping
// 	      exception return operation might vector to incorrect interrupt */
// #if defined __CORTEX_M && (__CORTEX_M == 4U)
// 	__DSB();
// #endif
// }

// void UART3_RX_TX_IRQHandler(void){
// 	uint32_t flags;
// 	uint8_t data;

// 	flags = UART_GetStatusFlags(UART3);
// 	if((kUART_FramingErrorFlag | kUART_NoiseErrorFlag) & flags){
// 		UART_ReadByte(UART3);//lectura para borrar los flags de error
// 	}
// 	else if((kUART_RxDataRegFullFlag | kUART_RxOverrunFlag) & flags){
// 		data = UART_ReadByte(UART3);
// 		uart3_onInterrupt(data);
// 	}
// 	    /* Add for ARM errata 838869, affects Cortex-M4, Cortex-M4F Store immediate overlapping
// 	      exception return operation might vector to incorrect interrupt */
// #if defined __CORTEX_M && (__CORTEX_M == 4U)
// 	__DSB();
// #endif
// }

// void UART4_RX_TX_IRQHandler(void){
// 	uint32_t flags;
// 	uint8_t data;

// 	flags = UART_GetStatusFlags(UART4);
// 	if((kUART_FramingErrorFlag | kUART_NoiseErrorFlag) & flags){
// 		UART_ReadByte(UART4);//lectura para borrar los flags de error
// 	}
// 	else if((kUART_RxDataRegFullFlag | kUART_RxOverrunFlag) & flags){
// 		data = UART_ReadByte(UART4);
// 		uart4_onInterrupt(data);

// 	}
// 	    /* Add for ARM errata 838869, affects Cortex-M4, Cortex-M4F Store immediate overlapping
// 	      exception return operation might vector to incorrect interrupt */
// #if defined __CORTEX_M && (__CORTEX_M == 4U)
// 	__DSB();
// #endif
// }

// #ifdef UART5
// void UART5_RX_TX_IRQHandler(void){
// 	uint32_t flags;
// 	uint8_t data;

// 	flags = UART_GetStatusFlags(UART5);
// 	if((kUART_FramingErrorFlag | kUART_NoiseErrorFlag) & flags){
// 		UART_ReadByte(UART5);//lectura para borrar los flags de error
// 	}
// 	else if((kUART_RxDataRegFullFlag | kUART_RxOverrunFlag) & flags){
// 		data = UART_ReadByte(UART5);
// 		uart5_onInterrupt(data);

// 	}
// 	    /* Add for ARM errata 838869, affects Cortex-M4, Cortex-M4F Store immediate overlapping
// 	      exception return operation might vector to incorrect interrupt */
// #if defined __CORTEX_M && (__CORTEX_M == 4U)
// 	__DSB();
// #endif
// }
// #endif

/**************SELECT AND PRESS CTR+K+U TO UNCOMMENT_______________________________*/
/**************BELONG TO KINETIS, INTERRUPT FUNCTIONS ARE COMMENTED NOW___________*/














uint32_t basicUART_InstallIRQ(st_uart_phy *this){
    



    /*DEBUG 4/3/22
    */


	// // release the pre registered UART handler/subroutine
	// ESP_ERROR_CHECK(uart_isr_free(this->uartConfig.uart_n));

	// // register new UART subroutine
	// ESP_ERROR_CHECK(uart_isr_register(this->uartConfig.uart_n,uart_intr_handle, this, ESP_INTR_FLAG_IRAM, &handle_console));
	

	// // enable RX interrupt
	// ESP_ERROR_CHECK(uart_enable_rx_intr(this->uartConfig.uart_n));

    /****--------------*****/

    uart_intr_config_t intrConfig={
		.intr_enable_mask			= UART_RXFIFO_FULL_INT_ENA_M,	//UART_RXFIFO_TOUT_INT_ENA_M | UART_RXFIFO_OVF_INT_ENA_M;
		//.rx_timeout_thresh			= 255,
		//.txfifo_empty_intr_thresh	= 0,	//no interrumpe, este valor no importa.
		.rxfifo_full_thresh			= 1,	//el codigo original interrumpe con cada byte recibido.
	};

    ESP_ERROR_CHECK(uart_intr_config(0,&intrConfig));
   // ESP_ERROR_CHECK(uart_isr_free(this->uartConfig.uart_n));
    ESP_ERROR_CHECK( uart_isr_register(0, uart_intr_handle, NULL, ESP_INTR_FLAG_IRAM, &handle_console) );
	ESP_ERROR_CHECK(uart_clear_intr_status(0, UART_RXFIFO_FULL_INT_CLR_M));
	ESP_ERROR_CHECK(uart_enable_rx_intr(0));
    
    /********************/
    
	/*BELONG TO KINETIS*/
    /*UART_EnableInterrupts(this->UART, kUART_RxDataRegFullInterruptEnable | kUART_RxOverrunInterruptEnable);
    EnableIRQ(this->IRQn);
    NVIC_SetPriority(this->IRQn, 2);*/
    return 0;
}


uint32_t basicUART_ParamsInstall(st_uart_phy *this, st_uart_config *config){
	
    /*BELONG TO KINETIS---> IT WILL BE  COMMENTED TO BE USED ESP32 */
//     switch(config->enum_GPIO){
// 	case enum_gpioA:
// 		this->Port_Pin = PORTA;
// 		this->GPIO_Pin = GPIOA;
// 		this->clockName = kCLOCK_PortA;
// 		break;
// 	case enum_gpioB:
// 		this->Port_Pin = PORTB;
// 		this->GPIO_Pin = GPIOB;
// 		this->clockName = kCLOCK_PortB;
// 		break;
// 	case enum_gpioC:
// 		this->Port_Pin = PORTC;
// 		this->GPIO_Pin = GPIOC;
// 		this->clockName = kCLOCK_PortC;
// 		break;
// 	case enum_gpioD:
// 		this->Port_Pin = PORTD;
// 		this->GPIO_Pin = GPIOD;
// 		this->clockName = kCLOCK_PortD;
// 		break;
// 	case enum_gpioE:
// 		this->Port_Pin = PORTE;
// 		this->GPIO_Pin = GPIOE;
// 		this->clockName = kCLOCK_PortE;
// 		break;
// 	default:
// 		break;
// 	}
// 	switch(config->uart_n){
// #ifdef UART0
// 	case enum_uart0:
// 		this->UART = UART0;
// 		this->IRQn = UART0_RX_TX_IRQn;
// 		this->srcClock_Hz = CLOCK_GetFreq(UART0_CLK_SRC);
// 		uart0_onInterrupt = config->onInterrupt;
// 		break;
// #endif
// #ifdef UART1
// 	case enum_uart1:
// 		this->UART = UART1;
// 		this->IRQn = UART1_RX_TX_IRQn;
// 		this->srcClock_Hz = CLOCK_GetFreq(UART1_CLK_SRC);
// 		uart1_onInterrupt = config->onInterrupt;
// 		break;
// #endif
// #ifdef UART2
// 	case enum_uart2:
// 		this->UART = UART2;
// 		this->IRQn = UART2_RX_TX_IRQn;
// 		this->srcClock_Hz = CLOCK_GetFreq(UART2_CLK_SRC);
// 		uart2_onInterrupt = config->onInterrupt;
// 		break;
// #endif
// #ifdef UART3
// 	case enum_uart3:
// 		this->UART = UART3;
// 		this->IRQn = UART3_RX_TX_IRQn;
// 		this->srcClock_Hz = CLOCK_GetFreq(UART3_CLK_SRC);
// 		uart3_onInterrupt = config->onInterrupt;
// 		break;
// #endif
// #ifdef UART4
// 	case enum_uart4:
// 		this->UART = UART4;
// 		this->IRQn = UART4_RX_TX_IRQn;
// 		this->srcClock_Hz = CLOCK_GetFreq(UART4_CLK_SRC);
// 		uart4_onInterrupt = config->onInterrupt;
// 		break;
// #endif
// #ifdef UART5
// 	case enum_uart5:
// 		this->UART = UART5;
// 		this->IRQn = UART5_RX_TX_IRQn;
// 		uart5_onInterrupt = config->onInterrupt;
// 		break;
// #endif
// 	default:
// 		break;
// 	}


	// this->uartConfig.uart_n		    = config->uart_n;
	this->buffer.rx_buff 	        = config->rxBuffer;
	this->buffer.tx_buff 	        = config->txBuffer;
    this->uartConfig.baud_rate      = config->baudrate;
    this->uartConfig.data_bits      = 8;
    this->uartConfig.flow_ctrl      = UART_HW_FLOWCTRL_DISABLE;
    this->uartConfig.parity         =  UART_PARITY_DISABLE;
	this->uartConfig.stop_bits      = UART_STOP_BITS_1,
	//this->portmux_select = config->mux_select;
	this->numberPinRX 		        = config->numberPinRX;
	// this->uartConfig.numberPinRX    = config->numberPinRX;
	this->numberPinTX 		        = config->numberPinTX;
	// this->uartConfig.numberPinTX    = config->numberPinTX;
	this->hasIRQ 			        = config->has_interrupt;
	// this->uartConfig.onInterrupt    = config->onInterrupt;
	uart0_onInterrupt               = config->onInterrupt;


/*new-temporal code*/
    // this->uartConfig.uartConfigESP.baud_rate = config->baudrate;
    // this->uartConfig.uart_n = config->uart_n;
    // this->uartConfig.onInterrupt = config->onInterrupt;
    // this->numberPinRX = config->numberPinRX;
    // this->numberPinTX = config->numberPinTX;
    // this->hasIRQ = config->has_interrupt;
    // this->buffer.rx_buff = config->rxBuffer;
	// this->buffer.tx_buff = config->txBuffer;
	// //this->portmux_select = config->mux_select; //BELONG TO KINETIS

    /*new-temporal code*/
    return 0;
}

uint32_t basicUART_Receive(st_uart_phy *this){
	return 0;
}

//NO FUNCIONA
//static const char *send = "AT\n\r";


uint32_t basicUART_Send(st_uart_phy *this, uint32_t len)
{
	//NO FUNCIONA	
	//uart_write_bytes(0, send, 4);
	//ESP_ERROR_CHECK(uart_write_bytes(0, "AT",2));
	
	
	
	/*FUNCIONA JUNTO CCON LO QUE ESTA COMENTADO QUE FUNCIONA EN MAIN*/
	uart_write_bytes(0, "AT\r\n", 4);
	/*________________________*/

	/*BELONG TO KINETIS*/
	//UART_WriteBlocking(this->UART, this->buffer.tx_buff, len);
	return 0;
}

uint32_t basicUART_Init(st_uart_phy *this, st_uart_config *config){
    uart_config_t conf;
	basicUART_ParamsInstall(this,  config);
	//CLOCK_EnableClock(this->clockName);  //BELONG TO KINETIS
    // PORT_SetPinMux(this->Port_Pin, this->numberPinRX, this->portmux_select); //BELONG TO KINETIS
    // PORT_SetPinMux(this->Port_Pin, this->numberPinTX, this->portmux_select); //BELONG TO KINETIS
	// UART_GetDefaultConfig(&this->uartConfig); //BELONG TO KINETIS
	// this->uartConfig.enableTx = true; //BELONG TO KINETIS
    // this->uartConfig.enableRx = true; //BELONG TO KINETIS
	//this->uartConfig.baudrate = config->baudrate;
 


    conf.baud_rate = this->uartConfig.baud_rate;

    conf.data_bits =  this->uartConfig.data_bits;

    conf.flow_ctrl =  this->uartConfig.flow_ctrl;

    conf.parity     =this->uartConfig.parity;

	conf.stop_bits =    this->uartConfig.stop_bits;     
	//this-

	/*DEBUG:*/

/*________ UART CONFIG __________*/

	ESP_ERROR_CHECK(uart_param_config(0, &espNew_uart_config) );
	//ESP_ERROR_CHECK(uart_param_config(EX_UART_NUM_1, &uart_config));

	//Set UART pins (using UART0 default pins ie no changes.)
	ESP_ERROR_CHECK(uart_set_pin(config->uart_n, 27, 26, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));

	//Install UART driver, and get the queue.
	ESP_ERROR_CHECK(uart_driver_install(config->uart_n, BUF_SIZE * 2, 0, 0, NULL, 0));


	// release the pre registered UART handler/subroutine
	ESP_ERROR_CHECK(uart_isr_free(config->uart_n));


	// register new UART subroutine
	ESP_ERROR_CHECK(uart_isr_register(config->uart_n,uart_intr_handle, NULL, ESP_INTR_FLAG_IRAM, &handle_console));
	

	// enable RX interrupt
	ESP_ERROR_CHECK(uart_enable_rx_intr(config->uart_n));



    /*___________________________*/
    
    /**/
    // UART_Init(config);
	
    // if(this->hasIRQ)
    // {
	// 	basicUART_InstallIRQ(this);
	// }

	return 0;
}



uint32_t basicUart_InstallFunctions(st_uart *this){
	this->uart_func.init = basicUART_Init;
	this->uart_func.receive = basicUART_Receive;
	this->uart_func.send = basicUART_Send;
	return 0;
}




/*NEW*---> choose where can it placed */




status_t UART_Init(st_uart_configuration* uartConfig){

    uart_hw_flowcontrol_t hw_flowcontrol_mode= UART_HW_FLOWCTRL_DISABLE;
#if defined(FSL_FEATURE_UART_HAS_MODEM_SUPPORT) && FSL_FEATURE_UART_HAS_MODEM_SUPPORT
    if(enableRxRTS && enableTxCTS)
        hw_flowcontrol_mode= UART_HW_FLOWCTRL_CTS_RTS;
    else if(enableRxRTS)
        hw_flowcontrol_mode= UART_HW_FLOWCTRL_RTS;
    else if(enableTxCTS)
        hw_flowcontrol_mode= UART_HW_FLOWCTRL_CTS;
    else
        hw_flowcontrol_mode= UART_HW_FLOWCTRL_DISABLE;
#endif



    esp_uart_config.baud_rate      = uartConfig->baudrate;
    esp_uart_config.data_bits      = UART_DATA_8_BITS;
    esp_uart_config.parity         = UART_PARITY_DISABLE;  //uartPhy->uartConfig.parityMode,
    esp_uart_config.stop_bits      = UART_STOP_BITS_1;     //uartPhy->uartConfig.stopBitCount,
    esp_uart_config.flow_ctrl      = hw_flowcontrol_mode;
    // esp_uart_config.rx_flow_ctrl_thresh = 122;             //importa si se usa flow control rts.



    // Configure UART parameters
    ESP_ERROR_CHECK(uart_param_config(uartConfig->uart_n, &esp_uart_config));
    uart_set_pin(uartConfig->uart_n, uartConfig->numberPinTX, uartConfig->numberPinRX, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    uart_driver_install(uartConfig->uart_n, BUF_SIZE*2, BUF_SIZE*2, 0, NULL, 0);    //sin queue de eventos.
    // release the pre registered UART handler/subroutine
	ESP_ERROR_CHECK(uart_isr_free(uartConfig->uart_n));
    return 0;
}




/*NEW---> ESP32*/

static void IRAM_ATTR uart_intr_handle(void *arg)
{


	//  uint8_t data;
  	//  ESP_ERROR_CHECK(uart_clear_intr_status( 0, UART_RXFIFO_FULL_INT_CLR));


	 /*DEBUG 4/3/22
    */


/*OLD CODE USED TO READ A BUFFER*/
  uint16_t rx_fifo_len, status;
  uint16_t i=0;
  status = UART0.int_st.val; // read UART interrupt Status
  rx_fifo_len = UART0.status.rxfifo_cnt; // read number of bytes in UART buffer
  
  while(rx_fifo_len)
    {
    rxbuf[i++] = UART0.fifo.rw_byte; // read all bytes
    rx_fifo_len--;
    }
  
//  ////after reading bytes from buffer clear UART interrupt status
//  uart_clear_intr_status( ((st_uart_phy*)arg)->uartConfig.uart_n, UART_RXFIFO_FULL_INT_CLR | UART_RXFIFO_TOUT_INT_CLR);

// //a test code or debug code to indicate UART receives successfully,
// //you can redirect received byte as echo also
// //uart_write_bytes(EX_UART_NUM, (const char*) "RX Done", 7);

// //Clear the buffer
//     uart_flush(((st_uart_phy*)arg)->uartConfig.uart_n);

    
 /**********************DEBUG*/



}