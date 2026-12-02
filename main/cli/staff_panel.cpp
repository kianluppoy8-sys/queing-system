// ============================================================
//  SCHOOL QUEUING SYSTEM  -  STAFF PANEL
// ------------------------------------------------------------
//  Separate program for staff (Registrar and Cashier).
//  It shares the queue with student_panel.exe through a simple
//  text file called queue_data.txt.
//
//  Staff tasks:
//    - Registrar panel for the DOCUMENTS queue
//    - Cashier panel for the TUITION / FEES queue
//    - Call the next student (FIFO)
//    - Mark the current ticket as completed
//    - Reset all queue data
//
//  Programming Fundamentals only:
//    output, escape sequences, input, operators, strings,
//    typecasting, selection, loops, one- and two-dimensional
//    arrays, simple file handling.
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
string ticketId[2][MAX_TICKETS];
string ticketStatus[2][MAX_TICKETS];
int totalIssued[2] = {0, 0};

// ---------- Display names ----------
string officeName[2] = {"REGISTRAR", "CASHIER"};
string categoryName[2] = {"DOCUMENTS", "TUITION / FEES"};
string windowName[2] = {"Registrar - Window 1", "Cashier - Window 1"};

// ============================================================
//  File handling  (shared with student_panel.cpp)
// ============================================================

