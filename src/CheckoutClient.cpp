#include "CheckoutClient.hpp"

#include <iostream>

CheckoutClient::CheckoutClient(IPaymentProcessor& paymentProcessor)
    : processor(paymentProcessor) {}

void CheckoutClient::completeOrder(double totalTL) {
    std::cout << "[CheckoutClient] Siparis odemesi baslatiliyor...\n";
    processor.pay(totalTL);
    std::cout << "[CheckoutClient] Siparis tamamlandi!\n";
}
