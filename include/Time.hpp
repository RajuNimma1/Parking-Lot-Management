#pragma once

#include <string>
#include <stdexcept>
/**
 * @docxize
 * - Class: Time
 * - Brief: Represents a time of day in hours and minutes, with parsing and arithmetic support.
 * - Members:
 *   - int hour: The hour component (0-23).
 *   - int minute: The minute component (0-59).
 * - Constructors:
 *   - Time(): Default constructor, initializes to 00:00.
 *   - Time(const std::string& t): Parses time from a string in "HH:MM" format.
 * - Operators:
 *   - int operator-(const Time& other) const: Returns the difference in minutes between two Time objects.
 * - Exceptions:
 *   - Throws std::invalid_argument if the input string is not a valid time.
 */

class Time {
public:
    int hour;
    int minute;

    Time() : hour(0), minute(0) {}

    explicit Time(const std::string& t) {
        const std::size_t pos = t.find(':');
        if (pos != std::string::npos) {
            hour = std::stoi(t.substr(0, pos));
            minute = std::stoi(t.substr(pos + 1));
            if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
                throw std::invalid_argument("Invalid time format");
            }
        } else {
            throw std::invalid_argument("Invalid time format");
        }
    }

    int operator-(const Time& other) const {
        return (hour * 60 + minute) - (other.hour * 60 + other.minute);
    }
};
