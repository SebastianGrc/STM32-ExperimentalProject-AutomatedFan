/*
 * GPIO.c
 *
 *  Created on: Aug 11, 2026
 *      Author: sebastian
 */

#include "GPIO.h"
#include "RCC.h"
#include "stm32f030x8.h"
#include <stdlib.h>



/****Helper Functions****/
static void marshal(struct GPIO_handler* hGPIO) {
	//Reset the values
	//Make sure to only reset values that are in GPIO_Config \
	  NOT all values.
	
	uint8_t pinNum = (2 * hGPIO->GPIO_Config->pinNum);
	
	hGPIO->GPIOx->MODER |= (hGPIO->GPIO_Config->MODE << pinNum);

	hGPIO->GPIOx->OTYPER |= (hGPIO->GPIO_Config->OTYPE << hGPIO->GPIO_Config->pinNum);

	hGPIO->GPIOx->OSPEEDR |= (hGPIO->GPIO_Config->OSPEED << pinNum);

	hGPIO->GPIOx->PUPDR |= (hGPIO->GPIO_Config->PUPD << pinNum);

	//AF logic
	if(hGPIO->GPIO_Config->MODE == AF) {
		if(hGPIO->GPIO_Config->pinNum > 7) {
			//High Register
			hGPIO->GPIOx->AFR[1] |= (hGPIO->GPIO_Config->AF << (4 * (hGPIO->GPIO_Config->pinNum%8)));
		}else {
			//Low Register
			hGPIO->GPIOx->AFR[0] |= (hGPIO->GPIO_Config->AF << (4 * (hGPIO->GPIO_Config->pinNum%8)));
		}
	}

}

// static void unmarshal(struct GPIO_handler* hGPIO) {

// }

//Sets the default values.	//Called after configure function, sets it to a known default state
// void GPIO_initialize(GPIO_TypeDef* GPIOx, uint8_t pin) {
// 	hGPIO->GPIOx = GPIOx;
// 	hGPIO->GPIO_Config-> 	= pin;
// 	hGPIO->GPIO_Config->MODE 	= INPUT;
// 	hGPIO->GPIO_Config->OTYPE 	= PUSH_PULL;
// 	hGPIO->GPIO_Config->OSPEED 	= LOW_SPEED;
// 	hGPIO->GPIO_Config->PUPD 	= NONE;
// 	hGPIO->GPIO_Config->AF 		= GPIO_AF0;		
// 	marshal(hGPIO);
// }


/****GPIO Management Funtions****/
//Maybe rename to GPIO_Init .   //Since there is no KNOWN default state for a GPIO.
//You HAVE to specify a port and a pin.
struct GPIO_handler* GPIO_Create(GPIO_TypeDef* GPIOx, uint8_t pin) {
	struct GPIO_handler* hGPIO = malloc(sizeof(struct GPIO_handler));
	if(hGPIO != NULL) {
		hGPIO->GPIOx = GPIOx;
		hGPIO->GPIO_Config->pinNum	= pin;
		hGPIO->GPIO_Config->MODE 	= INPUT;
		hGPIO->GPIO_Config->OTYPE 	= PUSH_PULL;
		hGPIO->GPIO_Config->OSPEED 	= LOW_SPEED;
		hGPIO->GPIO_Config->PUPD 	= NONE;
		hGPIO->GPIO_Config->AF 		= GPIO_AF0;		
		marshal(hGPIO);
	}
	return hGPIO;
}

void GPIO_Destroy(struct GPIO_handler* hGPIO) {
	if(hGPIO != NULL) {
		//Clean Up
		//I think for now its fine with not doing anything.
	}
	free(hGPIO);
}

//For the purpose of providing you're own configuration
struct GPIO_handler* GPIO_Config(GPIO_TypeDef* GPIOx, struct GPIO_Config* cGPIO) {
	RCC_Enable_Clock(RCC_GPIOA); //Temporary find solution later (should this function be called here?)
	
	struct GPIO_handler* hGPIO = malloc(sizeof(*hGPIO));
	if(hGPIO != NULL) {
		hGPIO->GPIOx = GPIOx;
		hGPIO->GPIO_Config = cGPIO;
		marshal(hGPIO);
	}
	//RCC_Enable_USART1(); // Same as previous comment
	return hGPIO;
}

// void GPIO_Init(struct GPIO_handler* hGPIO) {
// 	marshal(hGPIO);
// }


/****GPIO Status Functions****/



/****GPIO Control Functions****/
void GPIO_WriteOutput(GPIO_TypeDef* GPIOx, uint8_t pin, uint8_t value) {
	//FIX: Add checks
	GPIOx->ODR |= (value << pin);
}








