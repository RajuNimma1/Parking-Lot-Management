
#include <cmath>
#include <string>
#include "ParkingLot.hpp"

static bool nearly_equal(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) < eps;
}

int main() {
    ParkingLot lot(5);
    lot.clearAll();
    lot.setRates(60.0, 30.0); // per-hour

    // Non-VIP should avoid VIP slots 1-2 and take first normal slot (3)
    int slotA = lot.allocateSlotManual("KA01AB1234", "car", false, "10:00");
    assert(slotA == 3);

    // VIP allocations fill 1 then 2
    int slotV1 = lot.allocateSlotManual("KA02VIP1111", "car", true, "10:05");
    int slotV2 = lot.allocateSlotManual("KA03VIP2222", "bike", true, "10:10");
    assert(slotV1 == 1);
    assert(slotV2 == 2);

    // Next non-VIP takes slot 4
    int slotB = lot.allocateSlotManual("KA04BB5678", "bike", false, "10:15");
    assert(slotB == 4);

    // Capacity left should be 1 (slots 1-4 occupied in a 5-slot lot)
    assert(lot.getAvailableCount() == 1);

    // Invalid type
    int bad = lot.allocateSlotManual("KA05XX9999", "truck", false, "10:20");
    assert(bad == -1);

    // Release first car at 11:30 => 1.5 hours * 60 = 90
    double charges = 0.0; int minutes = 0;
    bool ok = lot.releaseSlotManual(slotA, "11:30", charges, minutes);
    assert(ok);
    assert(minutes == 90);
    assert(nearly_equal(charges, 90.0));

    // Earnings should equal charges so far
    assert(nearly_equal(lot.getTotalEarnings(), 90.0));

    return 0;
}
