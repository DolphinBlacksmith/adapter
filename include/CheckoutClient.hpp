#pragma once

#include "IPaymentProcessor.hpp"

// 4. CLIENT (İstemci)
// Yalnızca Target (IPaymentProcessor) arayüzü ile çalışır, eski servisi bilmez.
class CheckoutClient {
private:
    IPaymentProcessor& processor;

public:
    explicit CheckoutClient(IPaymentProcessor& paymentProcessor);
    void completeOrder(double totalTL);
};
