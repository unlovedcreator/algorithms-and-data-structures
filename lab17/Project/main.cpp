#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include "FoodStorage.h"
#include "Fruit.h"
#include "Meat.h"
#include "Parse.h"
#include "Vegetable.h"

// Ввод закрыт (Ctrl+D / Ctrl+Z): без этого меню зациклилось бы
struct InputClosed {};

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw InputClosed();
    }
    return line;
}

double readNumber(const std::string& prompt) {
    return parseNumber(readLine(prompt));
}

void showMenu() {
    std::cout << "\n===== FOOD MANAGER =====\n"
              << "1. Add fruit\n"
              << "2. Add vegetable\n"
              << "3. Add meat\n"
              << "4. Show all\n"
              << "5. Remove by number\n"
              << "6. Sort by calories\n"
              << "7. Sort by price\n"
              << "8. Sort by weight\n"
              << "9. Search by name\n"
              << "10. Search by type\n"
              << "11. Save to file\n"
              << "12. Load from file\n"
              << "0. Exit\n";
}

void addFood(FoodStorage& storage, const std::string& choice) {
    const std::string name = readLine("Name: ");
    const double calories = readNumber("Calories per 100 g: ");
    const double price = readNumber("Price: ");
    const double weight = readNumber("Weight (g): ");

    if (choice == "1") {
        const double vitaminC = readNumber("Vitamin C per 100 g (mg): ");
        storage.add(std::make_unique<Fruit>(name, calories, price, weight, vitaminC));
    }
    else if (choice == "2") {
        const std::string season = readLine("Season: ");
        storage.add(std::make_unique<Vegetable>(name, calories, price, weight, season));
    }
    else {
        const std::string animal = readLine("Animal: ");
        storage.add(std::make_unique<Meat>(name, calories, price, weight, animal));
    }
    std::cout << "Item added\n";
}

void sortAndShow(FoodStorage& storage, SortKey key) {
    storage.sortBy(key);
    storage.showAll();
}

int main() {
    const std::string filename = "food.txt";
    FoodStorage storage;
    std::cout << std::setprecision(10);

    try {
        while (true) {
            showMenu();
            const std::string choice = readLine("Your choice: ");

            try {
                if (choice == "0") {
                    break;
                }
                else if (choice == "1" || choice == "2" || choice == "3") {
                    addFood(storage, choice);
                }
                else if (choice == "4") {
                    storage.showAll();
                }
                else if (choice == "5") {
                    if (storage.isEmpty()) {
                        std::cout << "The storage is empty\n";
                        continue;
                    }
                    const double number = readNumber("Item number: ");
                    if (!(number >= 1 && number <= storage.size())
                        || number != static_cast<std::size_t>(number)) {
                        throw std::out_of_range("No item with this number");
                    }
                    storage.remove(static_cast<std::size_t>(number));
                    std::cout << "Item removed\n";
                }
                else if (choice == "6") {
                    sortAndShow(storage, SortKey::Calories);
                }
                else if (choice == "7") {
                    sortAndShow(storage, SortKey::Price);
                }
                else if (choice == "8") {
                    sortAndShow(storage, SortKey::Weight);
                }
                else if (choice == "9") {
                    storage.findByName(readLine("Name: "));
                }
                else if (choice == "10") {
                    storage.findByType(readLine("Type (Fruit/Vegetable/Meat): "));
                }
                else if (choice == "11") {
                    storage.saveToFile(filename);
                    std::cout << "Saved to " << filename << "\n";
                }
                else if (choice == "12") {
                    storage.loadFromFile(filename);
                    std::cout << "Loaded items: " << storage.size() << "\n";
                }
                else {
                    std::cout << "Invalid choice, try again\n";
                }
            }
            catch (const std::exception& e) {
                std::cerr << "Error: " << e.what() << "\n";
            }
        }
    }
    catch (const InputClosed&) {
        std::cout << "\n";
    }

    std::cout << "Goodbye!\n";
    return 0;
}
