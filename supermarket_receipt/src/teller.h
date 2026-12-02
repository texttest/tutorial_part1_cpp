#pragma once

#include <map>

#include "offer.h"
#include "product.h"
#include "receipt.h"
#include "shopping_cart.h"
#include "special_offer_type.h"
#include "supermarket_catalog.h"

namespace supermarket {

class Teller {
public:
    // The catalog must last as long as the teller
    explicit Teller(const SupermarketCatalog& catalog) : catalog(catalog) {}

    void addSpecialOffer(SpecialOfferType offerType, const Product& product, double argument);

    Receipt checksOutArticlesFrom(const ShoppingCart& theCart) const;

private:
    const SupermarketCatalog& catalog;
    std::map<Product, Offer> offers;
};

}  // namespace supermarket
