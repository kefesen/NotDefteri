#include "ders_kaydi.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

#include <iostream>
#include <memory>

// Adım 3 denemesi: bir ders kaydına not ekleme.
int main() {
    auto ders = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{"BILB2001", "Yazılım Geliştirme I", 5});
    okul::DersKaydi kayit(ders);
    kayit += std::make_unique<okul::Sinav>("Ara Sınav", 40, 78);
    std::cout << kayit << '\n'; // ağırlık 40: uyarı verir
    kayit += std::make_unique<okul::Odev>("Lab Ödevleri", 20, 90, 1);
    kayit += std::make_unique<okul::Proje>("Dönem Projesi", 40, 85, 90);
    std::cout << kayit;
    return 0;
}
