#pragma once

#include <string>

namespace okul {

// Soyut taban: her değerlendirmenin adı ve ağırlığı vardır,
// puanın nasıl hesaplandığını ise her tür kendisi belirler.
class Degerlendirme {
public:
    // Ağırlık yüzdedir (40 = %40). 0-100 dışındaysa AgirlikHatasi fırlatır.
    Degerlendirme(std::string ad, double agirlik);

    // Sanal yıkıcı: unique_ptr<Degerlendirme> silinirken doğru yıkıcı çalışır.
    virtual ~Degerlendirme() = default;

    // Kopyalama kapalı: taban türüyle kopyalamak nesneyi dilimlerdi.
    Degerlendirme(const Degerlendirme&) = delete;
    Degerlendirme& operator=(const Degerlendirme&) = delete;

    virtual double puan() const = 0; // 0-100 arası
    virtual std::string tur() const = 0;
    virtual std::string detay() const { return ""; } // karnede ek açıklama

    const std::string& ad() const { return ad_; }
    double agirlik() const { return agirlik_; }

protected:
    // Puan 0-100 arasındaysa aynen döndürür, değilse GecersizNot fırlatır.
    static double dogrulanmisPuan(double puan, const std::string& alan);

private:
    std::string ad_;
    double agirlik_;
};

} // namespace okul
