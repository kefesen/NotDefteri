#pragma once

#include "degerlendirme.hpp"

#include <string>

namespace okul {

// Ödev: geciken her gün için puan kırılır, puan 0'ın altına inmez.
class Odev : public Degerlendirme {
public:
    static constexpr double gunlukCeza = 10.0;

    Odev(std::string ad, double agirlik, double ham, int gecikmeGun);

    double puan() const override;
    std::string tur() const override { return "Ödev"; }
    std::string detay() const override;

private:
    double ham_;
    int gecikmeGun_;
};

} // namespace okul
