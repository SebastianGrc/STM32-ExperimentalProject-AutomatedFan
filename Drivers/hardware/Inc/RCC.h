/*
 * RCC.h
 *
 *  Created on: Aug 18, 2026
 *      Author: sebastian
 */


#ifndef RCC_H_
#define RCC_H_

#include <stdint.h>
#include <stm32f030x8.h>


void RCC_Enable_Clock(uint8_t GPIOp);

void RCC_Enable_USART1(void);


enum RCC_GPIO_PORT {
    RCC_GPIOA   = 17,
    RCC_GPIOB,
    RCC_GPIOC,
    RCC_GPIOD,
    RCC_GPIOF   = 22
};



#endif /* RCC_H_ */
