/*
 * File:   buildings.c
 * Author: mrkiw
 *
 * Created on April 5, 2026, 9:01 PM
 */


#include "../inc/buildings.h"
#include <xc.h>

const char* Building_GetCurrent(float lat, float lon) {
    for (int i = 0; campus_buildings[i].name != NULL; i++) {
        if (lat  >= campus_buildings[i].lat_min &&
            lat  <= campus_buildings[i].lat_max &&
            lon  >= campus_buildings[i].lon_min &&
            lon  <= campus_buildings[i].lon_max) {
            return campus_buildings[i].name;
        }
    }
    return campus_buildings[0].name;
}