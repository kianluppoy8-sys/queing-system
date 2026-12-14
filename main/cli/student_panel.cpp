// ============================================================
//  SCHOOL QUEUING SYSTEM  -  STUDENT PANEL
// ------------------------------------------------------------
//  Separate program for students.
//  It shares the queue with staff_panel.exe through a simple
//  text file called queue_data.txt.
//
//  Four counters, each with its own queue:
//    SHS Registrar      (Documents)       -> SD001, SD002, ...
//    SHS Cashier        (Tuition / Fees)  -> SF001, SF002, ...
//    College Registrar  (Documents)       -> CD001, CD002, ...
//    College Cashier    (Tuition / Fees)  -> CF001, CF002, ...
//
//  Student tasks:
//    1-4. Take a ticket for one of the four counters
//    5.   Check a ticket status
//
//  Programming Fundamentals only:
//    output, escape sequences, input, operators, strings,
//    typecasting, character functions, selection, loops,
//    one- and two-dimensional arrays, simple file handling.
// ============================================================

#include <iostream>
#include <string>
#include <cctype>
#include <fstream>
using namespace std;

// ---------- Constants ----------
const int MAX_TICKETS = 100;
const int NUM_OFFICES = 4;
const int SHS_REGISTRAR = 0;
const int SHS_CASHIER = 1;
const int COLLEGE_REGISTRAR = 2;
const int COLLEGE_CASHIER = 3;

const string DATA_FILE = "queue_data.txt";

// ---------- Shared queue data ----------
// One row per counter (see the constants above).
string ticketId[NUM_OFFICES][MAX_TICKETS];
string ticketStatus[NUM_OFFICES][MAX_TICKETS];
int totalIssued[NUM_OFFICES] = {0, 0, 0, 0};

// ---------- Display names ----------
string officeName[NUM_OFFICES] = {
    "SHS REGISTRAR", "SHS CASHIER", "COLLEGE REGISTRAR", "COLLEGE CASHIER"};
string categoryName[NUM_OFFICES] = {
    "SHS - DOCUMENTS", "SHS - TUITION / FEES",
    "COLLEGE - DOCUMENTS", "COLLEGE - TUITION / FEES"};
string ticketPrefix[NUM_OFFICES] = {"SD", "SF", "CD", "CF"};
string windowName[NUM_OFFICES] = {
    "SHS Registrar - Window 1", "SHS Cashier - Window 2",
    "College Registrar - Window 3", "College Cashier - Window 4"};

// ============================================================
//  File handling  (shared by student_panel.cpp and staff_panel.cpp)
// ============================================================

// Read every ticket from queue_data.txt into the arrays.
void loadData() {
    // Start with empty arrays.
    for (int office = 0; office < NUM_OFFICES; office++) {
        for (int i = 0; i < MAX_TICKETS; i++) {
            ticketId[office][i] = "";
            ticketStatus[office][i] = "";
        }
        totalIssued[office] = 0;
    }

    ifstream file(DATA_FILE);
    if (!file.is_open()) {
        return;                 // no file yet: queues are simply empty
    }

    string id;
    string status;

    // Each line looks like:  SD001 WAITING
    // The first two letters tell which counter the ticket belongs to.
    while (file >> id >> status) {
        int office = -1;

        for (int o = 0; o < NUM_OFFICES; o++) {
            if (id.substr(0, 2) == ticketPrefix[o]) {
                office = o;
            }
        }

        if (office != -1 && totalIssued[office] < MAX_TICKETS) {
            int index = totalIssued[office];
            ticketId[office][index] = id;
            ticketStatus[office][index] = status;
            totalIssued[office]++;
        }
    }

    file.close();
}

// Write the arrays back to queue_data.txt.
void saveData() {
    ofstream file(DATA_FILE);

    if (!file.is_open()) {
        cout << "Error: could not save " << DATA_FILE << "\n";
        return;
    }

    for (int office = 0; office < NUM_OFFICES; office++) {
        for (int i = 0; i < totalIssued[office]; i++) {
            file << ticketId[office][i] << " "
                 << ticketStatus[office][i] << "\n";
        }
    }

    file.close();
}

// ============================================================
//  Helper functions
// ============================================================

void printLine() {
    cout << "==============================================================\n";
}

void printTitle(string title) {
    printLine();
    cout << "  " << title << "\n";
    printLine();
}

// Build a ticket ID such as SD001 or CF012.
string makeTicketId(int office, int number) {
    string digits = to_string(number);

    while (digits.length() < 3) {
        digits = "0" + digits;
    }

    return ticketPrefix[office] + digits;
}

// Convert a string to uppercase, so sd001 and SD001 match.
string toUpperCase(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        text[i] = toupper(text[i]);
    }
    return text;
}

int countWaiting(int office) {
    int count = 0;

    for (int i = 0; i < totalIssued[office]; i++) {
        if (ticketStatus[office][i] == "WAITING") {
            count++;
        }
    }

    return count;
}

