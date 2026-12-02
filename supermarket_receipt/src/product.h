#pragma once

#include <string>

#include "product_unit.h"

namespace supermarket {

class Product {
public:
    // quantityType is printed after the quantity of a loose weight product on the receipt, e.g. " kg"
    Product(std::string name, ProductUnit unit, std::string quantityType = "");

    const std::string& getName() const { return name; }
    ProductUnit getUnit() const { return unit; }
    const std::string& getQuantityType() const { return quantityType; }

    bool operator==(const Product& other) const;
    bool operator<(const Product& other) const;

private:
    std::string name;
    ProductUnit unit;
    std::string quantityType;
};

}  // namespace supermarket
