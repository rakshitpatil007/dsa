#include <iostream>
#include <queue>
using namespace std;

struct Call {
    int customerID;
    int callTime;
};

queue<Call> q;

void addCall(int customerID, int callTime)
{
    q.push({customerID, callTime});
    cout << "Call added -> Customer ID: " << customerID
         << ", Call Time: " << callTime << " min\n";
}

void answerCall() {
    if (q.empty()) {
        cout << "No calls to answer. Queue is empty.\n";
        return;
    }
    Call c = q.front();
    cout << "Answering call -> Customer ID: " << c.customerID
         << ", Call Time: " << c.callTime << " min\n";
    q.pop();
}

void viewQueue() {
    if (q.empty()) {
        cout << "Queue is empty.\n";
        return;
    }
    queue<Call> temp = q;
    cout << "\nCalls in queue (front to rear):\n";
    cout << "Position\tCustomer ID\tCall Time (min)\n";
    int pos = 1;
    while (!temp.empty()) {
        cout << pos++ << "\t\t" << temp.front().customerID
             << "\t\t" << temp.front().callTime << "\n";
        temp.pop();
    }
    cout << "\n";
}

bool isQueueEmpty() {
    return q.empty();
}

int main() {
    int choice, id, time;

    do {
        cout << "\n--- Call Center Queue ---\n"
             << "1. Add Call\n2. Answer Call\n3. View Queue\n"
             << "4. Is Queue Empty?\n5. Exit\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Customer ID: ";
            cin >> id;
            cout << "Enter Call Time (minutes): ";
            cin >> time;
            addCall(id, time);
            break;
        case 2:
            answerCall();
            break;
        case 3:
            viewQueue();
            break;
        case 4:
            cout << (isQueueEmpty() ? "Yes, the queue is empty.\n"
                                    : "No, calls are waiting.\n");
            break;
        case 5:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 5);

    return 0;
}
