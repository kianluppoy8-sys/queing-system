// ============================================================
//  SCHOOL QUEUING SYSTEM  -  STUDENT PANEL
// ------------------------------------------------------------
//  Separate program for students.
//  It shares the queue with staff_panel.exe through a simple
//  text file called queue_data.txt.
//
//  Student tasks:
//    1. Take a DOCUMENTS ticket       -> D001, D002, ...
//    2. Take a TUITION / FEES ticket  -> F001, F002, ...
//    3. Check a ticket status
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
const int DOCUMENTS = 0;
const int FEES = 1;

const string DATA_FILE = "queue_data.txt";

// ---------- Shared queue data ----------
// Row 0 = Documents, Row 1 = Fees.
string ticketId[2][MAX_TICKETS];
string ticketStatus[2][MAX_TICKETS];
int totalIssued[2] = {0, 0};

// ---------- Display names ----------
string officeName[2] = {"REGISTRAR", "CASHIER"};
string categoryName[2] = {"DOCUMENTS", "TUITION / FEES"};
string ticketPrefix[2] = {"D", "F"};
string windowName[2] = {"Registrar - Window 1", "Cashier - Window 1"};

// ============================================================
//  File handling  (shared by student_panel.cpp and staff_panel.cpp)
// ============================================================

// Read every ticket from queue_data.txt into the arrays.
void loadData() {
    // Start with empty arrays.
    for (int office = 0; office < 2; office++) {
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

    // Each line looks like:  D001 WAITING
    while (file >> id >> status) {
        int office = -1;

        if (id.length() > 0) {
            if (id[0] == 'D') {
                office = DOCUMENTS;
            } else if (id[0] == 'F') {
                office = FEES;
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

    for (int office = 0; office < 2; office++) {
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

// Build a ticket ID such as D001 or F012.
string makeTicketId(int office, int number) {
    string digits = to_string(number);

    while (digits.length() < 3) {
        digits = "0" + digits;
    }

    return ticketPrefix[office] + digits;
}

// Convert a string to uppercase, so d001 and D001 match.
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
    cout << "Enter your ticket number (example D001): ";
    getline(cin, input);
    input = toUpperCase(input);

    bool found = false;

    for (int office = 0; office < 2 && found == false; office++) {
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
    cout << "\tRegistrar handles DOCUMENTS.\n";
    cout << "\tCashier handles TUITION / FEES.\n";

    do {
        cout << "\n";
        printTitle("STUDENT KIOSK");
        cout << "  1. Take DOCUMENTS ticket (Registrar)\n";
        cout << "  2. Take TUITION / FEES ticket (Cashier)\n";
        cout << "  3. Check my ticket status\n";
        cout << "  0. Exit\n";

        choice = readNumber("  Choose: ", 0, 3);

        switch (choice) {
        case 1:
            takeTicket(DOCUMENTS);
            break;
        case 2:
            takeTicket(FEES);
            break;
        case 3:
            checkTicket();
            break;
        case 0:
            cout << "\nThank you. Please wait for your number.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
