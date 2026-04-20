/** 
 * interrupt_manager.h
 * 
 * Provides an interrupt that manages all ISRs defined.
 */

#include "../inc/buildings.h"
#include "../inc/gnss.h"
#include "../inc/nmea_buffer.h"
#include "../inc/picgps_setup.h"
#include "../inc/xc8_oled.h"

/**
 * Peripheral ISRs
 */
void TIMER0_ISR() {
    INTCONbits.T0IF = 0;
    
    unsigned int adc = ADC_Read();
        
    if (adc <= 333) {
        PWM_1V();
    }

    if ((adc > 333) && (667 > adc)) {
        PWM_2V();
    }

    if (adc >= 667){
        PWM_3V();
    }
    
    GNSS_ProcessSentences();
    
    oled_writeCMD(OLED_CLEAR_DISP);
    oled_writeCMD(OLED_RETRN_HOME);
    
    const char *building = Building_GetCurrent(gnss.latitude, gnss.longitude);
    
    oled_writeSTR("Building:");
    oled_writeCMD(OLED_GO_TO_LINE2);
    oled_writeSTR(building);
}

/**
 * Interrupt handler
 */
void __interrupt (high_priority) ISR() {
    if (INTCONbits.T0IF == 1) {
        TIMER0_ISR();
    }
    if (PIR1bits.RCIF) {
        RingBuffer_Put(&rxBuf, RCREG);
    }
}