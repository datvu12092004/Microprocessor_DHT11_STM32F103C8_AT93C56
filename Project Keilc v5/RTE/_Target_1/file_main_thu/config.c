#include "config.h"

void delay_us(uint32_t us) {
    SysTick->LOAD = 72 * us;         // 1 us = 72 clocks (n?u HCLK = 72 MHz)
    SysTick->VAL = 0;
    SysTick->CTRL = 5;               // Enable SysTick, CPU clock
    while (!(SysTick->CTRL & (1 << 16))); // Ð?i t?i khi COUNTFLAG = 1
    SysTick->CTRL = 0;
}

void delay_ms(uint32_t ms) {
    while (ms--) delay_us(1000);
}

void GPIO_Config(void) {
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN;

    // PA1 - DHT11 (ban d?u output d? g?i tín hi?u start)
    GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1);
    GPIOA->CRL |= GPIO_CRL_MODE1_0;

    // SPI: PA4 (CS), PA5 (SCK), PA6 (MISO), PA7 (MOSI)
    GPIOA->CRL &= ~(GPIO_CRL_MODE4 | GPIO_CRL_CNF4);
    GPIOA->CRL |= GPIO_CRL_MODE4_0;

    GPIOA->CRL &= ~(GPIO_CRL_MODE5 | GPIO_CRL_CNF5 |
                    GPIO_CRL_MODE6 | GPIO_CRL_CNF6 |
                    GPIO_CRL_MODE7 | GPIO_CRL_CNF7);

    GPIOA->CRL |= GPIO_CRL_MODE5_0 | GPIO_CRL_CNF5_1; // SCK - alt push-pull
    GPIOA->CRL |= GPIO_CRL_CNF6_0;                    // MISO - input
    GPIOA->CRL |= GPIO_CRL_MODE7_0 | GPIO_CRL_CNF7_1; // MOSI - alt push-pull

    // PB6, PB7 - I2C
    GPIOB->CRL &= ~(GPIO_CRL_MODE6 | GPIO_CRL_CNF6 |
                    GPIO_CRL_MODE7 | GPIO_CRL_CNF7);
    GPIOB->CRL |= GPIO_CRL_MODE6_0 | GPIO_CRL_CNF6_1;
    GPIOB->CRL |= GPIO_CRL_MODE7_0 | GPIO_CRL_CNF7_1;
}

void SPI_Config(void) {
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
    SPI1->CR1 = 0;
    SPI1->CR1 |= SPI_CR1_MSTR | SPI_CR1_BR_2;  // Master mode, baudrate = fPCLK/32
    SPI1->CR1 |= SPI_CR1_SSM | SPI_CR1_SSI;    // Software NSS
    SPI1->CR1 |= SPI_CR1_SPE;                  // Enable SPI
}

void I2C_Config(void) {
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
    I2C1->CR1 = 0;
    I2C1->CR2 |= 36;       // APB1 = 36 MHz
    I2C1->CCR = 180;       // 100 kHz
    I2C1->TRISE = 37;
    I2C1->CR1 |= I2C_CR1_PE;
}
