#include "karne.hpp"

#include "harf_notu.hpp"
#include "hatalar.hpp"
#include "metin.hpp"

#include <ostream>
#include <utility>

namespace okul {

DersKaydi& Karne::dersEkle(std::shared_ptr<const DersTanimi> ders) {
    auto yeni = std::make_unique<DersKaydi>(std::move(ders));
    if (kayitBul(yeni->ders().kod) != nullptr) {
        throw KayitHatasi("öğrenci " + yeni->ders().kod + " dersine zaten kayıtlı");
    }
    kayitlar_.push_back(std::move(yeni));
    return *kayitlar_.back();
}

DersKaydi* Karne::kayitBul(const std::string& dersKodu) {
    for (const auto& kayit : kayitlar_) {
        if (kayit->ders().kod == dersKodu) {
            return kayit.get();
        }
    }
    return nullptr;
}

const DersKaydi* Karne::kayitBul(const std::string& dersKodu) const {
    for (const auto& kayit : kayitlar_) {
        if (kayit->ders().kod == dersKodu) {
            return kayit.get();
        }
    }
    return nullptr;
}

double Karne::gano() const {
    double puanToplami = 0;
    int krediToplami = 0;
    for (const auto& kayit : kayitlar_) {
        if (kayit->tamamlandiMi()) {
            puanToplami += harfKatsayisi(kayit->ortalama()) * kayit->ders().kredi;
            krediToplami += kayit->ders().kredi;
        }
    }
    if (krediToplami == 0) {
        return 0; // sıfıra bölmeyi önler
    }
    return puanToplami / krediToplami;
}

int Karne::tamamlananDersSayisi() const {
    int sayi = 0;
    for (const auto& kayit : kayitlar_) {
        if (kayit->tamamlandiMi()) {
            ++sayi;
        }
    }
    return sayi;
}

std::ostream& operator<<(std::ostream& os, const Karne& k) {
    os << "--- Karne: " << *k.ogrenci_ << " ---\n";
    if (k.kayitlar_.empty()) {
        return os << "Kayıtlı ders yok.\n";
    }
    for (const auto& kayit : k.kayitlar_) {
        os << *kayit;
    }
    if (k.tamamlananDersSayisi() == 0) {
        return os << "GANO: - (notları tamamlanan ders yok)\n";
    }
    return os << "GANO: " << ondalikYaz(k.gano(), 2) << '\n';
}

} // namespace okul
