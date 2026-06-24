/*
 * dht11.h
 *
 *  Created on: Jun 23, 2026
 *      Author: hanin ahmed
 */

#ifndef INC_DHT11_H_
#define INC_DHT11_H_

#include "main.h"

extern TIM_HandleTypeDef htim10;

typedef struct {
	uint8_t temperature;
	uint8_t humidity;
	uint8_t status;
	uint8_t padding;
} LogPacket_t;

// Public Interface
uint8_t DHT11_readData(LogPacket_t* packet);

#endif /* INC_DHT11_H_ */
