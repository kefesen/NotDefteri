// Testler her derleme türünde çalışsın diye NDEBUG kapatılır.
#undef NDEBUG

#include "metin.hpp"
#include "ogrenci.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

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

int main() {
    testMetin();
    testOgrenci();
    std::cout << "Tüm testler geçti\n";
    return 0;
}
