#include <xc.h>
#include "../inc/picgps_setup.h"
#include "../inc/xc8_oled.h"

void pic_setup(void) {
    OSCCON |= 0x60;
    
    INTCONbits.GIE  = 1;
    INTCONbits.PEIE = 1;
}

void spi_init(void) {
    TRISDbits.RD0 = 0;
    TRISDbits.RD1 = 0;
    TRISDbits.RD3 = 0;
    
    LATDbits.LD0 = 1;
    
//    SSPSTAT = 0xC0;
//    SSPCON  = 0x20;
    
//    PIE1bits.SSPIE = 1;
    
    __delay_ms(50);
    oled_writeCMD(0x01); // Clear Display
    __delay_ms(5);
    oled_writeCMD(0x02); // Return Home
    __delay_ms(5);
    oled_writeCMD(0x06); // Entry Mode Set
    __delay_ms(5);
    oled_writeCMD(0x38); // Function Set
    __delay_ms(5);
    oled_writeCMD(0x0C); // Display ON
    __delay_ms(5);
}

void adc_init(void) {
    // Enable analog on AN4 (RA4)
    ANSEL0bits.ANS4 = 1;
    TRISAbits.TRISA4 = 1;

    // --- Correct channel selection for PIC18F4331 ---
    ADCHSbits.GASEL1 = 0;
    ADCHSbits.GASEL0 = 1;   // Route AN4 to S/H-1

    // Single-channel mode
    ADCON0bits.ACMOD = 0;

    // Turn on ADC
    ADCON0bits.ADON = 1;

    // ADCON1 ? Vref+ = Vdd, Vref- = Vss
    ADCON1 = 0x00;

    // ADCON2 ? acquisition time + conversion clock
    ADCON2bits.ADCS = 0b010;  // Fosc/32
    ADCON2bits.ACQT = 0b101;  // 12 TAD
    ADCON2bits.ADFM = 1;      // Right justified
}

void timer_init(void) {
    INTCONbits.TMR0IE = 1;
    T0CONbits.T016BIT = 0;
    T0CONbits.T0CS = 0;
    T0CONbits.T0SE = 0;
    T0CONbits.PSA  = 0;
    T0CONbits.T0PS = 0b010;
    T0CONbits.TMR0ON = 1;
}

void uart_init(void) {
    TRISCbits.TRISC6 = 0; // RC6 as output (TX)
    TRISCbits.TRISC7 = 1; // RC7 as input  (RX)
    
    TXSTA = 0x24;
    RCSTA = 0x90;

    // Baud rate: 9600 @ 4 MHz
    // = 4,000,000 / (16 * 9600) - 1 ~= 25
    SPBRG = 25;
    
    // Enable RX interrupt
    PIE1bits.RCIE = 1;
    INTCONbits.GIE = 1;
    INTCONbits.PEIE  = 1;
}

void init_all(void) {
    adc_init();
    spi_init();
    uart_init();
    timer_init();
}

int ADC_Read(void) {
    ADCON0bits.GO = 1;
    while(ADCON0bits.GO);
    return ((ADRESH << 8) | ADRESL);
}

void PWM_1V(void) {
    // Config
    PTCON0bits.PTOPS = 0b0000;   // 1:1 postscale
    PTCON0bits.PTCKPS = 0b00;    // Fosc/4 prescale
    PTCON0bits.PTMOD = 0b00;     // Free-running mode

    // Set Period
    PTPERH = 0;
    PTPERL = 99;

    // Duty Cycle
    unsigned int duty = 130;
    PDC0H = (duty >> 8) & 0x3F;  // Upper bits
    PDC0L = duty & 0xFF;         // Lower 8 bits

    // Enable PWM0 Output
    OVDCONDbits.POVD0 = 1;       // PWM controls RB0
    
    OVDCONS = 0b00000000;        // No override
    PWMCON0bits.PWMEN0 = 1;      // Enable PWM0

    PTCON1bits.PTEN = 1;         // Enable PWM
}

void PWM_2V(void) {
    // Config
    PTCON0bits.PTOPS = 0b0000;   // 1:1 postscale
    PTCON0bits.PTCKPS = 0b00;    // Fosc/4 prescale
    PTCON0bits.PTMOD = 0b00;     // Free-running mode

    // Set Period
    PTPERH = 0;
    PTPERL = 99;

    // Duty Cycle
    unsigned int duty = 260;
    PDC0H = (duty >> 8) & 0x3F;  // Upper bits
    PDC0L = duty & 0xFF;         // Lower 8 bits

    // Enable PWM0 Output
    OVDCONDbits.POVD0 = 1;       // PWM controls RB0
    
    OVDCONS = 0b00000000;        // No override
    PWMCON0bits.PWMEN0 = 1;      // Enable PWM0

    PTCON1bits.PTEN = 1;         // Enable PWM
}

void PWM_3V(void) {
    // Config
    PTCON0bits.PTOPS = 0b0000;   // 1:1 postscale
    PTCON0bits.PTCKPS = 0b00;    // Fosc/4 prescale
    PTCON0bits.PTMOD = 0b00;     // Free-running mode

    // Set Period
    PTPERH = 0;
    PTPERL = 99;

    // Duty Cycle
    unsigned int duty = 390;
    PDC0H = (duty >> 8) & 0x3F;  // Upper bits 
    PDC0L = duty & 0xFF;         // Lower 8 bits

    // Enable PWM0 Output
    OVDCONDbits.POVD0 = 1;       // PWM controls RB0
    
    OVDCONS = 0b00000000;        // No override
    PWMCON0bits.PWMEN0 = 1;      // Enable PWM0

    PTCON1bits.PTEN = 1;         // Enable PWM
}