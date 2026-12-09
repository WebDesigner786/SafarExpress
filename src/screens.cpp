// screens.cpp
// The pages of the app: login, routes, seat map + booking form,
// tickets list and the sales report.
// Part of: Muhammad Momin

#include "gui.h"

void initApp(AppState* app)
{
    app->screen = LOGIN_SCREEN;
    app->username = "";
    app->route = 0;
    app->row = -1;
    app->col = -1;
    app->type = ADULT;
    setupBox(&app->userBox, 20, false);
    setupBox(&app->passBox, 20, false);
    setupBox(&app->nameBox, 28, false);
    setupBox(&app->cnicBox, 13, true);
    setupBox(&app->phoneBox, 11, true);
    setupBox(&app->searchBox, 20, false);
    app->message = "";
    app->isError = false;
    app->messageTime = 0;
    app->scroll = 0;
    app->sortedByName = false;
}

// a simple bus picture made of rectangles and circles
void drawBusIcon(float x, float y, float s, Color body, Color glass)
{
    DrawRectangleRounded({x, y, 200 * s, 90 * s}, 0.3f, 8, body);
    for (int i = 0; i < 4; i++)
        DrawRectangleRounded({x + (14 + i * 40) * s, y + 14 * s, 32 * s, 28 * s}, 0.25f, 6, glass);
    DrawRectangleRounded({x + 174 * s, y + 14 * s, 18 * s, 48 * s}, 0.3f, 6, glass);
    DrawCircle((int)(x + 45 * s), (int)(y + 90 * s), 17 * s, TEXT_DARK);
    DrawCircle((int)(x + 155 * s), (int)(y + 90 * s), 17 * s, TEXT_DARK);
    DrawCircle((int)(x + 45 * s), (int)(y + 90 * s), 7 * s, BORDER_GRAY);
    DrawCircle((int)(x + 155 * s), (int)(y + 90 * s), 7 * s, BORDER_GRAY);
}

void loginScreen(AppState* app)
{
    // left side: green panel with the app name
    DrawRectangle(0, 0, 480, HEIGHT, THEME_GREEN);
    drawBusIcon(60, 150, 1.4f, WHITE, {170, 215, 195, 255});
    drawText("Safar Express", 60, 330, 46, WHITE, true);
    drawText("Bus Ticket Booking System", 62, 392, 22, {205, 235, 220, 255});
    drawText("Book seats, print tickets and see", 62, 450, 17, {205, 235, 220, 255});
    drawText("daily sales from one simple window.", 62, 474, 17, {205, 235, 220, 255});
    drawText("CS-110 FoCP Semester Project  |  NUST SEECS", 62, HEIGHT - 50, 14, {170, 215, 195, 255});

    // right side: login card
    Rectangle card = {590, 150, 420, 400};
    drawCard(card);
    drawText("Staff Login", card.x + 40, card.y + 36, 30, TEXT_DARK, true);
    drawText("Sign in to continue", card.x + 40, card.y + 78, 16, TEXT_GRAY);

    textBox(&app->userBox, {card.x + 40, card.y + 150, 340, 46}, "Username");
    textBox(&app->passBox, {card.x + 40, card.y + 230, 340, 46}, "Password", true);

    bool submit = button({card.x + 40, card.y + 300, 340, 48}, "Login", THEME_GREEN);
    if (IsKeyPressed(KEY_ENTER))
        submit = true;
    drawText("Default account:  admin / 1234", card.x + 40, card.y + 362, 14, TEXT_GRAY);

    if (submit) {
        if (checkLogin(app->userBox.text, app->passBox.text)) {
            app->username = app->userBox.text;
            app->screen = ROUTES_SCREEN;
            clearBox(&app->passBox);
            showMessage(app, "Welcome, " + app->username + "!", false);
        } else {
            showMessage(app, "Wrong username or password.", true);
        }
    }
}

