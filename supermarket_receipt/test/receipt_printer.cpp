#include "receipt_printer.h"

#include <iomanip>
#include <sstream>

namespace supermarket {

namespace {

std::string formatNumber(double number, int decimals) {
    std::ostringstream text;
    text << std::fixed << std::setprecision(decimals) << number;
    return text.str();
}

std::string presentPrice(double price) {
    return formatNumber(price, 2);
}

std::string presentQuantity(const ReceiptItem& item) {
    return item.getProduct().getUnit() == ProductUnit::Each
               ? std::to_string(static_cast<int>(item.getQuantity()))
               : formatNumber(item.getQuantity(), 3) + item.getProduct().getQuantityType();
}

}  // namespace

std::string ReceiptPrinter::printReceipt(const Receipt& receipt) const {
    std::string result;
    for (const ReceiptItem& item : receipt.getItems()) {
        result += presentReceiptItem(item);
    }
    for (const Discount& discount : receipt.getDiscounts()) {
        result += presentDiscount(discount);
    }

    result += "\n";
    result += presentTotal(receipt);
    return result;
}

std::string ReceiptPrinter::presentReceiptItem(const ReceiptItem& item) const {
    std::string totalPricePresentation = presentPrice(item.getTotalPrice());
    const std::string& name = item.getProduct().getName();

    std::string line = formatLineWithWhitespace(name, totalPricePresentation);

    if (item.getQuantity() != 1) {
        line += "  " + presentPrice(item.getPrice()) + " * " + presentQuantity(item) + "\n";
    }
    return line;
}

std::string ReceiptPrinter::presentDiscount(const Discount& discount) const {
    std::string name = discount.getDescription() + "(" + discount.getProduct().getName() + ")";
    std::string value = presentPrice(discount.getDiscountAmount());

    return formatLineWithWhitespace(name, value);
}

std::string ReceiptPrinter::presentTotal(const Receipt& receipt) const {
    std::string name = "Total: ";
    std::string value = presentPrice(receipt.getTotalPrice());
    return formatLineWithWhitespace(name, value);
}

std::string ReceiptPrinter::formatLineWithWhitespace(const std::string& name, const std::string& value) const {
    std::string line = name;
    int whitespaceSize = columns - static_cast<int>(name.size()) - static_cast<int>(value.size());
    for (int i = 0; i < whitespaceSize; i++) {
        line += " ";
    }
    line += value;
    line += '\n';
    return line;
}

}  // namespace supermarket
