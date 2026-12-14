#ifndef PARSE_H
#define PARSE_H

#include <stdexcept>
#include <string>

// Строгое преобразование строки в число: "12abc" считается ошибкой
inline double parseNumber(const std::string& text) {
    try {
        std::size_t pos = 0;
        double value = std::stod(text, &pos);
        if (text.find_first_not_of(" \t", pos) == std::string::npos) {
            return value;
        }
    }
    catch (const std::logic_error&) {
        // stod не смог прочитать число, сообщение формируется ниже
    }
    throw std::invalid_argument("Not a valid number: \"" + text + "\"");
}

#endif
