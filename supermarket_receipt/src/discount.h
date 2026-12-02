#pragma once

#include <string>
#include <utility>

#include "product.h"

namespace supermarket {

class Discount {
public:
    Discount(Product product, std::string description, double discountAmount)
        : product(std::move(product)), description(std::move(description)), discountAmount(discountAmount) {}

    const Product& getProduct() const { return product; }
    const std::string& getDescription() const { return description; }
    double getDiscountAmount() const { return discountAmount; }

private:
    Product product;
    std::string description;
    double discountAmount;
};

}  // namespace supermarket
