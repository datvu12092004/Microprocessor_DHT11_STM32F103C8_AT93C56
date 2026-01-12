#include "stm32f10x.h"
#include "config.h"
#include "dht11.h"
#include "eeprom_93c56.h"
#include "lcd_i2c.h"
#include <stdio.h>
#include "stm32f10x_conf.h"

// Biến tĩnh để theo dõi địa chỉ EEPROM hiện tại
static uint8_t eeprom_addr = 0;
// Biến để theo dõi trạng thái bộ nhớ đầy
static uint8_t eeprom_full = 0;

int main(void) {
    uint8_t temp, humi, temp_dec, humi_dec;
    char lcd_buffer[20];

    // Cấu hình phần cứng
    GPIO_Config();
    SPI_Config();
    I2C_Config();
    LCD_Init();

    // Hiển thị thông điệp khởi động
    LCD_SetCursor(0, 0);
    LCD_SendString("BAI TAP LON ");
    LCD_SetCursor(1, 0);
    LCD_SendString("NHIET DO DO AM");
    delay_ms(2000);
    LCD_SendCommand(0x01);

    while (1) {
        if (DHT11_ReadData(&temp, &humi, &temp_dec, &humi_dec)) {
            // Kiểm tra xem bộ nhớ EEPROM có đầy không
            if (eeprom_full == 1) {
                // Hiển thị thông báo trước khi ghi đè
                LCD_SetCursor(0, 0);
                LCD_SendString("Ghi lai tu dau");
                LCD_SetCursor(1, 0);
                LCD_SendString("                ");
                delay_ms(2000); // Hiển thị thông báo 2 giây
                eeprom_full = 2; // Đánh dấu đã hiển thị thông báo
                eeprom_addr = 0; // Đặt lại địa chỉ để ghi đè từ đầu
            }

            // Lưu dữ liệu vào EEPROM (phần nguyên và thập phân)
            EEPROM_WriteByte(eeprom_addr, temp);      // Nhiệt độ nguyên
            EEPROM_WriteByte(eeprom_addr + 1, humi);  // Độ ẩm nguyên
            EEPROM_WriteByte(eeprom_addr + 2, temp_dec); // Nhiệt độ thập phân
            EEPROM_WriteByte(eeprom_addr + 3, humi_dec); // Độ ẩm thập phân

            // Tăng địa chỉ
            eeprom_addr += 4;
            // Kiểm tra nếu bộ nhớ đầy
            if (eeprom_addr >= 252) {
                eeprom_full = 1; // Đánh dấu bộ nhớ vừa đầy
            }

            // Hiển thị dữ liệu trên LCD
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
            // Hiển thị lỗi nếu đọc DHT11 thất bại
            LCD_SetCursor(0, 0);
            LCD_SendString("Cho mot luc...");
            LCD_SetCursor(1, 0);
            LCD_SendString("                ");
        }

        delay_ms(2000); // Chờ 2 giây
    }
}