#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <limits>
using namespace std;
namespace fs = std::filesystem;

void registerUser();
void loginUser();
bool userExists(const string& username);

int main() {
    int choice;

    do {
        cout << "\n==============================\n";
        cout << "     LOGIN & REGISTRATION     \n";
        cout << "==============================\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";

        // Check for invalid input
        if (!(cin >> choice)) {
            cin.clear(); // clear error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
            cout << "Invalid input! Please enter a number (1-3).\n";
            continue; // go back to menu
        }

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                cout << "Exiting... Goodbye!\n";
                break;
            default:
                cout << "Invalid choice! Please enter 1, 2, or 3.\n";
        }

    } while (choice != 3);

    return 0;
}

// Check if a user file already exists
bool userExists(const string& username) {
    string filename = "users/" + username + ".txt";
    return fs::exists(filename);
}

// Registration function
void registerUser() {
    string username, password;

    cout << "\n--- User Registration ---\n";
    cout << "Enter a username: ";
    cin >> username;

    fs::create_directory("users");

    if (userExists(username)) {
        cout << "Error: Username already exists! Try another one.\n";
        return;
    }

    cout << "Enter a password (min 4 characters): ";
    cin >> password;

    if (password.length() < 4) {
        cout << "Error: Password too short! Must be at least 4 characters.\n";
        return;
    }

    string filename = "users/" + username + ".txt";
    ofstream file(filename);
    file << username << endl << password << endl;
    file.close();

    cout << "✅ Registration successful! Welcome, " << username << ".\n";
}

// Login function
void loginUser() {
    string username, password, storedUser, storedPass;

    cout << "\n--- User Login ---\n";
    cout << "Enter username: ";
    cin >> username;

    if (!userExists(username)) {
        cout << "Error: Username not found! Please register first.\n";
        return;
    }

    cout << "Enter password: ";
    cin >> password;

    string filename = "users/" + username + ".txt";
    ifstream file(filename);

    getline(file, storedUser);
    getline(file, storedPass);
    file.close();

    if (password == storedPass)
        cout << "✅ Login successful! Welcome back, " << username << ".\n";
    else
        cout << "❌ Error: Incorrect password!\n";
}
