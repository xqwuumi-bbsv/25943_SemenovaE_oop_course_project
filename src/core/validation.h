#pragma once
/** @file validation.h
 * @brief Shared validation rules for domain values.
 */

#include <string>

namespace mealplanner {

    /** @brief Returns true for an empty string or whitespace-only text. */
    bool isBlank(const std::string& text);
    /** @brief Checks YYYY-MM-DD syntax and Gregorian month and leap-year rules. */
    bool isValidDate(const std::string& date);

}
