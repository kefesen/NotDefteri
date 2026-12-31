#pragma once

#include "ders_kaydi.hpp"
#include "ogrenci.hpp"

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

namespace okul {

// Bir öğrencinin bütün ders kayıtları ve genel not ortalaması (GANO).
class Karne {
public:
    // Öğrenciye sahip olmaz, yalnız bakar; öğrenci karneden uzun yaşamalıdır.
    explicit Karne(const Ogrenci& ogrenci) : ogrenci_(&ogrenci) {}

    // Yeni ders kaydı açar ve onu döndürür. Aynı ders ikinci kez
    // eklenirse KayitHatasi fırlatır.
    DersKaydi& dersEkle(std::shared_ptr<const DersTanimi> ders);

    // Koda göre kaydı bulur; yoksa nullptr döner.
    DersKaydi* kayitBul(const std::string& dersKodu);
    const DersKaydi* kayitBul(const std::string& dersKodu) const;

    // Kredi ağırlıklı ortalama (4'lük). Ağırlığı 100'e tamamlanmamış dersler
    // katılmaz; tamamlanan ders yoksa 0 döner.
    double gano() const;
    int tamamlananDersSayisi() const;

    const Ogrenci& ogrenci() const { return *ogrenci_; }

    friend std::ostream& operator<<(std::ostream& os, const Karne& k);

private:
    const Ogrenci* ogrenci_; // gözlemci, sahiplik almaz

    // Kayıtlar unique_ptr içinde: vektör büyüse de kaydın adresi değişmez,
    // dersEkle'nin döndürdüğü referans geçerli kalır.
    std::vector<std::unique_ptr<DersKaydi>> kayitlar_;
};

} // namespace okul
