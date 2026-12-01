#include "BankPaymentAdapter.hpp"

#include <cmath>
#include <iostream>

BankPaymentAdapter::BankPaymentAdapter(LegacyBankService& service)
    : legacyService(service) {}

void BankPaymentAdapter::pay(double amountTL) {
    int kurus = static_cast<int>(std::round(amountTL * 100.0));
    std::cout << "[BankPaymentAdapter] " << amountTL
              << " TL -> " << kurus << " kurus olarak donusturuluyor...\n";
    legacyService.sendTransfer("TRY", kurus);
}
