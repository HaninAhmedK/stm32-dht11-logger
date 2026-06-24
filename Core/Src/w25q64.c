/*
 * w25q64.c
 *
 *  Created on: Jun 22, 2026
 *      Author: hanin ahmed
 */

#include "w25q64.h"

// SPI Handle defined in main.c
extern SPI_HandleTypeDef hspi1;

static void cs_low(){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
}

static void cs_high(){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

uint32_t W25Q_readJEDC_ID(){
	uint8_t cmd = W25Q_CMD_JEDC_ID;
	uint8_t data[3] = {0};

	cs_low();

	HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);

	HAL_SPI_Receive(&hspi1, data, 3, HAL_MAX_DELAY);

	cs_high();

	return ((data[0] << 16) | (data[1] << 8) | data[2]);
}

void W25Q_writeEnable(){
	uint8_t cmd = W25Q_CMD_WRITE_ENABLE;

	cs_low();
	HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);
	cs_high();
}

void W25Q_waitForWriteEnd(){
	uint8_t cmd = W25Q_CMD_READ_STATUS_1;
	uint8_t status = 0;

	cs_low();

	// Send Read Status Register command
	HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);

	do{
		HAL_SPI_Receive(&hspi1, &status, 1, HAL_MAX_DELAY);
	} while((status & 0x01) == 0x01);

	cs_high();
}

void W25Q_eraseSector(uint32_t sectorAddr){
	// Enable write mode
	W25Q_writeEnable();

	// Command Array (command + sector address)
	uint8_t data[4];
	data[0] = W25Q_CMD_SECTOR_ERASE;
	data[1] = (sectorAddr >> 16) & 0xFF;  // High byte
	data[2] = (sectorAddr >> 8) & 0xFF;   // Mid byte
	data[3] = sectorAddr & 0xFF;          // Low byte

	cs_low();
	HAL_SPI_Transmit(&hspi1, data, 4, HAL_MAX_DELAY);
	cs_high();

	W25Q_waitForWriteEnd();               // Waits for writing process to finish (BLOCKING)

}

void W25Q_readData(uint32_t addr, uint8_t* buffer, uint32_t size){
	uint8_t cmd = W25Q_CMD_READ_DATA;

	uint8_t data[4];
	data[0] = cmd;
	data[1] = (addr >> 16) & 0xFF;
	data[2] = (addr >> 8) & 0xFF;
	data[3] = addr & 0xFF;

	cs_low();

	HAL_SPI_Transmit(&hspi1, data, 4, HAL_MAX_DELAY);
	HAL_SPI_Receive(&hspi1, buffer, size, HAL_MAX_DELAY);

	cs_high();
}

void W25Q_writePage(uint32_t addr, uint8_t* data, uint32_t size){

	if(size > 256){
		size = 256;
	}

	W25Q_writeEnable();

	uint8_t cmd[4];
	cmd[0] = W25Q_CMD_PAGE_PROGRAM;
	cmd[1] = (addr >> 16) & 0xFF;
	cmd[2] = (addr >> 8) & 0xFF;
	cmd[3] = addr & 0xFF;

	cs_low();

	HAL_SPI_Transmit(&hspi1, cmd, 4, HAL_MAX_DELAY);
	HAL_SPI_Transmit(&hspi1, data, size, HAL_MAX_DELAY);

	cs_high();

	// Block for write operation to finish
	W25Q_waitForWriteEnd();
}


uint32_t W25Q_findFirstEmptyAddress(){
	uint32_t addr = 0;
	uint8_t buffer[4];

	// Check the first four bytes of every page
	for(addr = 0; addr<W25Q_MAX_ADDRESS; addr += 256){
		W25Q_readData(addr, buffer, 4);

		if(buffer[0] == 0xFF && buffer[1] == 0xFF && buffer[2] == 0xFF && buffer[3] == 0xFF){
			// If the bytes are 1s
			break;
		}
	}
	// Step back one page if it is not the first page
	if(addr >= 256){
		addr -= 256;
	}

	while(addr < W25Q_MAX_ADDRESS){
		W25Q_readData(addr, buffer, 4);

		if(buffer[0] == 0xFF && buffer[1] == 0xFF && buffer[2] == 0xFF && buffer[3] == 0xFF){
			// We found the first blank space
			return addr;
		}
		addr += 4;
	}

	return 0; // Flash is completely full
}
