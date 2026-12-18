#ifndef LINKED_QUEUE_H
#define LINKED_QUEUE_H

struct Passenger {
    int id;
    int passengerId;
    char name[40];
    char gender;
    int busId;
    int seat;
    int fare;
    int hour;
};

struct WaitNode;

class LinkedQueue {
    WaitNode* front;
    WaitNode* rear;
    int count;
public:
    LinkedQueue();
    ~LinkedQueue();
    bool isEmpty();
    int size();
    void Insert(Passenger value);
    void InsertFront(Passenger value);
    bool Remove(int ticketId);
    Passenger Delete();
    void Display();
};

#endif
