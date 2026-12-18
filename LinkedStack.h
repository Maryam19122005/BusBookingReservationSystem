#ifndef LINKED_STACK_H
#define LINKED_STACK_H

struct LogNode;

struct AdminLogEntry {
    int ticketId;
    int passengerId;
    int busId;
    int departureHour;
    int travelHours;
    int fare;
    char passengerName[40];
    char action[24];
    char origin[32];
    char destination[32];
};

class LinkedStack {
    LogNode* top;
public:
    LinkedStack();
    ~LinkedStack();
    void push(AdminLogEntry entry);
    AdminLogEntry pop();
    void display();
};

#endif
