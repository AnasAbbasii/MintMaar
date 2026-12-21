#pragma once

#include "Graph.h"
#include <string>
#include <vector>

// Console colour and cursor helpers adapted from chato.cpp design reference.
void colour(int c);
void hideCursor();
void showCursor();

// Input navigation events for arrow-key driven menus.
enum class InputEvent {
    NONE,
    SELECT,
    MOVE_UP,
    MOVE_DOWN,
    BACK
};

// Utility string helpers.
bool isBlank(const std::string& s);
std::string trimText(const std::string& s);
std::string inputField(bool& cancelled);
bool parseNonNegativeInt(const std::string& text, int& value);

// Centralized console UI helper matching the chato.cpp visual identity:
// Dark cyan borders (3), bright cyan titles/info (11), white text (15),
// dark gray breadcrumbs/dividers (8), green success (2), light green status (10),
// amber warnings (6), red errors (12), inverse highlight bar (112).
class UI {
public:
    static const int BOX_WIDTH = 52;
    static const std::string LEFT_MARGIN;

    static void clear();
    static void line();
    static void thinLine();
    static void header(const std::string& title);
    static void sectionHeading(const std::string& heading);
    static void menuOption(const std::string& text, bool selected);
    static void breadcrumb(const std::string& path);
    static void success(const std::string& msg);
    static void error(const std::string& msg);
    static void warning(const std::string& msg);
    static void info(const std::string& msg);
    static void label(const std::string& lbl, const std::string& val, int valColour = 15);
    static void loading(const std::string& msg, int dots = 5, int delayMs = 200);
    static void pressKey();
    static void field(const std::string& label);
    static void menuFooter(bool allowBack = true, const std::string& backLabel = "Back");
    static void exitBanner();
    static bool confirmExit();
    static void boxMessage(const std::string& msg, int borderColour = 3, int textColour = 15);

    // Display a clean, compact table of all predefined airport locations.
    static void displayLocationsTable(const Graph& graph);

    // Display a formatted header showing the saved emergency services location.
    static void displayCurrentStationCard(const Location& currentLoc);
};

// Interactive menu supporting UP/DOWN arrows, ENTER, number shortcuts (1-9), and BACKSPACE.
class Menu {
private:
    int choice;
    std::vector<std::string> items;

public:
    Menu();
    void setItems(const std::vector<std::string>& menuItems);
    void setChoice(int c);
    int getChoice() const;
    void render(const std::string& title, bool allowBack = true, const std::string& backLabel = "Back") const;
    void renderLocationMenu(const std::string& title,
                            const Location& currentLoc,
                            const std::string& statusMessage = "") const;
    InputEvent handleKey();
};
