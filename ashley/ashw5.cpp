#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;

struct Ticket {
    string id;
    string type;
};

Ticket documentQueue[100];
Ticket tuitionQueue[100];

int docFront = 0, docRear = 0;
int tuitionFront = 0, tuitionRear = 0;

int docCount = 1;
int tuitionCount = 1;


string generateID(char prefix, int number) {
    stringstream ss;
    ss << prefix << setw(3) << setfill('0') << number;
    return ss.str();
}


void addDocument() {
    if (docRear >= 100) {
        cout << "Document queue is full!\n";
        return;
    }

    string id = generateID('D', docCount++);

    documentQueue[docRear].id = id;
    documentQueue[docRear].type = "Document";
    docRear++;

    cout << "Document added successfully!\n";
    cout << "Generated ID: " << id << endl;
}


void addTuition() {
    if (tuitionRear >= 100) {
        cout << "Tuition queue is full!\n";
        return;
    }

    string id = generateID('F', tuitionCount++);

    tuitionQueue[tuitionRear].id = id;
    tuitionQueue[tuitionRear].type = "Tuition";
    tuitionRear++;

    cout << "Tuition ticket added successfully!\n";
    cout << "Generated ID: " << id << endl;
}


void serveDocument() {
    if (docFront == docRear) {
        cout << "Document queue is empty!\n";
        return;
    }

    cout << "Serving Document: "
         << documentQueue[docFront].id << endl;

    docFront++;
}


void serveTuition() {
    if (tuitionFront == tuitionRear) {
        cout << "Tuition queue is empty!\n";
        return;
    }

    cout << "Serving Tuition Ticket: "
         << tuitionQueue[tuitionFront].id << endl;

    tuitionFront++;
}


void displayQueues() {
    cout << "\n--- DOCUMENT QUEUE ---\n";

    if (docFront == docRear) {
        cout << "Empty\n";
    } else {
        for (int i = docFront; i < docRear; i++) {
            cout << documentQueue[i].id << endl;
        }
    }

    cout << "\n--- TUITION QUEUE ---\n";

    if (tuitionFront == tuitionRear) {
        cout << "Empty\n";
    } else {
        for (int i = tuitionFront; i < tuitionRear; i++) {
            cout << tuitionQueue[i].id << endl;
        }
    }
}


int main() {
    int choice;

    do {
        cout << "\n===== QUEUE MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Document\n";
        cout << "2. Add Tuition Ticket\n";
        cout << "3. Serve Document\n";
        cout << "4. Serve Tuition Ticket\n";
        cout << "5. Display Queues\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addDocument();
                break;

            case 2:
                addTuition();
                break;

            case 3:
                serveDocument();
                break;

            case 4:
                serveTuition();
                break;

            case 5:
                displayQueues();
                break;

            case 6:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
