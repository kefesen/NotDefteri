// Testler her derleme türünde çalışsın diye NDEBUG kapatılır.
#undef NDEBUG

#include "degerlendirme.hpp"
#include "ders_kaydi.hpp"
#include "ders_tanimi.hpp"
#include "harf_notu.hpp"
#include "hatalar.hpp"
#include "karne.hpp"
#include "metin.hpp"
#include "odev.hpp"
#include "ogrenci.hpp"
#include "proje.hpp"
#include "sinav.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

// --- Yardımcılar ---

// double sonuçlar tam eşit çıkmayabilir; çok küçük farkı kabul eder.
bool yakin(double a, double b) {
    return std::abs(a - b) < 0.0001;
}

// Nesnenin operator<< çıktısını metin olarak verir.
template <typename T>
std::string yaz(const T& nesne) {
    std::ostringstream akis;
    akis << nesne;
    return akis.str();
}

// Verilen iş, beklenen türde hata fırlatıyor mu?
template <typename Hata, typename Is>
bool firlatirMi(Is is) {
    try {
        is();
    } catch (const Hata&) {
        return true;
    }
    return false;
}

// --- Testler ---

void testMetin() {
    assert(okul::kirp("  Ayşe \r") == "Ayşe");
    assert(okul::kirp("   ").empty());
    assert(okul::kirp("").empty());
    assert(okul::harflereAyir("çiçek").size() == 5); // 7 bayt, 5 harf
    assert(okul::hizala("Ödev", 6) == "Ödev  ");
    assert(okul::hizala("uzun metin", 4) == "uzun metin "); // sığmayan metin kesilmez
    assert(okul::ondalikYaz(82.4, 2) == "82.40");
    assert(okul::kisaYaz(40.0) == "40");
    assert(okul::kisaYaz(12.5) == "12.5");

    // Türk alfabesi: c < ç < d, ı < i, s < ş < t
    assert(okul::turkceKarsilastir("Çelik", "Demir") < 0);
    assert(okul::turkceKarsilastir("Can", "Çelik") < 0);
    assert(okul::turkceKarsilastir("can", "çan") < 0);
    assert(okul::turkceKarsilastir("Şahin", "Yılmaz") < 0);
    assert(okul::turkceKarsilastir("Işık", "İnce") < 0);
    assert(okul::turkceKarsilastir("Ak", "Aksoy") < 0);
    assert(okul::turkceKarsilastir("kaya", "KAYA") == 0);
    assert(okul::turkceKarsilastir("", "") == 0);
}

void testOgrenci() {
    okul::Ogrenci ayse("202612345", "Ayşe", "Yılmaz");
    assert(ayse.gecerliMi());

    // Geçersiz veriler
    assert(!okul::Ogrenci("12", "", "Yılmaz").gecerliMi());
    assert(!okul::Ogrenci("12345678", "Ali", "Ak").gecerliMi());   // 8 hane
    assert(!okul::Ogrenci("1234567890", "Ali", "Ak").gecerliMi()); // 10 hane
    assert(!okul::Ogrenci("20261234a", "Ali", "Ak").gecerliMi());  // harf var
    assert(!okul::Ogrenci("202612345", "   ", "Ak").gecerliMi());  // boş ad
    assert(okul::Ogrenci("12", "Ali", "Ak").ad().empty()); // geçersiz veri saklanmaz

    // Eşitlik ve sıra yalnız numaraya bağlıdır
    okul::Ogrenci ayniNumara("202612345", "Başka", "Biri");
    okul::Ogrenci sonraki("202612346", "Ali", "Ak");
    assert(ayse == ayniNumara);
    assert(ayse != sonraki);
    assert(ayse < sonraki);

    assert(yaz(ayse) == "Ayşe Yılmaz (202612345)");
}

void testDegerlendirme() {
    assert(yakin(okul::Sinav("Ara Sınav", 40, 78).puan(), 78));
    assert(yakin(okul::Odev("Lab", 20, 90, 1).puan(), 80));
    assert(yakin(okul::Odev("Lab", 20, 90, 0).puan(), 90));
    assert(yakin(okul::Odev("Lab", 20, 30, 5).puan(), 0)); // ceza 0'ın altına indirmez
    assert(yakin(okul::Proje("Dönem", 40, 85, 90).puan(), 88));

    // Sınır puanlar kabul edilir
    assert(yakin(okul::Sinav("S", 100, 0).puan(), 0));
    assert(yakin(okul::Sinav("S", 100, 100).puan(), 100));

    // Taban işaretçisi üzerinden her tür kendi kuralını uygular
    std::vector<std::unique_ptr<okul::Degerlendirme>> liste;
    liste.push_back(std::make_unique<okul::Sinav>("S", 40, 50));
    liste.push_back(std::make_unique<okul::Odev>("O", 20, 50, 2));
    liste.push_back(std::make_unique<okul::Proje>("P", 40, 50, 100));
    assert(yakin(liste[0]->puan(), 50) && liste[0]->tur() == "Sınav");
    assert(yakin(liste[1]->puan(), 30) && liste[1]->tur() == "Ödev");
    assert(yakin(liste[2]->puan(), 80) && liste[2]->tur() == "Proje");

    // Soyut taban örneklenemez, sanal yıkıcısı vardır
    static_assert(std::is_abstract_v<okul::Degerlendirme>);
    static_assert(std::has_virtual_destructor_v<okul::Degerlendirme>);
}

