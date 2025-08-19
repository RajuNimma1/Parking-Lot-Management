#include "ParkingLot.hpp"
#include <cassert>
#include <iostream>

// Friend class declaration (already declared in ParkingLot.hpp)
class TestParkingLot {
private:
    ParkingLot* lot;
public:
    TestParkingLot(ParkingLot* parkingLot) : lot(parkingLot) {}
    
    // Access the private method through friendship
    bool testIsValidPassword(const std::string& password) {
        return lot->isValidPassword(password);
    }
};

void test_isValidPassword() {
    ParkingLot lot(10); // Create a parking lot instance
    TestParkingLot testLot(&lot); // Create test wrapper
    
    // Valid passwords
    assert(testLot.testIsValidPassword("Abcdef1!"));
    assert(testLot.testIsValidPassword("StrongP@ssw0rd"));
    assert(testLot.testIsValidPassword("A1b2c3d4$"));

    // Invalid: too short
    assert(!testLot.testIsValidPassword("A1b!"));
    // Invalid: missing uppercase
    assert(!testLot.testIsValidPassword("abcdef1!"));
    // Invalid: missing lowercase
    assert(!testLot.testIsValidPassword("ABCDEF1!"));
    // Invalid: missing digit
    assert(!testLot.testIsValidPassword("Abcdefg!"));
    // Invalid: missing special character
    assert(!testLot.testIsValidPassword("Abcdef12"));

    std::cout << "All password validation tests passed!\n";
}

int main() {
    test_isValidPassword();
    return 0;
}
