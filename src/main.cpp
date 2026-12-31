#include "arama_agaci.hpp"
#include "hash_tablosu.hpp"
#include "obek.hpp"
#include "soyad_kaydi.hpp"

#include <iostream>
#include <string>
#include <utility>

// Adım 6 denemesi: üç yapı, üç farklı soru.
int main() {
    // Öbek: "GANO'su en yüksek kim?"
    okul::Obek<std::pair<double, std::string>> obek;
    obek.ekle({3.00, "Ayşe"});
    obek.ekle({3.73, "Elif"});
    obek.ekle({2.50, "Can"});
    std::cout << "En yüksek GANO: " << obek.enBuyuk().second << '\n';

    // Arama ağacı: "soyada göre alfabetik sıra nedir?"
    okul::Ogrenci ayse("202612345", "Ayşe", "Yılmaz");
    okul::Ogrenci elif("202612347", "Elif", "Çelik");
    okul::Ogrenci can("202612348", "Can", "Şahin");
    okul::AramaAgaci<okul::SoyadKaydi> agac;
    agac.ekle({&ayse});
    agac.ekle({&elif});
    agac.ekle({&can});
    agac.inorder([](const okul::SoyadKaydi& k) { std::cout << *k.ogrenci << '\n'; });

    // Hash tablosu: "bu numara kimin?"
    okul::HashTablosu<std::string, std::string> tablo;
    tablo.ekle("202612345", "Ayşe Yılmaz");
    const std::string* bulunan = tablo.bul("202612345");
    std::cout << "202612345 -> " << (bulunan != nullptr ? *bulunan : "yok") << '\n';
    return 0;
}
