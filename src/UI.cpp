#include "UI.h"

#include <chrono>
#include <conio.h>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <thread>
#include <windows.h>

using namespace std;

static HANDLE gConsole = GetStdHandle(STD_OUTPUT_HANDLE);

const string UI::LEFT_MARGIN = "  ";

void colour(int c) {
    SetConsoleTextAttribute(gConsole, (WORD)c);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(gConsole, &info);
}

void showCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = TRUE;
    SetConsoleCursorInfo(gConsole, &info);
}

bool isBlank(const string& s) {
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] != ' ' && s[i] != '\t' && s[i] != '\r') {
            return false;
        }
    }
    return true;
}

string trimText(const string& s) {
    int start = 0;
    while (start < (int)s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r')) {
        start++;
    }
    int end = (int)s.size();
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r')) {
        end--;
    }
    return s.substr(start, end - start);
}

string inputField(bool& cancelled) {
    cancelled = false;
    string text = "";
    while (true) {
        int ch = _getch();
        if (ch == 13) { // ENTER
            cout << endl;
            break;
        } else if (ch == 8) { // BACKSPACE
            if (text.empty()) {
                cancelled = true;
                cout << endl;
                return "";
            }
            text.pop_back();
            cout << "\b \b";
        } else if (ch == 27) { // ESC cancels cleanly
            cancelled = true;
            cout << endl;
            return "";
        } else if (ch == 0 || ch == 224) {
            _getch(); // Ignore arrow/function key prefix
        } else if (ch >= 32 && ch <= 126) {
            text.push_back((char)ch);
            cout << (char)ch;
        }
    }
    return text;
}

bool parseNonNegativeInt(const string& text, int& value) {
    string cleaned = trimText(text);
    if (cleaned.empty()) {
        return false;
    }
    for (int i = 0; i < (int)cleaned.size(); i++) {
        if (cleaned[i] < '0' || cleaned[i] > '9') {
            return false;
        }
    }
    try {
        size_t pos = 0;
        long long parsed = stoll(cleaned, &pos);
        if (pos != cleaned.size() || parsed < 0 || parsed > 100000) {
            return false;
        }
        value = (int)parsed;
        return true;
    } catch (...) {
        return false;
    }
}

static void printRepeated(const string& s, int count) {
    for (int i = 0; i < count; i++) {
        cout << s;
    }
}

static void printBoxRow(const string& text, int textColour) {
    colour(3);
    cout << "  ║";
    colour(textColour);
    int len = (int)text.size();
    int leftPad = (UI::BOX_WIDTH > len) ? (UI::BOX_WIDTH - len) / 2 : 0;
    int rightPad = (UI::BOX_WIDTH > len) ? (UI::BOX_WIDTH - len - leftPad) : 0;
    printRepeated(" ", leftPad);
    cout << text;
    printRepeated(" ", rightPad);
    colour(3);
    cout << "║" << endl;
}

void UI::clear() {
    system("cls");
    hideCursor();
}

void UI::line() {
    colour(3);
    cout << LEFT_MARGIN;
    printRepeated("═", BOX_WIDTH + 2);
    cout << endl;
    colour(15);
}

void UI::thinLine() {
    colour(8);
    cout << LEFT_MARGIN;
    printRepeated("─", BOX_WIDTH + 2);
    cout << endl;
    colour(15);
}

void UI::header(const string& title) {
    clear();
    colour(3);
    cout << LEFT_MARGIN << "╔";
    printRepeated("═", BOX_WIDTH);
    cout << "╗" << endl;

    printBoxRow(title, 11);

    colour(3);
    cout << LEFT_MARGIN << "╚";
    printRepeated("═", BOX_WIDTH);
    cout << "╝" << endl;
    colour(15);
    cout << endl;
}

void UI::sectionHeading(const string& heading) {
    colour(11);
    cout << LEFT_MARGIN << heading << endl << endl;
    colour(15);
}

void UI::menuOption(const string& text, bool selected) {
    if (selected) {
        cout << LEFT_MARGIN;
        colour(112);
        cout << " [ " << text << " ] ";
        colour(15);
        cout << endl;
    } else {
        colour(15);
        cout << LEFT_MARGIN << "[ " << text << " ]" << endl;
    }
}

void UI::breadcrumb(const string& path) {
    colour(8);
    cout << "  " << path << endl;
    thinLine();
    colour(15);
    cout << endl;
}

