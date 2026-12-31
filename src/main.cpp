#include "hatalar.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

#include <iostream>
#include <memory>
#include <vector>

// Adım 2 denemesi: aynı döngüde üç tür, üç farklı puan kuralı.
int main() {
    std::vector<std::unique_ptr<okul::Degerlendirme>> liste;
    liste.push_back(std::make_unique<okul::Sinav>("Ara Sınav", 40, 78));
    liste.push_back(std::make_unique<okul::Odev>("Lab Ödevleri", 20, 90, 1));
    liste.push_back(std::make_unique<okul::Proje>("Dönem Projesi", 40, 85, 90));
    for (const auto& d : liste) {
        std::cout << d->tur() << ' ' << d->ad() << ": " << d->puan() << '\n';
    }
    try {
        okul::Sinav hatali("Final", 60, 150);
    } catch (const okul::NotDefteriHatasi& hata) {
        std::cout << hata.what() << '\n';
    }
    return 0;
}
