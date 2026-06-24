/*
 * w25q64.h
 *
 *  Created on: Jun 22, 2026
 *      Author: hanin ahmed
 */

#ifndef INC_W25Q64_H_
#define INC_W25Q64_H_

#include "main.h"

#define W25Q_MAX_ADDRESS 0x800000
// --- W25Q64 Instruction Codes ---
#define W25Q_CMD_JEDC_ID      0x9F
#define W25Q_CMD_WRITE_ENABLE  0x06
#define W25Q_CMD_READ_STATUS_1 0x05
#define W25Q_CMD_SECTOR_ERASE  0x20
#define W25Q_CMD_READ_DATA     0x03
#define W25Q_CMD_PAGE_PROGRAM  0x02


// --- Public Functions ----
uint32_t W25Q_readJEDC_ID(void);

void W25Q_writeEnable(void);

void W25Q_waitForWriteEnd(void);

void W25Q_eraseSector(uint32_t sectorAddr);

void W25Q_readData(uint32_t addr, uint8_t* buffer, uint32_t size);

void W25Q_writePage(uint32_t addr, uint8_t* data, uint32_t size);

uint32_t W25Q_findFirstEmptyAddress(void);


#endif /* INC_W25Q64_H_ */
