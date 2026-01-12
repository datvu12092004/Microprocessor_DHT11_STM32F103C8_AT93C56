#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f10x.h"
#include "config.h"

uint8_t DHT11_ReadData(uint8_t *temp, uint8_t *humi, uint8_t *temp_dec, uint8_t *humi_dec);

#endif
