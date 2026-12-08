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


extern Kereta listKereta[5];
extern int trainCount;
extern const int adminFee;
extern Booking Bookings[100];
extern int bookingCount;

void tampilkanKereta(void);
void clear(void);
#endif