#include "Fruit.h"
#include <stdexcept>

Fruit::Fruit(const std::string& name, double calories, double price, double weight,
             double vitaminC)
    : Food(name, calories, price, weight), vitaminC(vitaminC) {
    if (!(vitaminC >= 0 && vitaminC <= MAX_VALUE)) {
        throw std::invalid_argument("Vitamin C must be between 0 and 1000000");
    }
}

std::string Fruit::getType() const { return "Fruit"; }

void Fruit::printDetails(std::ostream& out) const {
    out << "   Vitamin C (per 100 g): " << vitaminC << " mg\n";
}

void Fruit::saveDetails(std::ostream& out) const {
    out << vitaminC << "\n";
}
