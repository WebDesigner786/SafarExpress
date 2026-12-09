# Safar Express: Bus Ticket Booking System

Semester project for **CS-110 Fundamentals of Computer Programming (FoCP)**, BSCS-16 Section D, NUST SEECS.
Instructor: Sir Shah Khalid

| Member | CMS ID |
|---|---|
| Muhammad Abdullah | 586264 |
| Muhammad Momin | 599893 |

A desktop app for a bus company's ticket counter. Staff log in, pick a route, click a seat on the bus map, enter passenger details and book a ticket. The app works out the fare and discount, saves everything to a file, prints a ticket receipt, and shows a sales report.

![Seat booking screen](docs/screenshots/booking.png)

## Features

- **Staff login** (accounts are kept in `data/users.txt`)
- **6 routes**, each with its own 40-seat bus (10 rows × 4 seats)
- **Clickable seat map**: free seats are green, booked seats grey, the selected seat orange
- **Booking form** that checks name, CNIC (13 digits) and phone (11 digits, starts with 03)
- **Discounts**: students get 20% off, children 50% off
- **No double booking**: a booked seat can't be booked again
- **Tickets page**: search by name or CNIC, sort A to Z, print a receipt, cancel a ticket
- **Sales report**: tickets sold, revenue, seats filled, busiest route, and a bar chart for each route
- **Saves automatically** to `data/tickets.txt`, so data is still there after you close and reopen the app

## FoCP concepts used

| Concept | Where |
|---|---|
| Structs | `Seat`, `Route`, `Ticket`, `BusSystem` in `bus.h`; `TextBox`, `AppState` in `gui.h` |
| Enums | `SeatStatus`, `PassengerType`, `Screen` |
| Pointers | every function gets `BusSystem*`; `findTicket()` returns a `Ticket*` or `nullptr`; sorting swaps pointers |
| Dynamic memory | `new BusSystem` / `delete sys` in `main.cpp` |
| Arrays and 2D arrays | `Seat seats[10][4]`, the tickets array, `char text[40]` in the text box |
| Functions | the logic is split into small functions (`calculateFare`, `isValidCnic`, ...) |
| Searching | linear search in `searchTickets()` and `findTicket()` |
| Sorting | bubble sort in `sortByName()` |
| File handling | `ofstream` / `ifstream` in `filehandler.cpp` |
| Input validation and error handling | `isValidName/Cnic/Phone`, `try/catch` around `stoi` when loading the file |
| Loops, conditions, switch | everywhere, e.g. `typeName()` uses a switch |

## Project files

```
include/bus.h          structs, enums and function list           (Abdullah)
include/gui.h          colours, TextBox, AppState                  (shared)
src/main.cpp           window and main loop                        (Abdullah)
src/filehandler.cpp    save/load, receipts, login check            (Abdullah)
src/widgets.cpp        button, text box, card, pop-up message      (Abdullah)
src/logic.cpp          booking, fares, validation, search, sort    (Momin)
src/screens.cpp        login, routes, seat map, tickets, report    (Momin)
data/                  users.txt, tickets.txt and printed receipts
assets/                Poppins font
```

About 1,250 lines of code in total.

## How to build and run (Windows)

You need **MSYS2** (UCRT64) with g++, CMake, Ninja and Git. If they aren't installed yet, open the *MSYS2 UCRT64* terminal and run:

```
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja git
```

Then double-click **`build.bat`**. The first build downloads raylib, so it needs internet and takes a minute or two. After that, `run.bat` opens the app straight away.

Manual build:

```
cmake -S . -B build -G Ninja
cmake --build build
SafarExpress.exe
```

Default login: **admin / 1234** (second account: momin / 5678).

## Acknowledgements

- [raylib](https://www.raylib.com/) (zlib license): opens the window and draws shapes and text. The buttons, text boxes and screens are our own code.
- [Poppins](https://fonts.google.com/specimen/Poppins) font (SIL Open Font License, see `assets/OFL.txt`).
- We used an AI assistant (Claude) while building this project, for planning and help with code. We have gone through every file and can explain it.
