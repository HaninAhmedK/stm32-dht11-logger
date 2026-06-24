/*
 * lcd.c
 *
 *  Created on: Jun 23, 2026
 *      Author: hanin ahmed
 */

#include "lcd.h"

// Bring in the delay fuction from main.c
extern void delay_us(uint16_t us);

// Pulses the enable pin to read the data lines
static void LCD_enable(void){
	HAL_GPIO_WritePin(LCD_EN_GPIO_Port, LCD_EN_Pin, GPIO_PIN_SET);
	delay_us(2);   // Waits for 450ns
	HAL_GPIO_WritePin(LCD_EN_GPIO_Port, LCD_EN_Pin, GPIO_PIN_RESET);
	delay_us(50);  // Gives the LCD some time to process
}

void LCD_sendNibble(uint8_t nibble){
	HAL_GPIO_WritePin(LCD_D4_GPIO_Port, LCD_D4_Pin, (nibble & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LCD_D5_GPIO_Port, LCD_D5_Pin, (nibble & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LCD_D6_GPIO_Port, LCD_D6_Pin, (nibble & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LCD_D7_GPIO_Port, LCD_D7_Pin, (nibble & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);

	LCD_enable();
}

void LCD_sendCommand(uint8_t cmd){
	HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);
	LCD_sendNibble(cmd >> 4);    // Send upper nibble
	LCD_sendNibble(cmd & 0x0F);  // Send lower nibble

	if((cmd == 0x01) || (cmd == 0x02)){
		HAL_Delay(2);
	}
}

void LCD_sendData(uint8_t data){
	HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);
	LCD_sendNibble(data >> 4);    // Send upper nibble
	LCD_sendNibble(data & 0x0F);  // Send lower nibble
}

void LCD_init(){
	HAL_Delay(50);

	HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);

	// 4-bit Initialization sequence
	LCD_sendNibble(0x03);
	HAL_Delay(5);
	LCD_sendNibble(0x03);
	delay_us(150);
	LCD_sendNibble(0x03);
	LCD_sendNibble(0x02); // Finally, set to 4-bit mode

	LCD_sendCommand(0x28); // Function Set: 4-bit, 2 lines, 5x8 font
	LCD_sendCommand(0x0C); // Display ON, Cursor OFF
	LCD_sendCommand(0x06); // Entry Mode: Increment cursor automatically
	LCD_sendCommand(0x01); // Clear Display

}

void LCD_setCursor(uint8_t row, uint8_t col){
	uint8_t address = (row == 0) ? 0x80 : 0xC0;
	address += col;
	LCD_sendCommand(address);
}

void LCD_print(char* str){
	while(*str){
		LCD_sendData((uint8_t)(*str));
		str++;
	}
}

void LCD_clear(){
	LCD_sendCommand(0x01);
}
