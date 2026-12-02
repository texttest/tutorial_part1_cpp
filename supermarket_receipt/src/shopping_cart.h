#pragma once

#include <map>
#include <vector>

#include "offer.h"
#include "product.h"
#include "product_quantity.h"
#include "receipt.h"
#include "supermarket_catalog.h"

namespace supermarket {

class ShoppingCart {
public:
    const std::vector<ProductQuantity>& getItems() const { return items; }

    void addItem(const Product& product);
    void addItemQuantity(const Product& product, double quantity);

    void handleOffers(Receipt& receipt, const std::map<Product, Offer>& offers, const SupermarketCatalog& catalog) const;

private:
    std::vector<ProductQuantity> items;
    std::map<Product, double> productQuantities;
};

}  // namespace supermarket
