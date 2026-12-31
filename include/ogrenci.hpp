#pragma once

#include <compare>
#include <iosfwd>
#include <string>

namespace okul {

// Bir öğrenci: numara, ad, soyad. Kurucudan sonra değiştirilemez.
class Ogrenci {
public:
    // Geçersiz veri kabul edilmez: üç alan da boş kalır, gecerliMi() false döner.
    Ogrenci(const std::string& no, const std::string& ad, const std::string& soyad);

    const std::string& no() const { return no_; }
    const std::string& ad() const { return ad_; }
    const std::string& soyad() const { return soyad_; }
    bool gecerliMi() const { return !no_.empty(); }

    // İki öğrencinin aynı olması yalnız numaraya bağlıdır. "= default" ad ve
    // soyadı da karşılaştıracağı için bu iki operatör elle yazıldı.
    bool operator==(const Ogrenci& o) const { return no_ == o.no_; }
    auto operator<=>(const Ogrenci& o) const { return no_ <=> o.no_; }

    friend std::ostream& operator<<(std::ostream& os, const Ogrenci& o);

private:
    static bool numaraGecerliMi(const std::string& no); // tam 9 rakam

    std::string no_;
    std::string ad_;
    std::string soyad_;
};

} // namespace okul
