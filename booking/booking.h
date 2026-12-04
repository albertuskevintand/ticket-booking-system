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

typedef struct booking{
    char bookingCode[10];
    char passangerName[50];
    char trainId[10];
    int selectedRow;
    int selectedCol;
    int passangerType;
    int totalPrice;
}Booking;

const int adminFee;
Kereta listKereta[5];
int trainCount = 0;
Booking Bookings[3];
int bookingCount = 0;
#endif