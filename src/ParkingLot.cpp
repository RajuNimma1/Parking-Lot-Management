#include "ParkingLot.hpp"
#include "Utils.hpp"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <cctype>

using std::cin;
using std::cout;
using std::fixed;
using std::ifstream;
using std::invalid_argument;
using std::ofstream;
using std::setfill;
using std::setprecision;
using std::setw;
using std::string;

/**
 * @brief Construct a new ParkingLot instance with a maximum capacity.
 *
 * @param cap Maximum number of vehicles that can be parked at once.
 *
 * @details Initializes internal state and attempts to load a previously saved
 * admin password from persistent storage via loadAdminPassword().
 */
ParkingLot::ParkingLot(int cap) : capacity(cap) {
	loadAdminPassword();
}

/**
 * @brief Load the admin password from the file system.
 *
 * @details Reads the password from "admin_pass.txt" if it exists and stores it
 * in memory. If the file is missing or cannot be opened, clears the in-memory
 * password so that an admin must set it interactively.
 */
void ParkingLot::loadAdminPassword() {
	ifstream file("admin_pass.txt");
	if (file.is_open()) {
		std::getline(file, adminPassword);
		file.close();
	} else {
		adminPassword.clear();
	}
}

/**
 * @brief Persist the current admin password to the file system.
 *
 * @details Writes the password to "admin_pass.txt". If the file cannot be
 * opened, prints an error to stdout and returns without modifying the file
 * system.
 */
void ParkingLot::saveAdminPassword() {
	ofstream file("admin_pass.txt");
	if (!file.is_open()) {
		cout << "Error: Unable to save admin password.";
		return;
	}
	file << adminPassword;
	file.close();
}

/**
 * @brief Prompt for and verify the admin password.
 *
 * @return true If the entered password matches the stored password.
 * @return false If the password is not set or the entered password does not match.
 *
 * @details When no password has been set yet, informs the user and denies access.
 */
bool ParkingLot::isAdmin() {
	if (adminPassword.empty()) {
		cout << "Admin password not set yet. Please set it first.";
		return false;
	}
	string pass;
	cout << "Enter Admin Password: ";
	cin >> pass;
	return pass == adminPassword;
}

/**
 * @brief Validate password strength against policy.
 *
 * @param password Candidate password to check.
 * @return true If length >= 8 and contains at least one uppercase, one lowercase,
 * one digit, and one special (non-alphanumeric) character.
 * @return false Otherwise.
 */
bool ParkingLot::isValidPassword(const string& password) {
	if (password.length() < 8) return false;

	bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;

	for (char c : password) {
		if (isupper(static_cast<unsigned char>(c))) hasUpper = true;
		else if (islower(static_cast<unsigned char>(c))) hasLower = true;
		else if (isdigit(static_cast<unsigned char>(c))) hasDigit = true;
		else hasSpecial = true;  // any non-alphanumeric char counts as special
	}

	return hasUpper && hasLower && hasDigit && hasSpecial;
}

/**
 * @brief Check if a specific slot is free.
 *
 * @param slotNumber 1-based slot index to verify.
 * @return true If there is no vehicle currently assigned to the slot.
 * @return false If the slot is occupied.
 */
bool ParkingLot::isSlotFree(int slotNumber) const {
	return slots.find(slotNumber) == slots.end();
}

/**
 * @brief Find the next available slot, optionally prioritizing VIP slots.
 *
 * @param isVIP When true, search the VIP range [vipSlotsStart, vipSlotsEnd] first.
 * @return int Slot number if available; -1 if the lot is full or no suitable slot exists.
 */
int ParkingLot::findAvailableSlot(bool isVIP) const {
	if (isVIP) {
		for (int i = vipSlotsStart; i <= vipSlotsEnd; i++) {
			if (isSlotFree(i)) return i;
		}
	}
	if (static_cast<int>(slots.size()) >= capacity) return -1;
	for (int i = vipSlotsEnd + 1; i <= capacity; i++) {
		if (isSlotFree(i)) return i;
	}
	return -1;
}

