#include "karne.hpp"
#include "sinav.hpp"

#include <iostream>
#include <memory>

// Adım 4 denemesi: iki dersli bir karne ve GANO.
int main() {
    okul::Ogrenci elif("202612347", "Elif", "Çelik");
    okul::Karne karne(elif);
    auto yg = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{"BILB2001", "Yazılım Geliştirme I", 5});
    auto mat =
        std::make_shared<const okul::DersTanimi>(okul::DersTanimi{"MAT101", "Matematik I", 6});
    karne.dersEkle(yg) += std::make_unique<okul::Sinav>("Final", 100, 95);
    karne.dersEkle(mat) += std::make_unique<okul::Sinav>("Final", 100, 87);
    std::cout << karne; // GANO = (4.0*5 + 3.5*6) / 11
    return 0;
}
