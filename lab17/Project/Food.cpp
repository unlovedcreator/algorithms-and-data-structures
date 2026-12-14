#include "Food.h"
#include <stdexcept>

constexpr double Food::MAX_VALUE;

Food::Food(const std::string& name, double calories, double price, double weight)
    : name(name), calories(calories), price(price), weight(weight) {
    if (name.find_first_not_of(" \t") == std::string::npos) {
        throw std::invalid_argument("Name cannot be empty");
    }
    // Условия записаны через !(...), чтобы отсеять и NaN
    if (!(calories >= 0 && calories <= MAX_VALUE)) {
        throw std::invalid_argument("Calories must be between 0 and 1000000");
    }
    if (!(price >= 0 && price <= MAX_VALUE)) {
        throw std::invalid_argument("Price must be between 0 and 1000000");
    }
    if (!(weight > 0 && weight <= MAX_VALUE)) {
        throw std::invalid_argument("Weight must be greater than 0 and at most 1000000");
    }
}

const std::string& Food::getName() const { return name; }
double Food::getCalories() const { return calories; }
double Food::getPrice() const { return price; }
double Food::getWeight() const { return weight; }

void Food::printInfo() const {
    std::cout << "[" << getType() << "] " << name << "\n"
              << "   Calories (per 100 g): " << calories << " kcal\n"
              << "   Price: " << price << "\n"
              << "   Weight: " << weight << " g\n";
    printDetails(std::cout);
}

void Food::save(std::ostream& out) const {
    out << getType() << "\n"
        << name << "\n"
        << calories << "\n"
        << price << "\n"
        << weight << "\n";
    saveDetails(out);
}
