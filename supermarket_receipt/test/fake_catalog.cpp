#include "fake_catalog.h"

#include <stdexcept>

namespace supermarket {

void FakeCatalog::addProduct(const Product& product, double price) {
    products.insert_or_assign(product.getName(), product);
    prices.insert_or_assign(product.getName(), price);
}

double FakeCatalog::getUnitPrice(const Product& product) const {
    return prices.at(product.getName());
}

const Product& FakeCatalog::findProduct(const std::string& name) const {
    auto product = products.find(name);
    if (product == products.end()) {
        throw std::invalid_argument("Product not in catalog.csv: " + name);
    }
    return product->second;
}

}  // namespace supermarket
