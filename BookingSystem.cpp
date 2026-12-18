#include <iostream>
#include <cstring>
#include "BookingSystem.h"
using namespace std;

BookingSystem::BookingSystem()
    : ticketCount(0), nextTicketId(1001), ticketRoot(0), busRoot(0) {
    busIds[0] = 101; busIds[1] = 102; busIds[2] = 103; busIds[3] = 104; busIds[4] = 105;
    busFares[0] = 25; busFares[1] = 18; busFares[2] = 30; busFares[3] = 22; busFares[4] = 15;
    busHours[0] = 8; busHours[1] = 10; busHours[2] = 12; busHours[3] = 14; busHours[4] = 16;
    travelHours[0] = 3; travelHours[1] = 2; travelHours[2] = 4; travelHours[3] = 3; travelHours[4] = 2;
    busOrigins[0] = "Central Terminal";
    busOrigins[1] = "Central Terminal";
    busOrigins[2] = "Central Terminal";
    busOrigins[3] = "Central Terminal";
    busOrigins[4] = "Central Terminal";
    busDestinations[0] = "Northport";
    busDestinations[1] = "Lakeview";
    busDestinations[2] = "Hilltown";
    busDestinations[3] = "Coast City";
    busDestinations[4] = "Green Valley";
    for (int i = 0; i < BUS_COUNT; ++i) busRoot = insertAVL(busRoot, busIds[i]);
}

BookingSystem::~BookingSystem() {
    destroyBST(ticketRoot);
    destroyAVL(busRoot);
}

int BookingSystem::busIndex(int id) {
    for (int i = 0; i < BUS_COUNT; ++i)
        if (busIds[i] == id) return i;
    return -1;
}

int BookingSystem::recordIndex(int id) {
    for (int i = 0; i < ticketCount; ++i)
        if (tickets[i].passenger.id == id) return i;
    return -1;
}

bool BookingSystem::seatCompatible(int busId, int seat, char gender) {
    if (seat < 1 || seat > SEATS_PER_BUS) return false;
    int adjacentSeat = seat % 2 == 1 ? seat + 1 : seat - 1;
    for (int i = 0; i < ticketCount; ++i) {
        Passenger other = tickets[i].passenger;
        if (!tickets[i].active || tickets[i].waiting || other.busId != busId) continue;
        if (other.seat == seat) return false;
        if (other.seat == adjacentSeat && other.gender != gender) return false;
    }
    return true;
}

int BookingSystem::findAvailableSeat(int busId, char gender) {
    for (int seat = 1; seat <= SEATS_PER_BUS; ++seat)
        if (seatCompatible(busId, seat, gender)) return seat;
    return 0;
}

void BookingSystem::displayRoutes() {
    cout << "\nAvailable destinations:\n";
    for (int i = 0; i < BUS_COUNT; ++i) {
        cout << "Bus " << busIds[i] << " | " << busOrigins[i] << " -> " << busDestinations[i]
             << " | Depart " << (busHours[i] < 10 ? "0" : "") << busHours[i]
             << ":00 | Travel " << travelHours[i] << " hours | Fare $" << busFares[i] << "\n";
    }
    cout << "Choose a destination by entering its Bus ID.\n";
}

void BookingSystem::logAction(Passenger passenger, const char* action) {
    int index = busIndex(passenger.busId);
    if (index < 0) return;
    AdminLogEntry entry = {};
    entry.ticketId = passenger.id;
    entry.passengerId = passenger.passengerId;
    entry.busId = passenger.busId;
    entry.departureHour = busHours[index];
    entry.travelHours = travelHours[index];
    entry.fare = busFares[index];
    strcpy(entry.passengerName, passenger.name);
    strcpy(entry.action, action);
    strcpy(entry.origin, busOrigins[index]);
    strcpy(entry.destination, busDestinations[index]);
    adminLog.push(entry);
}

void BookingSystem::addToGate(int id) {
    int index = recordIndex(id);
    if (index < 0) return;
    int displacedId = 0;
    if (!boardingGate.enQueue(tickets[index].passenger, displacedId)) {
        cout << "Express gate is full of equal-priority passengers; ticket #"
             << id << " was not queued.\n";
        return;
    }
    if (displacedId)
        cout << "Female priority moved ticket #" << displacedId << " out of the full gate queue.\n";
}

