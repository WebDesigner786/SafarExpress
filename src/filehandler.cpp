// filehandler.cpp
// Saving and loading tickets, printing a ticket receipt and checking
// the staff login. Everything is stored in simple text files inside
// the data folder.
// Part of: Muhammad Abdullah

#include "bus.h"
#include <fstream>
#include <sstream>

const string TICKETS_FILE = "data/tickets.txt";
const string USERS_FILE = "data/users.txt";

// file format:
// first line  -> next ticket id
// other lines -> id|name|cnic|phone|type|route|row|col|price|active
void saveTickets(BusSystem* sys)
{
    ofstream file(TICKETS_FILE);
    if (!file)
        return;     // could not open the file, nothing to do

    file << sys->nextId << endl;
    for (int i = 0; i < sys->ticketCount; i++) {
        Ticket* t = &sys->tickets[i];
        file << t->id << "|" << t->name << "|" << t->cnic << "|" << t->phone << "|"
             << t->type << "|" << t->routeIndex << "|" << t->row << "|" << t->col << "|"
             << t->price << "|" << t->active << endl;
    }
    file.close();
}

void loadTickets(BusSystem* sys)
{
    sys->ticketCount = 0;
    sys->nextId = 1001;

    ifstream file(TICKETS_FILE);
    if (!file)
        return;     // first run, the file does not exist yet

    string line;
    if (getline(file, line)) {
        try {
            sys->nextId = stoi(line);
        } catch (...) {
            sys->nextId = 1001;
        }
    }

    while (getline(file, line) && sys->ticketCount < MAX_TICKETS) {
        if (line == "")
            continue;

        // split the line on '|'
        string part[10];
        stringstream ss(line);
        for (int i = 0; i < 10; i++)
            getline(ss, part[i], '|');

        Ticket t;
        try {
            t.id = stoi(part[0]);
            t.name = part[1];
            t.cnic = part[2];
            t.phone = part[3];
            t.type = (PassengerType)stoi(part[4]);
            t.routeIndex = stoi(part[5]);
            t.row = stoi(part[6]);
            t.col = stoi(part[7]);
            t.price = stoi(part[8]);
            t.active = (part[9] == "1");
        } catch (...) {
            continue;   // broken line, skip it
        }

        // skip lines that point to a seat that does not exist
        if (t.routeIndex < 0 || t.routeIndex >= sys->routeCount ||
            t.row < 0 || t.row >= ROWS || t.col < 0 || t.col >= COLS)
            continue;

        if (t.active) {
            Seat* seat = &sys->routes[t.routeIndex].seats[t.row][t.col];
            if (seat->status == BOOKED)
                continue;   // seat already taken by another line, ignore this one
            seat->status = BOOKED;
            seat->ticketId = t.id;
        }

        sys->tickets[sys->ticketCount] = t;
        sys->ticketCount++;

        if (t.id >= sys->nextId)
            sys->nextId = t.id + 1;
    }
    file.close();
}

// writes a receipt like data/ticket_1001.txt
bool exportTicket(BusSystem* sys, Ticket* t)
{
    if (t == nullptr)
        return false;

    Route* r = &sys->routes[t->routeIndex];
    ofstream file("data/ticket_" + to_string(t->id) + ".txt");
    if (!file)
        return false;

    file << "========================================" << endl;
    file << "              SAFAR EXPRESS" << endl;
    file << "           Bus Ticket Receipt" << endl;
    file << "========================================" << endl;
    file << "Ticket No   : " << t->id << endl;
    file << "Passenger   : " << t->name << endl;
    file << "CNIC        : " << t->cnic << endl;
    file << "Phone       : " << t->phone << endl;
    file << "Route       : " << r->from << " to " << r->to << endl;
    file << "Departure   : " << r->departure << endl;
    file << "Seat        : " << seatLabel(t->row, t->col) << endl;
    file << "Type        : " << typeName(t->type) << endl;
    file << "Base fare   : Rs. " << r->fare << endl;
    file << "Discount    : Rs. " << r->fare - t->price << endl;
    file << "Total paid  : Rs. " << t->price << endl;
    file << "Status      : " << (t->active ? "Confirmed" : "Cancelled") << endl;
    file << "========================================" << endl;
    file << "  Please reach 20 minutes before time." << endl;
    file.close();
    return true;
}

// users.txt has one "username password" pair on each line
bool checkLogin(string username, string password)
{
    ifstream file(USERS_FILE);
    if (!file) {
        // if the file is missing we still allow the default account
        return username == "admin" && password == "1234";
    }

    string u, p;
    while (file >> u >> p) {
        if (u == username && p == password)
            return true;
    }
    return false;
}