// one button of the top menu
void menuButton(AppState* app, float x, string text, Screen target)
{
    bool current = (app->screen == target) || (target == ROUTES_SCREEN && app->screen == SEATS_SCREEN);
    Color c = THEME_LIGHT;
    if (current)
        c = THEME_DARK;
    if (button({x, 16, 110, 38}, text, c)) {
        app->screen = target;
        app->scroll = 0;
    }
}

void topBar(AppState* app)
{
    DrawRectangle(0, 0, WIDTH, 70, THEME_GREEN);
    drawBusIcon(30, 22, 0.22f, WHITE, THEME_LIGHT);
    drawText("Safar Express", 86, 19, 24, WHITE, true);
    drawText("Logged in as " + app->username, 290, 26, 14, {190, 225, 210, 255});

    menuButton(app, 560, "Routes", ROUTES_SCREEN);
    menuButton(app, 680, "Tickets", TICKETS_SCREEN);
    menuButton(app, 800, "Report", REPORT_SCREEN);

    if (button({940, 16, 120, 38}, "Logout", {235, 245, 240, 255})) {
        app->screen = LOGIN_SCREEN;
        clearBox(&app->userBox);
        clearBox(&app->passBox);
    }
}

void routesScreen(AppState* app, BusSystem* sys)
{
    drawText("Available Routes", 40, 92, 28, TEXT_DARK, true);
    drawText("Pick a route to open its seat map and book a ticket.", 40, 130, 16, TEXT_GRAY);

    for (int i = 0; i < sys->routeCount; i++) {
        Route* r = &sys->routes[i];
        Rectangle card = {40 + (i % 3) * 345.0f, 172 + (i / 3) * 252.0f, 325, 232};
        drawCard(card);

        drawText(r->from, card.x + 24, card.y + 20, 22, TEXT_DARK, true);
        drawText("to " + r->to, card.x + 24, card.y + 50, 22, THEME_GREEN, true);
        drawText("Departure:  " + r->departure, card.x + 24, card.y + 90, 15, TEXT_GRAY);
        drawText("Fare:  " + money(r->fare), card.x + 24, card.y + 112, 15, TEXT_GRAY);

        // bar that shows how full the bus is
        int booked = bookedSeats(r);
        int total = ROWS * COLS;
        Rectangle bar = {card.x + 24, card.y + 146, 277, 8};
        DrawRectangleRounded(bar, roundness(bar, 4), 6, LIGHT_BG);
        if (booked > 0) {
            Rectangle filled = {bar.x, bar.y, bar.width * booked / total, bar.height};
            DrawRectangleRounded(filled, roundness(filled, 4), 6, THEME_GREEN);
        }
        drawText(to_string(total - booked) + " of " + to_string(total) + " seats free",
                 card.x + 24, card.y + 160, 14, TEXT_GRAY);

        if (button({card.x + 24, card.y + 184, 277, 36}, "Select Seats", THEME_GREEN)) {
            app->route = i;
            app->row = -1;
            app->col = -1;
            app->screen = SEATS_SCREEN;
        }
    }
}

// small coloured square + text, used for the seat legend
void legendItem(float x, float y, Color c, string text)
{
    DrawRectangleRounded({x, y, 18, 18}, 0.3f, 6, c);
    drawText(text, x + 26, y, 15, TEXT_GRAY);
}

