#pragma once

#include <xc.h>

#define NMEA_BUF_SIZE 128

typedef struct {
    char  data[NMEA_BUF_SIZE];
    unsigned short head;
    unsigned short tail;
    unsigned short full;
} RingBuffer;

extern RingBuffer rxBuf;
extern char nmea_sentence[NMEA_BUF_SIZE];

void  RingBuffer_Init(RingBuffer *buf);
void  RingBuffer_Put(RingBuffer *buf, char c);
char  RingBuffer_Get(RingBuffer *buf);
short RingBuffer_Available(RingBuffer *buf);