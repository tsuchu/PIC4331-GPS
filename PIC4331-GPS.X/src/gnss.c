/*
 * File:   gnss.c
 * Author: mrkiw
 *
 * Created on April 5, 2026, 7:02 PM
 */

#include <xc.h>
#include "../inc/gnss.h"
#include "../inc/nmea_buffer.h"
#include <string.h>

GNSS_Data gnss = {0};
extern char nmea_sentence[NMEA_BUF_SIZE];

// Convert NMEA DDMM.MMMM to decimal degrees
static float nmea_to_decimal(const char *field) {
    if (!field || field[0] == '\0') return 0.0f;
    float raw = atof(field);
    int deg = (int)(raw / 100);
    float min = raw - (deg * 100);
    return deg + (min / 60.0f);
}

static unsigned short nmea_checksum_valid(const char *sentence) {
    unsigned short calc = 0;
    const char *p = sentence + 1; // skip '$'
    while (*p && *p != '*') calc ^= *p++;
    if (*p != '*') return 0;
    unsigned short received = (unsigned short)strtol(p + 1, NULL, 16);
    return (calc == received);
}

// Parse a single NMEA sentence stored in buf
static void parse_sentence(char *buf) {
    if (!nmea_checksum_valid(buf)) return;

    char *fields[20];
    unsigned short n = 0;
    char *p = buf;
    fields[n++] = p;
    while (*p && n < 20) {
        if (*p == ',' || *p == '*') {
            *p = '\0';
            fields[n++] = p + 1;
        }
        p++;
    }

    // $GNRMC = minimum recommended data, could use GNGLL but would require parser rewrite
    if (strncmp(fields[0], "$GNRMC", 6) == 0 && n >= 9) {
        gnss.fix_valid = (fields[2][0] == 'A') ? 1 : 0;
        if (gnss.fix_valid) {
            gnss.latitude  = nmea_to_decimal(fields[3]);
            if (fields[4][0] == 'S') gnss.latitude  = -gnss.latitude;
            gnss.longitude = nmea_to_decimal(fields[5]);
            if (fields[6][0] == 'W') gnss.longitude = -gnss.longitude;
            gnss.speed_knots = atof(fields[7]);
        }
    }
}

// Call this from the main loop
void GNSS_ProcessSentences(void) {
    static unsigned short idx = 0;
    static unsigned short in_sentence = 0;

    while (RingBuffer_Available(&rxBuf)) {
        char c = RingBuffer_Get(&rxBuf);
        if (c == '$') {
            idx = 0;
            in_sentence = 1;
        }
        if (in_sentence) {
            nmea_sentence[idx++] = c;
            if (idx >= NMEA_BUF_SIZE - 1) { in_sentence = 0; idx = 0; } // overflow guard
            if (c == '\n') {
                nmea_sentence[idx] = '\0';
                parse_sentence(nmea_sentence);
                in_sentence = 0;
                idx = 0;
            }
        }
    }
    
}