void seatsScreen(AppState* app, BusSystem* sys)
{
    Route* route = &sys->routes[app->route];

    // ----- left side: the bus with its seats -----
    Rectangle bus = {40, 88, 400, 598};
    drawCard(bus);
    drawText("FRONT", bus.x + 26, bus.y + 26, 15, TEXT_GRAY, true);
    drawText("Door", bus.x + 26, bus.y + 46, 13, TEXT_GRAY);
    // steering wheel (driver sits on the right side in Pakistan)
    DrawCircleLines((int)(bus.x + bus.width - 60), (int)(bus.y + 40), 20, TEXT_GRAY);
    DrawCircleLines((int)(bus.x + bus.width - 60), (int)(bus.y + 40), 19, TEXT_GRAY);
    DrawCircle((int)(bus.x + bus.width - 60), (int)(bus.y + 40), 5, TEXT_GRAY);
    DrawLine((int)bus.x + 20, (int)bus.y + 76, (int)(bus.x + bus.width - 20), (int)bus.y + 76, BORDER_GRAY);

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            float x = bus.x + 30 + j * 74;
            if (j >= 2)
                x += 54;    // space for the aisle
            Rectangle seatBox = {x, bus.y + 92 + i * 49.0f, 64, 40};
            Seat* seat = &route->seats[i][j];

            Color c = SEAT_FREE;
            if (seat->status == BOOKED)
                c = SEAT_BOOKED;
            if (app->row == i && app->col == j)
                c = SEAT_PICKED;

            bool hover = CheckCollisionPointRec(GetMousePosition(), seatBox);
            if (hover) {
                SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
                c = ColorBrightness(c, -0.08f);
            }

            DrawRectangleRounded(seatBox, 0.3f, 6, c);
            DrawRectangleRounded({seatBox.x + 8, seatBox.y + seatBox.height - 7, seatBox.width - 16, 4},
                                 1.0f, 4, ColorBrightness(c, -0.2f));
            string label = seatLabel(i, j);
            float w = textWidth(label, 14, true);
            drawText(label, seatBox.x + (seatBox.width - w) / 2, seatBox.y + 10, 14, TEXT_DARK, true);

            if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                if (seat->status == EMPTY) {
                    app->row = i;
                    app->col = j;
                } else {
                    Ticket* t = findTicket(sys, seat->ticketId);
                    if (t != nullptr)
                        showMessage(app, "Seat " + label + " is already booked by " + t->name +
                                         " (Ticket #" + to_string(t->id) + ")", true);
                }
            }
        }
    }

    // ----- right side: route info -----
    Rectangle info = {470, 88, 590, 110};
    drawCard(info);
    drawText(route->from + "  to  " + route->to, info.x + 24, info.y + 18, 24, TEXT_DARK, true);
    drawText("Departure " + route->departure + "    Base fare " + money(route->fare),
             info.x + 24, info.y + 54, 15, TEXT_GRAY);
    drawText(to_string(ROWS * COLS - bookedSeats(route)) + " seats free",
             info.x + 24, info.y + 78, 15, THEME_GREEN, true);
    legendItem(info.x + 450, info.y + 22, SEAT_FREE, "Free");
    legendItem(info.x + 450, info.y + 48, SEAT_BOOKED, "Booked");
    legendItem(info.x + 450, info.y + 74, SEAT_PICKED, "Selected");

    // ----- right side: booking form -----
    Rectangle form = {470, 214, 590, 472};
    drawCard(form);
    drawText("Passenger Details", form.x + 24, form.y + 20, 22, TEXT_DARK, true);
    if (app->row == -1)
        drawText("No seat selected - click a free seat on the bus", form.x + 24, form.y + 54, 15, TEXT_GRAY);
    else
        drawText("Selected seat: " + seatLabel(app->row, app->col), form.x + 24, form.y + 54, 15, THEME_GREEN, true);

    textBox(&app->nameBox, {form.x + 24, form.y + 112, 542, 42}, "Full name");
    textBox(&app->cnicBox, {form.x + 24, form.y + 186, 263, 42}, "CNIC (13 digits, no dashes)");
    textBox(&app->phoneBox, {form.x + 303, form.y + 186, 263, 42}, "Phone (03xxxxxxxxx)");

    drawText("Passenger type", form.x + 24, form.y + 244, 15, TEXT_GRAY);
    string typeText[3] = {"Adult", "Student  -20%", "Child  -50%"};
    for (int k = 0; k < 3; k++) {
        Color c = BUTTON_GRAY;
        if (app->type == k)
            c = THEME_GREEN;
        if (button({form.x + 24 + k * 184.0f, form.y + 268, 174, 40}, typeText[k], c))
            app->type = (PassengerType)k;
    }

    int price = calculateFare(route->fare, app->type);
    drawText("Total fare", form.x + 24, form.y + 330, 15, TEXT_GRAY);
    drawText(money(price), form.x + 24, form.y + 350, 30, TEXT_DARK, true);

    if (button({form.x + 330, form.y + 338, 236, 50}, "Book Ticket", THEME_GREEN)) {
        if (app->row == -1) {
            showMessage(app, "Please select a seat first.", true);
        } else {
            string error = "";
            int id = bookSeat(sys, app->route, app->row, app->col, app->nameBox.text,
                              app->cnicBox.text, app->phoneBox.text, app->type, error);
            if (id == -1) {
                showMessage(app, error, true);
            } else {
                saveTickets(sys);
                exportTicket(sys, findTicket(sys, id));
                showMessage(app, "Ticket #" + to_string(id) + " booked! Receipt saved in the data folder.", false);
                clearBox(&app->nameBox);
                clearBox(&app->cnicBox);
                clearBox(&app->phoneBox);
                app->row = -1;
                app->col = -1;
                app->type = ADULT;
            }
        }
    }

    if (button({form.x + 24, form.y + 412, 140, 40}, "Back", BUTTON_GRAY)) {
        app->screen = ROUTES_SCREEN;
        app->row = -1;
    }
    if (button({form.x + 180, form.y + 412, 140, 40}, "Clear Form", BUTTON_GRAY)) {
        clearBox(&app->nameBox);
        clearBox(&app->cnicBox);
        clearBox(&app->phoneBox);
        app->row = -1;
        app->type = ADULT;
    }
}