void UI::success(const string& msg) {
    colour(2);
    cout << "  ✓ " << msg << endl;
    colour(15);
}

void UI::error(const string& msg) {
    colour(12);
    cout << "  ✗ " << msg << endl;
    colour(15);
}

void UI::warning(const string& msg) {
    colour(6);
    cout << "  ! " << msg << endl;
    colour(15);
}

void UI::info(const string& msg) {
    colour(11);
    cout << "  • " << msg << endl;
    colour(15);
}

void UI::label(const string& lbl, const string& val, int valColour) {
    colour(8);
    cout << "  " << lbl;
    colour(valColour);
    cout << val << endl;
    colour(15);
}

void UI::loading(const string& msg, int dots, int delayMs) {
    colour(2);
    cout << "  " << msg;
    for (int i = 0; i < dots; i++) {
        cout << "." << flush;
        this_thread::sleep_for(chrono::milliseconds(delayMs));
        while (_kbhit()) {
            _getch();
        }
    }
    colour(15);
    cout << endl;
}

void UI::pressKey() {
    cout << endl;
    colour(8);
    cout << "  Press any key to continue..." << endl;
    colour(15);
    while (_kbhit()) {
        _getch();
    }
    _getch();
}

void UI::field(const string& labelText) {
    colour(3);
    cout << "  > ";
    colour(15);
    cout << labelText << " : ";
}

void UI::menuFooter(bool allowBack, const string& backLabel) {
    cout << endl;
    colour(8);
    cout << LEFT_MARGIN << "[ ↑ ↓ NAVIGATE ]   [ ENTER SELECT ]" << endl;
    if (allowBack) {
        cout << endl;
        cout << LEFT_MARGIN << "[ ESC ] " << backLabel << endl;
    }
    colour(15);
}

void UI::boxMessage(const string& msg, int borderColour, int textColour) {
    colour(borderColour);
    cout << "  ╔";
    printRepeated("═", BOX_WIDTH);
    cout << "╗" << endl;

    cout << "  ║";
    colour(textColour);
    int len = (int)msg.size();
    int leftPad = (BOX_WIDTH > len) ? (BOX_WIDTH - len) / 2 : 0;
    int rightPad = (BOX_WIDTH > len) ? (BOX_WIDTH - len - leftPad) : 0;
    printRepeated(" ", leftPad);
    cout << msg;
    printRepeated(" ", rightPad);
    colour(borderColour);
    cout << "║" << endl;

    cout << "  ╚";
    printRepeated("═", BOX_WIDTH);
    cout << "╝" << endl;
    colour(15);
}

void UI::exitBanner() {
    clear();
    cout << endl << endl;
    colour(3);
    cout << "  ╔";
    printRepeated("═", BOX_WIDTH);
    cout << "╗" << endl;

    printBoxRow("Thank you for using", 11);
    printBoxRow("M I N T   M A A R !", 11);
    printBoxRow("Stay safe. Rapid response saves lives.", 8);

    colour(3);
    cout << "  ╚";
    printRepeated("═", BOX_WIDTH);
    cout << "╝" << endl;
    colour(15);
    this_thread::sleep_for(chrono::milliseconds(800));
}

bool UI::confirmExit() {
    int selected = 1; // 0 = YES, 1 = NO (default to NO for safety)
    while (true) {
        header("MINT MAAR");
        sectionHeading("Are you sure you want to exit MINT MAAR?");

        menuOption("YES", selected == 0);
        menuOption("NO", selected == 1);

        menuFooter(false);

        int key = _getch();
        if (key == 0 || key == 224) {
            int ext = _getch();
            if (ext == 72 || ext == 80) { // UP or DOWN toggles between YES and NO
                selected = 1 - selected;
            }
        } else if (key == 13) { // ENTER confirms selection
            return (selected == 0);
        } else if (key == 27 || key == 8) { // ESC or BACKSPACE cancels
            return false;
        }
    }
}

