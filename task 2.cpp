#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

static const string DB_FILE = "users.db";

// Simple hash function (C++98 friendly, not secure)
string hashPassword(const string &password, const string &salt) {
    unsigned long h = 5381;
    string combo = salt + ":" + password;
    for (size_t i = 0; i < combo.size(); ++i) {
        h = ((h << 5) + h) + combo[i]; // djb2 hash
    }
    stringstream ss;
    ss << h;
    return ss.str();
}

// Check if user exists
bool userExists(const string &username) {
    ifstream in(DB_FILE.c_str());
    if (!in) return false;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string u, salt, h;
        if (getline(ss, u, '|') && getline(ss, salt, '|') && getline(ss, h, '|')) {
            if (u == username) return true;
        }
    }
    return false;
}

// Save user
bool saveUser(const string &username, const string &salt, const string &hashv) {
    ofstream out(DB_FILE.c_str(), ios::app);
    if (!out) return false;
    out << username << '|' << salt << '|' << hashv << "|\n";
    return true;
}

// Read user
bool readUser(const string &username, string &saltOut, string &hashOut) {
    ifstream in(DB_FILE.c_str());
    if (!in) return false;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string u, salt, h;
        if (getline(ss, u, '|') && getline(ss, salt, '|') && getline(ss, h, '|')) {
            if (u == username) { saltOut = salt; hashOut = h; return true; }
        }
    }
    return false;
}

// Generate random salt
string randomSalt(size_t n = 8) {
    static const char al[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    string s = "";
    srand((unsigned)time(0));
    for (size_t i = 0; i < n; ++i) {
        s.push_back(al[rand() % (sizeof(al) - 1)]);
    }
    return s;
}

void registerUser() {
    cout << "=== Registration ===\n";
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    if (username.size() < 3) { cout << "Username must be at least 3 chars.\n"; return; }
    if (userExists(username)) { cout << "Error: Username already exists.\n"; return; }
    cout << "Enter password: ";
    cin >> password;
    if (password.size() < 4) { cout << "Password must be at least 4 chars.\n"; return; }

    string salt = randomSalt();
    string hashv = hashPassword(password, salt);
    if (saveUser(username, salt, hashv)) {
        cout << "Registration successful for user '" << username << "'.\n";
    } else {
        cout << "Error: Could not save user.\n";
    }
}

void loginUser() {
    cout << "=== Login ===\n";
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    string salt, storedHash;
    if (!readUser(username, salt, storedHash)) {
        cout << "Error: User not found.\n";
        return;
    }
    string inputHash = hashPassword(password, salt);
    if (inputHash == storedHash) {
        cout << "Login successful. Welcome, " << username << "!\n";
    } else {
        cout << "Invalid credentials.\n";
    }
}

int main() {
    cout << "===== School/Academy Management (Auth Demo) =====\n";
    while (true) {
        cout << "\n1) Register\n2) Login\n3) Exit\nChoose: ";
        int ch; 
        if (!(cin >> ch)) break;
        if (ch == 1) registerUser();
        else if (ch == 2) loginUser();
        else if (ch == 3) { cout << "Goodbye!\n"; break; }
        else cout << "Invalid choice.\n";
    }
    return 0;
}

