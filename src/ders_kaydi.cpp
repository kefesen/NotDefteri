#include "ders_kaydi.hpp"

#include "harf_notu.hpp"
#include "hatalar.hpp"
#include "metin.hpp"

#include <algorithm>
#include <cmath>
#include <ostream>
#include <utility>

namespace okul {

namespace {
// double toplamında oluşabilecek çok küçük farklar için pay.
constexpr double agirlikPayi = 0.001;
} // namespace

DersKaydi::DersKaydi(std::shared_ptr<const DersTanimi> ders) : ders_(std::move(ders)) {
    if (ders_ == nullptr) {
        throw GecersizBilgi("ders tanımı olmadan kayıt açılamaz");
    }
}

DersKaydi& DersKaydi::operator+=(std::unique_ptr<Degerlendirme> d) {
    if (d == nullptr) {
        throw GecersizBilgi("boş değerlendirme eklenemez");
    }
    // Önce denetle, sonra değiştir: hata olursa kayıt eski hâlinde kalır.
    double yeniToplam = agirlikToplami() + d->agirlik();
    if (yeniToplam > 100 + agirlikPayi) {
        throw AgirlikHatasi("toplam %" + kisaYaz(yeniToplam) + " olurdu, kalan pay %" +
                            kisaYaz(kalanAgirlik()));
    }
    bilesenler_.push_back(std::move(d)); // sahiplik kaba geçer
    return *this;
}

double DersKaydi::ortalama() const {
    double toplam = 0;
    for (const auto& d : bilesenler_) {
        toplam += d->puan() * d->agirlik() / 100.0; // sanal çağrı
    }
    return toplam;
}

double DersKaydi::agirlikToplami() const {
    double toplam = 0;
    for (const auto& d : bilesenler_) {
        toplam += d->agirlik();
    }
    return toplam;
}

double DersKaydi::kalanAgirlik() const {
    return std::max(0.0, 100 - agirlikToplami());
}

bool DersKaydi::tamamlandiMi() const {
    return std::abs(agirlikToplami() - 100) <= agirlikPayi;
}

std::ostream& operator<<(std::ostream& os, const DersKaydi& k) {
    os << k.ders_->kod << ' ' << k.ders_->ad << " (" << k.ders_->kredi << " kredi)\n";
    for (const auto& d : k.bilesenler_) {
        os << "  " << hizala(d->tur(), 7) << hizala(d->ad(), 17)
           << hizala("%" + kisaYaz(d->agirlik()), 6) << ondalikYaz(d->puan(), 1);
        if (!d->detay().empty()) {
            os << "  " << d->detay();
        }
        os << '\n';
    }
    os << "  Ortalama: " << ondalikYaz(k.ortalama(), 1) << "   Harf: " << harfNotu(k.ortalama())
       << '\n';
    if (!k.tamamlandiMi()) {
        os << "  UYARI: ağırlık toplamı %" << kisaYaz(k.agirlikToplami())
           << ", 100 olmalı. Not kesin değil, GANO'ya katılmaz.\n";
    }
    return os;
}

} // namespace okul
