/*
 * UART.c
 *
 *  Created on: Aug 11, 2026
 *      Author: sebastian
 */
#include <stm32f030x8.h>
#include <stdint.h>
#include "UART.h"
#include "UARTData.h"

/******Under the assumption that UART is ONLY bi-directional?******/
/******NOT one-way or Half-way communication?******/


static void marshal(USART_TypeDef* UARTx, struct UART_Data* uData) {
	//Reset values?
	//...

	//Turn off USART enable //WARNING Status flags are cleared
	//but USART configuration is kept.
	UARTx->CR1 &= ~USART_CR1_UE;

	if(uData->overSampling == UART_OVERSAMPLING_8) {
		UARTx->CR1 |= USART_CR1_OVER8;
	}else {
		UARTx->CR1 &= ~USART_CR1_OVER8;
	}

	if(uData->wordLenth == UART_DATA_BITS_8) {
		UARTx->CR1 &= ~USART_CR1_M;
	}else if(uData->wordLenth == UART_DATA_BITS_9) {
		UARTx->CR1 |= USART_CR1_M;
	}

	//BAUD Rate Calculations

	if(uData->stopBits == UART_1_STOP_BITS) {
		UARTx->CR2 &= ~USART_CR2_STOP;
	}else if(uData->stopBits == UART_2_STOP_BITS) {
		UARTx->CR2 |= USART_CR2_STOP_1;
	}
	
	UARTx->CR1 |= USART_CR1_UE;
}

static void unmarshal(struct UART_handle* me, struct UART_Data* uData) {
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

void UART_configure(USART_TypeDef* UARTx, struct UART_Data* uData) {
	marshal(UARTx, uData);
}


void UART_initialize(struct UART_handle* me) {
	// struct UART_Data uData;

	// uData.overSampling = UART_OVERSAMPLING_8;
	// uData.wordLenth = UART_DATA_BITS_8;
	// uData.buadRate  = 0;
	// uData.stopBits  = UART_2_STOP_BITS;

	// marshal(me, &uData);
}

//look into what type "char* data" needs to be like an array of uint8_t maybe?
void UART_write(USART_TypeDef* UARTx, char* data, uint8_t length) {
	UARTx->CR1 |= USART_CR1_TE;

	for(uint8_t i = 0; i < length; ++i) {
		//Probably put timer to make sure not to infinite loop
		while(~(UARTx->ISR & USART_ISR_TXE)) {}

		UARTx->TDR = (uint8_t)data[i];
	}

	while(UARTx->ISR & USART_ISR_TC) {}

	UARTx->CR1 &= ~USART_CR1_TE;
}

void buadGeneration_sampling8(int baud) {

}

void UART_Create(void) {
	//Allocate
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