// Position of a waiting ticket (1 = front of the line).
int waitingPosition(int office, int index) {
    int position = 0;

    for (int i = 0; i <= index; i++) {
        if (ticketStatus[office][i] == "WAITING") {
            position++;
        }
    }

    return position;
}

// Read a number from the keyboard and validate it.
int readNumber(string prompt, int low, int high) {
    int number;

    cout << prompt;
    while (!(cin >> number) || number < low || number > high) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Enter a number from "
             << low << " to " << high << ": ";
    }
    cin.ignore(1000, '\n');

    return number;
}

// ============================================================
//  Student operations
// ============================================================

void showTicket(int office, int index) {
    int position = waitingPosition(office, index);
    int waiting = countWaiting(office);

    printLine();
    cout << "                     QUEUE TICKET\n";
    printLine();
    cout << "  Ticket No   : " << ticketId[office][index] << "\n";
    cout << "  Category    : " << categoryName[office] << "\n";
    cout << "  Office      : " << officeName[office] << "\n";
    cout << "  Proceed to  : " << windowName[office] << "\n";
    cout << "  Status      : WAITING\n";
    cout << "  Position    : " << position << " of " << waiting << "\n";
    cout << "  Ahead of you: " << position - 1 << " student(s)\n";
    printLine();
    cout << "  Keep this number and wait for your turn.\n";
    cout << "  Watch the display board for NOW SERVING.\n";
    printLine();
}

// Add a new ticket to the back of the selected queue.
void takeTicket(int office) {
    loadData();                 // make sure we have the latest queue

    cout << "\n";

    if (totalIssued[office] >= MAX_TICKETS) {
        cout << "Sorry, the " << categoryName[office]
             << " queue is full.\n";
        return;
    }

    int index = totalIssued[office];
    int number = index + 1;

    ticketId[office][index] = makeTicketId(office, number);
    ticketStatus[office][index] = "WAITING";
    totalIssued[office]++;

    saveData();                 // share the new ticket with the staff panel
    showTicket(office, index);
}

// Let a student check a ticket number.
void checkTicket() {
    loadData();                 // get the latest statuses from the staff panel

    string input;

    printTitle("CHECK TICKET STATUS");
    cout << "Enter your ticket number (example SD001): ";
    getline(cin, input);
    input = toUpperCase(input);

    bool found = false;

    for (int office = 0; office < NUM_OFFICES && found == false; office++) {
        for (int i = 0; i < totalIssued[office]; i++) {
            if (ticketId[office][i] == input) {
                found = true;
                cout << "\n";

                if (ticketStatus[office][i] == "WAITING") {
                    int position = waitingPosition(office, i);

                    cout << "Ticket " << ticketId[office][i]
                         << " is WAITING.\n";
                    cout << "Category: " << categoryName[office] << "\n";
                    cout << "Position: " << position << " of "
                         << countWaiting(office) << "\n";
                    cout << "Students ahead: " << position - 1 << "\n";
                } else if (ticketStatus[office][i] == "SERVING") {
                    cout << ">>> NOW SERVING: " << ticketId[office][i]
                         << " <<<\n";
                    cout << "Please proceed to " << windowName[office]
                         << " now.\n";
                } else {
                    cout << "Ticket " << ticketId[office][i]
                         << " is COMPLETED.\n";
                    cout << "Thank you for your transaction.\n";
                }

                break;
            }
        }
    }

    if (found == false) {
        cout << "Ticket not found. Please check the number.\n";
    }
}

// ============================================================
//  Student menu
// ============================================================

int main() {
    int choice;



    cout << "\n\tSTUDENT PANEL\n";
    cout << "\tSHS and College each have a Registrar and a Cashier.\n";
    cout << "\tRegistrar handles DOCUMENTS.\n";
    cout << "\tCashier handles TUITION / FEES.\n";

    do {
        cout << "\n";
        printTitle("STUDENT KIOSK");
        cout << "  SHS\n";
        cout << "    1. DOCUMENTS ticket       (SHS Registrar)\n";
        cout << "    2. TUITION / FEES ticket  (SHS Cashier)\n";
        cout << "  COLLEGE\n";
        cout << "    3. DOCUMENTS ticket       (College Registrar)\n";
        cout << "    4. TUITION / FEES ticket  (College Cashier)\n";
        cout << "  ------------------------------------------\n";
        cout << "    5. Check my ticket status\n";
        cout << "    0. Exit\n";

        choice = readNumber("  Choose: ", 0, 5);

        switch (choice) {
        case 1:
            takeTicket(SHS_REGISTRAR);
            break;
        case 2:
            takeTicket(SHS_CASHIER);
            break;
        case 3:
            takeTicket(COLLEGE_REGISTRAR);
            break;
        case 4:
            takeTicket(COLLEGE_CASHIER);
            break;
        case 5:
            checkTicket();
            break;
        case 0:
            cout << "\nThank you. Please wait for your number.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
