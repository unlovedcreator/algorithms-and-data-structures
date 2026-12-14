#include "FoodStorage.h"
#include "Fruit.h"
#include "Meat.h"
#include "Parse.h"
#include "Vegetable.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>

namespace {

std::string toLower(std::string text) {
    for (char& c : text) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

std::string readField(std::istream& in) {
    std::string line;
    if (!std::getline(in, line)) {
        throw std::runtime_error("Unexpected end of file");
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back(); // файл мог быть сохранён в Windows
    }
    return line;
}

std::unique_ptr<Food> readItem(std::istream& in) {
    const std::string type = readField(in);
    const std::string name = readField(in);
    const double calories = parseNumber(readField(in));
    const double price = parseNumber(readField(in));
    const double weight = parseNumber(readField(in));
    const std::string extra = readField(in);

    if (type == "Fruit") {
        return std::make_unique<Fruit>(name, calories, price, weight, parseNumber(extra));
    }
    if (type == "Vegetable") {
        return std::make_unique<Vegetable>(name, calories, price, weight, extra);
    }
    if (type == "Meat") {
        return std::make_unique<Meat>(name, calories, price, weight, extra);
    }
    throw std::runtime_error("Unknown food type: " + type);
}

} // namespace

void FoodStorage::add(std::unique_ptr<Food> item) {
    items.push_back(std::move(item));
}

void FoodStorage::remove(std::size_t number) {
    if (number < 1 || number > items.size()) {
        throw std::out_of_range("No item with this number");
    }
    items.erase(items.begin() + (number - 1));
}

void FoodStorage::showAll() const {
    if (items.empty()) {
        std::cout << "The storage is empty\n";
        return;
    }
    for (std::size_t i = 0; i < items.size(); ++i) {
        std::cout << i + 1 << ". ";
        items[i]->printInfo();
    }
}

void FoodStorage::sortBy(SortKey key) {
    auto value = [key](const Food& food) {
        switch (key) {
        case SortKey::Calories: return food.getCalories();
        case SortKey::Price:    return food.getPrice();
        default:                return food.getWeight();
        }
    };
    std::stable_sort(items.begin(), items.end(),
        [&value](const std::unique_ptr<Food>& a, const std::unique_ptr<Food>& b) {
            return value(*a) < value(*b);
        });
}

// Поиск по части названия без учёта регистра
void FoodStorage::findByName(const std::string& query) const {
    bool found = false;
    for (const auto& item : items) {
        if (toLower(item->getName()).find(toLower(query)) != std::string::npos) {
            item->printInfo();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No items with name \"" << query << "\"\n";
    }
}

void FoodStorage::findByType(const std::string& type) const {
    bool found = false;
    for (const auto& item : items) {
        if (toLower(item->getType()) == toLower(type)) {
            item->printInfo();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No items of type \"" << type << "\"\n";
    }
}

void FoodStorage::saveToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) {
        throw std::runtime_error("Cannot open file for writing: " + filename);
    }
    out.precision(15);
    out << items.size() << "\n";
    for (const auto& item : items) {
        item->save(out);
    }
    out.flush();
    if (!out) {
        throw std::runtime_error("Failed to write file: " + filename);
    }
}

// Сначала читаем всё во временный вектор: при ошибке текущие данные не теряются
void FoodStorage::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        throw std::runtime_error("Cannot open file for reading: " + filename);
    }
    const double count = parseNumber(readField(in));
    if (!(count >= 0 && count <= 100000) || count != static_cast<int>(count)) {
        throw std::runtime_error("Invalid item count in file");
    }
    std::vector<std::unique_ptr<Food>> loaded;
    for (int i = 0; i < static_cast<int>(count); ++i) {
        loaded.push_back(readItem(in));
    }
    items = std::move(loaded);
}

std::size_t FoodStorage::size() const { return items.size(); }
bool FoodStorage::isEmpty() const { return items.empty(); }
