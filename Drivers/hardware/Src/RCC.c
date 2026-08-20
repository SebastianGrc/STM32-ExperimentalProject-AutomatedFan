/*
 * RCC.c
 *
 *  Created on: Aug 18, 2026
 *      Author: sebastian
 */

#include <stdint.h>
#include "RCC.h"

//No checking(type in arguement), is this the correct choice?
void RCC_Enable_Clock(uint8_t GPIOp) {
    RCC->AHBENR |= (1U<<GPIOp);
}

//ATTENTION
//Temporary function, FIX LATER
void RCC_Enable_USART1(void) {
    RCC->APB2ENR |= (1U<<14);
}

void RCC_Enable_Peripheral(uint8_t periph) {
    
}
