/*
 * GPIO.c
 *
 *  Created on: Aug 11, 2026
 *      Author: sebastian
 */

#include "GPIO.h"
#include "RCC.h"

//#include <stm32f030x8.h>

static void marshal(struct GPIO_handler* hGPIO) {
	//Reset the values
	//Make sure to only reset values that are in GPIO_Config \
	  NOT all values.
	
	uint8_t pinNum = (2 * hGPIO->GPIO_Config->pinNum);
	
	hGPIO->GPIOx->MODER |= (hGPIO->GPIO_Config->MODE << pinNum);

	hGPIO->GPIOx->OTYPER |= (hGPIO->GPIO_Config->OTYPE << hGPIO->GPIO_Config->pinNum);

	hGPIO->GPIOx->OSPEEDR |= (hGPIO->GPIO_Config->OSPEED << pinNum);

	hGPIO->GPIOx->PUPDR |= (hGPIO->GPIO_Config->PUPD << pinNum);

	//Finish AF logic

}

static void unmarshal(struct GPIO_handler* hGPIO) {

}

//Seperate from init
void GPIO_Config(struct GPIO_handler* hGPIO) {
	//FIX later 
	// hGPIO->GPIO_Config->MODER = 0
	// hGPIO->GPIO_Config->OTYPER = 0
	// hGPIO->GPIO_Config->OSPEEDR = 0
	// hGPIO->GPIO_Config->PUPDR = 0
}

void GPIO_initialize(struct GPIO_handler* hGPIO) {
	marshal(hGPIO);
}


void GPIO_WriteOutput(GPIO_TypeDef* GPIOx, uint8_t pin, uint8_t value) {
	//FIX: Add checks
	GPIOx->ODR |= (value << pin);
}


void GPIO_Init(struct GPIO_handler* hGPIO) {
	RCC_Enable_Clock(RCC_GPIOA); //Temporary find solution later (should this function be called here?)
	marshal(hGPIO);
	//RCC_Enable_USART1(); // Same as previous comment
}

struct GPIO_handler* GPIO_Create(void) {
	//Allocate
}

void GPIO_Destroy(struct GPIO_handler* hGPIO) {

}
