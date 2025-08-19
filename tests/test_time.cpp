#include <cassert>
#include <stdexcept>
#include "Time.hpp"

int main() {
    // Default constructed
    {
        Time t;
        assert(t.hour == 0 && t.minute == 0);
    }

    // Parsing
    {
        Time t("12:34");
        assert(t.hour == 12 && t.minute == 34);
    }

    // Invalid parsing
    {
        bool threw = false;
        try {
            Time t("25:61");
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        assert(threw);
    }

    // Difference and normalization (wrapping to next day by caller)
    {
        Time a("01:00");
        Time b("23:30");
        int diff = a - b;         // -1350
        if (diff < 0) diff += 24 * 60; // normalize
        assert(diff == 90);
    }

    return 0;
}
