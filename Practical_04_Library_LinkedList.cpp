#include <iostream>
#include <string>
using namespace std;

struct Book {
    int bookID;
    string title;
    string author;
    bool available;
    Book* next;
};

void addBook(Book*& head) {
    Book* newBook = new Book;
    cout << "\nEnter Book ID: ";
    cin >> newBook->bookID;
    cin.ignore();
    cout << "Enter Book Title: ";
    getline(cin, newBook->title);
    cout << "Enter Author: ";
    getline(cin, newBook->author);
    newBook->available = true;
    newBook->next = nullptr;

    if (head == nullptr) {
        head = newBook;
    }
    else {
        Book* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newBook;
    }
    cout << "\nBook added successfully!\n";
}

void displayBooks(Book* head) {
    if (head == nullptr) {
        cout << "\nLibrary is empty.\n";
        return;
    }
    Book* temp = head;
    cout << "\nLibrary Books\n";
    while (temp != nullptr) {
        cout << "\nBook ID      : " << temp->bookID << endl;
        cout << "Title        : " << temp->title << endl;
        cout << "Author       : " << temp->author << endl;
        cout << "Availability : ";
        if (temp->available)
            cout << "Available";
        else
            cout << "Not Available";
        cout << endl;
        temp = temp->next;
    }
}

void removeBook(Book*& head, int bookID) {
    if (head == nullptr) {
        cout << "\nLibrary is empty.\n";
        return;
    }
    Book* temp = head;
    Book* prev = nullptr;
    while (temp != nullptr && temp->bookID != bookID) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == nullptr) {
        cout << "\nBook not found.\n";
        return;
    }
    if (prev == nullptr)
        head = temp->next;
    else
        prev->next = temp->next;
    delete temp;
    cout << "\nBook removed successfully!\n";
}

void searchBook(Book* head, string search) {
    Book* temp = head;
    while (temp != nullptr) {
        if (temp->title == search || temp->author == search) {
            cout << "\nBook Found!\n";
            cout << "Book ID : " << temp->bookID << endl;
            cout << "Title   : " << temp->title << endl;
            cout << "Author  : " << temp->author << endl;
            if (temp->available)
                cout << "Status  : Available\n";
            else
                cout << "Status  : Not Available\n";
            return;
        }
        temp = temp->next;
    }
    cout << "\nBook not found!\n";
}

void updateBook(Book* head, int bookID) {
    Book* temp = head;
    while (temp != nullptr) {
        if (temp->bookID == bookID) {
            int choice;
            cout << "\nBook Found!";
            cout << "\n1. Available";
            cout << "\n2. Not Available";
            cout << "\nEnter new availability: ";
            cin >> choice;
            if (choice == 1) {
                temp->available = true;
                cout << "\nBook updated successfully!\n";
            }
            else if (choice == 2) {
                temp->available = false;
                cout << "\nBook updated successfully!\n";
            }
            else {
                cout << "\nInvalid choice!\n";
            }
            return;
        }
        temp = temp->next;
    }
    cout << "\nBook not found!\n";
}

void sortBooksByID(Book* head) {
    if (head == nullptr) {
        cout << "\nLibrary is empty.\n";
        return;
    }
    for (Book* i = head; i != nullptr; i = i->next) {
        for (Book* j = head; j->next != nullptr; j = j->next) {
            if (j->bookID > j->next->bookID) {
                swap(j->bookID, j->next->bookID);
                swap(j->title, j->next->title);
                swap(j->author, j->next->author);
                swap(j->available, j->next->available);
            }
        }
    }
    cout << "\nBooks sorted by Book ID successfully!\n";
    displayBooks(head);
}

int main() {
    Book* head = nullptr;
    int choice;
    int id;
    string search;

    do {
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Remove Book\n";
        cout << "4. Search Book\n";
        cout << "5. Update Book\n";
        cout << "6. Sort by Book ID\n";
        cout << "7. Exit\n";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addBook(head);
            break;
        case 2:
            displayBooks(head);
            break;
        case 3:
            cout << "\nEnter Book ID to remove: ";
            cin >> id;
            removeBook(head, id);
            break;
        case 4:
            cin.ignore();
            cout << "\nEnter Book Title OR Author: ";
            getline(cin, search);
            searchBook(head, search);
            break;
        case 5:
            cout << "\nEnter Book ID to update: ";
            cin >> id;
            updateBook(head, id);
            break;
        case 6:
            sortBooksByID(head);
            break;
        case 7:
            cout << "\nExiting Library Management System...\n";
            break;
        default:
            cout << "\nInvalid choice!\n";
        }
    } while (choice != 7);

    return 0;
}
