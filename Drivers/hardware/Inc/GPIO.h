/*
 * gpio_handler.h
 *
 *  Created on: Aug 11, 2026
 *      Author: sebastian
 */

#ifndef GPIO_H_
#define GPIO_H_

#include <stm32f030x8.h>

enum GPIO_MODE {
	INPUT,
	OUTPUT,
	AF,
	ANALOG
};


struct GPIO_Config {
	uint8_t				pinNum;
	enum GPIO_MODE 		mode;
	int		OTYPER;
	int 	OSPEEDR;
	int 	PUPDR;
};


struct GPIO_handler {
	GPIO_TypeDef* GPIOx;	//Port Letter
};



#endif /* GPIO_H_ */