void BookingSystem::showSeatMap(int busId) {
    if (busIndex(busId) < 0) {
        cout << "Unknown bus ID.\n";
        return;
    }
    cout << "\nBus " << busId << " seats (ticket, passenger, gender):\n";
    for (int seat = 1; seat <= SEATS_PER_BUS; seat += 2) {
        int seatsInPair = seat + 1 <= SEATS_PER_BUS ? 2 : 1;
        cout << "[";
        for (int offset = 0; offset < seatsInPair; ++offset) {
            int seatNumber = seat + offset;
            int ticketIndex = -1;
            for (int i = 0; i < ticketCount; ++i) {
                Passenger passenger = tickets[i].passenger;
                if (tickets[i].active && !tickets[i].waiting &&
                    passenger.busId == busId && passenger.seat == seatNumber) {
                    ticketIndex = i;
                    break;
                }
            }
            if (ticketIndex < 0) {
                cout << seatNumber << ":Empty";
            } else {
                Passenger passenger = tickets[ticketIndex].passenger;
                cout << seatNumber << ":#" << passenger.id << " " << passenger.name
                     << " (" << passenger.gender << ")";
            }
            if (offset == 0 && seatsInPair == 2) cout << " | ";
        }
        cout << "] ";
    }
    cout << "\n";
}

void BookingSystem::displayTicketDetails(int index) {
    Passenger passenger = tickets[index].passenger;
    int route = busIndex(passenger.busId);
    cout << "Ticket #" << passenger.id << " | Passenger #" << passenger.passengerId
         << " | " << passenger.name << " (" << (passenger.gender == 'F' ? "Female" : "Male") << ")"
         << " | Bus " << passenger.busId << " | " << busOrigins[route]
         << " -> " << busDestinations[route];
    if (tickets[index].waiting) cout << " | Waiting for a seat";
    else cout << " | Seat " << passenger.seat;
    cout << " | Depart " << (busHours[route] < 10 ? "0" : "") << busHours[route]
         << ":00 | Travel " << travelHours[route] << " hours | Fare $" << busFares[route] << "\n";
}

void BookingSystem::displayTickets() {
    bool found = false;
    cout << "\nActive bookings:\n";
    for (int i = 0; i < ticketCount; ++i) {
        if (!tickets[i].active || tickets[i].waiting) continue;
        displayTicketDetails(i);
        found = true;
    }
    if (!found) cout << "No active bookings.\n";
}

void BookingSystem::bookTicket() {
    if (ticketCount >= MAX_TICKETS) {
        cout << "Ticket storage is full; no booking was created.\n";
        return;
    }
    displayRoutes();
    Passenger passenger = {};
    int requestedSeat;
    cout << "Passenger ID: "; cin >> passenger.passengerId;
    cout << "Passenger name: "; cin >> ws; cin.getline(passenger.name, 40);
    cout << "Gender (M/F): "; cin >> passenger.gender;
    if (passenger.gender >= 'a' && passenger.gender <= 'z') passenger.gender -= 'a' - 'A';
    if (passenger.gender != 'M' && passenger.gender != 'F') {
        cout << "Booking stopped: gender must be M or F.\n";
        return;
    }
    cout << "Destination Bus ID: "; cin >> passenger.busId;
    int route = busIndex(passenger.busId);
    if (route < 0) {
        cout << "Booking stopped: select one of the Bus IDs listed above.\n";
        return;
    }
    cout << "Preferred seat (1-" << SEATS_PER_BUS << "): "; cin >> requestedSeat;
    passenger.id = nextTicketId++;
    passenger.fare = busFares[route];
    passenger.hour = busHours[route];
    int chosenSeat = seatCompatible(passenger.busId, requestedSeat, passenger.gender)
        ? requestedSeat : findAvailableSeat(passenger.busId, passenger.gender);
    passenger.seat = chosenSeat;

    TicketRecord& record = tickets[ticketCount++];
    record.passenger = passenger;
    record.active = true;
    record.waiting = chosenSeat == 0;
    record.promotedId = 0;
    logAction(passenger, chosenSeat ? "BOOKED" : "WAITING LIST");

    if (chosenSeat) {
        ticketRoot = insertBST(ticketRoot, passenger.id);
        addToGate(passenger.id);
        cout << "\nBooking confirmed: ticket #" << passenger.id << " for " << passenger.name
             << ".\nDestination: " << busDestinations[route] << " | Seat: " << chosenSeat
             << " | Departure: " << (busHours[route] < 10 ? "0" : "") << busHours[route]
             << ":00 | Travel time: " << travelHours[route] << " hours | Fare: $"
             << busFares[route] << "\n";
        if (chosenSeat != requestedSeat)
            cout << "Your requested seat was unavailable or incompatible; seat "
                 << chosenSeat << " was selected.\n";
    } else {
        waitingList.Insert(passenger);
        cout << "No valid seat is available on " << busDestinations[route]
             << ". " << passenger.name << " (ticket #" << passenger.id
             << ") has been added to the waiting list.\n";
    }
    undoStack.push(passenger.id);
}

