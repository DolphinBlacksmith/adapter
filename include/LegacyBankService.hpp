#pragma once

#include <string>

// 2. ADAPTEE (Uyarlanacak Sınıf)
// Mevcut sistemle uyumsuz arayüze sahip eski / üçüncü parti banka servisi.
class LegacyBankService {
public:
    void sendTransfer(const std::string& currency, int amountInSubunit) const;
};
