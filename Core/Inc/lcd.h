/*
 * lcd.h
 *
 *  Created on: Jun 23, 2026
 *      Author: hanin ahmed
 */

#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "main.h"

// Public Functions

void LCD_init(void);

void LCD_sendCommand(uint8_t cmd);

void LCD_sendData(uint8_t data);

void LCD_setCursor(uint8_t row, uint8_t col);

void LCD_print(char* str);

void LCD_clear(void);

#endif /* INC_LCD_H_ */
