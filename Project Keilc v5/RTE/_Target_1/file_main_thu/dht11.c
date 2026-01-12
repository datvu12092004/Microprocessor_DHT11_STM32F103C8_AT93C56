#include "dht11.h"

#define TIMEOUT 10000

static void DHT11_Start(void) {
    // PA1 as output
    GPIOA->CRL &= ~(GPIO_CRL_CNF1);
    GPIOA->CRL |= GPIO_CRL_MODE1_0;
    GPIOA->BRR = DHT11_PIN;
    delay_ms(18);
    GPIOA->BSRR = DHT11_PIN;

    // Chuy?n sang input floating
    GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1);
    GPIOA->CRL |= GPIO_CRL_CNF1_0;
    delay_us(40);
}

static uint8_t DHT11_ReadByte(void) {
    uint8_t data = 0;
    for (int i = 0; i < 8; i++) {
        int timeout = TIMEOUT;
        while (!(DHT11_PORT->IDR & DHT11_PIN)) {
            if (--timeout == 0) return 0;
        }

        delay_us(40);
        if (DHT11_PORT->IDR & DHT11_PIN) {
            data |= (1 << (7 - i));
        }

        timeout = TIMEOUT;
        while (DHT11_PORT->IDR & DHT11_PIN) {
            if (--timeout == 0) return 0;
        }
    }
    return data;
}

uint8_t DHT11_ReadData(uint8_t *temp, uint8_t *humi, uint8_t *temp_dec, uint8_t *humi_dec) {
    uint8_t buffer[5];
    DHT11_Start();

    int timeout = TIMEOUT;
    while (DHT11_PORT->IDR & DHT11_PIN) {
        if (--timeout == 0) return 0;
    }
    delay_us(80);

    timeout = TIMEOUT;
    while (!(DHT11_PORT->IDR & DHT11_PIN)) {
        if (--timeout == 0) return 0;
    }
    delay_us(80);

    for (int i = 0; i < 5; i++) {
        buffer[i] = DHT11_ReadByte();
    }

    // Debug t?m b? checksum
    *humi = buffer[0];
    *humi_dec = buffer[1];
    *temp = buffer[2];
    *temp_dec = buffer[3];
    return 1;
}
