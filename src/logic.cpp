// logic.cpp
// The rules of the system: fares, input checks, booking, cancelling,
// searching and sorting tickets.
// Part of: Muhammad Momin

#include "bus.h"

// adds one route to the system and marks all its seats as empty
void addRoute(BusSystem* sys, string from, string to, string departure, int fare)
{
    Route* r = &sys->routes[sys->routeCount];
    r->from = from;
    r->to = to;
    r->departure = departure;
    r->fare = fare;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            r->seats[i][j].status = EMPTY;
            r->seats[i][j].ticketId = -1;
        }
    }
    sys->routeCount++;
}

void setupRoutes(BusSystem* sys)
{
    sys->routeCount = 0;
    addRoute(sys, "Islamabad", "Lahore", "08:00 AM", 3500);
    addRoute(sys, "Islamabad", "Peshawar", "09:30 AM", 1800);
    addRoute(sys, "Islamabad", "Multan", "11:00 AM", 4200);
    addRoute(sys, "Rawalpindi", "Abbottabad", "02:00 PM", 1500);
    addRoute(sys, "Islamabad", "Karachi", "06:00 PM", 8500);
    addRoute(sys, "Lahore", "Islamabad", "09:00 PM", 3500);
}

// small helper: makes every letter lowercase (used for search + sort)
string toLowerText(string text)
{
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] >= 'A' && text[i] <= 'Z')
            text[i] = text[i] + 32;
    }
    return text;
}

// name must be at least 3 characters, only letters and spaces
bool isValidName(string name)
{
    if (name.length() < 3 || name[0] == ' ')
        return false;

    for (int i = 0; i < (int)name.length(); i++) {
        char c = name[i];
        bool isLetter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        if (!isLetter && c != ' ')
            return false;
    }
    return true;
}

// CNIC must be exactly 13 digits (we don't use dashes)
bool isValidCnic(string cnic)
{
    if (cnic.length() != 13)
        return false;

    for (int i = 0; i < 13; i++) {
        if (cnic[i] < '0' || cnic[i] > '9')
            return false;
    }
    return true;
}

// phone must be 11 digits and start with 03
bool isValidPhone(string phone)
{
    if (phone.length() != 11 || phone[0] != '0' || phone[1] != '3')
        return false;

    for (int i = 0; i < 11; i++) {
        if (phone[i] < '0' || phone[i] > '9')
            return false;
    }
    return true;
}

// students get 20% off, children pay half
int calculateFare(int baseFare, PassengerType type)
{
    if (type == STUDENT)
        return baseFare - (baseFare * 20 / 100);
    if (type == CHILD)
        return baseFare / 2;
    return baseFare;
}

string typeName(PassengerType type)
{
    switch (type) {
        case ADULT:   return "Adult";
        case STUDENT: return "Student";
        case CHILD:   return "Child";
    }
    return "Unknown";
}

// turns row/col into a label like "3B"
string seatLabel(int row, int col)
{
    string label = to_string(row + 1);
    label += (char)('A' + col);
    return label;
}

// books a seat. returns the new ticket id, or -1 if something is wrong
// (the reason is written into error)
int bookSeat(BusSystem* sys, int routeIndex, int row, int col,
             string name, string cnic, string phone, PassengerType type, string& error)
{
    if (routeIndex < 0 || routeIndex >= sys->routeCount || row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        error = "Invalid seat selected.";
        return -1;
    }

    Route* route = &sys->routes[routeIndex];
    Seat* seat = &route->seats[row][col];

    if (seat->status == BOOKED) {
        error = "This seat is already booked.";
        return -1;
    }
    if (!isValidName(name)) {
        error = "Name should have at least 3 letters (letters only).";
        return -1;
    }
    if (!isValidCnic(cnic)) {
        error = "CNIC must be exactly 13 digits.";
        return -1;
    }
    if (!isValidPhone(phone)) {
        error = "Phone must be 11 digits and start with 03.";
        return -1;
    }
    if (sys->ticketCount >= MAX_TICKETS) {
        error = "Ticket storage is full.";
        return -1;
    }

    // fill the next free ticket in the array
    Ticket* t = &sys->tickets[sys->ticketCount];
    t->id = sys->nextId;
    t->name = name;
    t->cnic = cnic;
    t->phone = phone;
    t->type = type;
    t->routeIndex = routeIndex;
    t->row = row;
    t->col = col;
    t->price = calculateFare(route->fare, type);
    t->active = true;

    sys->ticketCount++;
    sys->nextId++;

    // mark the seat as taken
    seat->status = BOOKED;
    seat->ticketId = t->id;

    return t->id;
}

// returns a pointer to the ticket with this id, or nullptr if not found
Ticket* findTicket(BusSystem* sys, int id)
{
    for (int i = 0; i < sys->ticketCount; i++) {
        if (sys->tickets[i].id == id)
            return &sys->tickets[i];
    }
    return nullptr;
}

// cancels a ticket and frees its seat again
bool cancelTicket(BusSystem* sys, int id)
{
    Ticket* t = findTicket(sys, id);
    if (t == nullptr || !t->active)
        return false;

    t->active = false;
    Seat* seat = &sys->routes[t->routeIndex].seats[t->row][t->col];
    seat->status = EMPTY;
    seat->ticketId = -1;
    return true;
}

// linear search on name or CNIC. matching tickets are put in results[]
// (as pointers, so no copying). returns how many were found.
// an empty key means "show all".
int searchTickets(BusSystem* sys, string key, Ticket* results[])
{
    int found = 0;
    key = toLowerText(key);

    for (int i = 0; i < sys->ticketCount; i++) {
        Ticket* t = &sys->tickets[i];
        if (!t->active)
            continue;

        bool nameMatch = toLowerText(t->name).find(key) != string::npos;
        bool cnicMatch = t->cnic.find(key) != string::npos;
        if (key == "" || nameMatch || cnicMatch) {
            results[found] = t;
            found++;
        }
    }
    return found;
}

// bubble sort A to Z by name. we only swap the pointers, not the tickets
void sortByName(Ticket* list[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (toLowerText(list[j]->name) > toLowerText(list[j + 1]->name)) {
                Ticket* temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

int bookedSeats(Route* route)
{
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (route->seats[i][j].status == BOOKED)
                count++;
        }
    }
    return count;
}

int routeRevenue(BusSystem* sys, int routeIndex)
{
    int total = 0;
    for (int i = 0; i < sys->ticketCount; i++) {
        if (sys->tickets[i].active && sys->tickets[i].routeIndex == routeIndex)
            total += sys->tickets[i].price;
    }
    return total;
}
