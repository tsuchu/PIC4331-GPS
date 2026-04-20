#include <xc.h>
typedef struct {
    const char *name;
    float lat_min, lat_max;
    float lon_min, lon_max;
} Building;

// Example: populate with your campus building coordinates
// Get real coordinates from Google Maps or your campus GIS data
const Building campus_buildings[] = {
    { "Test", 0, 0, 0, 0 },
    { "Engineering", 39.77377f, 39.77419f, -86.17287f, -86.17203f },
    { "Herron", 39.77071f, 39.77135f, -86.17220f, -86.17056f},
    { "Univ. Library", 39.77250f, 39.77348f, -86.17275f, -86.17174f },
    { "Science", 39.77296f, 39.77356f, -86.17094f, -86.17036f },
    { "Labratory", 39.77373f, 39.77415f, -86.17125f, -86.17033f },
    { "Innovation", 39.77383f, 39.77414f, -86.16982f, -86.16877f },
    { "Gateway", 39.77479f, 39.77588f, -86.16952f, -86.16864f },
    { "Blackford", 39.77464f, 39.77557f, -86.17100f, -86.17027f },
    { NULL, 0, 0, 0, 0 }  // sentinel
};

const char* Building_GetCurrent(float lat, float lon);