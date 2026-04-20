#include <xc.h>
#include "../inc/interrupt_manager.h"
#include "../inc/picgps_setup.h"
#include "../inc/nmea_buffer.h"

/**
 * Peripheral ISRs
 */
void TIMER0_ISR() {
    INTCONbits.T0IF = 0;
    
    int adc = ADC_Read();
        
    if (adc <= 333) {
        PWM_1V();
    }

    if ((adc > 333) && (667 > adc)) {
        PWM_2V();
    }

    if (adc >= 667){
        PWM_3V();
    }
}

/**
 * Interrupt handler
 */
void __interrupt (high_priority) ISR() {
    if (INTCONbits.T0IF == 1) {
        return TIMER0_ISR();
    }
    if (PIR1bits.RCIF) {
        RingBuffer_Put(&rxBuf, RCREG);
    }
}