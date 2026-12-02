#pragma once

#include <vector>

#include "discount.h"
#include "product.h"
#include "receipt_item.h"

namespace supermarket {

class Receipt {
public:
    Receipt();

    double getTotalPrice() const;

    void addProduct(const Product& product, double quantity, double price, double totalPrice);
    const std::vector<ReceiptItem>& getItems() const { return items; }

    void addDiscount(const Discount& discount);
    const std::vector<Discount>& getDiscounts() const { return discounts; }

private:
    std::vector<ReceiptItem> items;
    std::vector<Discount> discounts;
};

}  // namespace supermarket
