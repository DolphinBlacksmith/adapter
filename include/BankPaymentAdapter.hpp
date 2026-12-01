#pragma once

#include "IPaymentProcessor.hpp"
#include "LegacyBankService.hpp"

// 3. ADAPTER (Uyarlayıcı Sınıf)
// Target arayüzünü uygular ve çağrıları Adaptee'nin anlayacağı formata çevirir.
class BankPaymentAdapter : public IPaymentProcessor {
private:
    LegacyBankService& legacyService;

public:
    explicit BankPaymentAdapter(LegacyBankService& service);
    void pay(double amountTL) override;
};
