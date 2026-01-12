#ifndef __LCD_I2C_H
#define __LCD_I2C_H

#include "stm32f10x.h"
#include "config.h"

void LCD_Init(void);
void LCD_SendString(char *str);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_SendCommand(uint8_t cmd);   

#endif