void ticketsScreen(AppState* app, BusSystem* sys)
{
    drawText("Booked Tickets", 40, 92, 28, TEXT_DARK, true);
    textBox(&app->searchBox, {40, 164, 360, 42}, "Search by name or CNIC");

    string sortText = "Sort by Name";
    Color sortColor = BUTTON_GRAY;
    if (app->sortedByName) {
        sortText = "Sorted A to Z";
        sortColor = THEME_GREEN;
    }
    if (button({416, 164, 170, 42}, sortText, sortColor))
        app->sortedByName = !app->sortedByName;

    // search first, then sort the results if needed
    Ticket* list[MAX_TICKETS];
    int count = searchTickets(sys, app->searchBox.text, list);
    if (app->sortedByName)
        sortByName(list, count);

    string countText = to_string(count) + " ticket(s) found";
    if (count > 9)
        countText += "  (scroll for more)";
    drawText(countText, 1060 - textWidth(countText, 15), 177, 15, TEXT_GRAY);

    Rectangle table = {40, 222, 1020, 464};
    drawCard(table);

    // column headings
    float colX[8] = {64, 134, 330, 480, 690, 750, 840, 920};
    string heading[8] = {"ID", "Passenger", "CNIC", "Route", "Seat", "Type", "Fare", "Actions"};
    for (int c = 0; c < 8; c++)
        drawText(heading[c], colX[c], table.y + 18, 14, TEXT_GRAY, true);
    DrawLine((int)table.x + 16, (int)table.y + 46, (int)(table.x + table.width - 16), (int)table.y + 46, BORDER_GRAY);

    // scrolling with the mouse wheel
    int visibleRows = 9;
    app->scroll -= (int)GetMouseWheelMove();
    if (app->scroll > count - visibleRows)
        app->scroll = count - visibleRows;
    if (app->scroll < 0)
        app->scroll = 0;

    if (count == 0)
        drawText("No tickets found. Book one from the Routes page.", table.x + 330, table.y + 200, 16, TEXT_GRAY);

    for (int k = app->scroll; k < count && k < app->scroll + visibleRows; k++) {
        Ticket* t = list[k];
        Route* r = &sys->routes[t->routeIndex];
        float y = table.y + 58 + (k - app->scroll) * 44;

        if (k % 2 == 1)
            DrawRectangleRounded({table.x + 12, y - 6, table.width - 24, 40}, 0.25f, 6, LIGHT_BG);

        string name = t->name;
        if (name.length() > 20)
            name = name.substr(0, 18) + "..";

        drawText("#" + to_string(t->id), colX[0], y + 4, 15, TEXT_DARK, true);
        drawText(name, colX[1], y + 4, 15, TEXT_DARK);
        drawText(t->cnic, colX[2], y + 4, 15, TEXT_GRAY);
        drawText(r->from + " - " + r->to, colX[3], y + 4, 15, TEXT_DARK);
        drawText(seatLabel(t->row, t->col), colX[4], y + 4, 15, TEXT_DARK, true);
        drawText(typeName(t->type), colX[5], y + 4, 15, TEXT_GRAY);
        drawText(money(t->price), colX[6], y + 4, 15, TEXT_DARK);

        if (button({colX[7], y, 60, 30}, "Print", BUTTON_GRAY)) {
            if (exportTicket(sys, t))
                showMessage(app, "Receipt saved as data/ticket_" + to_string(t->id) + ".txt", false);
            else
                showMessage(app, "Could not save the receipt.", true);
        }
        if (button({colX[7] + 68, y, 66, 30}, "Cancel", DANGER_RED)) {
            int id = t->id;
            if (cancelTicket(sys, id)) {
                saveTickets(sys);
                showMessage(app, "Ticket #" + to_string(id) + " cancelled, seat is free again.", false);
            }
        }
    }
}

