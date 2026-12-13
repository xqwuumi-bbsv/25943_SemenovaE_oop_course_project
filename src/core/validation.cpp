/** @file validation.cpp
 * @brief Shared text and Gregorian calendar validation.
 */
#include "validation.h"
#include <algorithm>
#include <cctype>

namespace mealplanner {

    bool isBlank(const std::string& text) {
        return std::all_of(text.begin(), text.end(), [](unsigned char ch) {
            return std::isspace(ch) != 0;
        });
    }

    bool isValidDate(const std::string& date) {
        if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
            return false;
        }
        for (std::size_t i = 0; i < date.size(); ++i) {
            if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9')) {
                return false;
            }
        }
        const int year = std::stoi(date.substr(0, 4));
        const int month = std::stoi(date.substr(5, 2));
        const int day = std::stoi(date.substr(8, 2));
        if (year == 0 || month < 1 || month > 12) {
            return false;
        }
        const bool leap = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
        const int month_days[] = {31, leap ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        return day >= 1 && day <= month_days[month - 1];
    }

}
