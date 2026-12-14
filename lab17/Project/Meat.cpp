#include "Meat.h"
#include <stdexcept>

Meat::Meat(const std::string& name, double calories, double price, double weight,
           const std::string& animal)
    : Food(name, calories, price, weight), animal(animal) {
    if (animal.find_first_not_of(" \t") == std::string::npos) {
        throw std::invalid_argument("Animal cannot be empty");
    }
}

std::string Meat::getType() const { return "Meat"; }

void Meat::printDetails(std::ostream& out) const {
    out << "   Animal: " << animal << "\n";
}

void Meat::saveDetails(std::ostream& out) const {
    out << animal << "\n";
}
