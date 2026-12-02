// Test rig for TextTest.
//
// Reads one scenario from csv files in the current working directory (a TextTest sandbox):
//   catalog.csv - name,unit,price      (unit is a ProductUnit, e.g. Each or Kilo)
//   offers.csv  - name,offer,argument  (offer is a SpecialOfferType, e.g. TenPercentDiscount)
//   cart.csv    - name,quantity        (one call to addItemQuantity per line)
// A missing file means "nothing of that kind". It then checks out the cart with the real
// Teller and prints the receipt to stdout. It makes no assertions: the approved output is the assertion.

#include <iostream>
#include <stdexcept>
#include <string>

#include "csv_file.h"
#include "fake_catalog.h"
#include "receipt_printer.h"
#include "shopping_cart.h"
#include "teller.h"

using namespace supermarket;

namespace {

ProductUnit toProductUnit(const std::string& name) {
    if (name == "Kilo") return ProductUnit::Kilo;
    if (name == "Each") return ProductUnit::Each;
    throw std::invalid_argument("Not a ProductUnit: " + name);
}

SpecialOfferType toSpecialOfferType(const std::string& name) {
    if (name == "ThreeForTwo") return SpecialOfferType::ThreeForTwo;
    if (name == "TenPercentDiscount") return SpecialOfferType::TenPercentDiscount;
    if (name == "TwoForAmount") return SpecialOfferType::TwoForAmount;
    if (name == "FiveForAmount") return SpecialOfferType::FiveForAmount;
    throw std::invalid_argument("Not a SpecialOfferType: " + name);
}

}  // namespace

int main() {
    FakeCatalog catalog;
    for (const CsvRow& row : readCsvRows("catalog.csv")) {
        catalog.addProduct(Product(row["name"], toProductUnit(row["unit"])), row.number("price"));
    }

    Teller teller(catalog);
    for (const CsvRow& row : readCsvRows("offers.csv")) {
        teller.addSpecialOffer(toSpecialOfferType(row["offer"]), catalog.findProduct(row["name"]), row.number("argument"));
    }

    ShoppingCart cart;
    for (const CsvRow& row : readCsvRows("cart.csv")) {
        cart.addItemQuantity(catalog.findProduct(row["name"]), row.number("quantity"));
    }

    Receipt receipt = teller.checksOutArticlesFrom(cart);
    std::cout << ReceiptPrinter().printReceipt(receipt);
}
