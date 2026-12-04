#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include "booking.h"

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

const int adminFee = 10000;
int trainCount = 5;
Booking Bookings[3];
int bookingCount = 0;

// Source - https://stackoverflow.com/a/36253316
// Posted by nbro
// Retrieved 2026-12-04, License - CC BY-SA 3.0

void clear(){
    #if defined(__linux__) || defined(__unix__) || defined(__APPLE__)
        system("clear");
    #endif

    #if defined(_WIN32) || defined(_WIN64)
        system("cls");
    #endif
}


//untuk lihat list kereta
void showTrains(){
    clear();
    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");
    printf("| %-8s | %-18s | %-13s | %-18s | %-9s | %-16s | %-8s | %-4s |\n",
           "Train ID", "Nama Kereta", "Asal", "Tujuan", "Kelas", "Berangkat", "Harga", "Sisa");
    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");

    for(int i = 0; i < trainCount; i++){
        Kereta k = listKereta[i];
        printf("| %-8s | %-18.18s | %-13.13s | %-18.18s | %-9s | %-10s %-5s | Rp%6d | %4d |\n",
               k.trainId, k.trainName, k.origin, k.destination,
               k.trainclass, k.departDate, k.departureTime, k.price, k.availableseat);
    }

    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");
}