// one small box at the top of the report page
void statCard(float x, string title, string value)
{
    Rectangle r = {x, 150, 240, 100};
    drawCard(r);
    drawText(title, r.x + 22, r.y + 20, 15, TEXT_GRAY);
    float size = 28;
    if (textWidth(value, size, true) > 200)
        size = 18;      // long text like a route name gets a smaller font
    drawText(value, r.x + 22, r.y + 50, size, TEXT_DARK, true);
}

void reportScreen(BusSystem* sys)
{
    drawText("Sales Report", 40, 92, 28, TEXT_DARK, true);

    int totalBooked = 0;
    int totalRevenue = 0;
    int busiest = 0;
    for (int i = 0; i < sys->routeCount; i++) {
        totalBooked += bookedSeats(&sys->routes[i]);
        totalRevenue += routeRevenue(sys, i);
        if (bookedSeats(&sys->routes[i]) > bookedSeats(&sys->routes[busiest]))
            busiest = i;
    }
    int totalSeats = sys->routeCount * ROWS * COLS;
    int percent = 0;
    if (totalSeats > 0)
        percent = totalBooked * 100 / totalSeats;

    statCard(40, "Tickets sold", to_string(totalBooked));
    statCard(300, "Total revenue", money(totalRevenue));
    statCard(560, "Seats filled", to_string(percent) + "%");
    string busiestText = "-";
    if (totalBooked > 0)
        busiestText = sys->routes[busiest].from + " - " + sys->routes[busiest].to;
    statCard(820, "Busiest route", busiestText);

    // bar chart: booked seats on each route
    Rectangle chart = {40, 272, 1020, 414};
    drawCard(chart);
    drawText("Seats booked on each route", chart.x + 24, chart.y + 20, 20, TEXT_DARK, true);

    for (int i = 0; i < sys->routeCount; i++) {
        Route* r = &sys->routes[i];
        int booked = bookedSeats(r);
        float y = chart.y + 74 + i * 54;

        drawText(r->from + " - " + r->to, chart.x + 24, y + 3, 15, TEXT_DARK);

        Rectangle back = {chart.x + 260, y, 500, 26};
        DrawRectangleRounded(back, roundness(back, 6), 6, LIGHT_BG);
        if (booked > 0) {
            Rectangle bar = {back.x, back.y, back.width * booked / (ROWS * COLS), back.height};
            if (bar.width < 14)
                bar.width = 14;     // so even 1 seat is easy to see
            DrawRectangleRounded(bar, roundness(bar, 6), 6, THEME_GREEN);
        }
        drawText(to_string(booked) + " / " + to_string(ROWS * COLS), chart.x + 780, y + 3, 15, TEXT_DARK, true);
        drawText(money(routeRevenue(sys, i)), chart.x + 870, y + 3, 15, TEXT_GRAY);
    }
}
