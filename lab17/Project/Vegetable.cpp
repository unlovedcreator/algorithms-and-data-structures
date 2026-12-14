#include "Vegetable.h"
#include <stdexcept>

Vegetable::Vegetable(const std::string& name, double calories, double price,
                     double weight, const std::string& season)
    : Food(name, calories, price, weight), season(season) {
    if (season.find_first_not_of(" \t") == std::string::npos) {
        throw std::invalid_argument("Season cannot be empty");
    }
}

std::string Vegetable::getType() const { return "Vegetable"; }

void Vegetable::printDetails(std::ostream& out) const {
    out << "   Season: " << season << "\n";
}

void Vegetable::saveDetails(std::ostream& out) const {
    out << season << "\n";
}
