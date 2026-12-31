#include "not_defteri.hpp"

#include "algoritmalar.hpp"
#include "harf_notu.hpp"
#include "hatalar.hpp"
#include "metin.hpp"
#include "obek.hpp"
#include "odev.hpp"
#include "proje.hpp"
#include "sinav.hpp"

#include <iterator>
#include <sstream>

namespace okul {

// --- Kayıt işlemleri ---

void NotDefteri::ogrenciEkle(const Ogrenci& ogrenci) {
    if (!ogrenci.gecerliMi()) {
        throw GecersizBilgi("numara 9 rakam olmalı, ad ve soyad boş olmamalı");
    }
    if (karneIndeksi_.bul(ogrenci.no()) != nullptr) {
        throw KayitHatasi(ogrenci.no() + " numaralı öğrenci zaten var");
    }
    // Listedeki öğrencinin adresi sabittir; karne ve ağaç ona bakar.
    const Ogrenci& eklenen = ogrenciler_.ekleSona(ogrenci);
    karneler_.push_back(Karne(eklenen));
    karneIndeksi_.ekle(eklenen.no(), karneler_.size() - 1);
    soyadAgaci_.ekle(SoyadKaydi{&eklenen});
}

std::shared_ptr<const DersTanimi> NotDefteri::dersEkle(const std::string& kod,
                                                       const std::string& ad, int kredi) {
    auto ders = std::make_shared<const DersTanimi>(DersTanimi{kirp(kod), kirp(ad), kredi});
    if (!ders->gecerliMi()) {
        throw GecersizBilgi("ders kodu ve adı boş olmamalı, kredi 1-30 arası olmalı");
    }
    for (const auto& d : dersler_) {
        if (d->kod == ders->kod) {
            throw KayitHatasi(ders->kod + " kodlu ders zaten var");
        }
    }
    dersler_.push_back(ders);
    return ders;
}

DersKaydi& NotDefteri::derseKaydet(const std::string& no,
                                   std::shared_ptr<const DersTanimi> ders) {
    return karneler_[karneSirasi(no)].dersEkle(std::move(ders));
}

// --- Erişim ---

std::size_t NotDefteri::karneSirasi(const std::string& no) const {
    const std::size_t* sira = karneIndeksi_.bul(no);
    if (sira == nullptr) {
        throw OgrenciBulunamadi(no);
    }
    return *sira;
}

const Karne& NotDefteri::karne(const std::string& no) const {
    return karneler_[karneSirasi(no)];
}

DersKaydi& NotDefteri::kayit(const std::string& no, const std::string& dersKodu) {
    Karne& k = karneler_[karneSirasi(no)]; // öğrenci yoksa hata
    dersBul(dersKodu);                     // ders yoksa hata
    DersKaydi* bulunan = k.kayitBul(dersKodu);
    if (bulunan == nullptr) {
        throw KayitHatasi(no + " numaralı öğrenci " + dersKodu + " dersine kayıtlı değil");
    }
    return *bulunan;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& kod) const {
    auto it = bul(dersler_.begin(), dersler_.end(),
                  [&kod](const std::shared_ptr<const DersTanimi>& d) { return d->kod == kod; });
    if (it == dersler_.end()) {
        throw DersBulunamadi(kod);
    }
    return *it;
}

// --- Raporlar ---

std::vector<DersSonucu> NotDefteri::basariSirasi(const std::string& dersKodu) const {
    dersBul(dersKodu); // ders yoksa burada hata fırlar
    std::vector<DersSonucu> sonuclar;
    for (const auto& k : karneler_) {
        const DersKaydi* bulunan = k.kayitBul(dersKodu);
        if (bulunan != nullptr && bulunan->tamamlandiMi()) {
            double ortalama = bulunan->ortalama();
            sonuclar.push_back({&k.ogrenci(), ortalama, harfNotu(ortalama)});
        }
    }
    sirala(sonuclar.begin(), sonuclar.end(), [](const DersSonucu& a, const DersSonucu& b) {
        return a.ortalama > b.ortalama; // yüksek olan önce
    });
    return sonuclar;
}

DersRaporu NotDefteri::dersRaporu(const std::string& dersKodu) const {
    std::vector<DersSonucu> sonuclar = basariSirasi(dersKodu);
    DersRaporu rapor;
    for (const auto& k : karneler_) {
        if (k.kayitBul(dersKodu) != nullptr) {
            ++rapor.kayitliOgrenci;
        }
    }
    if (sonuclar.empty()) {
        return rapor; // sıfıra bölmeyi önler
    }
    std::vector<double> ortalamalar;
    for (const auto& s : sonuclar) {
        ortalamalar.push_back(s.ortalama);
    }
    rapor.tamamlananOgrenci = static_cast<int>(sonuclar.size());
    rapor.ortalama =
        topla(ortalamalar.begin(), ortalamalar.end(), 0.0) / rapor.tamamlananOgrenci;
    rapor.enYuksek = ortalamalar.front(); // liste yüksekten düşüğe sıralı
    rapor.enDusuk = ortalamalar.back();
    return rapor;
}

std::vector<DersSonucu> NotDefteri::kalanlar(const std::string& dersKodu) const {
    std::vector<DersSonucu> sonuclar = basariSirasi(dersKodu);
    std::vector<DersSonucu> kalan;
    filtrele(sonuclar.begin(), sonuclar.end(), std::back_inserter(kalan),
             [](const DersSonucu& s) { return kaldiMi(s.harf); });
    return kalan;
}

std::vector<std::pair<std::string, int>> NotDefteri::harfDagilimi(
    const std::string& dersKodu) const {
    std::vector<DersSonucu> sonuclar = basariSirasi(dersKodu);
    std::vector<std::pair<std::string, int>> dagilim;
    for (const auto& aralik : harfTablosu()) {
        std::vector<DersSonucu> buHarf;
        filtrele(sonuclar.begin(), sonuclar.end(), std::back_inserter(buHarf),
                 [&aralik](const DersSonucu& s) { return s.harf == aralik.harf; });
        dagilim.push_back({aralik.harf, static_cast<int>(buHarf.size())});
    }
    return dagilim;
}

std::vector<std::pair<double, std::string>> NotDefteri::onurListesi(std::size_t n) const {
    // pair önce first'e (GANO) göre karşılaştırılır; öbek en yüksek GANO'yu verir.
    Obek<std::pair<double, std::string>> obek;
    for (const auto& k : karneler_) {
        if (k.tamamlananDersSayisi() > 0) {
            std::ostringstream isim;
            isim << k.ogrenci();
            obek.ekle({k.gano(), isim.str()});
        }
    }
    std::vector<std::pair<double, std::string>> liste;
    while (!obek.bosMu() && liste.size() < n) {
        liste.push_back(obek.enBuyukCikar());
    }
    return liste;
}

std::vector<const Ogrenci*> NotDefteri::sinifListesi() const {
    std::vector<const Ogrenci*> liste;
    soyadAgaci_.inorder([&liste](const SoyadKaydi& k) { liste.push_back(k.ogrenci); });
    return liste;
}

// --- Örnek veri ---

void NotDefteri::ornekVeriEkle() {
    if (!ogrenciler_.bosMu() || !dersler_.empty()) {
        throw KayitHatasi("örnek veri yalnız boş deftere yüklenir");
    }
    auto yg = dersEkle("BILB2001", "Yazılım Geliştirme I", 5);
    auto mat = dersEkle("MAT101", "Matematik I", 6);
    auto fiz = dersEkle("FIZ101", "Fizik I", 4);

    ogrenciEkle(Ogrenci("202612345", "Ayşe", "Yılmaz"));
    ogrenciEkle(Ogrenci("202612346", "Mehmet", "Kaya"));
    ogrenciEkle(Ogrenci("202612347", "Elif", "Çelik"));
    ogrenciEkle(Ogrenci("202612348", "Can", "Şahin"));
    ogrenciEkle(Ogrenci("202612349", "Zeynep", "Arslan"));

    DersKaydi& ayseYg = derseKaydet("202612345", yg);
    ayseYg += std::make_unique<Sinav>("Ara Sınav", 40, 78);
    ayseYg += std::make_unique<Odev>("Lab Ödevleri", 20, 90, 1);
    ayseYg += std::make_unique<Proje>("Dönem Projesi", 40, 85, 90);

    DersKaydi& mehmetYg = derseKaydet("202612346", yg);
    mehmetYg += std::make_unique<Sinav>("Ara Sınav", 40, 55);
    mehmetYg += std::make_unique<Odev>("Lab Ödevleri", 20, 70, 3);
    mehmetYg += std::make_unique<Proje>("Dönem Projesi", 40, 50, 60);
    DersKaydi& mehmetMat = derseKaydet("202612346", mat);
    mehmetMat += std::make_unique<Sinav>("Ara Sınav", 40, 62);
    mehmetMat += std::make_unique<Sinav>("Final", 60, 71);

    DersKaydi& elifYg = derseKaydet("202612347", yg);
    elifYg += std::make_unique<Sinav>("Ara Sınav", 40, 95);
    elifYg += std::make_unique<Odev>("Lab Ödevleri", 20, 100, 0);
    elifYg += std::make_unique<Proje>("Dönem Projesi", 40, 90, 94);
    DersKaydi& elifMat = derseKaydet("202612347", mat);
    elifMat += std::make_unique<Sinav>("Ara Sınav", 40, 88);
    elifMat += std::make_unique<Sinav>("Final", 60, 91);

    DersKaydi& canYg = derseKaydet("202612348", yg);
    canYg += std::make_unique<Sinav>("Ara Sınav", 40, 72);
    canYg += std::make_unique<Odev>("Lab Ödevleri", 20, 85, 0);
    canYg += std::make_unique<Proje>("Dönem Projesi", 40, 78, 80);
    DersKaydi& canFiz = derseKaydet("202612348", fiz);
    canFiz += std::make_unique<Sinav>("Ara Sınav", 40, 66); // final girilmedi: uyarı verir

    DersKaydi& zeynepYg = derseKaydet("202612349", yg);
    zeynepYg += std::make_unique<Sinav>("Ara Sınav", 40, 30);
    zeynepYg += std::make_unique<Odev>("Lab Ödevleri", 20, 60, 2);
    zeynepYg += std::make_unique<Proje>("Dönem Projesi", 40, 35, 45);
    DersKaydi& zeynepMat = derseKaydet("202612349", mat);
    zeynepMat += std::make_unique<Sinav>("Ara Sınav", 40, 90);
    zeynepMat += std::make_unique<Sinav>("Final", 60, 96);
}

} // namespace okul
