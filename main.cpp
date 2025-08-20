#include <bits/stdc++.h>
using namespace std;

class Flight {
public:
    int flightNo;
    string origin, destination;
    int ecoSeats, busSeats;
    double ecoPrice, busPrice;

    Flight(int no, string o, string d, int e, int b, double ep, double bp) {
        flightNo = no;
        origin = o;
        destination = d;
        ecoSeats = e;
        busSeats = b;
        ecoPrice = ep;
        busPrice = bp;
    }
};

class Passenger {
public:
    string name;
    int age;
    string gender;
    string contact;
    int flightNo;
    string seatClass;
    string paymentMethod;
    double amountPaid;

    Passenger(string n, int a, string g, string c, int f, string sc, string pay, double amt) {
        name = n;
        age = a;
        gender = g;
        contact = c;
        flightNo = f;
        seatClass = sc;
        paymentMethod = pay;
        amountPaid = amt;
    }
};

class AirlineSystem {
    vector<Flight> flights;
    vector<Passenger> passengers;

public:
    AirlineSystem() {
        // Preloaded flights
        flights.push_back(Flight(101, "Delhi", "Mumbai", 15, 5, 3800, 5300));
        flights.push_back(Flight(202, "Amritsar", "Bangalore", 10, 8, 5500, 8250));
        flights.push_back(Flight(303, "Chennai", "Kolkata", 8, 3, 4200, 6300));
    }

    void showFlights() {
        cout << "\nAvailable Flights:\n";
        for (auto &f : flights) {
            cout << "Flight " << f.flightNo << " | " << f.origin << " -> " << f.destination
                 << " | Economy: " << f.ecoSeats << " seats @ Rs." << f.ecoPrice
                 << " | Business: " << f.busSeats << " seats @ Rs." << f.busPrice << endl;
        }
    }

    void bookTicket() {
        int fno;
        cout << "Enter Flight Number to Book: ";
        cin >> fno;

        for (auto &f : flights) {
            if (f.flightNo == fno) {
                string seatClass;
                cout << "Choose Seat Class (Economy(E)/Business(B)): ";
                cin >> seatClass;

                double price = 0;
                if (seatClass == "Economy" || seatClass == "economy" || seatClass == "E") {
                    if (f.ecoSeats <= 0) {
                        cout << "No Economy seats available!\n";
                        return;
                    }
                    price = f.ecoPrice;
                    f.ecoSeats--;
                    seatClass = "Economy";
                } else if (seatClass == "Business" || seatClass == "business" || seatClass == "B") {
                    if (f.busSeats <= 0) {
                        cout << "No Business seats available!\n";
                        return;
                    }
                    price = f.busPrice;
                    f.busSeats--;
                    seatClass = "Business";
                } else {
                    cout << "Invalid Seat Class!\n";
                    return;
                }

                // Passenger details
                string name, gender, contact, payMethod;
                int age;
                cout << "Enter Passenger Name: ";
                cin >> name;
                cout << "Enter Age: ";
                cin >> age;
                cout << "Enter Gender (M/F/O): ";
                cin >> gender;
                cout << "Enter Contact Number: ";
                cin >> contact;

                cout << "Select Payment Method (Cash/UPI): ";
                cin >> payMethod;
                if (!(payMethod == "Cash" || payMethod == "UPI" || payMethod == "cash" || payMethod == "upi")) {
                    cout << "Invalid Payment Method! Booking Failed.\n";
                    return;
                }

                passengers.push_back(Passenger(name, age, gender, contact, f.flightNo, seatClass, payMethod, price));

                cout << "Ticket booked for " << name << " on Flight " << f.flightNo << endl;
                cout << "Class: " << seatClass << " | Amount Paid: Rs." << price;
                if (payMethod == "Cash" || payMethod == "cash") {
                    cout << " | Payment: Via Cash" << endl;
                } else {
                    cout << " | Payment: Via UPI" << endl;
                }
                return;
            }
        }
        cout << "Invalid Flight Number!\n";
    }

    void cancelTicket() {
        string name;
        cout << "Enter Passenger Name to Cancel Ticket: ";
        cin >> name;

        for (int i = 0; i < passengers.size(); i++) {
            if (passengers[i].name == name) {
                int fno = passengers[i].flightNo;
                string seatClass = passengers[i].seatClass;

                // Restore seat
                for (auto &f : flights) {
                    if (f.flightNo == fno) {
                        if (seatClass == "Economy")
                            f.ecoSeats++;
                        else
                            f.busSeats++;
                        break;
                    }
                }

                passengers.erase(passengers.begin() + i);
                cout << "Ticket for " << name << " cancelled. Seat restored.\n";
                return;
            }
        }
        cout << "Passenger not found!\n";
    }

    void passengerList() {
        cout << "\nPassenger List:\n";
        if (passengers.empty()) {
            cout << "No bookings yet.\n";
            return;
        }
        for (auto &p : passengers) {
            cout << "Name: " << p.name << " | Age: " << p.age
                 << " | Gender: " << p.gender << " | Contact: " << p.contact
                 << " | Flight: " << p.flightNo << " | Class: " << p.seatClass
                 << " | Payment: " << p.paymentMethod
                 << " | Amount: Rs." << p.amountPaid << endl;
        }
    }
};

int main() {
    AirlineSystem system;
    int choice;

    do {
        cout << "\n===== AIRLINE BOOKING SYSTEM =====\n";
        cout << "1. View Flights\n2. Book Ticket\n3. Cancel Ticket\n4. Passenger List\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: system.showFlights(); break;
        case 2: system.bookTicket(); break;
        case 3: system.cancelTicket(); break;
        case 4: system.passengerList(); break;
        case 5: cout << "Exiting system... Goodbye!\n"; break;
        default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 5);

    return 0;
}