void UI::displayLocationsTable(const Graph& graph) {
    colour(3);
    cout << "  ┌────┬──────┬──────────────────────────────────────┐" << endl;
    cout << "  │ ";
    colour(11);
    cout << "ID";
    colour(3);
    cout << " │ ";
    colour(11);
    cout << "Code";
    colour(3);
    cout << " │ ";
    colour(11);
    cout << "Airport Location";
    colour(3);
    cout << "                     │" << endl;
    cout << "  ├────┼──────┼──────────────────────────────────────┤" << endl;

    const vector<Location>& locations = graph.getLocations();
    for (int i = 0; i < (int)locations.size(); i++) {
        const Location& loc = locations[i];
        colour(3);
        cout << "  │ ";
        colour(11);
        cout << setw(2) << loc.id;
        colour(3);
        cout << " │ ";
        colour(10);
        cout << left << setw(4) << loc.code << right;
        colour(3);
        cout << " │ ";
        colour(15);
        cout << left << setw(36) << loc.name << right;
        colour(3);
        cout << " │" << endl;
    }

    cout << "  └────┴──────┴──────────────────────────────────────┘" << endl;
    colour(15);
}

void UI::displayCurrentStationCard(const Location& currentLoc) {
    colour(3);
    cout << "  ┌────────────────────────────────────────────────────┐" << endl;
    cout << "  │ ";
    colour(10);
    string text = "Emergency Services Unit : " + currentLoc.name + " [" + currentLoc.code + "]";
    cout << text;
    int pad = BOX_WIDTH - 2 - (int)text.size();
    for (int i = 0; i < pad; i++) {
        cout << " ";
    }
    colour(3);
    cout << " │" << endl;
    cout << "  └────────────────────────────────────────────────────┘" << endl;
    colour(15);
    cout << endl;
}

Menu::Menu() {
    choice = 0;
}

void Menu::setItems(const vector<string>& menuItems) {
    items = menuItems;
    if (choice >= (int)items.size()) {
        choice = 0;
    }
}

void Menu::setChoice(int c) {
    if (items.empty()) {
        choice = 0;
        return;
    }
    if (c < 0) {
        choice = 0;
    } else if (c >= (int)items.size()) {
        choice = (int)items.size() - 1;
    } else {
        choice = c;
    }
}

int Menu::getChoice() const {
    return choice;
}

void Menu::render(const string& title, bool allowBack, const string& backLabel) const {
    UI::header("MINT MAAR");
    UI::sectionHeading(title);
    for (int i = 0; i < (int)items.size(); i++) {
        UI::menuOption(items[i], i == choice);
    }
    UI::menuFooter(allowBack, backLabel);
}

void Menu::renderLocationMenu(const string& title,
                              const Location& currentLoc,
                              const string& statusMessage) const {
    UI::header(title);
    UI::sectionHeading("SELECT YOUR EMERGENCY LOCATION");

    colour(8);
    cout << UI::LEFT_MARGIN << "Current Unit Location: ";
    colour(10);
    cout << currentLoc.name << " [" << currentLoc.code << "]" << endl << endl;
    colour(15);

    for (int i = 0; i < (int)items.size(); i++) {
        UI::menuOption(items[i], i == choice);
    }

    if (!statusMessage.empty()) {
        cout << endl;
        colour(6);
        cout << UI::LEFT_MARGIN << "! " << statusMessage << endl;
        colour(15);
    }

    cout << endl;
    colour(8);
    cout << UI::LEFT_MARGIN << "[ ↑ ↓ NAVIGATE ]   [ ENTER SELECT ]" << endl << endl;
    cout << UI::LEFT_MARGIN << "[ ESC ] Settings" << endl;
    cout << UI::LEFT_MARGIN << "[ ESC ESC ] Shutdown" << endl;
    colour(15);
}

InputEvent Menu::handleKey() {
    if (items.empty()) {
        return InputEvent::NONE;
    }
    int key = _getch();
    if (key == 0 || key == 224) {
        int ext = _getch();
        if (ext == 72) { // UP arrow
            choice = (choice - 1 + (int)items.size()) % (int)items.size();
            return InputEvent::MOVE_UP;
        }
        if (ext == 80) { // DOWN arrow
            choice = (choice + 1) % (int)items.size();
            return InputEvent::MOVE_DOWN;
        }
    } else if (key == 13) { // ENTER
        return InputEvent::SELECT;
    } else if (key == 8 || key == 27) { // BACKSPACE or ESC
        return InputEvent::BACK;
    } else if (key >= '1' && key <= '9') {
        int index = key - '1';
        if (index < (int)items.size()) {
            choice = index;
            return InputEvent::SELECT;
        }
    }
    return InputEvent::NONE;
}
