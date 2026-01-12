#include "stm32f10x.h"
#include "config.h"
#include "dht11.h"
#include "eeprom_93c56.h"
#include "lcd_i2c.h"
#include <stdio.h>
#include "stm32f10x_conf.h"

int main(void) {
    uint8_t temp, humi, temp_dec, humi_dec;
    char lcd_buffer[20];

    GPIO_Config();
    SPI_Config();
    I2C_Config();
    LCD_Init();

    LCD_SetCursor(0, 0);
    LCD_SendString("BAI TAP LON ");
    LCD_SetCursor(1, 0);
    LCD_SendString("NHIET DO DO AM");
    delay_ms(2000);
    LCD_SendCommand(0x01);

    while (1) {
        // Ki?m tra nút PA0
        if (!(GPIOA->IDR & GPIO_IDR_IDR0)) {
            delay_ms(20);
            if (!(GPIOA->IDR & GPIO_IDR_IDR0)) {
                // Ð?c d? li?u t? EEPROM
                temp = EEPROM_ReadByte(0x00);
                humi = EEPROM_ReadByte(0x01);

                LCD_SetCursor(0, 0);
                LCD_SendString("                ");
                sprintf(lcd_buffer, "EEPROM T:%d C", temp);
                LCD_SetCursor(0, 0);
                LCD_SendString(lcd_buffer);

                LCD_SetCursor(1, 0);
                LCD_SendString("                ");
                sprintf(lcd_buffer, "EEPROM H:%d %%", humi);
                LCD_SetCursor(1, 0);
                LCD_SendString(lcd_buffer);

                while (!(GPIOA->IDR & GPIO_IDR_IDR0)); // ch? nh? nút
                delay_ms(20);
            }
        } else {
            // Ð?c t? DHT11
            if (DHT11_ReadData(&temp, &humi, &temp_dec, &humi_dec)) {
                EEPROM_WriteByte(0x00, temp);
                EEPROM_WriteByte(0x01, humi);

                LCD_SetCursor(0, 0);
                LCD_SendString("                ");
                sprintf(lcd_buffer, "Temp: %d.%d C", temp, temp_dec);
                LCD_SetCursor(0, 0);
                LCD_SendString(lcd_buffer);

                LCD_SetCursor(1, 0);
                LCD_SendString("                ");
                sprintf(lcd_buffer, "Humi: %d.%d %%", humi, humi_dec);
                LCD_SetCursor(1, 0);
                LCD_SendString(lcd_buffer);
            } else {
                LCD_SetCursor(0, 0);
                LCD_SendString("Cho mot luc...");
                LCD_SetCursor(1, 0);
                LCD_SendString("                ");
            }
        }

        delay_ms(2000);
    }
}
