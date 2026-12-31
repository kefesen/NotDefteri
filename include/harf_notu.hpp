#pragma once

#include <string>
#include <vector>

namespace okul {

// Harf notu tablosunun bir satırı: "alt ve üzeri ortalama bu harfi alır".
struct HarfAraligi {
    double alt;
    std::string harf;
    double katsayi; // 4'lük sistemdeki karşılığı
};

// AA'dan FF'ye bütün satırlar. Eşikler yalnız burada durur.
const std::vector<HarfAraligi>& harfTablosu();

double yuvarla(double sayi); // iki ondalığa yuvarlar

std::string harfNotu(double ortalama);
double harfKatsayisi(double ortalama);
bool kaldiMi(const std::string& harf); // FD ya da FF

} // namespace okul
