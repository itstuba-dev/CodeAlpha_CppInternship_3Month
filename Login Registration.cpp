#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

const string DB_FILE = "users.txt";

class AuthSystem {
private:
    bool userExists(const string& username) {
        ifstream file(DB_FILE);
        string u, p;
        while (file >> u >> p)
            if (u == username) { file.close(); return true; }
        file.close();
        return false;
    }

    bool validatePassword(const string& pass) {
        if (pass.length() < 6) {
            cout << "  Password must be at least 6 characters!\n";
            return false;
        }
        return true;
    }

    string maskInput() {
        string input;
        char ch;
        while ((ch = cin.get()) != '\n')
            input += ch;
        return input;
    }

public:
    void registerUser() {
        string username, password, confirm;

        cout << "\n  -- Register New Account --------\n";
        cout << "  Username : ";
        cin >> username;

        if (username.length() < 3) {
            cout << "  Username must be at least 3 characters!\n";
            return;
        }

        if (userExists(username)) {
            cout << "  Username already taken! Try another.\n";
            return;
        }

        cin.ignore();
        cout << "  Password : ";
        password = maskInput();

        if (!validatePassword(password)) return;

        cout << "  Confirm  : ";
        confirm = maskInput();

        if (password != confirm) {
            cout << "  Passwords do not match!\n";
            return;
        }

        ofstream file(DB_FILE, ios::app);
        file << username << " " << password << "\n";
        file.close();

        cout << "\n  Registration successful! You can now login.\n";
    }

    void loginUser() {
        string username, password;

        cout << "\n  -- Login ------------------------\n";
        cout << "  Username : ";
        cin >> username;

        cin.ignore();
        cout << "  Password : ";
        password = maskInput();

        ifstream file(DB_FILE);
        string u, p;
        while (file >> u >> p) {
            if (u == username && p == password) {
                file.close();
                cout << "\n  ================================\n";
                cout << "  Login successful! Welcome, " << username << "!\n";
                cout << "  ================================\n";
                return;
            }
        }
        file.close();
        cout << "\n  Invalid username or password!\n";
    }

    void viewUsers() {
        ifstream file(DB_FILE);
        if (!file) { cout << "  No users registered yet.\n"; return; }

        string u, p;
        int count = 1;
        cout << "\n  -- Registered Users ------------\n";
        while (file >> u >> p)
            cout << "  " << count++ << ". " << u << "\n";
        file.close();
        cout << "  --------------------------------\n";
    }
};

void showMenu() {
    cout << "\n  ==================================\n";
    cout << "    LOGIN & REGISTRATION SYSTEM\n";
    cout << "  ==================================\n";
    cout << "  1. Register\n";
    cout << "  2. Login\n";
    cout << "  3. View Registered Users\n";
    cout << "  0. Exit\n";
    cout << "  ==================================\n";
    cout << "  Your choice: ";
}

int main() {
    AuthSystem auth;
    int choice;

    cout << "\n  Welcome to the CodeAlpha Login System!\n";
    cout << "  Credentials saved to users.txt\n";

    do {
        showMenu();
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  Enter a valid number: ";
        }
        switch (choice) {
            case 1: auth.registerUser(); break;
            case 2: auth.loginUser();    break;
            case 3: auth.viewUsers();    break;
            case 0: cout << "\n  Goodbye!\n\n"; break;
            default: cout << "  Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}