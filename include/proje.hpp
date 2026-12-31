#pragma once

#include "degerlendirme.hpp"

#include <string>

namespace okul {

// Proje: raporun %40'ı ile sunumun %60'ının toplamı.
class Proje : public Degerlendirme {
public:
    static constexpr double raporPayi = 0.40;
    static constexpr double sunumPayi = 0.60;

    Proje(std::string ad, double agirlik, double rapor, double sunum);

    double puan() const override { return rapor_ * raporPayi + sunum_ * sunumPayi; }
    std::string tur() const override { return "Proje"; }

private:
    double rapor_;
    double sunum_;
};

} // namespace okul
