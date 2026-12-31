#pragma once

#include "degerlendirme.hpp"
#include "ders_tanimi.hpp"

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <vector>

namespace okul {

// Bir öğrencinin bir derse kaydı. Ders tanımını paylaşır (shared_ptr),
// değerlendirmelerin ise tek sahibidir (unique_ptr).
class DersKaydi {
public:
    explicit DersKaydi(std::shared_ptr<const DersTanimi> ders);

    // Değerlendirme ekler; sahiplik kayda geçer. Toplam ağırlık 100'ü
    // aşacaksa AgirlikHatasi fırlatır ve kayıt hiç değişmez.
    DersKaydi& operator+=(std::unique_ptr<Degerlendirme> d);

    double ortalama() const;       // ağırlıklı ortalama
    double agirlikToplami() const; // 100 olmalı
    double kalanAgirlik() const;   // 100'e kadar eklenebilecek pay
    bool tamamlandiMi() const;     // ağırlık toplamı 100 mü?

    const DersTanimi& ders() const { return *ders_; }
    std::size_t bilesenSayisi() const { return bilesenler_.size(); }

    friend std::ostream& operator<<(std::ostream& os, const DersKaydi& k);

private:
    std::shared_ptr<const DersTanimi> ders_;
    std::vector<std::unique_ptr<Degerlendirme>> bilesenler_;
};

} // namespace okul
