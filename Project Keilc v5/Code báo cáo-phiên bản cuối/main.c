#include "stm32f10x.h"
#include "config.h"
#include "dht11.h"
#include "eeprom_93c56.h"
#include "lcd_i2c.h"
#include <stdio.h>
#include "stm32f10x_conf.h"

// Bi?n tinh d? theo dõi d?a ch? EEPROM hien tai
static uint8_t eeprom_addr = 0;
// Bi?n d? theo dõi tr?ng thái b? nh? d?y
static uint8_t eeprom_full = 0;

int main(void) {
    uint8_t temp, humi, temp_dec, humi_dec;
    char lcd_buffer[20];

    // C?u hình ph?n c?ng
    GPIO_Config();
    SPI_Config();
    I2C_Config();
    LCD_Init();

    // Hi?n th? thông di?p kh?i d?ng
    LCD_SetCursor(0, 0);
    LCD_SendString("BAI TAP LON ");
    LCD_SetCursor(1, 0);
    LCD_SendString("NHIET DO DO AM");
    delay_ms(2000);
    LCD_SendCommand(0x01);

    while (1) {
        if (DHT11_ReadData(&temp, &humi, &temp_dec, &humi_dec)) {
            // Ki?m tra xem b? nh? EEPROM có d?y không
            if (eeprom_full == 1) {
                // Hi?n th? thông báo tru?c khi ghi dè
                LCD_SetCursor(0, 0);
                LCD_SendString("Ghi lai tu dau");
                LCD_SetCursor(1, 0);  
                LCD_SendString("                ");
                delay_ms(2000); // Hi?n th? thông báo 2 giây
                eeprom_full = 2; // danh dau da hien thông báo
                eeprom_addr = 0; // Ð?t l?i d?a ch? d? ghi dè t? d?u
            }

            // Luu d? li?u vào EEPROM (ph?n nguyên và th?p phân)
            EEPROM_WriteByte(eeprom_addr, temp);      // Nhi?t d? nguyên
            EEPROM_WriteByte(eeprom_addr + 1, humi);  // Ð? ?m nguyên
            EEPROM_WriteByte(eeprom_addr + 2, temp_dec); // Nhi?t d? th?p phân
            EEPROM_WriteByte(eeprom_addr + 3, humi_dec); // Ð? ?m th?p phân

            // Tang d?a ch?
            eeprom_addr += 4;
            // Ki?m tra n?u b? nh? d?y
            if (eeprom_addr >= 252) {
                eeprom_full = 1; // Ðánh d?u b? nh? v?a d?y
            }

            // Hi?n th? d? li?u trên LCD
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
            // Hi?n th? l?i n?u d?c DHT11 th?t b?i
            LCD_SetCursor(0, 0);
            LCD_SendString("Cho mot luc...");
            LCD_SetCursor(1, 0);
            LCD_SendString("                ");
        }

        delay_ms(2000); // Ch? 2 giây
    }
}