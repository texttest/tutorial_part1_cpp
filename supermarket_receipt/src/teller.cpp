#include "teller.h"

namespace supermarket {

void Teller::addSpecialOffer(SpecialOfferType offerType, const Product& product, double argument) {
    offers.insert_or_assign(product, Offer(offerType, product, argument));
}

Receipt Teller::checksOutArticlesFrom(const ShoppingCart& theCart) const {
    Receipt receipt;
    for (const ProductQuantity& pq : theCart.getItems()) {
        const Product& p = pq.getProduct();
        double quantity = pq.getQuantity();
        double unitPrice = catalog.getUnitPrice(p);
        double price = quantity * unitPrice;
        receipt.addProduct(p, quantity, unitPrice, price);
    }
    theCart.handleOffers(receipt, offers, catalog);

    return receipt;
}

}  // namespace supermarket
