#pragma once

#include "ogrenci.hpp"

namespace okul {

// Arama ağacına konan küçük kayıt: öğrenciye bakar, onu kopyalamaz.
//
// Ogrenci'nin kendi karşılaştırması numaraya göredir. Aynı sınıfa bir de
// soyada göre < yazsaydık "a < b" iki ayrı anlama gelirdi. Bu yüzden soyad
// sırası Ogrenci'ye dokunmadan bu kaydın serbest operator<'ında durur.
struct SoyadKaydi {
    const Ogrenci* ogrenci; // gözlemci
};

// Soyad, eşitse ad, o da eşitse numara (Türk alfabesine göre).
bool operator<(const SoyadKaydi& a, const SoyadKaydi& b);

} // namespace okul
