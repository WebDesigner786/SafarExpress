// gui.h
// Things shared by the GUI files: window size, colours, the TextBox
// struct, the AppState struct and the drawing functions.

#ifndef GUI_H
#define GUI_H

#include "raylib.h"
#include "bus.h"

const int WIDTH = 1100;
const int HEIGHT = 700;

// colour theme of the app
const Color THEME_GREEN = {16, 105, 72, 255};
const Color THEME_LIGHT = {30, 130, 92, 255};
const Color THEME_DARK  = {10, 70, 48, 255};
const Color LIGHT_BG    = {240, 244, 242, 255};
const Color TEXT_DARK   = {30, 36, 40, 255};
const Color TEXT_GRAY   = {105, 114, 120, 255};
const Color BORDER_GRAY = {214, 221, 218, 255};
const Color BUTTON_GRAY = {222, 228, 225, 255};
const Color SEAT_FREE   = {190, 228, 208, 255};
const Color SEAT_BOOKED = {168, 173, 178, 255};
const Color SEAT_PICKED = {245, 166, 35, 255};
const Color DANGER_RED  = {196, 52, 52, 255};

// which page is open right now
enum Screen { LOGIN_SCREEN, ROUTES_SCREEN, SEATS_SCREEN, TICKETS_SCREEN, REPORT_SCREEN };

// our own text input box
struct TextBox {
    char text[40];
    int length;
    int maxLength;
    bool digitsOnly;
    bool active;        // true when the user clicked on it
};

// everything the GUI needs to remember between frames
struct AppState {
    Screen screen;
    string username;
    int route;              // route that is open on the seat page
    int row;                // selected seat, -1 if nothing selected
    int col;
    PassengerType type;
    TextBox userBox, passBox, nameBox, cnicBox, phoneBox, searchBox;
    string message;         // the pop-up message at the bottom
    bool isError;
    float messageTime;      // seconds left before the message hides
    int scroll;             // first row shown in the tickets table
    bool sortedByName;
};

// ---------- widgets.cpp ----------
void loadFonts();
void unloadFonts();
void drawText(string text, float x, float y, float size, Color color, bool bold = false);
float textWidth(string text, float size, bool bold = false);
float roundness(Rectangle r, float radius);
void drawCard(Rectangle r);
bool button(Rectangle r, string text, Color color);
void setupBox(TextBox* box, int maxLength, bool digitsOnly);
void clearBox(TextBox* box);
void textBox(TextBox* box, Rectangle r, string label, bool hidden = false);
void showMessage(AppState* app, string text, bool isError);
void drawMessage(AppState* app);
string money(int amount);

// ---------- screens.cpp ----------
void initApp(AppState* app);
void loginScreen(AppState* app);
void topBar(AppState* app);
void routesScreen(AppState* app, BusSystem* sys);
void seatsScreen(AppState* app, BusSystem* sys);
void ticketsScreen(AppState* app, BusSystem* sys);
void reportScreen(BusSystem* sys);

#endif