/**
 * @brief Write a receipt to disk for a released parking slot.
 *
 * @param slotNumber Slot that has been released.
 * @param vehicle Vehicle information captured at entry.
 * @param exitTime Exit time.
 * @param durationMinutes Total parking duration in minutes (handles wrap across midnight externally).
 * @param charges Computed charge in rupees.
 * @return std::string Path to the receipt file (relative or under receiptDirectory if configured).
 *
 * @details Creates a text file named "receipt_<vehicleNumber>.txt" either in the
 * working directory or under receiptDirectory when set. If the file cannot be
 * opened, returns the intended path without writing contents.
 */
std::string ParkingLot::writeReceipt(int slotNumber,
									  const VehicleInfo& vehicle,
									  const Time& exitTime,
									  int durationMinutes,
									  double charges) const {
	time_t now = time(nullptr);
	tm* ltm = localtime(&now);
	char dateStr[20];
	strftime(dateStr, sizeof(dateStr), "%Y-%m-%d", ltm);

	string receiptPath = receiptDirectory.empty()
						 ? ("receipt_" + vehicle.vehicleNumber + ".txt")
						 : (receiptDirectory + "/receipt_" + vehicle.vehicleNumber + ".txt");
	ofstream receipt(receiptPath);
	if (!receipt.is_open()) return receiptPath;

	const double hours = durationMinutes / 60.0;

	receipt << "----- Parking Receipt -----\n";
	receipt << "Date          : " << dateStr << "\n";
	receipt << "Vehicle Number: " << vehicle.vehicleNumber << "\n";
	receipt << "Vehicle Type  : " << vehicle.vehicleType << "\n";
	receipt << "VIP Member    : " << (vehicle.isVIP ? "Yes" : "No") << "\n";
	receipt << "Slot Number   : " << slotNumber << "\n";
	receipt << "Entry Time    : " << setw(2) << setfill('0') << vehicle.entryTime.hour
			<< ":" << setw(2) << vehicle.entryTime.minute << "\n";
	receipt << "Exit Time     : " << setw(2) << setfill('0') << exitTime.hour
			<< ":" << setw(2) << exitTime.minute << "\n";
	receipt << "Duration (hrs): " << fixed << setprecision(2) << hours << "\n";
	receipt << "Charges       : Rs. " << fixed << setprecision(2) << charges << "\n";
	return receiptPath;
}

/**
 * @brief Interactively set the admin password once.
 *
 * @details Enforces the strength policy via isValidPassword(), asks for
 * confirmation, saves it with saveAdminPassword(), and prevents resetting if a
 * password is already present.
 */
void ParkingLot::setAdminPassword() {
	if (!adminPassword.empty()) {
		cout << "Password already set. Cannot reset.";
		return;
	}

	string pass1, pass2;
	while (true) {
		cout << "Set new admin password: ";
		cin >> pass1;

		if (!isValidPassword(pass1)) {
			cout << "Password must be at least 8 characters and include uppercase, lowercase, digit, and special character.";
			continue;
		}

		cout << "Confirm password: ";
		cin >> pass2;

		if (pass1 == pass2) {
			adminPassword = pass1;
			saveAdminPassword();
			cout << "Admin password set successfully.";
			break;
		} else {
			cout << "Passwords do not match. Try again.";
		}
	}
}

/**
 * @brief Interactively allocate a parking slot to a vehicle.
 *
 * @details Prompts for vehicle number, type, VIP status, and entry time. Validates
 * inputs, finds an available slot (preferring VIP range when applicable), and on
 * success stores the vehicle info in memory and prints the allocation summary.
 * Handles malformed time input and unsupported vehicle types.
 */
