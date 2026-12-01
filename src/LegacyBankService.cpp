#include "LegacyBankService.hpp"

#include <iostream>

void LegacyBankService::sendTransfer(const std::string& currency, int amountInSubunit) const {
    std::cout << "[LegacyBankService] Transfer gerceklestirildi: "
              << amountInSubunit << " kurus (" << currency << ")\n";
}
