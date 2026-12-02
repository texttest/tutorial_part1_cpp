#pragma once

#include <utility>

#include "product.h"

namespace supermarket {

class ReceiptItem {
public:
    ReceiptItem(Product product, double quantity, double price, double totalPrice)
        : product(std::move(product)), price(price), totalPrice(totalPrice), quantity(quantity) {}

    const Product& getProduct() const { return product; }
    double getPrice() const { return price; }
    double getTotalPrice() const { return totalPrice; }
    double getQuantity() const { return quantity; }

private:
    Product product;
    double price;
    double totalPrice;
    double quantity;
};

}  // namespace supermarket
