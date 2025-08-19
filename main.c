#include <avr/io.h>
#include <util/delay.h>

#define DATA_PIN   PD4
#define CLOCK_PIN  PD2
#define LATCH_PIN  PD3

// Послать один бит в 74HC595
void shift_out(uint8_t bit_val) {
    if (bit_val) {
        PORTD |= (1 << DATA_PIN);
    } else {
        PORTD &= ~(1 << DATA_PIN);
    }

    // Такт по CLOCK
    PORTD |= (1 << CLOCK_PIN);
    _delay_us(1);
    PORTD &= ~(1 << CLOCK_PIN);
}

// Отправка целого байта
void shift_out_byte(uint8_t data) {
    for (int i = 7; i >= 0; i--) {
        shift_out((data >> i) & 0x01);
    }
}

// Записать байт в 74HC595
void latch_data(uint8_t data) {
    PORTD &= ~(1 << LATCH_PIN);// закрыть защёлку
    shift_out_byte(data);         // отправить байт
    PORTD |= (1 << LATCH_PIN);   // защёлкнуть данные
}

int main(void) {
    DDRD |= (1 << DATA_PIN) | (1 << CLOCK_PIN) | (1 << LATCH_PIN);

    while (1) {
        // Перебираем по очереди светодиоды
        for (uint8_t j = 1; j < 5; j++) {
            uint8_t value = (1 << j);
            latch_data(value);
            _delay_ms(300);
        }
    }
}
