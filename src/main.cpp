#include "harf_notu.hpp"
#include "hatalar.hpp"
#include "metin.hpp"
#include "not_defteri.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

#include <cstdlib>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

// Bu dosya yalnız klavyeden okur ve ekrana yazar.
// Bütün kurallar NotDefteri ve onun kullandığı sınıflardadır.

using okul::hizala;
using okul::NotDefteri;
using okul::ondalikYaz;

namespace {

// Girdi akışı kapandığında (Ctrl+Z / Ctrl+D) menüden çıkmak için.
struct GirdiBitti {};

// --- Klavyeden okuma ---

// Bir satır okur ve kenar boşluklarını atar. Boş satırda yeniden sorar.
std::string metinOku(const std::string& istem) {
    std::string satir;
    while (true) {
        std::cout << istem;
        if (!std::getline(std::cin, satir)) {
            throw GirdiBitti{};
        }
        if (satir.find('\0') != std::string::npos) {
            // Bazı eski Windows konsolları Türkçe harfi 0 baytı olarak verir.
            std::cout << "Konsol bu harfi okuyamadı; Türkçe harf kullanmadan yazın.\n";
            continue;
        }
        satir = okul::kirp(satir);
        if (!satir.empty()) {
            return satir;
        }
    }
}

// Satırın tamamı bir sayı olana kadar sorar; harf girişi programı bozmaz.
template <typename Sayi>
Sayi sayiOku(const std::string& istem) {
    std::string satir = metinOku(istem);
    while (true) {
        for (char& c : satir) {
            if (c == ',') {
                c = '.'; // 78,5 de 78.5 de kabul edilir
            }
        }
        std::istringstream akis(satir);
        Sayi sayi{};
        char fazla = '\0';
        if (akis >> sayi && !(akis >> fazla)) {
            return sayi;
        }
        satir = metinOku("Lütfen bir sayı girin: ");
    }
}

// --- Menü seçenekleri ---

void menuYaz() {
    std::cout << "====== NotDefteri ======\n"
              << hizala("1) Öğrenci ekle", 23) << hizala("2) Ders tanımla", 22)
              << "3) Derse kaydet\n"
              << hizala("4) Not gir", 23) << hizala("5) Karne göster", 22) << "6) Ders raporu\n"
              << hizala("7) Örnek veri yükle", 23) << hizala("8) Öğrenci listesi", 22)
              << "9) Öğrenci ara\n"
              << hizala("10) Sınıf listesi", 23) << hizala("11) Onur listesi", 22)
              << "12) Başarı sırası\n"
              << hizala("13) Kalanlar", 23) << hizala("14) Harf dağılımı", 22)
              << "15) Menüyü göster\n"
              << "0) Çıkış\n";
}

// Ders kodu sormadan önce tanımlı dersleri gösterir.
std::string dersKoduOku(const NotDefteri& defter) {
    std::cout << "Tanımlı dersler:";
    for (const auto& d : defter.dersler()) {
        std::cout << ' ' << d->kod;
    }
    std::cout << (defter.dersler().empty() ? " (yok)\n" : "\n");
    return metinOku("Ders kodu: ");
}

void ogrenciEkle(NotDefteri& defter) {
    std::string no = metinOku("Öğrenci no (9 rakam): ");
    std::string ad = metinOku("Ad: ");
    std::string soyad = metinOku("Soyad: ");
    okul::Ogrenci yeni(no, ad, soyad);
    defter.ogrenciEkle(yeni);
    std::cout << "Eklendi: " << yeni << '\n';
}

void dersTanimla(NotDefteri& defter) {
    std::string kod = metinOku("Ders kodu: ");
    std::string ad = metinOku("Ders adı: ");
    int kredi = sayiOku<int>("Kredi: ");
    auto ders = defter.dersEkle(kod, ad, kredi);
    std::cout << "Tanımlandı: " << ders->kod << ' ' << ders->ad << '\n';
}

void derseKaydet(NotDefteri& defter) {
    std::string no = metinOku("Öğrenci no: ");
    const okul::Ogrenci& ogrenci = defter.karne(no).ogrenci();
    auto ders = defter.dersBul(dersKoduOku(defter));
    defter.derseKaydet(no, ders);
    std::cout << ogrenci << " -> " << ders->kod << " kaydı yapıldı.\n";
}

std::unique_ptr<okul::Degerlendirme> degerlendirmeOku() {
    int tur = sayiOku<int>("Tür (1 Sınav, 2 Ödev, 3 Proje): ");
    while (tur < 1 || tur > 3) {
        tur = sayiOku<int>("1, 2 ya da 3 girin: ");
    }
    std::string ad = metinOku("Değerlendirme adı: ");
    double agirlik = sayiOku<double>("Ağırlık (%): ");
    if (tur == 1) {
        double ham = sayiOku<double>("Puan (0-100): ");
        return std::make_unique<okul::Sinav>(ad, agirlik, ham);
    }
    if (tur == 2) {
        double ham = sayiOku<double>("Ham puan (0-100): ");
        int gun = sayiOku<int>("Gecikme (gün): ");
        return std::make_unique<okul::Odev>(ad, agirlik, ham, gun);
    }
    double rapor = sayiOku<double>("Rapor puanı (0-100): ");
    double sunum = sayiOku<double>("Sunum puanı (0-100): ");
    return std::make_unique<okul::Proje>(ad, agirlik, rapor, sunum);
}

void notGir(NotDefteri& defter) {
    std::string no = metinOku("Öğrenci no: ");
    defter.karne(no); // öğrenci yoksa hata: not sorulmadan önce bildirilir
    okul::DersKaydi& kayit = defter.kayit(no, dersKoduOku(defter));
    kayit += degerlendirmeOku();
    std::cout << "Not eklendi. Ağırlık toplamı %" << okul::kisaYaz(kayit.agirlikToplami());
    if (kayit.tamamlandiMi()) {
        std::cout << ", ders tamamlandı.\n";
    } else {
        std::cout << ", eklenecek pay %" << okul::kisaYaz(kayit.kalanAgirlik()) << ".\n";
    }
}

void karneGoster(const NotDefteri& defter) {
    std::cout << defter.karne(metinOku("Öğrenci no: "));
}

void dersRaporu(const NotDefteri& defter) {
    auto ders = defter.dersBul(dersKoduOku(defter));
    okul::DersRaporu rapor = defter.dersRaporu(ders->kod);
    std::cout << "--- Ders raporu: " << ders->kod << ' ' << ders->ad << " ---\n"
              << "Kayıtlı öğrenci: " << rapor.kayitliOgrenci
              << ", notları tamamlanan: " << rapor.tamamlananOgrenci << '\n';
    if (rapor.tamamlananOgrenci == 0) {
        std::cout << "Hesaplanacak not yok.\n";
        return;
    }
    std::cout << "Ortalama : " << ondalikYaz(rapor.ortalama, 1) << '\n'
              << "En yüksek: " << ondalikYaz(rapor.enYuksek, 1) << '\n'
              << "En düşük : " << ondalikYaz(rapor.enDusuk, 1) << '\n';
}

void ornekVeriYukle(NotDefteri& defter) {
    defter.ornekVeriEkle();
    std::cout << defter.ogrenciler().boyut() << " öğrenci ve " << defter.dersler().size()
              << " ders yüklendi.\n";
}

void ogrencileriListele(const NotDefteri& defter) {
    if (defter.ogrenciler().bosMu()) {
        std::cout << "Kayıtlı öğrenci yok.\n";
        return;
    }
    for (const auto& o : defter.ogrenciler()) {
        std::cout << o << '\n';
    }
}

void ogrenciAra(const NotDefteri& defter) {
    const okul::Karne& karne = defter.karne(metinOku("Öğrenci no: "));
    std::cout << "Bulundu: " << karne.ogrenci() << ", tamamlanan ders "
              << karne.tamamlananDersSayisi() << ", GANO " << ondalikYaz(karne.gano(), 2) << '\n';
}

void sinifListesi(const NotDefteri& defter) {
    std::cout << "--- Sınıf listesi (soyada göre) ---\n";
    for (const okul::Ogrenci* o : defter.sinifListesi()) {
        std::cout << hizala(o->soyad(), 16) << hizala(o->ad(), 14) << o->no() << '\n';
    }
}

void onurListesi(const NotDefteri& defter) {
    int n = sayiOku<int>("Kaç öğrenci: ");
    if (n < 1) {
        std::cout << "En az 1 girin.\n";
        return;
    }
    std::cout << "--- Onur listesi ---\n";
    int sira = 1;
    for (const auto& satir : defter.onurListesi(static_cast<std::size_t>(n))) {
        std::cout << sira << ". " << ondalikYaz(satir.first, 2) << "  " << satir.second << '\n';
        ++sira;
    }
}

void sonuclariYaz(const std::vector<okul::DersSonucu>& sonuclar) {
    if (sonuclar.empty()) {
        std::cout << "Listelenecek öğrenci yok.\n";
    }
    for (const auto& s : sonuclar) {
        std::cout << hizala(ondalikYaz(s.ortalama, 1), 7) << s.harf << "  " << *s.ogrenci << '\n';
    }
}

void harfDagilimi(const NotDefteri& defter) {
    for (const auto& satir : defter.harfDagilimi(dersKoduOku(defter))) {
        std::cout << satir.first << " | "
                  << hizala(std::string(static_cast<std::size_t>(satir.second), '#'), 10)
                  << satir.second << '\n';
    }
}

void secimiUygula(int secim, NotDefteri& defter) {
    switch (secim) {
    case 1: ogrenciEkle(defter); break;
    case 2: dersTanimla(defter); break;
    case 3: derseKaydet(defter); break;
    case 4: notGir(defter); break;
    case 5: karneGoster(defter); break;
    case 6: dersRaporu(defter); break;
    case 7: ornekVeriYukle(defter); break;
    case 8: ogrencileriListele(defter); break;
    case 9: ogrenciAra(defter); break;
    case 10: sinifListesi(defter); break;
    case 11: onurListesi(defter); break;
    case 12: sonuclariYaz(defter.basariSirasi(dersKoduOku(defter))); break;
    case 13: sonuclariYaz(defter.kalanlar(dersKoduOku(defter))); break;
    case 14: harfDagilimi(defter); break;
    case 15: menuYaz(); break;
    default: std::cout << "Böyle bir seçenek yok (menü için 15).\n"; break;
    }
}

} // namespace

int main() {
#ifdef _WIN32
    std::system("chcp 65001 > nul"); // Windows konsolunu UTF-8'e alır
#endif
    NotDefteri defter;
    menuYaz();
    try {
        while (true) {
            int secim = sayiOku<int>("Seçiminiz: ");
            if (secim == 0) {
                break;
            }
            try {
                secimiUygula(secim, defter);
            } catch (const okul::NotDefteriHatasi& hata) {
                std::cout << hata.what() << '\n'; // menü çalışmaya devam eder
            }
        }
    } catch (const GirdiBitti&) {
        std::cout << '\n';
    }
    std::cout << "Güle güle.\n";
    return 0;
}
