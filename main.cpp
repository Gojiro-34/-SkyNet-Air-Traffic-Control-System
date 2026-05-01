
#include "ATCSystem.h"
#include <iostream>
#include <cstdlib>
using namespace std;


void clearScreen();
void pressEnterToContinue();
void displayMainMenu();
void airspaceManagementMenu(ATCSystem& atc);
void flightManagementMenu(ATCSystem& atc);
void monitoringMenu(ATCSystem& atc);
void systemMenu(ATCSystem& atc);

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pressEnterToContinue() {
    cout << "\n Press ENTER to continue...";
    cin.ignore();
    cin.get();
}

void displayMainMenu() {
    cout << "\n";
    cout << "============================================================\n";
    cout << "                                                            \n";
    cout << "          SKYNET AIR TRAFFIC CONTROL SYSTEM                \n";
    cout << "                                                            \n";
    cout << "============================================================\n";
    cout << "\n";
    cout << "  +----------------------------------------------------+\n";
    cout << "  |                   MAIN MENU                        |\n";
    cout << "  +----------------------------------------------------+\n";
    cout << "  |                                                    |\n";
    cout << "  |  1. Airspace Management                            |\n";
    cout << "  |  2. Flight Management                              |\n";
    cout << "  |  3. Monitoring & Visualization                     |\n";
    cout << "  |  4. System Operations                              |\n";
    cout << "  |  0. Exit System                                    |\n";
    cout << "  |                                                    |\n";
    cout << "  +----------------------------------------------------+\n";
    cout << "\n Enter your choice: ";
}

void airspaceManagementMenu(ATCSystem& atc) {
    while (true) {
        clearScreen();
        cout << "\n";
        cout << "============================================================\n";
        cout << "              AIRSPACE MANAGEMENT MENU                      \n";
        cout << "============================================================\n";
        cout << "\n";
        cout << "  1. Add Airport\n";
        cout << "  2. Add Waypoint\n";
        cout << "  3. Add Flight Corridor (Connect Nodes)\n";
        cout << "  4. Display Airspace Graph\n";
        cout << "  5. Remove Node\n";
        cout << "  0. Back to Main Menu\n";
        cout << "\n Enter your choice: ";

        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\n[ERROR] Invalid input!\n";
            pressEnterToContinue();
            continue;
        }

        clearScreen();

        switch (choice) {
        case 1: { 
            string name;
            int x, y;

            cout << "\n============================================\n";
            cout << "              ADD AIRPORT                   \n";
            cout << "============================================\n\n";

            cin.ignore();
            cout << "  Airport Code (e.g., JFK, LHR, DXB): ";
            getline(cin, name);

            cout << "  X coordinate (0-19): ";
            cin >> x;
            cout << "  Y coordinate (0-19): ";
            cin >> y;

            atc.addAirport(name, x, y);
            pressEnterToContinue();
            break;
        }

        case 2: { 
            string name;
            int x, y;

            cout << "\n============================================\n";
            cout << "             ADD WAYPOINT                   \n";
            cout << "============================================\n\n";

            cin.ignore();
            cout << "  Waypoint Name (e.g., WP1, ALPHA): ";
            getline(cin, name);

            cout << "  X coordinate (0-19): ";
            cin >> x;
            cout << "  Y coordinate (0-19): ";
            cin >> y;

            atc.addWaypoint(name, x, y);
            pressEnterToContinue();
            break;
        }

        case 3: { 
            string from, to;
            int distance;

            cout << "\n============================================\n";
            cout << "          ADD FLIGHT CORRIDOR               \n";
            cout << "============================================\n\n";

            cin.ignore();
            cout << "  From Node: ";
            getline(cin, from);

            cout << "  To Node: ";
            getline(cin, to);

            cout << "  Distance (km): ";
            cin >> distance;

            atc.addFlightCorridor(from, to, distance);
            pressEnterToContinue();
            break;
        }

        case 4: { 
            atc.displayAirspace();
            pressEnterToContinue();
            break;
        }

        case 5: { 
            string name;

            cout << "\n============================================\n";
            cout << "             REMOVE NODE                    \n";
            cout << "============================================\n\n";

            cin.ignore();
            cout << "  Node Name to Remove: ";
            getline(cin, name);

            atc.removeNode(name);
            pressEnterToContinue();
            break;
        }

        case 0:
            return; 

        default:
            cout << "\n[ERROR] Invalid choice! Please select 0-5.\n";
            pressEnterToContinue();
            break;
        }
    }
}

