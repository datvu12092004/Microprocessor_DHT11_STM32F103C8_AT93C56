#include "lcd_i2c.h"

void I2C_Write(uint8_t address, uint8_t data) {
    while (I2C_PORT->SR2 & I2C_SR2_BUSY);
    I2C_PORT->CR1 |= I2C_CR1_START;
    while (!(I2C_PORT->SR1 & I2C_SR1_SB));
    I2C_PORT->DR = (address << 1);
    while (!(I2C_PORT->SR1 & I2C_SR1_ADDR));
    (void)I2C_PORT->SR2;
    I2C_PORT->DR = data;
    while (!(I2C_PORT->SR1 & I2C_SR1_TXE));
    I2C_PORT->CR1 |= I2C_CR1_STOP;
}

void LCD_SendCommand(uint8_t cmd) {
    uint8_t data_u, data_l;
    uint8_t data_t[4];
    data_u = (cmd & 0xF0);
    data_l = ((cmd << 4) & 0xF0);
    data_t[0] = data_u | 0x0C;
    data_t[1] = data_u | 0x08;
    data_t[2] = data_l | 0x0C;
    data_t[3] = data_l | 0x08;
    for (int i = 0; i < 4; i++) {
        I2C_Write(LCD_ADDRESS, data_t[i]);
    }
}

static void LCD_SendData(uint8_t data) {
    uint8_t data_u, data_l;
    uint8_t data_t[4];
    data_u = (data & 0xF0);
    data_l = ((data << 4) & 0xF0);
    data_t[0] = data_u | 0x0D;
    data_t[1] = data_u | 0x09;
    data_t[2] = data_l | 0x0D;
    data_t[3] = data_l | 0x09;
    for (int i = 0; i < 4; i++) {
        I2C_Write(LCD_ADDRESS, data_t[i]);
    }
}

void LCD_Init(void) {
    delay_ms(50);
    LCD_SendCommand(0x33);
    delay_ms(5);
    LCD_SendCommand(0x32);
    delay_ms(5);
    LCD_SendCommand(0x28);
    delay_ms(5);
    LCD_SendCommand(0x0C);
    delay_ms(5);
    LCD_SendCommand(0x01);
    delay_ms(5);
}

void LCD_SendString(char *str) {
    while (*str) {
        LCD_SendData(*str++);
    }
}

void LCD_SetCursor(uint8_t row, uint8_t col) {
    uint8_t address = (row == 0) ? 0x80 + col : 0xC0 + col;
    LCD_SendCommand(address);
}