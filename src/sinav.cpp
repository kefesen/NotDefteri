#include "sinav.hpp"

#include <utility>

namespace okul {

Sinav::Sinav(std::string ad, double agirlik, double ham)
    : Degerlendirme(std::move(ad), agirlik), ham_(dogrulanmisPuan(ham, "sınav puanı")) {}

} // namespace okul
