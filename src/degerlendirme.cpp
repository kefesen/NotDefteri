#include "degerlendirme.hpp"

#include "hatalar.hpp"
#include "metin.hpp"

#include <utility>

namespace okul {

Degerlendirme::Degerlendirme(std::string ad, double agirlik)
    : ad_(std::move(ad)), agirlik_(agirlik) {
    if (!(agirlik_ > 0 && agirlik_ <= 100)) {
        throw AgirlikHatasi("%" + kisaYaz(agirlik_) + " (0'dan büyük, en çok 100 olmalı)");
    }
}

double Degerlendirme::dogrulanmisPuan(double puan, const std::string& alan) {
    if (!(puan >= 0 && puan <= 100)) {
        throw GecersizNot(alan + " " + kisaYaz(puan) + " (0-100 arası olmalı)");
    }
    return puan;
}

} // namespace okul