void testHatalar() {
    using okul::AgirlikHatasi;
    using okul::GecersizNot;
    assert(firlatirMi<GecersizNot>([] { okul::Sinav("S", 40, 101); }));
    assert(firlatirMi<GecersizNot>([] { okul::Sinav("S", 40, -1); }));
    assert(firlatirMi<GecersizNot>([] { okul::Odev("O", 20, 90, -1); }));
    assert(firlatirMi<GecersizNot>([] { okul::Proje("P", 40, 50, 120); }));
    assert(firlatirMi<AgirlikHatasi>([] { okul::Sinav("S", 0, 50); }));
    assert(firlatirMi<AgirlikHatasi>([] { okul::Sinav("S", 101, 50); }));
    // Ortak taban bütün hataları yakalar
    assert(firlatirMi<okul::NotDefteriHatasi>([] { okul::Sinav("S", 40, 101); }));
}

void testHarfNotu() {
    assert(okul::harfNotu(100) == "AA");
    assert(okul::harfNotu(90) == "AA");
    assert(okul::harfNotu(89.99) == "BA");
    assert(okul::harfNotu(82.4) == "BB");
    assert(okul::harfNotu(60) == "DD");
    assert(okul::harfNotu(50) == "FD");
    assert(okul::harfNotu(49.9) == "FF");
    assert(okul::harfNotu(0) == "FF");
    assert(okul::harfNotu(89.99999999) == "AA"); // double hatası harfi düşürmez
    assert(yakin(okul::harfKatsayisi(82.4), 3.0));
    assert(okul::kaldiMi("FD") && okul::kaldiMi("FF") && !okul::kaldiMi("DD"));
}

void testDersKaydi() {
    auto ders = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{"BILB2001", "Yazılım Geliştirme I", 5});
    okul::DersKaydi kayit(ders);

    // Boş kayıt
    assert(yakin(kayit.ortalama(), 0));
    assert(!kayit.tamamlandiMi());

    kayit += std::make_unique<okul::Sinav>("Ara Sınav", 40, 78);
    assert(yaz(kayit).find("UYARI") != std::string::npos); // toplam henüz 40
    kayit += std::make_unique<okul::Odev>("Lab Ödevleri", 20, 90, 1);
    kayit += std::make_unique<okul::Proje>("Dönem Projesi", 40, 85, 90);

    // Elle: 78*0.40 + 80*0.20 + 88*0.40 = 31.2 + 16 + 35.2 = 82.4
    assert(yakin(kayit.ortalama(), 82.4));
    assert(kayit.tamamlandiMi());
    assert(yaz(kayit).find("UYARI") == std::string::npos);

    // 100'ü aşan ekleme reddedilir ve kayıt hiç değişmez
    assert(firlatirMi<okul::AgirlikHatasi>(
        [&kayit] { kayit += std::make_unique<okul::Sinav>("Fazla", 10, 100); }));
    assert(kayit.bilesenSayisi() == 3);
    assert(yakin(kayit.ortalama(), 82.4));

    // Ders tanımı kopyalanmaz, paylaşılır
    okul::DersKaydi ikinci(ders);
    assert(&kayit.ders() == &ikinci.ders());
    assert(ders.use_count() == 3); // ders, kayit, ikinci

    assert(firlatirMi<okul::GecersizBilgi>([] { okul::DersKaydi bos(nullptr); }));
}

void testKarne() {
    okul::Ogrenci ayse("202612345", "Ayşe", "Yılmaz");
    okul::Karne karne(ayse);
    assert(yakin(karne.gano(), 0)); // ders yokken sıfıra bölme yok
    assert(karne.tamamlananDersSayisi() == 0);

    auto besKredi = std::make_shared<const okul::DersTanimi>(okul::DersTanimi{"A1", "A", 5});
    auto ucKredi = std::make_shared<const okul::DersTanimi>(okul::DersTanimi{"B1", "B", 3});
    auto yarim = std::make_shared<const okul::DersTanimi>(okul::DersTanimi{"C1", "C", 4});

    karne.dersEkle(besKredi) += std::make_unique<okul::Sinav>("Final", 100, 95); // AA = 4.0
    karne.dersEkle(ucKredi) += std::make_unique<okul::Sinav>("Final", 100, 72);  // CC = 2.0
    // Elle: (4.0*5 + 2.0*3) / 8 = 3.25
    assert(yakin(karne.gano(), 3.25));

    // Ağırlığı tamamlanmamış ders GANO'yu değiştirmez
    karne.dersEkle(yarim) += std::make_unique<okul::Sinav>("Ara Sınav", 40, 10);
    assert(yakin(karne.gano(), 3.25));
    assert(karne.tamamlananDersSayisi() == 2);

    assert(karne.kayitBul("A1") != nullptr);
    assert(karne.kayitBul("YOK") == nullptr);
    assert(firlatirMi<okul::KayitHatasi>([&] { karne.dersEkle(ucKredi); }));
}

int main() {
    testMetin();
    testOgrenci();
    testDegerlendirme();
    testHatalar();
    testHarfNotu();
    testDersKaydi();
    testKarne();
    std::cout << "Tüm testler geçti\n";
    return 0;
}
