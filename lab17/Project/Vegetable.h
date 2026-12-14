#ifndef VEGETABLE_H
#define VEGETABLE_H

#include "Food.h"

class Vegetable : public Food {
private:
    std::string season;

protected:
    void printDetails(std::ostream& out) const override;
    void saveDetails(std::ostream& out) const override;

public:
    Vegetable(const std::string& name, double calories, double price, double weight,
              const std::string& season);
    std::string getType() const override;
};

#endif
