#pragma once

#include <utility>

#include "product.h"

namespace supermarket {

class ProductQuantity {
public:
    ProductQuantity(Product product, double quantity) : product(std::move(product)), quantity(quantity) {}

    const Product& getProduct() const { return product; }
    double getQuantity() const { return quantity; }

private:
    Product product;
    double quantity;
};

}  // namespace supermarket
