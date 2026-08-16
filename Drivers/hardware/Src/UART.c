/*
 * UART.c
 *
 *  Created on: Aug 11, 2026
 *      Author: sebastian
 */
#include <stm32f030x8.h>
#include <stdint.h>
#include "UART.h"

/******Under the assumption that UART is ONLY bi-directional?******/
/******NOT one-way or Half-way communication?******/


void marshal(struct UART_handle* me, struct UART_Data* uData) {
	//Reset values?

	//Turn off USART enable //WARNING Status flags are cleared
	//but USART configuration is kept.
	me->UARTx->CR1 &= ~USART_CR1_UE;

	if(uData->wordLenth == UART_DATA_BITS_8) {
		me->UARTx->CR1 &= ~USART_CR1_M;
	}else if(uData->wordLenth == UART_DATA_BITS_9) {
		me->UARTx->CR1 |= USART_CR1_M;
	}

	//BAUD Rate Calculations

	if(uData->stopBits == UART_1_STOP_BITS) {
		me->UARTx->CR2 &= ~USART_CR2_STOP;
	}else if(uData->stopBits == UART_2_STOP_BITS) {
		me->UARTx->CR2 |= USART_CR2_STOP_1;
	}

	me->UARTx->CR1 |= USART_CR1_UE;
}

void unmarshal(struct UART_handle* me, struct UART_Data* uData) {
	//struct UARTData uData;

	if(me->UARTx->CR1 & ~USART_CR1_M) {
		uData->wordLenth = UART_DATA_BITS_8;
	}else {
		uData->wordLenth = UART_DATA_BITS_9;
	}

	//BAUD Rate Calculations to retrieve value

	if(me->UARTx->CR2 & ~USART_CR2_STOP) {
		uData->stopBits = UART_1_STOP_BITS;
	}else{
		uData->stopBits = UART_2_STOP_BITS;
	}

	//return &uData;
}

void UART_configure(struct UART_handle* me, USART_TypeDef* location) {
	me->UARTx = location;
}


void UART_initialize(struct UART_handle* me) {
	struct UART_Data uData;

	uData.wordLenth = UART_DATA_BITS_8;
	uData.buadRate  = 0;
	uData.stopBits  = UART_2_STOP_BITS;

	marshal(me, &uData);
}

//look into what type "char* data" needs to be like an array of uint8_t maybe?
void UART_write(struct UART_handle* me, char* data, uint8_t length) {
	me->UARTx->CR1 |= USART_CR1_TE;

	for(uint8_t i = 0; i < length; ++i) {
		//Probably put timer to make sure not to infinite loop
		while(~(me->UARTx->ISR & USART_ISR_TXE)) {}

		me->UARTx->TDR = (uint8_t)data[i];
	}

	while(me->UARTx->ISR & USART_ISR_TC) {}

	me->UARTx->CR1 &= ~USART_CR1_TE;
}

void UART_tx(struct UART_handle* me) {

}

void UART_initTX() {
	/****RCC****/
	//maybe not make a generalized class of RCC/GPIO, adds more complications,
	//should just be forward and just a tiny/medium amount of flexibility
	//Enable GPIOA on RCC_AHBENR bit 17

	/****GPIO****/
	//Set MODER PA2 to AF			PA2 USART2_TX @AF1
		//Set AFRL to 0001
	//Set TOYPER
	//Set OSPEEDR
	//Set PUPDR


	/****RCC****/
	//Enable USART

	/****UART****/
	//Set CR1 on M[1:0] to 00
	//Set BAUD Rate in BRR register
	//Set # of stop bits in CR2

	//Enable USART by UE in CR1

	//Maybe enable DMA in CR3

	//Set TE bit in CR1

	//

}
