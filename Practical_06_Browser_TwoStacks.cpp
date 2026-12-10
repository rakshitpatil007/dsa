#include <iostream>
#include <stack>
#include <string>
using namespace std;

class Browser
{
    stack<string> backStack;
    stack<string> forwardStack;
    string currentPage;

public:
    Browser()
    {
        currentPage = "";
    }

    void visitNewPage(string page)
    {
        if (currentPage != "")
        {
            backStack.push(currentPage);
        }
        currentPage = page;
        while (!forwardStack.empty())
        {
            forwardStack.pop();
        }
        cout << "Visited: " << currentPage << endl;
    }

    void goBack()
    {
        if (backStack.empty())
        {
            cout << "No previous page available!" << endl;
            return;
        }
        forwardStack.push(currentPage);
        currentPage = backStack.top();
        backStack.pop();
        cout << "Moved back to: " << currentPage << endl;
    }

    void goForward()
    {
        if (forwardStack.empty())
        {
            cout << "No forward page available!" << endl;
            return;
        }
        backStack.push(currentPage);
        currentPage = forwardStack.top();
        forwardStack.pop();
        cout << "Moved forward to: " << currentPage << endl;
    }

    void displayCurrentPage()
    {
        if (currentPage == "")
        {
            cout << "No webpage is currently open!" << endl;
        }
        else
        {
            cout << "Current Page: " << currentPage << endl;
        }
    }

    void displayHistory()
    {
        stack<string> temp;
        cout << "\nBack Stack (top to bottom): ";
        if (backStack.empty())
        {
            cout << "Empty";
        }
        else
        {
            temp = backStack;
            while (!temp.empty())
            {
                cout << temp.top() << " ";
                temp.pop();
            }
        }
        cout << "\nForward Stack (top to bottom): ";
        if (forwardStack.empty())
        {
            cout << "Empty";
        }
        else
        {
            temp = forwardStack;
            while (!temp.empty())
            {
                cout << temp.top() << " ";
                temp.pop();
            }
        }
        cout << endl;
    }
};

int main()
{
    Browser browser;
    int choice;
    string page;

    do
    {
        cout << "\n******** Browser Navigation System ********\n";
        cout << "1. Visit New Page\n";
        cout << "2. Back\n";
        cout << "3. Forward\n";
        cout << "4. Display Current Page\n";
        cout << "5. Display Navigation History\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter webpage name : ";
            cin >> page;
            browser.visitNewPage(page);
            break;
        case 2:
            browser.goBack();
            break;
        case 3:
            browser.goForward();
            break;
        case 4:
            browser.displayCurrentPage();
            break;
        case 5:
            browser.displayHistory();
            break;
        case 0:
            cout << "Exiting Browser Navigation System.\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
