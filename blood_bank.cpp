#include <iostream>
#include <pqxx/pqxx>  // PostgreSQL C++ library
#include <unordered_map>
#include <queue>
#include <string>
#include <ctime>
#include <list>

using namespace std;
using namespace pqxx;

// Database connection details
const string dbname = "bloodbank";
const string user = "postgre";
const string password = "postgresql2025";
const string host = "localhost";
const int port = 5432;

// Structure for Donor and Patient
struct Donor {
    int donorID;
    string name;
    int age;
    string bloodGroup;
    string contactInfo;
};

struct Patient {
    int patientID;
    string name;
    string bloodGroupNeeded;
    int urgencyLevel;
    time_t requestDate;
    
    bool operator<(const Patient& other) const {
        return urgencyLevel > other.urgencyLevel;  // Higher urgency has higher priority
    }
};

// Structure for Blood Unit (FIFO, Expiry Management)
struct BloodUnit {
    string bloodGroup;
    int quantity;
    time_t expiryDate;
};

// Donation History Linked List
struct DonationHistory {
    string bloodGroup;
    int quantityDonated;
    time_t donationDate;
    DonationHistory* next;
};

// Global variables for storing data in memory
unordered_map<int, Donor> donorRecords;
unordered_map<string, int> bloodStock;
queue<BloodUnit> bloodQueue;
priority_queue<Patient> patientQueue;
DonationHistory* donationHistoryHead = nullptr;

// Function to connect to PostgreSQL Database
connection* connectDatabase() {
    try {
        connection* C = new connection("dbname = " + dbname + " user = " + user + " password = " + password + " host = " + host + " port = " + to_string(port));
        if (C->is_open()) {
            cout << "Connected to database: " << dbname << endl;
            return C;
        } else {
            cerr << "Connection failed" << endl;
            exit(1);
        }
    } catch (const exception &e) {
        cerr << e.what() << endl;
        exit(1);
    }
}

// Add Donor to Database and Memory
void addDonor(connection* C) {
    int donorID;
    string name, bloodGroup, contact;
    int age;

    cout << "Enter Donor ID: ";
    cin >> donorID;
    cout << "Enter Donor Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Age: ";
    cin >> age;
    cout << "Enter Blood Group: ";
    cin >> bloodGroup;
    cout << "Enter Contact Info: ";
    cin.ignore();
    getline(cin, contact);

    // Insert into PostgreSQL
    work W(*C);
    string query = "INSERT INTO Donor (DonorID, Name, Age, BloodGroup, ContactInfo) VALUES (" + to_string(donorID) + ", '" + name + "', " + to_string(age) + ", '" + bloodGroup + "', '" + contact + "')";
    W.exec(query);
    W.commit();

    // Store in unordered_map for fast access
    donorRecords[donorID] = {donorID, name, age, bloodGroup, contact};

    cout << "Donor added successfully!" << endl;
}

// Add Blood Donation to Database and Memory
void donateBlood(connection* C) {
    int donorID, quantity;
    cout << "Enter Donor ID: ";
    cin >> donorID;
    cout << "Enter Quantity (in units): ";
    cin >> quantity;

    // Check if donor exists
    if (donorRecords.find(donorID) == donorRecords.end()) {
        cout << "Donor not found!" << endl;
        return;
    }

    // Insert Donation into PostgreSQL
    work W(*C);
    string bloodGroup = donorRecords[donorID].bloodGroup;
    string query = "INSERT INTO Donation (DonorID, BloodGroup, QuantityDonated, DonationDate) VALUES (" + to_string(donorID) + ", '" + bloodGroup + "', " + to_string(quantity) + ", CURRENT_DATE)";
    W.exec(query);
    W.commit();

    // Update blood stock in memory and PostgreSQL
    bloodStock[bloodGroup] += quantity;
    cout << "Blood donated successfully!" << endl;
}

// Add Patient Request to Priority Queue
void requestBlood(connection* C) {
    int patientID;
    string name, bloodGroupNeeded;
    int urgencyLevel;

    cout << "Enter Patient ID: ";
    cin >> patientID;
    cout << "Enter Patient Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Blood Group Needed: ";
    cin >> bloodGroupNeeded;
    cout << "Enter Urgency Level (1-High, 2-Medium, 3-Low): ";
    cin >> urgencyLevel;

    // Add to Priority Queue
    Patient p = {patientID, name, bloodGroupNeeded, urgencyLevel, time(0)};
    patientQueue.push(p);

    cout << "Blood request added successfully!" << endl;
}

// Manage Expiry (FIFO) Blood Units
void manageBloodExpiry() {
    while (!bloodQueue.empty()) {
        BloodUnit frontUnit = bloodQueue.front();
        if (frontUnit.expiryDate < time(0)) {
            bloodQueue.pop(); // Remove expired blood
        } else {
            break;
        }
    }
}

// Show Menu
void showMenu() {
    cout << "Blood Bank Management System" << endl;
    cout << "1. Add Donor" << endl;
    cout << "2. Donate Blood" << endl;
    cout << "3. Request Blood" << endl;
    cout << "4. Manage Expiry" << endl;
    cout << "5. Exit" << endl;
}

int main() {
    // Connect to Database
    connection* C = connectDatabase();

    int choice;
    while (true) {
        showMenu();
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                addDonor(C);
                break;
            case 2:
                donateBlood(C);
                break;
            case 3:
                requestBlood(C);
                break;
            case 4:
                manageBloodExpiry();
                cout << "Expired blood units removed!" << endl;
                break;
            case 5:
                cout << "Exiting..." << endl;
                delete C;
                return 0;
            default:
                cout << "Invalid choice! Try again." << endl;
        }
    }

    return 0;
}
