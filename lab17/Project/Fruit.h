#ifndef FRUIT_H
#define FRUIT_H

#include "Food.h"

class Fruit : public Food {
private:
    double vitaminC; // мг на 100 г

protected:
    void printDetails(std::ostream& out) const override;
    void saveDetails(std::ostream& out) const override;

public:
    Fruit(const std::string& name, double calories, double price, double weight,
          double vitaminC);
    std::string getType() const override;
};

#endif
