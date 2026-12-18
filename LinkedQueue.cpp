#include <iostream>
#include "LinkedQueue.h"
using namespace std;

struct WaitNode {
    Passenger passenger;
    WaitNode* next;
    WaitNode(Passenger value) : passenger(value), next(0) {}
};

LinkedQueue::LinkedQueue() : front(0), rear(0), count(0) {}

LinkedQueue::~LinkedQueue() {
    while (!isEmpty()) Delete();
}

bool LinkedQueue::isEmpty() {
    return front == 0;
}

int LinkedQueue::size() {
    return count;
}

void LinkedQueue::Insert(Passenger value) {
    WaitNode* node = new WaitNode(value);
    if (isEmpty()) front = rear = node;
    else {
        rear->next = node;
        rear = node;
    }
    ++count;
}

void LinkedQueue::InsertFront(Passenger value) {
    WaitNode* node = new WaitNode(value);
    if (isEmpty()) {
        front = rear = node;
    } else {
        node->next = front;
        front = node;
    }
    ++count;
}

bool LinkedQueue::Remove(int ticketId) {
    WaitNode* previous = 0;
    WaitNode* current = front;
    while (current && current->passenger.id != ticketId) {
        previous = current;
        current = current->next;
    }
    if (!current) return false;
    if (previous) previous->next = current->next;
    else front = current->next;
    if (rear == current) rear = previous;
    delete current;
    --count;
    return true;
}

Passenger LinkedQueue::Delete() {
    Passenger empty = {};
    if (isEmpty()) return empty;
    WaitNode* old = front;
    Passenger value = old->passenger;
    front = front->next;
    if (!front) rear = 0;
    delete old;
    --count;
    return value;
}

void LinkedQueue::Display() {
    if (isEmpty()) {
        cout << "Waiting list is empty.\n";
        return;
    }
    cout << "Waiting list (front to rear):\n";
    for (WaitNode* node = front; node; node = node->next) {
        cout << "Ticket " << node->passenger.id << " | Passenger "
             << node->passenger.passengerId << " | " << node->passenger.name
             << " | Bus " << node->passenger.busId << "\n";
    }
}