void ParkingLot::allocateSlot() {
	string vNumber, vType;
	char vipChoice;
	bool isVIP = false;

	cout << "Enter Vehicle Number (max 10 chars): ";
	cin >> vNumber;
	if (vNumber.length() > 10) {
		cout << "Error: Vehicle number must be 10 characters or less.\n";
		return;
	}
	// Check for duplicate vehicle number
	for (const auto& pair : slots) {
		if (pair.second.vehicleNumber == vNumber) {
			cout << "Error: This vehicle number is already parked. No slot will be allocated.\n";
			return;
		}
	}
	cout << "Enter Vehicle Type (Car/Bike): ";
	cin >> vType;
	vType = toLower(vType);
	if (vType != "car" && vType != "bike") {
		cout << "Invalid vehicle type. Please enter Car or Bike.";
		return;
	}

	cout << "VIP Member? (y/n): ";
	cin >> vipChoice;
	isVIP = (vipChoice == 'y' || vipChoice == 'Y');

	// Automatically take system time for entry
	time_t now = time(nullptr);
	tm* ltm = localtime(&now);
	char buf[6];
	snprintf(buf, sizeof(buf), "%02d:%02d", ltm->tm_hour, ltm->tm_min);
	string entryTime(buf);

	try {
		const int slotNumber = findAvailableSlot(isVIP);
		if (slotNumber == -1) {
			cout << "No available slots.";
			return;
		}
		VehicleInfo v{vNumber, vType, Time(entryTime), isVIP};
		slots[slotNumber] = v;
		cout << "Slot " << slotNumber << " allocated to vehicle " << vNumber << (isVIP ? " (VIP)" : "");
		cout << "\nEntry Time (system): " << entryTime << "\n";
	} catch (const invalid_argument&) {
		cout << "Invalid entry time format. Please use HH:MM format.";
	}
}

/**
 * @brief Interactively release a slot and finalize billing.
 *
 * @details Prompts for the slot number and exit time (or uses current time), computes
 * the duration and charges based on vehicle type, updates total earnings, writes a
 * receipt, prints a summary, and frees the slot. Handles invalid time formats.
 */
void ParkingLot::releaseSlot() {
	int slotNumber;
	string exitTime;
	cout << "Enter Slot Number to release: ";
	cin >> slotNumber;

	if (slots.find(slotNumber) == slots.end()) {
		cout << "Slot not found!";
		return;
	}

	cout << "Enter Exit Time (HH:MM) or enter 00:00 to take current time: ";
	cin >> exitTime;

	Time exitT;
	try {
		if (exitTime == "00:00") {
			time_t now = time(nullptr);
			tm* ltm = localtime(&now);
			exitT.hour = ltm->tm_hour;
			exitT.minute = ltm->tm_min;
		} else {
			exitT = Time(exitTime);
		}

		const VehicleInfo& v = slots[slotNumber];

		int duration = exitT - v.entryTime;
		if (duration < 0) duration += 24 * 60; // handle next day exit

		const double rate = (v.vehicleType == "car") ? carRate : bikeRate;
		const double hours = duration / 60.0;
		const double charges = rate * hours;

		totalEarnings += charges;

		const string receiptPath = writeReceipt(slotNumber, v, exitT, duration, charges);

		cout << "Slot " << slotNumber << " released. Charges: Rs. " << charges << "\n";
		if (!receiptPath.empty()) {
			cout << "Receipt saved as: " << receiptPath << "\n";
		}

		slots.erase(slotNumber);
	} catch (const invalid_argument&) {
		cout << "Invalid entry time format. Please use HH:MM format.";
	}
}

/**
 * @brief Search for a currently parked vehicle by its number and display its slot.
 */
void ParkingLot::searchVehicle() {
	string vNumber;
	cout << "Enter Vehicle Number to search: ";
	cin >> vNumber;
	for (const auto& pair : slots) {
		if (pair.second.vehicleNumber == vNumber) {
			cout << " Vehicle " << vNumber << " is in Slot " << pair.first
				 << (pair.second.isVIP ? " (VIP)" : "") << "\n";
			return;
		}
	}
	cout << "Vehicle not found in parking lot.";
}

/**
 * @brief Display the list of parked vehicles and overall availability.
 */
