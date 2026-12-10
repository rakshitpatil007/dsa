#include <iostream>
using namespace std;

struct node {
    int seatNo;
    node* next;
    node* prev;
};

class theatre {
    int m, n;
    node *head[10];   // array of head pointers

public:
    theatre() {
        m = 0;
        n = 0;
        for (int i = 0; i < 10; i++) {
            head[i] = NULL;
        }
    }

    void create() {
        cout << "\nEnter number of rows in the theatre : ";
        cin >> m;
        if (m > 10) m = 10;
        cout << "Enter number of seats in a row: ";
        cin >> n;
        for (int i = 0; i < m; i++) {
            head[i] = NULL;
            for (int j = 1; j <= n; j++) {
                insert(i, j);
            }
        }
    }

    void display() {
        cout << "\nAvailable Seats :\n";
        for (int i = 0; i < m; i++) {
            cout << "Row " << i + 1 << " : ";
            if (head[i] == NULL) {
                cout << " No seats available!";
            } else {
                node *temp = head[i];
                do {
                    cout << temp->seatNo << "\t";
                    temp = temp->next;
                } while (temp != head[i]);
            }
            cout << endl;
        }
    }

    void insert(int row, int seat) {
        node *newnode = new node;
        newnode->seatNo = seat;
        if (head[row] == NULL) {
            head[row] = newnode;
            newnode->next = newnode;
            newnode->prev = newnode;
        } else {
            node *last = head[row]->prev;
            newnode->next = head[row];
            newnode->prev = last;
            last->next = newnode;
            head[row]->prev = newnode;
        }
    }

    node* find(int row, int seat) {
        if (head[row] == NULL) return NULL;
        node *temp = head[row];
        do {
            if (temp->seatNo == seat) {
                return temp;
            }
            temp = temp->next;
        } while (temp != head[row]);
        return NULL;
    }

    bool book(int row, int seat) {
        if (row < 0 || row >= m || seat < 1 || seat > n) return false;
        node *p = find(row, seat);
        if (p == NULL) return false;   // already booked
        if (p->next == p) {
            head[row] = NULL;
        } else {
            p->prev->next = p->next;
            p->next->prev = p->prev;
            if (p == head[row]) {
                head[row] = p->next;
            }
        }
        delete p;
        return true;
    }

    bool cancel(int row, int seat) {
        if (row < 0 || row >= m || seat < 1 || seat > n) return false;
        if (find(row, seat) != NULL) return false;

        node *newnode = new node;
        newnode->seatNo = seat;

        if (head[row] == NULL) {
            head[row] = newnode;
            newnode->next = newnode;
            newnode->prev = newnode;
            return true;
        }

        node *temp = head[row];
        if (seat < temp->seatNo) {
            node *last = temp->prev;
            newnode->next = temp;
            newnode->prev = last;
            last->next = newnode;
            temp->prev = newnode;
            head[row] = newnode;
            return true;
        }

        while (temp->next != head[row] && temp->next->seatNo < seat) {
            temp = temp->next;
        }
        newnode->next = temp->next;
        newnode->prev = temp;
        temp->next->prev = newnode;
        temp->next = newnode;
        return true;
    }
};

int main() {
    theatre t;
    cout << "***** Theatre Ticket System *****\n";
    t.create();
    int choice, r, s;

    do {
        t.display();
        cout << "\n1. Book a Seat\n2. Cancel a Booking\n3. Exit\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Row number and Seat number to book: ";
            cin >> r >> s;
            // (r-1) for matching 0-based index
            if (t.book(r - 1, s)) {
                cout << "Seat successfully booked!\n";
            } else {
                cout << "Seat booking failed! (Already booked or invalid seat)\n";
            }
            break;

        case 2:
            cout << "Enter Row number and Seat number to cancel: ";
            cin >> r >> s;
            if (t.cancel(r - 1, s)) {
                cout << "Booking successfully canceled!\n";
            } else {
                cout << "Cancellation failed! \n";
            }
            break;

        case 3:
            cout << "Thank you!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 3);

    return 0;
}
