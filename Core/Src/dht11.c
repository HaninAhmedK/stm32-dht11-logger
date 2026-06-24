/*
 * dht11.c
 *
 *  Created on: Jun 23, 2026
 *      Author: hanin ahmed
 */

#include "dht11.h"

extern void delay_us(uint16_t us);

// Helper function to switch the gpio mode
static void DHT11_setPinMode(uint32_t mode){
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	// DHT11 is connected to PA0
	GPIO_InitStruct.Pin = GPIO_PIN_0;
	GPIO_InitStruct.Mode = mode;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

uint8_t DHT11_readData(LogPacket_t* packet){
	uint8_t responseData[5] = {0};
	uint16_t timeout_counter = 0;

	// Start Signal
	DHT11_setPinMode(GPIO_MODE_OUTPUT_PP);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);
	HAL_Delay(18);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET);
	delay_us(30);

	// Switching to input mode and waiting for sensior input
	DHT11_setPinMode(GPIO_MODE_INPUT);

	// Wait for pin to go low
	timeout_counter = 0;
	while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET){
		delay_us(1);
		if(++timeout_counter > 100) return 0xFF;
	}

	// Wait for pin to go HIGH
	timeout_counter = 0;
	while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET){
		delay_us(1);
		if(++timeout_counter > 100) return 0xFF;
	}

	// Wait for pin to go low again (end of response and start of transmission)
	timeout_counter = 0;
	while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET){
		delay_us(1);
		if(++timeout_counter > 100) return 0xFF;
	}

	// Capturing the data
	for(int i=0; i<40; i++){
		// Wait for the initial 50us LOW pulse to finsih
		while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET);

		// Measure the length of the high pulse
		__HAL_TIM_SET_COUNTER(&htim10, 0);
		while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET);
		uint16_t high_pulse_duration = __HAL_TIM_GET_COUNTER(&htim10);

		// Calculate the byte index
		uint8_t byte_idx = i / 8;
		responseData[byte_idx] <<= 1;

		if(high_pulse_duration > 40){
			responseData[byte_idx] |= 0x01;
		}
	}

	//verify checksum
	if(responseData[4] == ((responseData[0] + responseData[1] + responseData[2] + responseData[3]) & 0xFF)){
		packet->humidity = responseData[0];
		packet->temperature = responseData[2];
		packet->status = 0x00;
		return 0x00;
	}else{
		packet->status = 0xFF;
		return 0xFF;
	}
}
