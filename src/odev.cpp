#include "odev.hpp"

#include "hatalar.hpp"
#include "metin.hpp"

#include <utility>

namespace okul {

Odev::Odev(std::string ad, double agirlik, double ham, int gecikmeGun)
    : Degerlendirme(std::move(ad), agirlik),
      ham_(dogrulanmisPuan(ham, "ödev puanı")),
      gecikmeGun_(gecikmeGun) {
    if (gecikmeGun_ < 0) {
        throw GecersizNot("gecikme günü negatif olamaz");
    }
}

double Odev::puan() const {
    double p = ham_ - gunlukCeza * gecikmeGun_;
    return p < 0 ? 0 : p;
}

std::string Odev::detay() const {
    if (gecikmeGun_ == 0) {
        return "";
    }
    return "(ham " + kisaYaz(ham_) + ", " + std::to_string(gecikmeGun_) + " gün gecikme)";
}

} // namespace okul
