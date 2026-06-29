#include <bits/stdc++.h>
using namespace std;

struct Passenger {
    string name;
    char gender; // 'M' or 'F'
};

class Bus {
    string busNumber;
    string driver;
    string arrival;
    string departure;
    string from;
    string to;
    Passenger* seats[8][4];

public:
    Bus() {
        for (int i = 0; i < 8; i++)
            for (int j = 0; j < 4; j++)
                seats[i][j] = nullptr;
    }

    void install();
    void manualInstall(string bn, string drv, string arr, string dep, string src, string dst);
    void allotSeat();
    void show();
    void available();
    string getBusNumber() { return busNumber; }
    string getFrom() { return from; }
    string getTo() { return to; }
    string getArrival() { return arrival; }
    string getDeparture() { return departure; }
    string getDriver() { return driver; }
};

Bus buses[10];
int busCount = 0;

// Validate 24-hour format time string "HH:MM"
bool isValidTimeFormat(const string& time) {
    if (time.size() != 5 || time[2] != ':') return false;
    if (!isdigit(time[0]) || !isdigit(time[1]) || !isdigit(time[3]) || !isdigit(time[4]))
        return false;

    int hour = stoi(time.substr(0, 2));
    int minute = stoi(time.substr(3, 2));
    return (hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59);
}

// Check if any adjacent seat is occupied by female
bool isAdjacentFemale(int row, int col, Passenger* layout[8][4]) {
    //left pair: 0-1
    if (col == 0 && layout[row][1] != nullptr && layout[row][1]->gender == 'F') return true;
    if (col == 1 && layout[row][0] != nullptr && layout[row][0]->gender == 'F') return true;

    // Right pair: 2-3
    if (col == 2 && layout[row][3] != nullptr && layout[row][3]->gender == 'F') return true;
    if (col == 3 && layout[row][2] != nullptr && layout[row][2]->gender == 'F') return true;
    return false;
}

// Manual install for preloading buses
void Bus::manualInstall(string bn, string drv, string arr, string dep, string src, string dst) {
    busNumber = bn;
    driver = drv;
    arrival = arr;
    departure = dep;
    from = src;
    to = dst;
}

void Bus::install() {
    cout << "Enter bus number: ";
    cin >> busNumber;
    cout << "Enter driver's name: ";
    cin >> driver;

    do {
        cout << "Enter arrival time (HH:MM, 24-hour format): ";
        cin >> arrival;
        if (!isValidTimeFormat(arrival))
            cout << "Invalid! Example: 06:30, 14:45, 23:59\n";
    } while (!isValidTimeFormat(arrival));

    do {
        cout << "Enter departure time (HH:MM, 24-hour format): ";
        cin >> departure;
        if (!isValidTimeFormat(departure))
            cout << "Invalid! Example: 07:00, 18:30, 22:15\n";
    } while (!isValidTimeFormat(departure));

    cout << "From: ";
    cin >> from;
    cout << "To: ";
    cin >> to;
    cout << "Bus Installed Successfully.\n";
}

void Bus::allotSeat() {
    string bno;
    cout << "Enter bus number: ";
    cin >> bno;

    for (int i = 0; i < busCount; i++) {
        if (buses[i].busNumber == bno) {
            int seat;
            cout << "Enter seat number (1-32): ";
            cin >> seat;

            if (seat < 1 || seat > 32) {
                cout << "Invalid seat number.\n";
                return;
            }

            int row = (seat - 1) / 4;
            int col = (seat - 1) % 4;

            if (buses[i].seats[row][col] != nullptr) {
                cout << "Seat already reserved.\n";
                return;
            }

            Passenger* p = new Passenger();
            cout << "Enter passenger name: ";
            cin >> p->name;
            cout << "Enter gender (M/F): ";
            cin >> p->gender;

            if (p->gender == 'M') {
                if (isAdjacentFemale(row, col, buses[i].seats)) {
                    cout << "Cannot place male next to a woman.\n";
                    delete p;
                    return;
                }
            }

            buses[i].seats[row][col] = p;

            // Confirmation Ticket
            cout << "\n====== TICKET CONFIRMATION ======\n";
            cout << "Passenger Name : " << p->name << "\n";
            cout << "Gender         : " << (p->gender == 'M' ? "Male" : "Female") << "\n";
            cout << "Seat Number    : " << seat << "\n";
            cout << "Bus Number     : " << buses[i].getBusNumber() << "\n";
            cout << "Driver         : " << buses[i].getDriver() << "\n";
            cout << "Route          : " << buses[i].getFrom() << " -> " << buses[i].getTo() << "\n";
            cout << "Arrival Time   : " << buses[i].getArrival() << "\n";
            cout << "Departure Time : " << buses[i].getDeparture() << "\n";
            cout << "=================================\n";
            return;
        }
    }

    cout << "Bus not found.\n";
}

