#include "stm32f103xb.h"
#include<main.h>
// 1. Global variable for timing
volatile uint32_t mstick = 0;

void ms_delay(uint32_t ms);


void ms_delay(uint32_t ms) {
    uint32_t start = mstick;
    while((mstick - start) < ms);
}

int main(void) {
    /* 1️⃣ Enable GPIOC clock (Standard HSI is 8MHz by default) */
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;

    /* 2️⃣ Configure PC13 as output (Push-Pull, 2 MHz) */
    GPIOC->CRH &= ~(0xF << 20);   // Clear bits 20-23
    GPIOC->CRH |=  (0x2 << 20);   // Set MODE13 to 10 (Output 2MHz), CNF13 to 00

    /* 3️⃣ Configure SysTick for 1ms arrival */
    // 8,000,000 Hz / 1000 = 8000 ticks per
    SysTick->LOAD = 8000 - 1;
    SysTick->VAL  = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | // Use processor clock
                    SysTick_CTRL_TICKINT_Msk   | // Enable interrupt
                    SysTick_CTRL_ENABLE_Msk;     // Enable counter

    while(1) {
        GPIOC->ODR ^= (1 << 13); // Toggle PC13
        ms_delay(2000);          // Wait 1 second
    }
}
