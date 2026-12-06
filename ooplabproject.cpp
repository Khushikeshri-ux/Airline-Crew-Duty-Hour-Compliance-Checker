
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

// Flight Structure
struct Flight {
    string flightName;
    int dutyHours;
    int restHours;
};

// Custom Exception
class DutyException : public exception {
public:
    const char* what() const throw() {
        return "Duty hour or rest hour limit violated!";
    }
};

// Crew Class
class Crew {
private:
    int crewID;
    string name;
    const int maxDutyHours;
    const int minRestHours;

    Flight flights[7];
    int count;
    int totalDuty;
    int totalRest;

public:
    static int violations;

    // Constructor
    Crew(int id, string n, int maxDuty = 60, int minRest = 10)
        : crewID(id), name(n),
          maxDutyHours(maxDuty), minRestHours(minRest) {
        count = 0;
        totalDuty = 0;
        totalRest = 0;
    }

    // Log Flight
    void addFlight(string f, int duty, int rest) {
        if (count >= 7) {
            cout << "Weekly flight limit reached!\n";
            return;
        }

        flights[count].flightName = f;
        flights[count].dutyHours = duty;
        flights[count].restHours = rest;
        count++;
        totalDuty += duty;
        totalRest += rest;
    }

    // Check Compliance
    void checkCompliance() const {
        try {
            if (totalDuty > maxDutyHours ||
                totalRest < minRestHours) {
                throw DutyException();
            }

            cout << "Status: COMPLIANT\n";
        }
        catch (const DutyException& e) {
            violations++;
            cout << "Status: VIOLATION\n";
            cout << e.what() << endl;
        }
    }

    // Display Report
    void report() const {
        cout << "\n--------------------------\n";
        cout << "Crew ID: " << crewID << endl;
        cout << "Crew Name: " << name << endl;
        cout << "Total Duty Hours: " << totalDuty << endl;
        cout << "Total Rest Hours: " << totalRest << endl;

        checkCompliance();

        cout << "Flights Logged: " << count << endl;
        cout << "--------------------------\n";
    }
};

// Static Member Initialization
int Crew::violations = 0;

// Main Function
int main() {
    Crew crew[4] = {
        Crew(101, "Rahul"),
        Crew(102, "Priya"),
        Crew(103, "Aman"),
        Crew(104, "Sneha")
    };

    // Crew 1
    crew[0].addFlight("AI101", 8, 12);
    crew[0].addFlight("AI102", 9, 11);
    crew[0].addFlight("AI103", 7, 13);

    // Crew 2
    crew[1].addFlight("AI201", 20, 8);
    crew[1].addFlight("AI202", 18, 9);

    // Crew 3
    crew[2].addFlight("AI301", 10, 12);
    crew[2].addFlight("AI302", 12, 11);

    // Crew 4
    crew[3].addFlight("AI401", 15, 12);
    crew[3].addFlight("AI402", 14, 13);

    // Generate Reports
    cout << "\nAIRLINE CREW COMPLIANCE REPORT\n";

    for (int i = 0; i < 4; i++) {
        crew[i].report();
    }

    cout << "\nTotal Violations: "
         << Crew::violations << endl;

    return 0;
}

