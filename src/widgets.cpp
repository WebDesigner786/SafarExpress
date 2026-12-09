// widgets.cpp
// Our own small GUI pieces made with raylib: text, cards, buttons,
// text boxes and the pop-up message.
// Part of: Muhammad Abdullah

#include "gui.h"

Font regularFont;
Font boldFont;
bool customFont = false;

// loads the Poppins font. if the files are missing we use raylib's default font
void loadFonts()
{
    if (FileExists("assets/Poppins-Regular.ttf") && FileExists("assets/Poppins-SemiBold.ttf")) {
        regularFont = LoadFontEx("assets/Poppins-Regular.ttf", 48, 0, 0);
        boldFont = LoadFontEx("assets/Poppins-SemiBold.ttf", 48, 0, 0);

        // makes small text look smooth instead of blurry
        GenTextureMipmaps(&regularFont.texture);
        GenTextureMipmaps(&boldFont.texture);
        SetTextureFilter(regularFont.texture, TEXTURE_FILTER_TRILINEAR);
        SetTextureFilter(boldFont.texture, TEXTURE_FILTER_TRILINEAR);
        customFont = true;
    } else {
        regularFont = GetFontDefault();
        boldFont = GetFontDefault();
    }
}

void unloadFonts()
{
    if (customFont) {
        UnloadFont(regularFont);
        UnloadFont(boldFont);
    }
}

void drawText(string text, float x, float y, float size, Color color, bool bold)
{
    Font f = regularFont;
    if (bold)
        f = boldFont;
    DrawTextEx(f, text.c_str(), {x, y}, size, 0.5f, color);
}

float textWidth(string text, float size, bool bold)
{
    Font f = regularFont;
    if (bold)
        f = boldFont;
    return MeasureTextEx(f, text.c_str(), size, 0.5f).x;
}

// raylib wants roundness from 0 to 1, this turns a corner radius in pixels into that
float roundness(Rectangle r, float radius)
{
    float smallSide = r.width;
    if (r.height < smallSide)
        smallSide = r.height;
    float value = (radius * 2) / smallSide;
    if (value > 1)
        value = 1;
    return value;
}

// white box with a soft shadow
void drawCard(Rectangle r)
{
    Rectangle shadow = {r.x, r.y + 3, r.width, r.height};
    DrawRectangleRounded(shadow, roundness(shadow, 14), 8, {0, 0, 0, 18});
    DrawRectangleRounded(r, roundness(r, 14), 8, WHITE);
}

// draws a button and returns true when it is clicked
bool button(Rectangle r, string text, Color color)
{
    bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    Color c = color;
    if (hover) {
        c = ColorBrightness(color, -0.08f);
        SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
    }
    DrawRectangleRounded(r, roundness(r, 10), 8, c);

    // dark text on light buttons, white text on dark buttons
    int brightness = (color.r * 299 + color.g * 587 + color.b * 114) / 1000;
    Color textColor = WHITE;
    if (brightness > 170)
        textColor = TEXT_DARK;

    float size = 17;
    if (r.height < 44)
        size = 15;
    if (r.height <= 32)
        size = 13.5f;
    float w = textWidth(text, size, true);
    drawText(text, r.x + (r.width - w) / 2, r.y + (r.height - size) / 2 + 1, size, textColor, true);

    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void setupBox(TextBox* box, int maxLength, bool digitsOnly)
{
    box->maxLength = maxLength;
    box->digitsOnly = digitsOnly;
    box->active = false;
    clearBox(box);
}

void clearBox(TextBox* box)
{
    box->text[0] = '\0';
    box->length = 0;
}

// a text box that the user can click and type in
void textBox(TextBox* box, Rectangle r, string label, bool hidden)
{
    bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        box->active = hover;
    if (hover)
        SetMouseCursor(MOUSE_CURSOR_IBEAM);

    // read the keys typed in this frame
    if (box->active) {
        int key = GetCharPressed();
        while (key > 0) {
            bool allowed = (key >= 32 && key <= 126);
            if (box->digitsOnly && (key < '0' || key > '9'))
                allowed = false;
            if (key == '|')
                allowed = false;    // '|' is the separator in our save file

            if (allowed && box->length < box->maxLength) {
                box->text[box->length] = (char)key;
                box->length++;
                box->text[box->length] = '\0';
            }
            key = GetCharPressed();
        }

        if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && box->length > 0) {
            box->length--;
            box->text[box->length] = '\0';
        }
    }

    drawText(label, r.x, r.y - 24, 15, TEXT_GRAY);

    // border (green when active) and white inside
    Color border = BORDER_GRAY;
    if (box->active)
        border = THEME_GREEN;
    DrawRectangleRounded(r, roundness(r, 9), 8, border);
    Rectangle inside = {r.x + 2, r.y + 2, r.width - 4, r.height - 4};
    DrawRectangleRounded(inside, roundness(inside, 8), 8, WHITE);

    string shown = box->text;
    if (hidden)
        shown = string(box->length, '*');
    float textY = r.y + (r.height - 18) / 2 + 1;
    drawText(shown, r.x + 14, textY, 18, TEXT_DARK);

    // blinking cursor
    if (box->active && (int)(GetTime() * 2) % 2 == 0) {
        float w = textWidth(shown, 18);
        DrawRectangle((int)(r.x + 15 + w), (int)(r.y + 11), 2, (int)(r.height - 22), TEXT_DARK);
    }
}

void showMessage(AppState* app, string text, bool isError)
{
    app->message = text;
    app->isError = isError;
    app->messageTime = 3.5f;
}

// pop-up message at the bottom of the window
void drawMessage(AppState* app)
{
    if (app->messageTime <= 0)
        return;
    app->messageTime -= GetFrameTime();

    float w = textWidth(app->message, 16) + 48;
    Rectangle r = {(WIDTH - w) / 2, HEIGHT - 64, w, 44};
    Color c = THEME_DARK;
    if (app->isError)
        c = DANGER_RED;
    DrawRectangleRounded(r, 1.0f, 8, c);
    drawText(app->message, r.x + 24, r.y + 13, 16, WHITE);
}

// 12500 -> "Rs. 12,500"
string money(int amount)
{
    string digits = to_string(amount);
    string result = "";
    int count = 0;
    for (int i = (int)digits.length() - 1; i >= 0; i--) {
        result = digits[i] + result;
        count++;
        if (count % 3 == 0 && i > 0)
            result = "," + result;
    }
    return "Rs. " + result;
}
