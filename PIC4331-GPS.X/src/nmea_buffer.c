/*
 * File:   nmea_buffer.c
 * Author: mrkiw
 *
 * Created on April 5, 2026, 6:55 PM
 */


#include "../inc/nmea_buffer.h"
#include <string.h>

RingBuffer rxBuf;
volatile char    nmea_sentence[NMEA_BUF_SIZE];
volatile uint8_t nmea_ready = 0;

void RingBuffer_Init(RingBuffer *buf) {
    buf->head = 0;
    buf->tail = 0;
    buf->full = 0;
}
void RingBuffer_Put(RingBuffer *buf, char c) {
    if (!buf->full) {
        buf->data[buf->head] = c;
        buf->head = (buf->head + 1) % NMEA_BUF_SIZE;
        buf->full = (buf->head == buf->tail);
    }
}
char RingBuffer_Get(RingBuffer *buf) {
    char c = buf->data[buf->tail];
    buf->full = 0;
    buf->tail = (buf->tail + 1) % NMEA_BUF_SIZE;
    return c;
}
uint8_t RingBuffer_Available(RingBuffer *buf) {
    if (buf->full) return NMEA_BUF_SIZE;
    return (buf->head - buf->tail + NMEA_BUF_SIZE) % NMEA_BUF_SIZE;
}