int BookingSystem::assignWaitingPassenger(int busId, int seat) {
    int waitingAtStart = waitingList.size();
    for (int i = 0; i < waitingAtStart; ++i) {
        Passenger passenger = waitingList.Delete();
        if (passenger.busId == busId && seatCompatible(busId, seat, passenger.gender)) {
            passenger.seat = seat;
            int index = recordIndex(passenger.id);
            if (index >= 0) {
                tickets[index].passenger = passenger;
                tickets[index].active = true;
                tickets[index].waiting = false;
                ticketRoot = insertBST(ticketRoot, passenger.id);
                addToGate(passenger.id);
                logAction(passenger, "PROMOTED FROM WAITLIST");
                cout << "Waiting-list update: " << passenger.name << " (ticket #"
                     << passenger.id << ") is assigned seat " << seat << ".\n";
                return passenger.id;
            }
            return 0;
        }
        waitingList.Insert(passenger);
    }
    return 0;
}

void BookingSystem::cancelTicket() {
    int id;
    cout << "Enter the generated Ticket ID (for example 1001), not Passenger ID: ";
    cin >> id;
    int index = recordIndex(id);
    if (index < 0 || !tickets[index].active || tickets[index].waiting) {
        cout << "No active seated ticket with ID #" << id << " was found.\n";
        return;
    }
    Passenger passenger = tickets[index].passenger;
    tickets[index].active = false;
    boardingGate.remove(id);
    ticketRoot = deleteBST(ticketRoot, id);
    logAction(passenger, "CANCELLED / REFUND");
    undoStack.push(-id);
    cout << "Ticket #" << id << " for " << passenger.name << " is cancelled; seat "
         << passenger.seat << " on " << busDestinations[busIndex(passenger.busId)]
         << " is free.\n";
    tickets[index].promotedId = assignWaitingPassenger(passenger.busId, passenger.seat);
    if (!tickets[index].promotedId) cout << "No eligible passenger was waiting for this seat.\n";
}

void BookingSystem::undoLastAction() {
    int action = undoStack.show_top();
    if (!action) {
        cout << "Nothing to undo.\n";
        return;
    }
    int id = action > 0 ? action : -action;
    int index = recordIndex(id);
    if (index < 0) {
        cout << "Undo unavailable: ticket record #" << id << " was not found.\n";
        undoStack.pop();
        return;
    }

    if (action > 0) {
        TicketRecord& record = tickets[index];
        if (record.active) {
            Passenger passenger = record.passenger;
            if (record.waiting) waitingList.Remove(id);
            else {
                boardingGate.remove(id);
                ticketRoot = deleteBST(ticketRoot, id);
            }
            record.active = false;
            record.waiting = false;
            logAction(passenger, "BOOKING UNDONE");
            cout << "Undo complete: booking #" << id << " for " << passenger.name
                 << " was removed";
            cout << (passenger.seat ? " from the seat map and gate.\n" : " from the waiting list.\n");
        } else {
            cout << "Ticket #" << id << " is already inactive; no change was needed.\n";
        }
        undoStack.pop();
        return;
    }

    TicketRecord& cancelled = tickets[index];
    Passenger passenger = cancelled.passenger;
    int promotedIndex = recordIndex(cancelled.promotedId);
    if (cancelled.promotedId && promotedIndex >= 0) {
        TicketRecord& promoted = tickets[promotedIndex];
        if (!promoted.active || promoted.waiting || promoted.passenger.seat != passenger.seat) {
            cout << "Undo unavailable: the replacement passenger's booking has changed.\n";
            return;
        }
        Passenger waitingPassenger = promoted.passenger;
        boardingGate.remove(waitingPassenger.id);
        ticketRoot = deleteBST(ticketRoot, waitingPassenger.id);
        waitingPassenger.seat = 0;
        promoted.passenger = waitingPassenger;
        promoted.waiting = true;
        waitingList.InsertFront(waitingPassenger);
    }

    if (!seatCompatible(passenger.busId, passenger.seat, passenger.gender)) {
        cout << "Undo unavailable: seat " << passenger.seat
             << " is now occupied by another passenger.\n";
        if (cancelled.promotedId && promotedIndex >= 0) {
            Passenger waitingPassenger = tickets[promotedIndex].passenger;
            waitingList.Remove(waitingPassenger.id);
            waitingPassenger.seat = passenger.seat;
            tickets[promotedIndex].passenger = waitingPassenger;
            tickets[promotedIndex].waiting = false;
            ticketRoot = insertBST(ticketRoot, waitingPassenger.id);
            addToGate(waitingPassenger.id);
        }
        return;
    }

    cancelled.active = true;
    cancelled.waiting = false;
    cancelled.promotedId = 0;
    ticketRoot = insertBST(ticketRoot, id);
    addToGate(id);
    logAction(passenger, "CANCELLATION UNDONE");
    cout << "Undo complete: ticket #" << id << " for " << passenger.name
         << " was restored to seat " << passenger.seat << ".\n";
    if (promotedIndex >= 0 && tickets[promotedIndex].waiting)
        cout << "Ticket #" << tickets[promotedIndex].passenger.id
             << " was returned to the front of the waiting list.\n";
    undoStack.pop();
}