void loadData() {
    for (int office = 0; office < 2; office++) {
        for (int i = 0; i < MAX_TICKETS; i++) {
            ticketId[office][i] = "";
            ticketStatus[office][i] = "";
        }
        totalIssued[office] = 0;
    }

    ifstream file(DATA_FILE);
    if (!file.is_open()) {
        return;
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

int countWaiting(int office) {
    int count = 0;

    for (int i = 0; i < totalIssued[office]; i++) {
        if (ticketStatus[office][i] == "WAITING") {
            count++;
        }
    }

    return count;
}

int countCompleted(int office) {
    int count = 0;

    for (int i = 0; i < totalIssued[office]; i++) {
        if (ticketStatus[office][i] == "COMPLETED") {
            count++;
        }
    }

    return count;
}

// Return the array index of the first WAITING ticket, or -1.
int firstWaiting(int office) {
    for (int i = 0; i < totalIssued[office]; i++) {
        if (ticketStatus[office][i] == "WAITING") {
            return i;
        }
    }
    return -1;
}

// Return the array index of the SERVING ticket, or -1.
int servingIndex(int office) {
    for (int i = 0; i < totalIssued[office]; i++) {
        if (ticketStatus[office][i] == "SERVING") {
            return i;
        }
    }
    return -1;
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
//  Staff operations
// ============================================================

void showQueue(int office) {
    printTitle(officeName[office] + " - " + categoryName[office]);

    int current = servingIndex(office);

    cout << "  NOW SERVING : ";
    if (current == -1) {
        cout << "None\n";
    } else {
        cout << ticketId[office][current] << "\n";
    }

    cout << "  WAITING     : " << countWaiting(office) << "\n";
    cout << "  COMPLETED   : " << countCompleted(office) << "\n";
    cout << "--------------------------------------------------------------\n";
    cout << "  Waiting line:\n";

    if (countWaiting(office) == 0) {
        cout << "    (empty)\n";
    } else {
        int position = 0;

        for (int i = 0; i < totalIssued[office]; i++) {
            if (ticketStatus[office][i] == "WAITING") {
                position++;
                cout << "    " << position << ". "
                     << ticketId[office][i] << "\n";
            }
        }
    }

    printLine();
}

// Call the first waiting student (FIFO).
void callNext(int office) {
    loadData();                 // get the latest tickets from the student panel

    cout << "\n";

    // Finish the student who is currently being served.
    int current = servingIndex(office);
    if (current != -1) {
        ticketStatus[office][current] = "COMPLETED";
        cout << "Completed ticket: " << ticketId[office][current] << "\n";
    }

    // Call the ticket that arrived first.
    int next = firstWaiting(office);
    if (next == -1) {
        saveData();
        cout << "No students are waiting.\n";
        cout << "Ask students to take a ticket at the student panel.\n";
        return;
    }

    ticketStatus[office][next] = "SERVING";
    saveData();                 // share the new status with the student panel

    cout << ">>> NOW SERVING: " << ticketId[office][next] << " <<<\n";
    cout << "Student should proceed to " << windowName[office] << ".\n";
}

// Mark the current ticket completed without calling the next student.
void completeCurrent(int office) {
    loadData();

    cout << "\n";

    int current = servingIndex(office);

    if (current == -1) {
        cout << "No ticket is currently being served.\n";
        return;
    }

    ticketStatus[office][current] = "COMPLETED";
    saveData();

    cout << "Ticket " << ticketId[office][current]
         << " is now COMPLETED.\n";
    cout << "The counter is free.\n";
}

// Show every ticket of one queue, including completed ones.
void showFullQueue(int office) {
    loadData();

    cout << "\n";
    printTitle(officeName[office] + " - FULL QUEUE");

    cout << "  Total issued: " << totalIssued[office] << "\n";
    cout << "  Waiting     : " << countWaiting(office) << "\n";
    cout << "  Completed   : " << countCompleted(office) << "\n\n";

    if (totalIssued[office] == 0) {
        cout << "  No tickets have been issued yet.\n";
    } else {
        for (int i = 0; i < totalIssued[office]; i++) {
            cout << "  " << ticketId[office][i]
                 << "   " << ticketStatus[office][i] << "\n";
        }
    }

    printLine();
}

// Clear every ticket and counter, then save the empty queue.
void resetAllData() {
    for (int office = 0; office < 2; office++) {
        for (int i = 0; i < MAX_TICKETS; i++) {
            ticketId[office][i] = "";
            ticketStatus[office][i] = "";
        }
        totalIssued[office] = 0;
    }

    saveData();
}

// ============================================================
//  Staff menus
// ============================================================

void staffMenu(int office) {
    int choice;

    do {
        loadData();             // refresh before every menu display
        cout << "\n";
        showQueue(office);

        cout << "  1. Call NEXT student\n";
        cout << "  2. Mark current ticket COMPLETED\n";
        cout << "  3. Show full queue\n";
        cout << "  0. Back to staff menu\n";

        choice = readNumber("  Choose: ", 0, 3);

        switch (choice) {
        case 1:
            callNext(office);
            break;
        case 2:
            completeCurrent(office);
            break;
        case 3:
            showFullQueue(office);
            break;
        case 0:
            break;
        }
    } while (choice != 0);
}

int main() {
    int choice;

    cout << "\n\tSTAFF PANEL\n";
    cout << "\tRegistrar handles DOCUMENTS.\n";
    cout << "\tCashier handles TUITION / FEES.\n";

    do {
        loadData();
        cout << "\n";
        printTitle("STAFF PANEL - CHOOSE A COUNTER");

        for (int office = 0; office < 2; office++) {
            int current = servingIndex(office);

            cout << "  " << officeName[office] << " - "
                 << categoryName[office] << "\n";
            cout << "    Waiting: " << countWaiting(office)
                 << "   Now serving: ";

            if (current == -1) {
                cout << "None\n";
            } else {
                cout << ticketId[office][current] << "\n";
            }
        }

        printLine();
        cout << "  1. Registrar Panel (Documents)\n";
        cout << "  2. Cashier Panel (Tuition / Fees)\n";
        cout << "  3. Reset all queue data\n";
        cout << "  0. Exit\n";

        choice = readNumber("  Choose: ", 0, 3);

        switch (choice) {
        case 1:
            staffMenu(DOCUMENTS);
            break;
        case 2:
            staffMenu(FEES);
            break;
        case 3: {
            cout << "\n  This clears every ticket in both queues.\n";
            int confirm = readNumber("  1 = Yes, 0 = No: ", 0, 1);

            if (confirm == 1) {
                resetAllData();
                cout << "  All queue data has been reset.\n";
            } else {
                cout << "  Reset cancelled.\n";
            }
            break;
        }
        case 0:
            cout << "\nStaff panel closed.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
