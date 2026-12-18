#ifndef ARRAY_QUEUE_H
#define ARRAY_QUEUE_H

#include "LinkedQueue.h"

class ArrayQueue {
    static const int LIMIT = 5;
    Passenger data[LIMIT];
    int front;
    int rear;
    int count;
public:
    ArrayQueue();
    bool isFull();
    bool isEmpty();
    bool enQueue(Passenger passenger, int& displacedId);
    Passenger deQueue();
    bool remove(int ticketId);
    void displayQueue();
};

#endif
