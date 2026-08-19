/*
 * UART.h
 *
 *  Created on: Aug 11, 2026
 *      Author: sebastian
 */

#ifndef UART_H_
#define UART_H_

#include "UARTData.h"

struct UART_handle {
	USART_TypeDef* UARTx;

	//What more??
};


//void UART_Init(struct UART_handle* me);
//void UART_Cleanup(struct UART_handle* me);


/****UART Management Functions****/

//Sets memory address and the pins; Must be called first
void UART_configure(USART_TypeDef* UARTx, struct UART_Data* uData);

//Sets UART default values and disables UART(off) //Called after configure
void UART_initialize(struct UART_handle* me);


void UART_disable(struct UART_handle* me);
void UART_enable(struct UART_handle* me);


/****UART Status Functions****/
//read values from UART(this should NOT be RX or TX)



/****UART Control Functions****/
void UART_write(USART_TypeDef* UARTx, char* data, uint8_t length);
//printf() ???

#endif /* UART_H_ */