void BookingSystem::sortingDemos() {
    int vipSeats[5] = {5, 1, 4, 2, 3};
    bubbleSort(vipSeats, 5);
    cout << "\nVIP mini-bus seats (bubble sort): ";
    for (int i = 0; i < 5; ++i) cout << vipSeats[i] << (i == 4 ? '\n' : ' ');

    BusInfo buses[BUS_COUNT];
    for (int i = 0; i < BUS_COUNT; ++i) {
        buses[i].id = busIds[i];
        buses[i].fare = busFares[i];
    }
    selectionSortByFare(buses, BUS_COUNT);
    cout << "Destinations by fare (selection sort):\n";
    for (int i = 0; i < BUS_COUNT; ++i) {
        int route = busIndex(buses[i].id);
        cout << busDestinations[route] << " ($" << buses[i].fare << ") ";
    }
    cout << "\n";

    int ids[MAX_TICKETS], idCount = 0;
    Passenger departures[MAX_TICKETS];
    int departureCount = 0;
    for (int i = 0; i < ticketCount; ++i) {
        if (tickets[i].active && !tickets[i].waiting) {
            ids[idCount++] = tickets[i].passenger.id;
            departures[departureCount++] = tickets[i].passenger;
        }
    }
    if (idCount) mergeSortTicketIds(ids, 0, idCount - 1);
    cout << "Active ticket IDs (merge sort): ";
    if (!idCount) cout << "none";
    for (int i = 0; i < idCount; ++i) cout << ids[i] << (i + 1 == idCount ? '\n' : ' ');

    insertionSortByHour(departures, departureCount);
    cout << "Departures (insertion sort):\n";
    if (!departureCount) cout << "No active departures.\n";
    for (int i = 0; i < departureCount; ++i) {
        int route = busIndex(departures[i].busId);
        cout << "Ticket #" << departures[i].id << " | " << departures[i].name
             << " -> " << busDestinations[route] << " at "
             << (departures[i].hour < 10 ? "0" : "") << departures[i].hour << ":00\n";
    }

    int distances[5] = {42, 18, 75, 30, 55};
    quickSortDistances(distances, 0, 4);
    cout << "Sample route distances (quick sort): ";
    for (int i = 0; i < 5; ++i) cout << distances[i] << (i == 4 ? '\n' : ' ');
}

void BookingSystem::searchTicket() {
    int id;
    cout << "Enter generated Ticket ID: ";
    cin >> id;
    if (!searchBST(ticketRoot, id)) {
        cout << "Ticket #" << id << " is not in the active ticket registry.\n";
        return;
    }
    int index = recordIndex(id);
    if (index >= 0 && tickets[index].active) {
        cout << "Ticket found:\n";
        displayTicketDetails(index);
    }
}

void BookingSystem::displayMenu() {
    cout << "\n=== BUS BOOKING & RESERVATION ===\n"
         << "1. Book ticket (routes, seat and fare)\n"
         << "2. Cancel ticket by Ticket ID\n"
         << "3. Seat map (passenger names and Ticket IDs)\n"
         << "4. Show active bookings\n"
         << "5. Show waiting passengers\n"
         << "6. Boarding gate (female priority, maximum 5)\n"
         << "7. Undo last booking or cancellation\n"
         << "8. Route and trip activity log\n"
         << "9. Sorting demonstrations\n"
         << "10. Find ticket and passenger (BST)\n"
         << "11. Bus ID index (AVL)\n"
         << "0. Exit\nChoice: ";
}

void BookingSystem::run() {
    int choice;
    do {
        displayMenu();
        cin >> choice;
        switch (choice) {
            case 1:
                bookTicket();
                break;
            case 2:
                cancelTicket();
                break;
            case 3: {
                int id;
                cout << "Enter Bus ID: ";
                cin >> id;
                showSeatMap(id);
                break;
            }
            case 4:
                displayTickets();
                break;
            case 5:
                waitingList.Display();
                break;
            case 6:
                boardingGate.displayQueue();
                break;
            case 7:
                undoStack.displayStack();
                undoLastAction();
                break;
            case 8:
                adminLog.display();
                break;
            case 9:
                sortingDemos();
                break;
            case 10:
                searchTicket();
                break;
            case 11:
                cout << "Registered Bus IDs (AVL, sorted): ";
                inorderAVL(busRoot);
                cout << "\n";
                break;
            case 0:
                cout << "Goodbye.\n";
                break;
            default:
                cout << "Unknown choice. Enter a menu number from 0 to 11.\n";
        }
    } while (choice != 0);
}
