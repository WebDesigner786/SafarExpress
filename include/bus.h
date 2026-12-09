// bus.h
// All the data types of Safar Express (structs + enums) and the
// functions that work on them.
// Part of: Muhammad Abdullah (data model)

#ifndef BUS_H
#define BUS_H

#include <string>
using namespace std;

const int ROWS = 10;          // every bus has 10 rows of seats
const int COLS = 4;           // 4 seats in a row: 2 + aisle + 2
const int MAX_ROUTES = 6;
const int MAX_TICKETS = 500;

// a seat can only be in one of these two states
enum SeatStatus { EMPTY, BOOKED };

// passenger type decides the discount
enum PassengerType { ADULT, STUDENT, CHILD };

struct Seat {
    SeatStatus status;
    int ticketId;       // ticket that owns this seat, -1 when empty
};

struct Route {
    string from;
    string to;
    string departure;
    int fare;                   // base fare in rupees
    Seat seats[ROWS][COLS];     // 2D array = seat map of the bus
};

struct Ticket {
    int id;
    string name;
    string cnic;
    string phone;
    PassengerType type;
    int routeIndex;     // which route (index in routes array)
    int row;
    int col;
    int price;          // fare after discount
    bool active;        // false means the ticket was cancelled
};

// the whole program data is kept inside one struct
struct BusSystem {
    Route routes[MAX_ROUTES];
    int routeCount;
    Ticket tickets[MAX_TICKETS];
    int ticketCount;
    int nextId;         // id for the next new ticket
};

// ---------- logic.cpp ----------
void setupRoutes(BusSystem* sys);
bool isValidName(string name);
bool isValidCnic(string cnic);
bool isValidPhone(string phone);
int calculateFare(int baseFare, PassengerType type);
string typeName(PassengerType type);
string seatLabel(int row, int col);
int bookSeat(BusSystem* sys, int routeIndex, int row, int col,
             string name, string cnic, string phone, PassengerType type, string& error);
bool cancelTicket(BusSystem* sys, int id);
Ticket* findTicket(BusSystem* sys, int id);
int searchTickets(BusSystem* sys, string key, Ticket* results[]);
void sortByName(Ticket* list[], int n);
int bookedSeats(Route* route);
int routeRevenue(BusSystem* sys, int routeIndex);

// ---------- filehandler.cpp ----------
void saveTickets(BusSystem* sys);
void loadTickets(BusSystem* sys);
bool exportTicket(BusSystem* sys, Ticket* t);
bool checkLogin(string username, string password);

#endif
