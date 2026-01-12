#ifndef __CONFIG_H
#define __CONFIG_H

#include "stm32f10x.h"

// Ð?nh nghia chân cho DHT11
#define DHT11_PORT GPIOA
#define DHT11_PIN GPIO_Pin_1

// Ð?nh nghia chân cho EEPROM 93C56
#define EEPROM_CS_PORT GPIOA
#define EEPROM_CS_PIN GPIO_Pin_4
#define EEPROM_SPI SPI1

// Ð?nh nghia chân I2C cho LCD
#define I2C_PORT I2C1
#define LCD_ADDRESS 0x27 // Ð?a ch? I2C c?a PCF8574

void GPIO_Config(void);
void SPI_Config(void);
void I2C_Config(void);
void delay_us(uint32_t us);
void delay_ms(uint32_t ms);

#endif