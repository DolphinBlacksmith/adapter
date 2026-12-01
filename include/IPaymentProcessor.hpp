#pragma once

// 1. TARGET (Hedef Arayüz)
// İstemcinin (Client) beklediği standart ödeme arayüzü.
class IPaymentProcessor {
public:
    virtual ~IPaymentProcessor() = default;
    virtual void pay(double amountTL) = 0;
};
