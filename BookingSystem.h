#ifndef BOOKING_SYSTEM_H
#define BOOKING_SYSTEM_H

#include "ArrayStack.h"
#include "LinkedStack.h"
#include "ArrayQueue.h"
#include "LinkedQueue.h"
#include "Sorting.h"
#include "BST.h"
#include "AVL.h"

struct TicketRecord {
    Passenger passenger;
    bool active;
    bool waiting;
    int promotedId;
};

class BookingSystem {
    enum { SEATS_PER_BUS = 3, MAX_TICKETS = 100, BUS_COUNT = 5 };

    TicketRecord tickets[MAX_TICKETS];
    int ticketCount;
    int nextTicketId;
    int busIds[BUS_COUNT];
    int busFares[BUS_COUNT];
    int busHours[BUS_COUNT];
    int travelHours[BUS_COUNT];
    const char* busOrigins[BUS_COUNT];
    const char* busDestinations[BUS_COUNT];
    ArrayStack undoStack;
    LinkedStack adminLog;
    ArrayQueue boardingGate;
    LinkedQueue waitingList;
    BSTNode* ticketRoot;
    AVLNode* busRoot;

    int busIndex(int id);
    int recordIndex(int id);
    bool seatCompatible(int busId, int seat, char gender);
    int findAvailableSeat(int busId, char gender);
    void addToGate(int id);
    void displayRoutes();
    void logAction(Passenger passenger, const char* action);
    void showSeatMap(int busId);
    void displayTickets();
    void displayTicketDetails(int index);
    void bookTicket();
    int assignWaitingPassenger(int busId, int seat);
    void cancelTicket();
    void undoLastAction();
    void sortingDemos();
    void searchTicket();
    void displayMenu();

public:
    BookingSystem();
    ~BookingSystem();
    void run();
};

#endif
