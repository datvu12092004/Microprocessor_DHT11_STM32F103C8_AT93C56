#include "eeprom_93c56.h"

// G?i byte qua SPI
static void SPI_Transmit(uint8_t data) {
    while (!(EEPROM_SPI->SR & SPI_SR_TXE)); // Ch? TXE
    EEPROM_SPI->DR = data; // G?i d? li?u
    while (!(EEPROM_SPI->SR & SPI_SR_RXNE)); // Ch? nh?n d? li?u
    (void)EEPROM_SPI->DR; // Ð?c b? d? li?u nh?n
}

// Nh?n byte t? SPI
static uint8_t SPI_Receive(void) {
    SPI_Transmit(0xFF); // G?i dummy byte
    while (!(EEPROM_SPI->SR & SPI_SR_RXNE)); // Ch? nh?n
    return EEPROM_SPI->DR; // Ð?c d? li?u
}

// G?i l?nh t?i EEPROM
static void EEPROM_SendInstruction(uint16_t instruction) {
    EEPROM_CS_PORT->BSRR = EEPROM_CS_PIN; // CS = 1
    SPI_Transmit((instruction >> 8) & 0xFF); // G?i byte cao
    SPI_Transmit(instruction & 0xFF); // G?i byte th?p
    EEPROM_CS_PORT->BRR = EEPROM_CS_PIN; // CS = 0
}

// Vi?t byte vào EEPROM
void EEPROM_WriteByte(uint8_t address, uint8_t data) {
    // B?t ch? d? ghi
    EEPROM_SendInstruction(0x0500 | 0x01); // EWEN
    delay_us(10);
    // G?i l?nh vi?t và d? li?u
    EEPROM_SendInstruction((0x0500 | (address & 0xFF)) << 1);
    SPI_Transmit(data);
    delay_ms(5); // Ch? th?i gian ghi
}

// Ð?c byte t? EEPROM
uint8_t EEPROM_ReadByte(uint8_t address) {
    EEPROM_SendInstruction((0x0600 | (address & 0xFF)) << 1);
    return SPI_Receive();
}