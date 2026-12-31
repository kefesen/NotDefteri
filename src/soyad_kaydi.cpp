#include "soyad_kaydi.hpp"

#include "metin.hpp"

namespace okul {

bool operator<(const SoyadKaydi& a, const SoyadKaydi& b) {
    int fark = turkceKarsilastir(a.ogrenci->soyad(), b.ogrenci->soyad());
    if (fark == 0) {
        fark = turkceKarsilastir(a.ogrenci->ad(), b.ogrenci->ad());
    }
    if (fark == 0) {
        return a.ogrenci->no() < b.ogrenci->no();
    }
    return fark < 0;
}

} // namespace okul
