/*
 * UARTData.h
 *
 *  Created on: Aug 12, 2026
 *      Author: sebastian
 */

#ifndef UARTDATA_H_
#define UARTDATA_H_

//This is to separate UART address from its configurations
//With this we can have different presets(Templates) that we can switch out
//e.g. We can have multiple templates with different BAUD rates with different parameters

enum UART_DATA_BITS {
	UART_DATA_BITS_8,
	UART_DATA_BITS_9
};

enum UART_STOP_BITS {
	UART_1_STOP_BITS,
	UART_2_STOP_BITS
};


struct UART_Data {
	enum UART_DATA_BITS		wordLenth;
	uint8_t					buadRate;  //Change the type length?
	enum UART_STOP_BITS		stopBits;
};

#endif /* UARTDATA_H_ */
