#pragma once

#include "product.h"

namespace supermarket {

class SupermarketCatalog {
public:
    virtual ~SupermarketCatalog() = default;

    virtual void addProduct(const Product& product, double price) = 0;

    virtual double getUnitPrice(const Product& product) const = 0;
};

}  // namespace supermarket
