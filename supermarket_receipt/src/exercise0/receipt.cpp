#include "receipt.h"

namespace supermarket {

Receipt::Receipt()
    : items{ReceiptItem(Product("Welcome to Acme Supermarket!", ProductUnit::Each), 1, 0.00, 0.00)} {}

double Receipt::getTotalPrice() const {
    double total = 0.0;
    for (const ReceiptItem& item : items) {
        total += item.getTotalPrice();
    }
    for (const Discount& discount : discounts) {
        total -= discount.getDiscountAmount();
    }
    return total;
}

void Receipt::addProduct(const Product& product, double quantity, double price, double totalPrice) {
    items.emplace_back(product, quantity, price, totalPrice);
}

void Receipt::addDiscount(const Discount& discount) {
    discounts.push_back(discount);
}

}  // namespace supermarket
