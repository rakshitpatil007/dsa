#include <iostream>
#include <queue>
#include <string>
using namespace std;

class Queue {
    queue<string> q;

public:
    void addJob(string name) {
        q.push(name);
        cout << "Print job added successfully!\n";
    }

    void processJob() {
        if (q.empty()) {
            cout << "No print jobs available!\n";
            return;
        }
        cout << "Printing: " << q.front() << endl;
        q.pop();
        cout << "Print job completed!\n";
    }

    void cancelJob(string name) {
        queue<string> temp;
        bool found = false;
        while (!q.empty()) {
            if (q.front() == name && !found) {
                found = true;
            }
            else {
                temp.push(q.front());
            }
            q.pop();
        }
        q = temp;
        if (found)
            cout << "Print job cancelled!\n";
        else
            cout << "Print job not found!\n";
    }

    void displayQueue() {
        if (q.empty()) {
            cout << "Print queue is empty!\n";
            return;
        }
        queue<string> temp = q;
        cout << "\nPending Print Jobs:\n";
        while (!temp.empty()) {
            cout << temp.front() << endl;
            temp.pop();
        }
    }
};

int main() {
    Queue p;
    int ch;
    string name;

    do {
        cout << "\n--- PRINT SYSTEM ---";
        cout << "\n1. Add Print Job";
        cout << "\n2. Process Next Job";
        cout << "\n3. Cancel Print Job";
        cout << "\n4. Display Print Queue";
        cout << "\n5. Exit";
        cout << "\nEnter your choice: ";
        cin >> ch;

        switch (ch) {
        case 1:
            cout << "Enter document name: ";
            cin >> name;
            p.addJob(name);
            break;
        case 2:
            p.processJob();
            break;
        case 3:
            cout << "Enter document name to cancel: ";
            cin >> name;
            p.cancelJob(name);
            break;
        case 4:
            p.displayQueue();
            break;
        case 5:
            cout << "Exiting...";
            break;
        default:
            cout << "Invalid choice!";
        }
    } while (ch != 5);

    return 0;
}