void Bus::show() {
    cout << "\n-------------------------------------\n";
    cout << "| Driver [D]                        |\n";
    cout << "|                                   |\n";

    int seatNum = 1;
    for (int i = 0; i < 8; i++) {
        string line = "|";
        for (int j = 0; j < 2; j++) {
            Passenger* p = seats[i][j];
            string label = p == nullptr ? "    " : (p->gender == 'F' ? " F " : " M ");
            string a = "";
            if (seatNum < 10) a = "0";
            else a = "";
            line += " [" + a + to_string(seatNum) + "]" + label;
            seatNum++;
        }
        line += "   ";
        for (int j = 2; j < 4; j++) {
            Passenger* p = seats[i][j];
            string label = p == nullptr ? "    " : (p->gender == 'F' ? " F " : " M ");
            string a = "";
            if (seatNum < 10) a = "0";
            else a = "";
            line += "[" + a + to_string(seatNum) + "]" + label + " ";
            seatNum++;
        }
        line += "|\n";
        cout << line;
    }

    cout << "-------------------------------------\n";
    cout << "F = Female, M = Male, Empty = Available\n";
}

void Bus::available() {
    cout << "\nAvailable Buses:\n";
    for (int i = 0; i < busCount; i++) {
        cout << i + 1 << ". Bus No: " << buses[i].getBusNumber()
             << " | From: " << buses[i].getFrom()
             << " | To: " << buses[i].getTo()
             << " | Driver: " << buses[i].getDriver()
             << " | Arr: " << buses[i].getArrival()
             << " | Dep: " << buses[i].getDeparture() << "\n";
    }
}

// Load initial South Indian buses with realistic times
void preloadBuses() {
    buses[busCount++].manualInstall("1023", "Ravi",    "06:30", "14:15", "Hyderabad",   "Bangalore");
    buses[busCount++].manualInstall("2045", "Kiran",   "07:00", "12:45", "Chennai",     "Coimbatore");
    buses[busCount++].manualInstall("3087", "Manoj",   "09:00", "13:30", "Kochi",       "Trivandrum");
    buses[busCount++].manualInstall("4109", "Suresh",  "05:45", "08:30", "Bangalore",   "Mysore");
    buses[busCount++].manualInstall("5196", "Arun",    "10:00", "16:30", "Vijayawada",  "Tirupati");
}

int main() {
    preloadBuses();

    int choice;
    while (true) {
        cout << "\n=== Bus Reservation System ===\n";
        cout << "1. Install New Bus\n";
        cout << "2. Reserve Seat\n";
        cout << "3. Show Bus Details\n";
        cout << "4. Show Available Buses\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                if (busCount < 10) {
                    buses[busCount].install();
                    busCount++;
                } else {
                    cout << "Max bus limit reached.\n";
                }
                break;
            case 2:
                if (busCount == 0) {
                    cout << "No buses available.\n";
                } else {
                    buses[0].allotSeat();
                }
                break;
            case 3: {
                string bno;
                cout << "Enter bus number: ";
                cin >> bno;
                bool found = false;
                for (int i = 0; i < busCount; i++) {
                    if (buses[i].getBusNumber() == bno) {
                        buses[i].show();
                        found = true;
                        break;
                    }
                }
                if (!found)
                    cout << "Bus not found.\n";
                break;
            }
            case 4:
                buses[0].available();
                break;
            case 5:
                cout << "Exiting program.\n";
                return 0;
            default:
                cout << "Invalid choice.\n";
        }
    }
}
