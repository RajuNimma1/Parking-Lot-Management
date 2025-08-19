/**
 * @file ParkingLot.hpp
 * @brief Declaration of the ParkingLot class and related structures for managing a parking lot system.
 *
 * This file contains the definition of the ParkingLot class, which provides functionalities
 * for allocating and releasing parking slots, managing vehicle information, handling VIP slots,
 * calculating earnings, and supporting administrative operations such as changing rates and
 * setting passwords. It also includes test-friendly helper methods for non-interactive usage.
 *
 * @author
 * @date
 */

#pragma once

#include <string>
#include <unordered_map>
#include "Time.hpp"

class ParkingLot {
private:
    struct VehicleInfo {
        std::string vehicleNumber;
        std::string vehicleType;
        Time entryTime;
        bool isVIP{false};
    };

    std::unordered_map<int, VehicleInfo> slots; // slot number -> vehicle info
    int capacity;
    double totalEarnings{0.0};
    double carRate{50.0}, bikeRate{30.0};
    std::string adminPassword;
    int vipSlotsStart{1}, vipSlotsEnd{2};
    std::string receiptDirectory; // optional output dir for receipts

    void loadAdminPassword();
    void saveAdminPassword();
    bool isAdmin();
    bool isValidPassword(const std::string& password);

    // Friend class for testing
    friend class TestParkingLot;

    // Internal helpers to reduce duplication and improve clarity
    bool isSlotFree(int slotNumber) const;
    int findAvailableSlot(bool isVIP) const;
    std::string writeReceipt(int slotNumber,
                             const VehicleInfo& vehicle,
                             const Time& exitTime,
                             int durationMinutes,
                             double charges) const;
/**
 * @docxize
 * - Class: ParkingLot
 * - Brief: Manages parking lot operations including slot allocation, release, VIP handling, earnings, and admin controls.
 * - Members:
 *   - struct VehicleInfo: Holds vehicle number, type, entry time, and VIP status.
 *   - slots: Maps slot numbers to vehicle info.
 *   - capacity: Total number of slots.
 *   - totalEarnings: Accumulated earnings.
 *   - carRate, bikeRate: Parking rates for cars and bikes.
 *   - adminPassword: Password for admin operations.
 *   - vipSlotsStart, vipSlotsEnd: Range of VIP slots.
 *   - receiptDirectory: Directory for storing receipts.
 * - Methods:
 *   - loadAdminPassword, saveAdminPassword: Handle admin password persistence.
 *   - isAdmin, isValidPassword: Admin authentication helpers.
 *   - setAdminPassword: Set or change admin password.
 *   - allocateSlot, releaseSlot: Interactive slot management.
 *   - searchVehicle: Find vehicle by number.
 *   - displayParkingStatus: Show current parking status.
 *   - showEarnings: Display total earnings.
 *   - changeRates: Modify parking rates.
 *   - allocateSlotManual, releaseSlotManual: Non-interactive helpers for testing.
 *   - getCapacity, getAvailableCount, getTotalEarnings: Accessors.
 *   - setRates, clearAll, setReceiptDirectory, setVipRange: Configuration helpers.
 */

public:
    explicit ParkingLot(int cap);

    void setAdminPassword();
    void allocateSlot();
    void releaseSlot();
    void searchVehicle();
    void displayParkingStatus();
    void showEarnings();
    void changeRates();

    // Test-friendly helpers (non-interactive)
    int allocateSlotManual(const std::string& vehicleNumber,
                           const std::string& vehicleType,
                           bool isVIP,
                           const std::string& entryTime);

    bool releaseSlotManual(int slotNumber,
                           const std::string& exitTime,
                           double& outCharges,
                           int& outMinutes);

    int getCapacity() const { return capacity; }
    int getAvailableCount() const { return capacity - static_cast<int>(slots.size()); }
    double getTotalEarnings() const { return totalEarnings; }
    void setRates(double car, double bike) { carRate = car; bikeRate = bike; }
    void clearAll() { slots.clear(); totalEarnings = 0.0; }
    void setReceiptDirectory(const std::string& dir) { receiptDirectory = dir; }
    void setVipRange(int start, int end) { vipSlotsStart = start; vipSlotsEnd = end; }
};
