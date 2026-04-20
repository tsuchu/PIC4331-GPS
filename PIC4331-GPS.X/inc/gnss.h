
typedef struct {
    float    latitude;   // decimal degrees, negative = South
    float    longitude;  // decimal degrees, negative = West
    uint8_t  fix_valid;  // 1 = active fix
    float    speed_knots;
} GNSS_Data;

extern GNSS_Data gnss;

void GNSS_ProcessSentences(void);