#ifndef BOOKING_H
#define BOOKING_H
#include <stdbool.h>
typedef struct kereta{
    char trainId[10];
    char trainName[50];
    char origin[50];
    char destination[50];
    char departureTime[20];
    char departDate[20];
    char trainclass[15];
    int price;
    bool seats[25][4];
    int availableseat;
}Kereta;

#endif