void flightManagementMenu(ATCSystem& atc) {
    while (true) {
        clearScreen();
        cout << "\n";
        cout << "============================================================\n";
        cout << "               FLIGHT MANAGEMENT MENU                       \n";
        cout << "============================================================\n";
        cout << "\n";
        cout << "  1. Add New Flight\n";
        cout << "  2. Search Flight Information\n";
        cout << "  3. Declare Emergency\n";
        cout << "  4. Process Landing (Next in Queue)\n";
        cout << "  5. Find Safe Route for Flight\n";
        cout << "  0. Back to Main Menu\n";
        cout << "\n Enter your choice: ";

        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\n[ERROR] Invalid input!\n";
            pressEnterToContinue();
            continue;
        }

        clearScreen();

        switch (choice) {
        case 1: { 
            string flightID, model, origin, dest;
            int fuel, priority, x, y;

            cout << "\n============================================\n";
            cout << "              ADD NEW FLIGHT                \n";
            cout << "============================================\n\n";

            cin.ignore();
            cout << "  Flight ID (e.g., PK-786): ";
            getline(cin, flightID);

            cout << "  Aircraft Model: ";
            getline(cin, model);

            cout << "  Fuel Level (0-100): ";
            cin >> fuel;

            cin.ignore();
            cout << "  Origin Airport: ";
            getline(cin, origin);

            cout << "  Destination Airport: ";
            getline(cin, dest);

            cout << "\n  Priority Level:\n";
            cout << "    1 = CRITICAL (Emergency/Hijack)\n";
            cout << "    2 = HIGH (Low Fuel)\n";
            cout << "    3 = MEDIUM (Commercial)\n";
            cout << "    4 = LOW (Cargo/Private)\n";
            cout << "  Enter Priority: ";
            cin >> priority;

            cout << "\n  Starting Position:\n";
            cout << "    X coordinate (0-19): ";
            cin >> x;
            cout << "    Y coordinate (0-19): ";
            cin >> y;

            atc.addFlight(flightID, model, fuel, origin, dest, priority, x, y);
            pressEnterToContinue();
            break;
        }

        case 2: { 
            string flightID;

            cout << "\n============================================\n";
            cout << "             SEARCH FLIGHT                  \n";
            cout << "============================================\n\n";

            cin.ignore();
            cout << "  Enter Flight ID: ";
            getline(cin, flightID);

            atc.searchFlight(flightID);
            pressEnterToContinue();
            break;
        }

        case 3: { 
            string flightID;

            cout << "\n============================================\n";
            cout << "           DECLARE EMERGENCY                \n";
            cout << "============================================\n\n";

            cin.ignore();
            cout << "  Enter Flight ID: ";
            getline(cin, flightID);

            atc.declareEmergency(flightID);
            pressEnterToContinue();
            break;
        }

        case 4: { 
            cout << "\n============================================\n";
            cout << "           PROCESS LANDING                  \n";
            cout << "============================================\n";

            atc.processLanding();
            pressEnterToContinue();
            break;
        }

        case 5: { 
            string flightID;

            cout << "\n============================================\n";
            cout << "          FIND SAFE ROUTE                   \n";
            cout << "============================================\n\n";

            cin.ignore();
            cout << "  Enter Flight ID: ";
            getline(cin, flightID);

            atc.findSafeRouteForFlight(flightID);
            pressEnterToContinue();
            break;
        }

        case 0:
            return; 

        default:
            cout << "\n[ERROR] Invalid choice! Please select 0-5.\n";
            pressEnterToContinue();
            break;
        }
    }
}

