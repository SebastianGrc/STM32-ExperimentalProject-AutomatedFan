/*
 * gpio_handler.h
 *
 *  Created on: Aug 11, 2026
 *      Author: sebastian
 */

#ifndef GPIO_H_
#define GPIO_H_

#include "GPIO.H"
#include <stm32f030x8.h>
#include <stdint.h>

// enum GPIO_MODE;
// enum GPIO_OTYPE;
// enum GPIO_OSPEED;
// enum GPIO_PUPD;

//Allocates memory
struct GPIO_handler* GPIO_Create(void);

//Configures the pin
void GPIO_Init(struct GPIO_handler* hGPIO);

//Writes to output
void GPIO_WriteOutput(GPIO_TypeDef* GPIOx, uint8_t pin, uint8_t value);


//From what i've read from other peoples code on defining configurations.
/*On the GPIO_Config assign uin8_t. (Correct)
    If you instead want to hold enum's inside a struct DON'T,
  since a enum default size is an int(4 bytes(check you're compiler)),
  each enum will waste memory since we only need one value from the enum,
  but instead were allocating memory for all the possible values that it
  can be. Which is why we need to hold the least possible of bits which
  is 8 bits(1 byte) uint8_t.
    
  Should I assign the uint8_t with a Enum or a Macro? (Uncertain)
    ...
  

  But instead of directly taking integers/assigning values to 
  try to be memory efficient and sacraficing code readability,
  use an enum such as GPIO_MODE, instead of a Macro since an
  enum will automatically hold 4 bytes a single Macro will also.

  Macros defining the values as you would of in enum's.
  such as " #define GPIO_MODE_IN   0x0U
  			#define GPIO_MODE_OUT  0x1U " 
  Its the same as an enum except that you have to sacrafice
  4 bytes per macro, not as efficient as an enum.

  
*/

struct GPIO_Config {
	uint8_t		pinNum;
	uint8_t	 	MODE;
	uint8_t		OTYPE;
	uint8_t		OSPEED;
	uint8_t		PUPD;
	uint8_t		AF;		//? If Available	//Figure out late if to include?
};


struct GPIO_handler {
	GPIO_TypeDef* GPIOx;	//Port Letter
	struct GPIO_Config* GPIO_Config; //Pointer for the \
									  ability for a template
};



enum GPIO_MODE {
	INPUT 	= 0x0U,
	OUTPUT 	= 0x1U,
	AF 		= 0x2U,
	ANALOG 	= 0x3U
};

enum GPIO_OTYPE {
	PUSH_PULL 	= 0x0U,
	OPEN_DRAIN 	= 0x1U
};

enum GPIO_OSPEED {
	LOW_SPEED 		= 0x0U,		//In Doc's it says "x0: Low speed" what does x mean? Can it be zeroed?
	MEDIUM_SPEED 	= 0x1U,
	HIGH_SPEED 		= 0x3U
};

enum GPIO_PUPD {
	NONE 		= 0x0U,
	PULL_UP 	= 0x1U,
	PULL_DOWN 	= 0x2U
};

#endif /* GPIO_H_ */
