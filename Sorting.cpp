#include "Sorting.h"

void bubbleSort(int values[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - i - 1; ++j) {
            if (values[j] > values[j + 1]) {
                int temp = values[j];
                values[j] = values[j + 1];
                values[j + 1] = temp;
            }
        }
    }
}

void insertionSortByHour(Passenger values[], int n) {
    for (int i = 1; i < n; ++i) {
        Passenger key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j].hour > key.hour) {
            values[j + 1] = values[j];
            --j;
        }
        values[j + 1] = key;
    }
}

void selectionSortByFare(BusInfo values[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int smallest = i;
        for (int j = i + 1; j < n; ++j) {
            if (values[j].fare < values[smallest].fare) smallest = j;
        }
        BusInfo temp = values[i];
        values[i] = values[smallest];
        values[smallest] = temp;
    }
}

void mergeTicketIds(int values[], int left, int middle, int right) {
    int leftSize = middle - left + 1;
    int rightSize = right - middle;
    int* L = new int[leftSize];
    int* R = new int[rightSize];
    for (int i = 0; i < leftSize; ++i) L[i] = values[left + i];
    for (int i = 0; i < rightSize; ++i) R[i] = values[middle + 1 + i];
    int i = 0, j = 0, k = left;
    while (i < leftSize && j < rightSize)
        values[k++] = L[i] <= R[j] ? L[i++] : R[j++];
    while (i < leftSize) values[k++] = L[i++];
    while (j < rightSize) values[k++] = R[j++];
    delete[] L;
    delete[] R;
}

void mergeSortTicketIds(int values[], int left, int right) {
    if (left >= right) return;
    int middle = left + (right - left) / 2;
    mergeSortTicketIds(values, left, middle);
    mergeSortTicketIds(values, middle + 1, right);
    mergeTicketIds(values, left, middle, right);
}

int partitionDistances(int values[], int low, int high) {
    int pivot = values[high];
    int smaller = low - 1;
    for (int i = low; i < high; ++i) {
        if (values[i] <= pivot) {
            ++smaller;
            int temp = values[smaller];
            values[smaller] = values[i];
            values[i] = temp;
        }
    }
    int temp = values[smaller + 1];
    values[smaller + 1] = values[high];
    values[high] = temp;
    return smaller + 1;
}

void quickSortDistances(int values[], int low, int high) {
    if (low >= high) return;
    int pivot = partitionDistances(values, low, high);
    quickSortDistances(values, low, pivot - 1);
    quickSortDistances(values, pivot + 1, high);
}
