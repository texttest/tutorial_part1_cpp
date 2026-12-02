#include "product.h"

#include <tuple>
#include <utility>

namespace supermarket {

Product::Product(std::string name, ProductUnit unit, std::string quantityType)
    : name(std::move(name)), unit(unit), quantityType(unit == ProductUnit::Kilo ? " KG" : std::move(quantityType)) {}

bool Product::operator==(const Product& other) const {
    return name == other.name && unit == other.unit;
}

bool Product::operator<(const Product& other) const {
    return std::tie(name, unit) < std::tie(other.name, other.unit);
}

}  // namespace supermarket
