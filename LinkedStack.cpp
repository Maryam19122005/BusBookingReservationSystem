#include <iostream>
#include "LinkedStack.h"
using namespace std;

struct LogNode {
    AdminLogEntry entry;
    LogNode* next;
    LogNode(AdminLogEntry value) : entry(value), next(0) {}
};

LinkedStack::LinkedStack() : top(0) {}

LinkedStack::~LinkedStack() {
    while (top) pop();
}

void LinkedStack::push(AdminLogEntry entry) {
    LogNode* node = new LogNode(entry);
    node->next = top;
    top = node;
}

AdminLogEntry LinkedStack::pop() {
    AdminLogEntry empty = {};
    if (!top) return empty;
    LogNode* old = top;
    AdminLogEntry entry = old->entry;
    top = top->next;
    delete old;
    return entry;
}

void LinkedStack::display() {
    if (!top) {
        cout << "Admin log is empty.\n";
        return;
    }
    cout << "Recent trip activity:\n";
    for (LogNode* node = top; node; node = node->next) {
        AdminLogEntry entry = node->entry;
        cout << "Ticket #" << entry.ticketId << " | " << entry.passengerName
             << " | " << entry.action << " | Bus " << entry.busId
             << " | " << entry.origin << " -> " << entry.destination
             << " | Depart " << (entry.departureHour < 10 ? "0" : "")
             << entry.departureHour << ":00 | Travel " << entry.travelHours
             << "h | Fare $" << entry.fare << "\n";
    }
}
