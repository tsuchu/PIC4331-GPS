/*
 * File:   buildings.c
 * Author: mrkiw
 *
 * Created on April 5, 2026, 9:01 PM
 */


//#include "../inc/buildings.h"
//#include <xc.h>
//
//// Example: populate with your campus building coordinates
//// Get real coordinates from Google Maps or your campus GPS data
//const Building campus_buildings[6] = {
//    { "Engineering", 39.77377f, 39.77419f, -86.17287f, -86.17203f },
//    //{ "Univ. Library", 39.77250f, 39.77348f, -86.17275f, -86.17174f },
//    //{ "Science", 39.77296f, 39.77356f, -86.17094f, -86.17036f },
//    //{ "Labratory", 39.77373f, 39.77415f, -86.17125f, -86.17033f },
//    //{ "Blackford", 39.77464f, 39.77557f, -86.17100f, -86.17027f },
//    //{ NULL, 0, 0, 0, 0 }  // sentinel
//};
//
//const char* Building_GetCurrent(float lat, float lon) {
//    for (int i = 0; campus_buildings[i].name != NULL; i++) {
//        if (lat  >= campus_buildings[i].lat_min &&
//            lat  <= campus_buildings[i].lat_max &&
//            lon  >= campus_buildings[i].lon_min &&
//            lon  <= campus_buildings[i].lon_max) {
//            return campus_buildings[i].name;
//        }
//    }
//    return campus_buildings[0].name;
//}