#pragma once

#include <string>

#include "discount.h"
#include "receipt.h"
#include "receipt_item.h"

namespace supermarket {

class ReceiptPrinter {
public:
    explicit ReceiptPrinter(int columns = 40) : columns(columns) {}

    std::string printReceipt(const Receipt& receipt) const;

private:
    std::string presentReceiptItem(const ReceiptItem& item) const;
    std::string presentDiscount(const Discount& discount) const;
    std::string presentTotal(const Receipt& receipt) const;
    std::string formatLineWithWhitespace(const std::string& name, const std::string& value) const;

    int columns;
};

}  // namespace supermarket
