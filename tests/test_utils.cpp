#include <cassert>
#include <string>
#include "Utils.hpp"

int main() {
    assert(toLower("Car") == std::string("car"));
    assert(toLower("BIKE") == std::string("bike"));
    assert(toLower("123-ABC") == std::string("123-abc"));
    return 0;
}