void monitoringMenu(ATCSystem& atc) {
    while (true) {
        clearScreen();
        cout << "\n";
        cout << "============================================================\n";
        cout << "           MONITORING & VISUALIZATION MENU                  \n";
        cout << "============================================================\n";
        cout << "\n";
        cout << "  1. Display Radar (Real-Time Visualization)\n";
        cout << "  2. Print Flight Log (Historical Data)\n";
        cout << "  3. Display Airspace Network\n";
        cout << "  0. Back to Main Menu\n";
        cout << "\n Enter your choice: ";

        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\n[ERROR] Invalid input!\n";
            pressEnterToContinue();
            continue;
        }

        clearScreen();

        switch (choice) {
        case 1: { 
            atc.displayRadar();
            pressEnterToContinue();
            break;
        }

        case 2: { 
            atc.printFlightLog();
            pressEnterToContinue();
            break;
        }

        case 3: { 
            atc.displayAirspace();
            pressEnterToContinue();
            break;
        }

        case 0:
            return; 

        default:
            cout << "\n[ERROR] Invalid choice! Please select 0-3.\n";
            pressEnterToContinue();
            break;
        }
    }
}

void systemMenu(ATCSystem& atc) {
    while (true) {
        clearScreen();
        cout << "\n";
        cout << "============================================================\n";
        cout << "                 SYSTEM OPERATIONS MENU                     \n";
        cout << "============================================================\n";
        cout << "\n";
        cout << "  1. Save System State\n";
        cout << "  2. Load System State\n";
        cout << "  0. Back to Main Menu\n";
        cout << "\n Enter your choice: ";

        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\n[ERROR] Invalid input!\n";
            pressEnterToContinue();
            continue;
        }

        clearScreen();

        switch (choice) {
        case 1: { 
            string filename;

            cout << "\n============================================\n";
            cout << "           SAVE SYSTEM STATE                \n";
            cout << "============================================\n\n";

            cin.ignore();
            cout << "  Enter filename (e.g., atc_state.txt): ";
            getline(cin, filename);

            atc.saveState(filename);
            pressEnterToContinue();
            break;
        }

        case 2: { 
            string filename;

            cout << "\n============================================\n";
            cout << "           LOAD SYSTEM STATE                \n";
            cout << "============================================\n\n";

            cin.ignore();
            cout << "  Enter filename: ";
            getline(cin, filename);

            atc.loadState(filename);
            pressEnterToContinue();
            break;
        }

        case 0:
            return; 

        default:
            cout << "\n[ERROR] Invalid choice! Please select 0-2.\n";
            pressEnterToContinue();
            break;
        }
    }
}

int main() {
    ATCSystem atc;

    cout << "\n============================================================\n";
    cout << "    SKYNET ATC SYSTEM INITIALIZED                           \n";
    cout << "============================================================\n";
    cout << "\n[SUCCESS] System initialized with default airspace:\n";
    cout << "  - 4 Airports: JFK, LHR, DXB, HND\n";
    cout << "  - 4 Waypoints: WP1, WP2, WP3, WP4\n";
    cout << "  - Pre-configured flight corridors\n";
    cout << "\n[INFO] You can add more airports/waypoints or start adding flights.\n";
    pressEnterToContinue();

    while (true) {
        clearScreen();
        displayMainMenu();

        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\n[ERROR] Invalid input! Please enter a number.\n";
            pressEnterToContinue();
            continue;
        }

        switch (choice) {
        case 1:
            airspaceManagementMenu(atc);
            break;

        case 2:
            flightManagementMenu(atc);
            break;

        case 3:
            monitoringMenu(atc);
            break;

        case 4:
            systemMenu(atc);
            break;

        case 0: {
            clearScreen();
            cout << "\n============================================\n";
            cout << "    Thank you for using SkyNet ATC!        \n";
            cout << "    System shutting down...                \n";
            cout << "============================================\n\n";
            return 0;
        }

        default: {
            cout << "\n[ERROR] Invalid choice! Please select 0-4.\n";
            pressEnterToContinue();
            break;
        }
        }
    }

    return 0;
}