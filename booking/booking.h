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

Kereta listKereta[5] = {
    {
        .trainId       = "KA101",
        .trainName     = "Argo Bromo Anggrek",
        .origin        = "Gambir",
        .destination   = "Surabaya Pasarturi",
        .departureTime = "08:20",
        .departDate    = "2026-12-20",
        .trainclass    = "Eksekutif",
        .price         = 650000,
        .availableseat = 100
    },
    {
        .trainId       = "KA102",
        .trainName     = "Gajayana",
        .origin        = "Gambir",
        .destination   = "Malang",
        .departureTime = "18:40",
        .departDate    = "2026-12-20",
        .trainclass    = "Eksekutif",
        .price         = 720000,
        .availableseat = 100
    },
    {
        .trainId       = "KA103",
        .trainName     = "Matarmaja",
        .origin        = "Pasar Senen",
        .destination   = "Malang",
        .departureTime = "10:15",
        .departDate    = "2026-12-21",
        .trainclass    = "Ekonomi",
        .price         = 245000,
        .availableseat = 100
    },
    {
        .trainId       = "KA104",
        .trainName     = "Malioboro Ekspres",
        .origin        = "Malang",
        .destination   = "Yogyakarta",
        .departureTime = "08:00",
        .departDate    = "2026-12-22",
        .trainclass    = "Bisnis",
        .price         = 300000,
        .availableseat = 100
    },
    {
        .trainId       = "KA105",
        .trainName     = "Penataran",
        .origin        = "Surabaya Kota",
        .destination   = "Malang",
        .departureTime = "09:30",
        .departDate    = "2026-12-23",
        .trainclass    = "Ekonomi",
        .price         = 15000,
        .availableseat = 100
    }
};
const int adminFee;
int trainCount = 5;
Booking Bookings[3];
int bookingCount = 0;
#endif