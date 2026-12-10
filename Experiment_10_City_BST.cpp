#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

struct City {
    string name;
    int population;
    City *left, *right;
};

class BST {
    City* root;

    City* insert(City* r, string n, int p) {
        if (!r) {
            City* t = new City{n, p, NULL, NULL};
            return t;
        }
        if (n < r->name)
            r->left = insert(r->left, n, p);
        else if (n > r->name)
            r->right = insert(r->right, n, p);
        else
            cout << "City already exists!\n";
        return r;
    }

    City* findMin(City* r) {
        while (r->left) r = r->left;
        return r;
    }

    City* deleteCity(City* r, string n) {
        if (!r) return NULL;
        if (n < r->name)
            r->left = deleteCity(r->left, n);
        else if (n > r->name)
            r->right = deleteCity(r->right, n);
        else {
            if (!r->left) {
                City* t = r->right;
                delete r;
                return t;
            }
            if (!r->right) {
                City* t = r->left;
                delete r;
                return t;
            }
            City* t = findMin(r->right);
            r->name = t->name;
            r->population = t->population;
            r->right = deleteCity(r->right, t->name);
        }
        return r;
    }

    void ascending(City* r) {
        if (!r) return;
        ascending(r->left);
        cout << r->name << " - " << r->population << endl;
        ascending(r->right);
    }

    void descending(City* r) {
        if (!r) return;
        descending(r->right);
        cout << r->name << " - " << r->population << endl;
        descending(r->left);
    }

    int height(City* r) {
        if (!r) return 0;
        return 1 + max(height(r->left), height(r->right));
    }

public:
    BST() { root = NULL; }

    void add(string n, int p) {
        root = insert(root, n, p);
    }

    void remove(string n) {
        root = deleteCity(root, n);
    }

    void update(string n, int p) {
        City* t = root;
        while (t) {
            if (t->name == n) {
                t->population = p;
                cout << "Population updated!\n";
                return;
            }
            t = (n < t->name) ? t->left : t->right;
        }
        cout << "City not found!\n";
    }

    void displayAscending() {
        ascending(root);
    }

    void displayDescending() {
        descending(root);
    }

    void comparisons() {
        cout << "Maximum comparisons: " << height(root) << endl;
    }
};

int main() {
    BST b;
    int ch, p;
    string n;

    do {
        cout << "\n1. Add City\n2. Delete City\n3. Update Population";
        cout << "\n4. Ascending Order\n5. Descending Order";
        cout << "\n6. Maximum Comparisons\n7. Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        switch (ch) {
        case 1:
            cout << "Enter city name and population: ";
            cin >> n >> p;
            b.add(n, p);
            break;
        case 2:
            cout << "Enter city to delete: ";
            cin >> n;
            b.remove(n);
            break;
        case 3:
            cout << "Enter city and new population: ";
            cin >> n >> p;
            b.update(n, p);
            break;
        case 4:
            cout << "\nCities in Ascending Order:\n";
            b.displayAscending();
            break;
        case 5:
            cout << "\nCities in Descending Order:\n";
            b.displayDescending();
            break;
        case 6:
            b.comparisons();
            break;
        case 7:
            cout << "Exiting...";
            break;
        default:
            cout << "Invalid choice!";
        }
    } while (ch != 7);

    return 0;
}
