#ifndef FOOD_H
#define FOOD_H

#include <iostream>
#include <string>

// Базовый абстрактный класс
class Food {
private:
    std::string name;
    double calories; // ккал на 100 г
    double price;    // цена продукта
    double weight;   // вес в граммах

protected:
    // Виртуальные методы для полей, которые есть только у производных классов
    virtual void printDetails(std::ostream& out) const = 0;
    virtual void saveDetails(std::ostream& out) const = 0;

public:
    static constexpr double MAX_VALUE = 1000000.0;

    // Конструктор проверяет данные и бросает std::invalid_argument
    Food(const std::string& name, double calories, double price, double weight);
    virtual ~Food() = default;

    const std::string& getName() const;
    double getCalories() const;
    double getPrice() const;
    double getWeight() const;

    virtual std::string getType() const = 0;

    void printInfo() const;
    void save(std::ostream& out) const;
};

#endif
