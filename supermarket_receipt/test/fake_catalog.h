#pragma once

#include <map>
#include <string>

#include "product.h"
#include "supermarket_catalog.h"

namespace supermarket {

class FakeCatalog : public SupermarketCatalog {
public:
    void addProduct(const Product& product, double price) override;

    double getUnitPrice(const Product& product) const override;

    // The product with this name, which must have been added
    const Product& findProduct(const std::string& name) const;

private:
    std::map<std::string, Product> products;
    std::map<std::string, double> prices;
};

}  // namespace supermarket