void ParkingLot::displayParkingStatus() {
	if (slots.empty()) {
		cout << "No vehicles parked currently.";
		return;
	}
	cout << "\n---- Current Parked Vehicles ----\n";
	for (const auto& pair : slots) {
		cout << "Slot " << pair.first
			 << " | Vehicle: " << pair.second.vehicleNumber
			 << " | Type: " << pair.second.vehicleType
			 << (pair.second.isVIP ? " | VIP" : "")
			 << " | Entry: " << setw(2) << setfill('0') << pair.second.entryTime.hour
			 << ":" << setw(2) << pair.second.entryTime.minute << "\n";
	}
	cout << "Available Slots: " << capacity - static_cast<int>(slots.size()) << "/" << capacity << "\n";
}

/**
 * @brief Show the total earnings collected so far (admin only).
 *
 * @details Requires a successful admin authentication via isAdmin().
 */
void ParkingLot::showEarnings() {
	if (!isAdmin()) {
		cout << "Access Denied.";
		return;
	}
	cout << " Total Earnings: Rs. " << fixed << setprecision(2) << totalEarnings << "\n";
}

/**
 * @brief Update the hourly rates for cars and bikes (admin only).
 *
 * @details Prompts for new rates and updates them in memory after successful
 * admin authentication.
 */
void ParkingLot::changeRates() {
	if (!isAdmin()) {
		cout << "Access Denied.";
		return;
	}
	cout << "Enter new Car rate: ";
	cin >> carRate;
	cout << "Enter new Bike rate: ";
	cin >> bikeRate;
	cout << "Rates updated.";
}

/**
 * @brief Programmatically allocate a slot without interactive I/O.
 *
 * @param vehicleNumber Vehicle registration number.
 * @param vehicleType Vehicle type: "car" or "bike" (case-insensitive).
 * @param isVIP Whether the vehicle belongs to a VIP member.
 * @param entryTime Entry time in HH:MM (24-hour) format.
 * @return int Allocated slot number on success; -1 on invalid input or when no
 * slot is available.
 *
 * @details On success, stores the vehicle info in memory. Invalid time format
 * and unsupported vehicle types are handled internally, returning -1.
 */
int ParkingLot::allocateSlotManual(const string& vehicleNumber,
								   const string& vehicleType,
								   bool isVIP,
								   const string& entryTime) {
	string vType = toLower(vehicleType);
	if (vType != "car" && vType != "bike") {
		return -1;
	}
	for (const auto& pair : slots) {
        if (pair.second.vehicleNumber == vehicleNumber) {
            return -1;
        }
    }
	try {
		const int slotNumber = findAvailableSlot(isVIP);
		if (slotNumber == -1) {
			return -1;
		}
		VehicleInfo v{vehicleNumber, vType, Time(entryTime), isVIP};
		slots[slotNumber] = v;
		return slotNumber;
	} catch (const invalid_argument&) {
		return -1;
	}
}

/**
 * @brief Programmatically release a slot and compute billing without interactive I/O.
 *
 * @param slotNumber Slot to release.
 * @param exitTime Exit time in HH:MM (24-hour) format.
 * @param outCharges Output parameter set to the computed charge in rupees upon success.
 * @param outMinutes Output parameter set to the total parking duration in minutes upon success.
 * @return true On successful release and computation.
 * @return false If the slot does not exist or if the time format is invalid.
 *
 * @details Updates total earnings, writes a receipt, and frees the slot when successful.
 */
bool ParkingLot::releaseSlotManual(int slotNumber,
									 const string& exitTime,
									 double& outCharges,
									 int& outMinutes) {
	if (slots.find(slotNumber) == slots.end()) {
		return false;
	}
	try {
		Time exitT(exitTime);
		const VehicleInfo& v = slots[slotNumber];

		int duration = exitT - v.entryTime;
		if (duration < 0) duration += 24 * 60;

		const double rate = (v.vehicleType == "car") ? carRate : bikeRate;
		const double hours = duration / 60.0;
		const double charges = rate * hours;

		totalEarnings += charges;

		writeReceipt(slotNumber, v, exitT, duration, charges);

		slots.erase(slotNumber);
		outCharges = charges;
		outMinutes = duration;
		return true;
	} catch (const invalid_argument&) {
		return false;
	}
}

