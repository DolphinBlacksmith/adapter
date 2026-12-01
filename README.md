# Adapter Tasarım Kalıbı (C++)

Bu proje, **Yazılım Mimarisi** dersi kapsamında **Adapter (Uyarlayıcı) Tasarım Kalıbı**'nın (**Object Adapter**) C++17 ile uygulamasını ve UML Class Diyagramını göstermektedir.

## Senaryo

Yeni e-ticaret ödeme istemcisi (`CheckoutClient`), ödemeleri **TL (`double`)** cinsinden standart `IPaymentProcessor` arayüzü üzerinden gerçekleştirmektedir. Ancak mevcut/eski banka servisi (`LegacyBankService`) yalnızca **para birimi + kuruş (`int`)** parametreleri alan `sendTransfer` metodunu sunmaktadır.

`BankPaymentAdapter` sınıfı, `IPaymentProcessor` arayüzünü uygulayarak `pay(double amountTL)` çağrılarını `LegacyBankService::sendTransfer("TRY", kurus)` çağrısına dönüştürür. Böylece `CheckoutClient` eski banka servisinin detaylarına bağımlı kalmadan çalışır.

## UML Class Diyagramı

![Adapter Tasarım Kalıbı UML Class Diyagramı](docs/class_diagram.svg)

<details>
<summary>Mermaid UML Kaynağı</summary>

```mermaid
classDiagram
    class CheckoutClient {
        -processor : IPaymentProcessor
        +CheckoutClient(paymentProcessor : IPaymentProcessor)
        +completeOrder(totalTL : double) void
    }

    class IPaymentProcessor {
        <<interface>>
        +pay(amountTL : double)* void
    }

    class BankPaymentAdapter {
        -legacyService : LegacyBankService
        +BankPaymentAdapter(service : LegacyBankService)
        +pay(amountTL : double) void
    }

    class LegacyBankService {
        +sendTransfer(currency : string, amountInSubunit : int) void
    }

    CheckoutClient --> IPaymentProcessor : kullanir
    IPaymentProcessor <|.. BankPaymentAdapter : uygular
    BankPaymentAdapter --> LegacyBankService : uyarlar
```

</details>

## GoF Rol Eşleştirmesi

| GoF Rolü | Sınıf | Sorumluluğu |
| :--- | :--- | :--- |
| **Client** | `CheckoutClient` | İş mantığını yürütür; yalnızca `IPaymentProcessor` arayüzüne bağımlıdır. |
| **Target** | `IPaymentProcessor` | İstemcinin beklediği soyut ödeme arayüzü (`pay`). |
| **Adaptee** | `LegacyBankService` | Uyumsuz arayüze sahip mevcut/eski banka servisi (`sendTransfer`). |
| **Adapter** | `BankPaymentAdapter` | `IPaymentProcessor` arayüzünü uygular ve çağrıları `LegacyBankService` formatına çevirir. |

## Proje Yapısı

```text
adapter/
├── include/
│   ├── IPaymentProcessor.hpp     # Target (Hedef Arayüz)
│   ├── LegacyBankService.hpp     # Adaptee (Uyarlanacak Sınıf)
│   ├── BankPaymentAdapter.hpp    # Adapter (Uyarlayıcı)
│   └── CheckoutClient.hpp        # Client (İstemci)
├── src/
│   ├── LegacyBankService.cpp
│   ├── BankPaymentAdapter.cpp
│   ├── CheckoutClient.cpp
│   └── main.cpp
├── docs/
│   ├── class_diagram.svg         # Vektör UML Class Diyagramı
│   ├── class_diagram.png         # Yüksek çözünürlüklü PNG UML Diyagramı
│   └── class_diagram.mmd         # Mermaid UML kaynağı
├── Makefile
└── README.md
```

## Derleme ve Çalıştırma

### `make` ile
```bash
make run
```

### Doğrudan `g++` ile
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o adapter_demo && ./adapter_demo
```

### Örnek Çıktı
```text
[CheckoutClient] Siparis odemesi baslatiliyor...
[BankPaymentAdapter] 149.9 TL -> 14990 kurus olarak donusturuluyor...
[LegacyBankService] Transfer gerceklestirildi: 14990 kurus (TRY)
[CheckoutClient] Siparis tamamlandi!
```
