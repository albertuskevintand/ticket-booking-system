#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include "booking.h"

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