#include <iostream>
#include "ArrayQueue.h"
using namespace std;

ArrayQueue::ArrayQueue() : front(-1), rear(-1), count(0) {}

bool ArrayQueue::isFull() {
    return count == LIMIT;
}

bool ArrayQueue::isEmpty() {
    return count == 0;
}

bool ArrayQueue::enQueue(Passenger passenger, int& displacedId) {
    displacedId = 0;
    Passenger ordered[LIMIT];
    int size = count;
    for (int i = 0; i < size; ++i) ordered[i] = data[(front + i) % LIMIT];

    if (size == LIMIT) {
        if (passenger.gender != 'F') return false;
        int lastMale = -1;
        for (int i = 0; i < size; ++i)
            if (ordered[i].gender == 'M') lastMale = i;
        if (lastMale < 0) return false;
        displacedId = ordered[lastMale].id;
        for (int i = lastMale; i < size - 1; ++i) ordered[i] = ordered[i + 1];
        --size;
    }

    int position = size;
    if (passenger.gender == 'F') {
        for (int i = 0; i < size; ++i) {
            if (ordered[i].gender == 'M') {
                position = i;
                break;
            }
        }
    }
    for (int i = size; i > position; --i) ordered[i] = ordered[i - 1];
    ordered[position] = passenger;
    ++size;

    front = 0;
    rear = size - 1;
    count = size;
    for (int i = 0; i < size; ++i) data[i] = ordered[i];
    return true;
}

Passenger ArrayQueue::deQueue() {
    Passenger empty = {};
    if (isEmpty()) return empty;
    Passenger passenger = data[front];
    if (--count == 0) front = rear = -1;
    else front = (front + 1) % LIMIT;
    return passenger;
}

bool ArrayQueue::remove(int ticketId) {
    if (isEmpty()) return false;
    Passenger kept[LIMIT];
    int keptCount = 0;
    bool removed = false;
    for (int i = 0; i < count; ++i) {
        Passenger current = data[(front + i) % LIMIT];
        if (current.id == ticketId && !removed) {
            removed = true;
        } else {
            kept[keptCount++] = current;
        }
    }
    if (!removed) return false;
    front = rear = -1;
    count = 0;
    int displacedId;
    for (int i = 0; i < keptCount; ++i) enQueue(kept[i], displacedId);
    return true;
}

void ArrayQueue::displayQueue() {
    if (isEmpty()) {
        cout << "Boarding gate is empty.\n";
        return;
    }
    cout << "Boarding order (female priority, maximum 5):\n";
    for (int i = 0; i < count; ++i) {
        Passenger passenger = data[(front + i) % LIMIT];
        cout << i + 1 << ". Ticket #" << passenger.id << " | " << passenger.name
             << " (" << (passenger.gender == 'F' ? "Female" : "Male") << ")\n";
    }
}
