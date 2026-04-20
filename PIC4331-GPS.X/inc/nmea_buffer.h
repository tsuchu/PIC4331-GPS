#include <xc.h>

#define NMEA_BUF_SIZE 128

typedef struct {
    char    data[NMEA_BUF_SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t full;
} RingBuffer;

extern RingBuffer rxBuf;
extern volatile char nmea_sentence[NMEA_BUF_SIZE];
extern volatile uint8_t nmea_ready;

void RingBuffer_Init(RingBuffer *buf);
void RingBuffer_Put(RingBuffer *buf, char c);
char RingBuffer_Get(RingBuffer *buf);
uint8_t RingBuffer_Available(RingBuffer *buf);