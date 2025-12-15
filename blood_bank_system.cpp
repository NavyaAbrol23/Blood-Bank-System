// Blood Bank Management System 

#include <iostream>
#include <string>
#include <unordered_map>
#include <queue>
#include <list>
#include <map>
#include <vector>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <limits>

using namespace std;

// Data Structures
unordered_map<string, string> donorRecords; // Donor ID -> Blood Group
unordered_map<string, int> bloodStock;      // Blood Group -> Quantity in ml
queue<pair<string, time_t>> bloodQueue;      // Blood Group, Donation Timestamp
priority_queue<pair<int, string>> patientQueue; // Urgency, Blood Group
list<pair<string, time_t>> donationHistory; // Donor ID, Timestamp

string currentHospital = "Central Hospital";
const int BLOOD_EXPIRY_DAYS = 42;
const int DONATION_INTERVAL_DAYS = 90;
const int BLOOD_UNIT_SIZE = 250; // Each donation unit = 250 ml

unordered_map<string, time_t> lastDonation;

map<string, vector<string>> compatibleGroups = {
    {"O-", {"O-", "O+", "A-", "A+", "B-", "B+", "AB-", "AB+"}},
    {"O+", {"O+", "A+", "B+", "AB+"}},
    {"A-", {"A-", "A+", "AB-", "AB+"}},
    {"A+", {"A+", "AB+"}},
    {"B-", {"B-", "B+", "AB-", "AB+"}},
    {"B+", {"B+", "AB+"}},
    {"AB-", {"AB-", "AB+"}},
    {"AB+", {"AB+"}}
};

void saveData();
void loadData();

// Helper Functions
time_t getCurrentTime() {
    return time(0);
}

double daysBetween(time_t t1, time_t t2) {
    return difftime(t2, t1) / (60 * 60 * 24);
}

void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// Main Operations
bool adminLogin() {
    string username, password;
    cout << "\n============== Admin Login ==============\n";
    cout << "Username: "; cin >> username;
    cout << "Password: "; cin >> password;
    return (username == "admin" && password == "password");
}

void addDonor() {
    string id, bg;
    cout << "\n============== Add Donor ==============\n";
    cout << "Enter Donor ID: "; cin >> id;
    cout << "Enter Blood Group (O+/A-/etc.): "; cin >> bg;
    donorRecords[id] = bg;
    cout << "Donor added successfully!\n";
}

void donateBlood() {
    string id;
    cout << "\n============== Donate Blood ==============\n";
    cout << "Enter Donor ID: "; cin >> id;
    if (donorRecords.find(id) == donorRecords.end()) {
        cout << "Donor not found.\n";
        return;
    }

    time_t now = getCurrentTime();
    if (lastDonation.find(id) != lastDonation.end() && daysBetween(lastDonation[id], now) < DONATION_INTERVAL_DAYS) {
        cout << "Donor not eligible yet for next donation.\n";
        return;
    }

    string bg = donorRecords[id];
    bloodStock[bg] += BLOOD_UNIT_SIZE;
    bloodQueue.push({bg, now});
    donationHistory.push_back({id, now});
    lastDonation[id] = now;

    cout << "Donation successful! Blood stock updated.\n";
    cout << "\nCertificate: Thank you " << id << " for donating at " << currentHospital << "!\n";
}

void checkBloodExpiry() {
    time_t now = getCurrentTime();
    while (!bloodQueue.empty()) {
        auto front = bloodQueue.front();
        if (daysBetween(front.second, now) > BLOOD_EXPIRY_DAYS) {
            bloodStock[front.first] -= BLOOD_UNIT_SIZE;
            bloodQueue.pop();
            cout << "Removed expired blood unit.\n";
        } else break;
    }
}

void requestBlood() {
    string bg;
    int urgency;
    cout << "\n============== Request Blood ==============\n";
    cout << "Enter required Blood Group: "; cin >> bg;
    cout << "Enter Urgency (1-10, 10 = most urgent): ";
    while (!(cin >> urgency) || urgency < 1 || urgency > 10) {
        cout << "Invalid input. Enter urgency between 1-10: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    patientQueue.push({urgency, bg});
    cout << "Request added to priority queue.\n";
}

void processRequests() {
    cout << "\n============== Process Requests ==============\n";
    if (patientQueue.empty()) {
        cout << "No patient requests.\n";
        return;
    }
    auto patient = patientQueue.top();
    patientQueue.pop();

    string needed = patient.second;
    bool fulfilled = false;

    for (string donorBG : compatibleGroups[needed]) {
        if (bloodStock[donorBG] >= BLOOD_UNIT_SIZE) {
            bloodStock[donorBG] -= BLOOD_UNIT_SIZE;
            cout << "Blood Request Fulfilled for " << needed << ".\n";
            fulfilled = true;
            break;
        }
    }
    if (!fulfilled) {
        cout << "Cannot fulfill request currently.\n";
    }
}

void viewStock() {
    cout << "\n============== Blood Stock ==============\n";
    for (auto& bg : bloodStock) {
        cout << bg.first << " : " << bg.second << " ml\n";
    }
}

void viewDonors() {
    cout << "\n============== Registered Donors ==============\n";
    for (auto& d : donorRecords) {
        cout << "ID: " << d.first << " | Blood Group: " << d.second << endl;
    }
}

void viewDonationHistory() {
    cout << "\n============== Donation History ==============\n";
    for (auto& dh : donationHistory) {
        cout << "Donor ID: " << dh.first << " | Date: " << ctime(&dh.second);
    }
}

void changeHospital() {
    cout << "\n============== Change Hospital ==============\n";
    cout << "Enter New Hospital Name: ";
    cin.ignore();
    getline(cin, currentHospital);
    cout << "Hospital Changed Successfully.\n";
}

void saveData() {
    ofstream file("bloodbank_data.txt");
    for (auto& d : donorRecords) file << d.first << " " << d.second << "\n";
    file.close();
}

void loadData() {
    ifstream file("bloodbank_data.txt");
    string id, bg;
    while (file >> id >> bg) donorRecords[id] = bg;
    file.close();
}

int main() {
    loadData();

    if (!adminLogin()) {
        cout << "Unauthorized Access. Exiting...\n";
        return 0;
    }

    int choice;
    do {
        checkBloodExpiry();
        cout << "\n============== Blood Bank Main Menu ==============\n";
        cout << "1. Add Donor\n2. Donate Blood\n3. Request Blood\n4. Process Requests\n5. View Blood Stock\n6. View Donors\n7. View Donation History\n8. Change Hospital\n9. Save and Exit\n";
        cout << "Enter choice: ";
        while (!(cin >> choice) || choice < 1 || choice > 9) {
            cout << "Invalid choice. Enter 1-9: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
            case 1: addDonor(); break;
            case 2: donateBlood(); break;
            case 3: requestBlood(); break;
            case 4: processRequests(); break;
            case 5: viewStock(); break;
            case 6: viewDonors(); break;
            case 7: viewDonationHistory(); break;
            case 8: changeHospital(); break;
            case 9: saveData(); cout << "Data Saved. Exiting...\n"; break;
        }

        if (choice != 9) pause();

    } while (choice != 9);

    return 0;
}
