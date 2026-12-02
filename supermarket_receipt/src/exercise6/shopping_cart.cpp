#include "shopping_cart.h"

#include <optional>
#include <sstream>
#include <string>

namespace supermarket {

namespace {

std::string toString(double number) {
    std::ostringstream text;
    text << number;
    return text.str();
}

}  // namespace

void ShoppingCart::addItem(const Product& product) {
    addItemQuantity(product, 1.0);
}

void ShoppingCart::addItemQuantity(const Product& product, double quantity) {
    items.emplace_back(product, quantity);
    if (productQuantities.count(product) > 0) {
        productQuantities[product] += quantity;
    } else {
        productQuantities[product] = quantity;
    }
}

void ShoppingCart::handleOffers(Receipt& receipt, const std::map<Product, Offer>& offers, const SupermarketCatalog& catalog) const {
    for (const auto& [p, quantity] : productQuantities) {
        if (offers.count(p) > 0) {
            const Offer& offer = offers.at(p);
            double unitPrice = catalog.getUnitPrice(p);
            int quantityAsInt = static_cast<int>(quantity);
            std::optional<Discount> discount;
            int x = 1;
            if (offer.getOfferType() == SpecialOfferType::ThreeForTwo) {
                x = 3;

            } else if (offer.getOfferType() == SpecialOfferType::TwoForAmount) {
                x = 2;
                if (quantityAsInt >= 2) {
                    double total = offer.getArgument() * (quantityAsInt / x) + quantityAsInt % 2 * unitPrice;
                    double discountN = unitPrice * quantity - total;
                    discount = Discount(p, "2 for " + toString(offer.getArgument()), -discountN);
                }

            } if (offer.getOfferType() == SpecialOfferType::FiveForAmount) {
                x = 5;
            }
            int numberOfXs = quantityAsInt / x;
            if (offer.getOfferType() == SpecialOfferType::ThreeForTwo && quantityAsInt > 2) {
                double discountAmount = quantity * unitPrice - ((numberOfXs * 2 * unitPrice) + quantityAsInt % 3 * unitPrice);
                discount = Discount(p, "3 for 2", -discountAmount);
            }
            if (offer.getOfferType() == SpecialOfferType::TenPercentDiscount) {
                discount = Discount(p, toString(offer.getArgument()) + "% off", -quantity * unitPrice * offer.getArgument() / 100.0);
            }
            if (offer.getOfferType() == SpecialOfferType::FiveForAmount && quantityAsInt >= 5) {
                double discountTotal = unitPrice * quantity - (offer.getArgument() * numberOfXs + quantityAsInt % 5 * unitPrice);
                discount = Discount(p, "BONUS: " + std::to_string(x) + " for " + toString(offer.getArgument()), -discountTotal);
            }
            if (discount)
                receipt.addDiscount(*discount);
        }

    }
}

}  // namespace supermarket
