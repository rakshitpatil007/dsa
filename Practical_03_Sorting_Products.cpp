#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Product {
    int id;
    string name;
    string manufacturer;
    double price;
    double rating;
};

void display(Product p[], int n) {
    cout << left
         << setw(8)  << "ID"
         << setw(15) << "Name"
         << setw(15) << "Manufacturer"
         << setw(10) << "Price"
         << setw(8)  << "Rating" << endl;
    cout << "--------------------------------------------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << left
             << setw(8)  << p[i].id
             << setw(15) << p[i].name
             << setw(15) << p[i].manufacturer
             << setw(10) << p[i].price
             << setw(8)  << p[i].rating << endl;
    }
}

void swapProduct(Product &a, Product &b) {
    Product temp = a;
    a = b;
    b = temp;
}

void bubbleSortByID(Product p[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].id > p[j + 1].id) {
                swapProduct(p[j], p[j + 1]);
            }
        }
    }
}

void selectionSortByPrice(Product p[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (p[j].price < p[minIndex].price) {
                minIndex = j;
            }
        }
        swapProduct(p[i], p[minIndex]);
    }
}

void insertionSortByRating(Product p[], int n) {
    for (int i = 1; i < n; i++) {
        Product key = p[i];
        int j = i - 1;
        while (j >= 0 && p[j].rating < key.rating) {
            p[j + 1] = p[j];
            j--;
        }
        p[j + 1] = key;
    }
}

int main() {
    int n;
    cout << "Enter number of products (1-50): ";
    cin >> n;
    if (n < 1 || n > 50) {
        cout << "Invalid number of products." << endl;
        return 0;
    }
    Product products[50];
    Product byID[50];
    Product byPrice[50];
    Product byRating[50];

    cout << "\nEnter product details:\n";
    for (int i = 0; i < n; i++) {
        cout << "\nProduct " << i + 1 << endl;
        cout << "Product ID: ";
        cin >> products[i].id;
        cout << "Name: ";
        cin >> products[i].name;
        cout << "Manufacturer: ";
        cin >> products[i].manufacturer;
        cout << "Price: ";
        cin >> products[i].price;
        cout << "Quality Rating (0-5): ";
        cin >> products[i].rating;
        if (products[i].price < 0 ||
            products[i].rating < 0 ||
            products[i].rating > 5) {
            cout << "Invalid price or quality rating." << endl;
            return 0;
        }
        byID[i] = products[i];
        byPrice[i] = products[i];
        byRating[i] = products[i];
    }

    cout << "\n\nA. Products in Increasing Product ID:\n";
    bubbleSortByID(byID, n);
    display(byID, n);

    cout << "\n\nB. Products in Increasing Price:\n";
    selectionSortByPrice(byPrice, n);
    display(byPrice, n);

    cout << "\n\nC. Products in Decreasing Quality Rating:\n";
    insertionSortByRating(byRating, n);
    display(byRating, n);

    return 0;
}
