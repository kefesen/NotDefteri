#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace okul {

// Baştaki ve sondaki boşlukları atar: "  Ayşe " -> "Ayşe".
std::string kirp(const std::string& metin);

// UTF-8 metni harflerine ayırır. Türkçe harfler 2 bayttır; bu fonksiyon
// "ş"yi iki parça değil tek harf olarak verir.
std::vector<std::string> harflereAyir(const std::string& metin);

// Metni sağına boşluk ekleyerek istenen harf sayısına tamamlar (sütun hizası).
std::string hizala(const std::string& metin, std::size_t genislik);

// Sayıyı sabit ondalık basamakla yazar: ondalikYaz(82.4, 2) -> "82.40".
std::string ondalikYaz(double sayi, int basamak);

// En çok iki ondalıkla, gereksiz sıfır olmadan yazar: 40.0 -> "40", 12.5 -> "12.5".
std::string kisaYaz(double sayi);

// Türk alfabesine göre karşılaştırır (ç c'den, ş s'den sonra gelir).
// a önce gelirse negatif, eşitlerse 0, b önce gelirse pozitif döner.
int turkceKarsilastir(const std::string& a, const std::string& b);

} // namespace okul
