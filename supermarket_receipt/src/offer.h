#pragma once

#include <utility>

#include "product.h"
#include "special_offer_type.h"

namespace supermarket {

class Offer {
public:
    Offer(SpecialOfferType offerType, Product product, double argument)
        : offerType(offerType), product(std::move(product)), argument(argument) {}

    SpecialOfferType getOfferType() const { return offerType; }
    const Product& getProduct() const { return product; }
    double getArgument() const { return argument; }

private:
    SpecialOfferType offerType;
    Product product;
    double argument;
};

}  // namespace supermarket
