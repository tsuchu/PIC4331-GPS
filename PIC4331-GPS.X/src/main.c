/*
 * File:   main.c
 * Author: abilbro
 *
 * Created on March 26, 2026, 11:22 AM
 */

#include <xc.h>
#include "../inc/picgps_setup.h"
#include "../inc/pic_pins.h"
#include "../inc/xc8_oled.h"
#include "../inc/nmea_buffer.h"
#include "../inc/gnss.h"

void main(void) {
    pic_setup();
    init_all();
    RingBuffer_Init(&rxBuf);
    
    for (;;) {
        GNSS_ProcessSentences();

        oled_writeCMD(OLED_CLEAR_DISP);
        oled_writeCMD(OLED_RETRN_HOME);

        //const char *building = Building_GetCurrent(gnss.latitude, gnss.longitude);

        oled_writeSTR("Building:");
        oled_writeCMD(OLED_GO_TO_LINE2);
        oled_writeSTR("placeholder");
    }
    
    return;
}
