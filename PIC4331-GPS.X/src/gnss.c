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
#include <stdlib.h>
#include <stdio.h>

GNSS_Data gnss = {0};

// Convert NMEA DDMM.MMMM to decimal degrees
static float nmea_to_decimal(const char *field) {
    if (!field || field[0] == '\0') return 0.0f;
    float raw = atof(field);
    int deg = (int)(raw / 100);
    float min = raw - (deg * 100);
    return deg + (min / 60.0f);
}

static uint8_t nmea_checksum_valid(const char *sentence) {
    uint8_t calc = 0;
    const char *p = sentence + 1; // skip '$'
    while (*p && *p != '*') calc ^= *p++;
    if (*p != '*') return 0;
    uint8_t received = (uint8_t)strtol(p + 1, NULL, 16);
    return (calc == received);
}

// Parse a single NMEA sentence stored in buf
static void parse_sentence(char *buf) {
    if (!nmea_checksum_valid(buf)) return;

    char *fields[20];
    uint8_t n = 0;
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
            printf("Lat:%f \nLong:%f", gnss.latitude, gnss.longitude);
        }
    }
}

// Call this from the main loop
void GNSS_ProcessSentences(void) {
    static char sentence[NMEA_BUF_SIZE];
    static uint8_t idx = 0;
    static uint8_t in_sentence = 0;

    while (RingBuffer_Available(&rxBuf)) {
        char c = RingBuffer_Get(&rxBuf);
        if (c == '$') {
            idx = 0;
            in_sentence = 1;
        }
        if (in_sentence) {
            sentence[idx++] = c;
            if (idx >= NMEA_BUF_SIZE - 1) { in_sentence = 0; idx = 0; } // overflow guard
            if (c == '\n') {
                sentence[idx] = '\0';
                parse_sentence(sentence);
                in_sentence = 0;
                idx = 0;
            }
        }
    }
    
}