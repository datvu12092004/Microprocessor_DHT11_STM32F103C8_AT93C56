#ifndef __EEPROM_93C56_H
#define __EEPROM_93C56_H

#include "stm32f10x.h"
#include "config.h"

void EEPROM_WriteByte(uint8_t address, uint8_t data);
uint8_t EEPROM_ReadByte(uint8_t address);

#endif