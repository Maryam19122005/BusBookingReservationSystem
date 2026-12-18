#ifndef SORTING_H
#define SORTING_H

#include "LinkedQueue.h"

struct BusInfo {
    int id;
    int fare;
};

void bubbleSort(int values[], int n);
void insertionSortByHour(Passenger values[], int n);
void selectionSortByFare(BusInfo values[], int n);
void mergeSortTicketIds(int values[], int left, int right);
void quickSortDistances(int values[], int low, int high);

#endif
