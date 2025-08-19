#include <iostream>
#include "ParkingLot.hpp"

using namespace std;

int main() {
    ParkingLot pl(10);  // 10 total slots (including VIP slots)
    int choice;

    while (true) {
        cout << "\n======= Parking Lot Management System =======\n";
        cout << "1. Allocate Slot\n";
        cout << "2. Release Slot\n";
        cout << "3. Search Vehicle\n";
        cout << "4. View Parking Status\n";
        cout << "5. Show Total Earnings (Admin)\n";
        cout << "6. Change Rates (Admin)\n";
        cout << "7. Set Admin Password\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        /**
         * @docxize
         * - Function: main
         * - Brief: Entry point for the Parking Lot Management System application.
         * - Details:
         *   - Presents a menu-driven interface for users to allocate and release parking slots, search vehicles, view status, manage rates, and perform admin operations.
         *   - Uses a ParkingLot object to manage all parking lot functionalities.
         * - Menu Options:
         *   1. Allocate Slot
         *   2. Release Slot
         *   3. Search Vehicle
         *   4. View Parking Status
         *   5. Show Total Earnings (Admin)
         *   6. Change Rates (Admin)
         *   7. Set Admin Password
         *   8. Exit
         */

        switch (choice) {
            case 1: pl.allocateSlot(); break;
            case 2: pl.releaseSlot(); break;
            case 3: pl.searchVehicle(); break;
            case 4: pl.displayParkingStatus(); break;
            case 5: pl.showEarnings(); break;
            case 6: pl.changeRates(); break;
            case 7: pl.setAdminPassword(); break;
            case 8: cout << "Goodbye!\n"; return 0;
            default: cout << "Invalid choice. Please try again.";
        }
    }
}

