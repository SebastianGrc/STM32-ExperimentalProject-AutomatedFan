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

// enum UART_OVERAMPLING;
// enum UART_DATA_BITS;
// enum UART_STOP_BITS;

enum UART_OVERAMPLING {
	UART_OVERSAMPLING_8,
	UART_OVERSAMPLING_16
};

enum UART_DATA_BITS {
	UART_DATA_BITS_8,
	UART_DATA_BITS_9
};

enum UART_STOP_BITS {
	UART_1_STOP_BITS,
	UART_2_STOP_BITS
};

struct UART_Data {
	enum UART_OVERAMPLING	overSampling;
	enum UART_DATA_BITS		wordLenth;
	enum UART_STOP_BITS		stopBits;
	uint8_t					buadRate;  //Change the type length?
};


#endif /* UARTDATA_H_ */
