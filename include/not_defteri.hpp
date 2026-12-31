#pragma once

#include "arama_agaci.hpp"
#include "ders_tanimi.hpp"
#include "hash_tablosu.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"
#include "soyad_kaydi.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace okul {

// Bir öğrencinin bir dersteki sonucu (raporlarda kullanılır).
struct DersSonucu {
    const Ogrenci* ogrenci; // gözlemci
    double ortalama;
    std::string harf;
};

struct DersRaporu {
    int kayitliOgrenci = 0;    // derse kayıtlı bütün öğrenciler
    int tamamlananOgrenci = 0; // notları tamamlananlar (istatistik bunlardan)
    double ortalama = 0;
    double enYuksek = 0;
    double enDusuk = 0;
};

// Programın iş kuralları: öğrenciler, dersler, karneler ve raporlar.
// Ekrana yazmaz, klavyeden okumaz; bu yüzden testlerden de çağrılır.
class NotDefteri {
public:
    // --- Kayıt işlemleri ---
    void ogrenciEkle(const Ogrenci& ogrenci);
    std::shared_ptr<const DersTanimi> dersEkle(const std::string& kod, const std::string& ad,
                                               int kredi);
    DersKaydi& derseKaydet(const std::string& no, std::shared_ptr<const DersTanimi> ders);

    // --- Erişim (bulunamazsa hata fırlatır) ---
    const Karne& karne(const std::string& no) const; // numarayla O(1)
    DersKaydi& kayit(const std::string& no, const std::string& dersKodu);
    std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;

    const Liste<Ogrenci>& ogrenciler() const { return ogrenciler_; }
    const std::vector<std::shared_ptr<const DersTanimi>>& dersler() const { return dersler_; }

    // --- Raporlar ---
    DersRaporu dersRaporu(const std::string& dersKodu) const;
    std::vector<DersSonucu> basariSirasi(const std::string& dersKodu) const; // yüksekten düşüğe
    std::vector<DersSonucu> kalanlar(const std::string& dersKodu) const;     // FD ve FF
    std::vector<std::pair<std::string, int>> harfDagilimi(const std::string& dersKodu) const;
    std::vector<std::pair<double, std::string>> onurListesi(std::size_t n) const; // GANO, isim
    std::vector<const Ogrenci*> sinifListesi() const; // soyada göre alfabetik

    // Kodda tanımlı örnek veriyi ekler. Yalnız boş deftere yüklenir.
    void ornekVeriEkle();

private:
    std::size_t karneSirasi(const std::string& no) const;

    Liste<Ogrenci> ogrenciler_; // öğrencilerin sahibi
    std::vector<std::shared_ptr<const DersTanimi>> dersler_;
    std::vector<Karne> karneler_;
    HashTablosu<std::string, std::size_t> karneIndeksi_; // numara -> karneler_ indisi
    AramaAgaci<SoyadKaydi> soyadAgaci_;
};

} // namespace okul
