#include "metin.hpp"

#include <cmath>
#include <sstream>

namespace okul {

std::string kirp(const std::string& metin) {
    const std::string bosluklar = " \t\r\n";
    std::size_t ilk = metin.find_first_not_of(bosluklar);
    if (ilk == std::string::npos) {
        return ""; // metin tümüyle boşluk
    }
    std::size_t son = metin.find_last_not_of(bosluklar);
    return metin.substr(ilk, son - ilk + 1);
}

std::vector<std::string> harflereAyir(const std::string& metin) {
    std::vector<std::string> harfler;
    for (char c : metin) {
        // UTF-8'de bir harfin ikinci ve sonraki baytları 10xxxxxx biçimindedir.
        bool devamBayti = (static_cast<unsigned char>(c) & 0xC0) == 0x80;
        if (devamBayti && !harfler.empty()) {
            harfler.back() += c;
        } else {
            harfler.push_back(std::string(1, c));
        }
    }
    return harfler;
}

std::string hizala(const std::string& metin, std::size_t genislik) {
    std::size_t uzunluk = harflereAyir(metin).size();
    if (uzunluk >= genislik) {
        return metin + " "; // sığmadı: yine de bir boşluk bırak
    }
    return metin + std::string(genislik - uzunluk, ' ');
}

std::string ondalikYaz(double sayi, int basamak) {
    std::ostringstream akis;
    akis.setf(std::ios::fixed);
    akis.precision(basamak);
    akis << sayi;
    return akis.str();
}

std::string kisaYaz(double sayi) {
    std::ostringstream akis;
    akis << std::round(sayi * 100) / 100;
    return akis.str();
}

namespace {

// Harfin alfabedeki sırası. Harf olmayan karakterler harflerden önce gelir.
int harfSirasi(const std::string& harf) {
    static const std::vector<std::string> kucuk = {
        "a", "b", "c", "ç", "d", "e", "f", "g", "ğ", "h", "ı", "i", "j", "k", "l", "m",
        "n", "o", "ö", "p", "q", "r", "s", "ş", "t", "u", "ü", "v", "w", "x", "y", "z"};
    static const std::vector<std::string> buyuk = {
        "A", "B", "C", "Ç", "D", "E", "F", "G", "Ğ", "H", "I", "İ", "J", "K", "L", "M",
        "N", "O", "Ö", "P", "Q", "R", "S", "Ş", "T", "U", "Ü", "V", "W", "X", "Y", "Z"};
    for (std::size_t i = 0; i < kucuk.size(); ++i) {
        if (harf == kucuk[i] || harf == buyuk[i]) {
            return 1000 + static_cast<int>(i);
        }
    }
    return static_cast<int>(static_cast<unsigned char>(harf[0]));
}

} // namespace

int turkceKarsilastir(const std::string& a, const std::string& b) {
    std::vector<std::string> harflerA = harflereAyir(a);
    std::vector<std::string> harflerB = harflereAyir(b);
    for (std::size_t i = 0; i < harflerA.size() && i < harflerB.size(); ++i) {
        int fark = harfSirasi(harflerA[i]) - harfSirasi(harflerB[i]);
        if (fark != 0) {
            return fark; // ilk farklı harf sonucu belirler
        }
    }
    // Buraya kadar aynı: kısa olan önce gelir ("Ak" < "Aksoy").
    return static_cast<int>(harflerA.size()) - static_cast<int>(harflerB.size());
}

} // namespace okul
