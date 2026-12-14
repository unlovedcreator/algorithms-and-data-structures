#ifndef MEAT_H
#define MEAT_H

#include "Food.h"

class Meat : public Food {
private:
    std::string animal;

protected:
    void printDetails(std::ostream& out) const override;
    void saveDetails(std::ostream& out) const override;

public:
    Meat(const std::string& name, double calories, double price, double weight,
         const std::string& animal);
    std::string getType() const override;
};

#endif
