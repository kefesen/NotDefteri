#pragma once

#include <stdexcept>
#include <string>

namespace okul {

// Programın bütün hatalarının ortak tabanı. Menü yalnız bunu yakalar;
// türetilmiş hataların hepsi aynı catch bloğuna düşer.
class NotDefteriHatasi : public std::runtime_error {
public:
    explicit NotDefteriHatasi(const std::string& mesaj) : std::runtime_error(mesaj) {}
};

// Puan 0-100 dışında ya da gecikme günü negatif.
class GecersizNot : public NotDefteriHatasi {
public:
    explicit GecersizNot(const std::string& mesaj)
        : NotDefteriHatasi("Geçersiz not: " + mesaj) {}
};

// Ağırlık 0-100 dışında ya da dersin toplamı 100'ü aşıyor.
class AgirlikHatasi : public NotDefteriHatasi {
public:
    explicit AgirlikHatasi(const std::string& mesaj)
        : NotDefteriHatasi("Ağırlık hatası: " + mesaj) {}
};

class OgrenciBulunamadi : public NotDefteriHatasi {
public:
    explicit OgrenciBulunamadi(const std::string& no)
        : NotDefteriHatasi("Öğrenci bulunamadı: " + no) {}
};

class DersBulunamadi : public NotDefteriHatasi {
public:
    explicit DersBulunamadi(const std::string& kod)
        : NotDefteriHatasi("Ders bulunamadı: " + kod) {}
};

// Aynı kayıt ikinci kez eklenmek istendi ya da aranan ders kaydı yok.
class KayitHatasi : public NotDefteriHatasi {
public:
    explicit KayitHatasi(const std::string& mesaj)
        : NotDefteriHatasi("Kayıt hatası: " + mesaj) {}
};

// Öğrenci ya da ders bilgisi kurala uymuyor.
class GecersizBilgi : public NotDefteriHatasi {
public:
    explicit GecersizBilgi(const std::string& mesaj)
        : NotDefteriHatasi("Geçersiz bilgi: " + mesaj) {}
};

} // namespace okul
