#ifndef FOOD_STORAGE_H
#define FOOD_STORAGE_H

#include <memory>
#include <string>
#include <vector>
#include "Food.h"

enum class SortKey { Calories, Price, Weight };

class FoodStorage {
private:
    std::vector<std::unique_ptr<Food>> items;

public:
    void add(std::unique_ptr<Food> item);
    void remove(std::size_t number); // номер с 1, как в списке

    void showAll() const;
    void sortBy(SortKey key);
    void findByName(const std::string& query) const;
    void findByType(const std::string& type) const;

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    std::size_t size() const;
    bool isEmpty() const;
};

#endif
