#include "BankPaymentAdapter.hpp"
#include "CheckoutClient.hpp"
#include "LegacyBankService.hpp"

int main() {
    LegacyBankService legacyBank;            // Adaptee (Uyumsuz eski servis)
    BankPaymentAdapter adapter(legacyBank);  // Adapter (Uyarlayıcı)
    CheckoutClient checkout(adapter);        // Client (İstemci)

    checkout.completeOrder(149.90);

    return 0;
}
