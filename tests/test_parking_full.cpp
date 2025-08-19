#include "ParkingLot.hpp"
#include <cassert>
#include <iostream>

void test_allocationFailsWhenFull() {
    ParkingLot lot(3); // Small lot with 3 slots
    lot.clearAll();
    lot.setRates(50.0, 25.0);
    
    // Disable VIP slots for this test to use all slots
    lot.setVipRange(0, 0); // No VIP slots

    // Fill all slots
    int slot1 = lot.allocateSlotManual("KA01AA1111", "car", false, "09:00");
    int slot2 = lot.allocateSlotManual("KA02BB2222", "bike", false, "09:05");
    int slot3 = lot.allocateSlotManual("KA03CC3333", "car", false, "09:10");
    assert(slot1 > 0);
    assert(slot2 > 0);
    assert(slot3 > 0);

    // Now the lot is full, next allocation should fail
    int slotFail = lot.allocateSlotManual("KA04DD4444", "car", false, "09:15");
    assert(slotFail == -1);

    std::cout << "Parking full allocation test passed!\n";
}

int main() {
    test_allocationFailsWhenFull();
    return 0;
}
