// main.cpp
// Safar Express - Bus Ticket Booking System
// CS-110 Fundamentals of Computer Programming, NUST SEECS
// Muhammad Abdullah (586264) and Muhammad Momin (599893)
//
// Opens the window and keeps drawing the page that is open
// until the user closes the window.

#include "gui.h"

int main()
{
    // BusSystem is big (500 tickets), so we create it on the heap with new
    BusSystem* sys = new BusSystem;
    setupRoutes(sys);
    loadTickets(sys);

    SetConfigFlags(FLAG_MSAA_4X_HINT);      // smoother edges
    InitWindow(WIDTH, HEIGHT, "Safar Express - Bus Ticket Booking System");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);                   // ESC should not close the app
    loadFonts();

    AppState app;
    initApp(&app);

    while (!WindowShouldClose()) {
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
        BeginDrawing();
        ClearBackground(LIGHT_BG);

        if (app.screen == LOGIN_SCREEN) {
            loginScreen(&app);
        } else {
            topBar(&app);
            if (app.screen == ROUTES_SCREEN)
                routesScreen(&app, sys);
            else if (app.screen == SEATS_SCREEN)
                seatsScreen(&app, sys);
            else if (app.screen == TICKETS_SCREEN)
                ticketsScreen(&app, sys);
            else if (app.screen == REPORT_SCREEN)
                reportScreen(sys);
        }

        drawMessage(&app);
        EndDrawing();
    }

    saveTickets(sys);       // save one last time before closing
    unloadFonts();
    CloseWindow();
    delete sys;
    return 0;
}
