// Testler her derleme türünde çalışsın diye NDEBUG kapatılır.
#undef NDEBUG

#include "algoritmalar.hpp"
#include "arama_agaci.hpp"
#include "degerlendirme.hpp"
#include "ders_kaydi.hpp"
#include "ders_tanimi.hpp"
#include "harf_notu.hpp"
#include "hash_tablosu.hpp"
#include "hatalar.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "metin.hpp"
#include "obek.hpp"
#include "odev.hpp"
#include "ogrenci.hpp"
#include "proje.hpp"
#include "sinav.hpp"
#include "soyad_kaydi.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <iterator>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// --- Yardımcılar ---

// double sonuçlar tam eşit çıkmayabilir; çok küçük farkı kabul eder.
bool yakin(double a, double b) {
    return std::abs(a - b) < 0.0001;
}

// Nesnenin operator<< çıktısını metin olarak verir.
template <typename T>
std::string yaz(const T& nesne) {
    std::ostringstream akis;
    akis << nesne;
    return akis.str();
}

// Verilen iş, beklenen türde hata fırlatıyor mu?
template <typename Hata, typename Is>
bool firlatirMi(Is is) {
    try {
        is();
    } catch (const Hata&) {
        return true;
    }
    return false;
}

// --- Testler ---

void testMetin() {
    assert(okul::kirp("  Ayşe \r") == "Ayşe");
    assert(okul::kirp("   ").empty());
    assert(okul::kirp("").empty());
    assert(okul::harflereAyir("çiçek").size() == 5); // 7 bayt, 5 harf
    assert(okul::hizala("Ödev", 6) == "Ödev  ");
    assert(okul::hizala("uzun metin", 4) == "uzun metin "); // sığmayan metin kesilmez
    assert(okul::ondalikYaz(82.4, 2) == "82.40");
    assert(okul::kisaYaz(40.0) == "40");
    assert(okul::kisaYaz(12.5) == "12.5");

    // Türk alfabesi: c < ç < d, ı < i, s < ş < t
    assert(okul::turkceKarsilastir("Çelik", "Demir") < 0);
    assert(okul::turkceKarsilastir("Can", "Çelik") < 0);
    assert(okul::turkceKarsilastir("can", "çan") < 0);
    assert(okul::turkceKarsilastir("Şahin", "Yılmaz") < 0);
    assert(okul::turkceKarsilastir("Işık", "İnce") < 0);
    assert(okul::turkceKarsilastir("Ak", "Aksoy") < 0);
    assert(okul::turkceKarsilastir("kaya", "KAYA") == 0);
    assert(okul::turkceKarsilastir("", "") == 0);
}

void testOgrenci() {
    okul::Ogrenci ayse("202612345", "Ayşe", "Yılmaz");
    assert(ayse.gecerliMi());

    // Geçersiz veriler
    assert(!okul::Ogrenci("12", "", "Yılmaz").gecerliMi());
    assert(!okul::Ogrenci("12345678", "Ali", "Ak").gecerliMi());   // 8 hane
    assert(!okul::Ogrenci("1234567890", "Ali", "Ak").gecerliMi()); // 10 hane
    assert(!okul::Ogrenci("20261234a", "Ali", "Ak").gecerliMi());  // harf var
    assert(!okul::Ogrenci("202612345", "   ", "Ak").gecerliMi());  // boş ad
    assert(okul::Ogrenci("12", "Ali", "Ak").ad().empty()); // geçersiz veri saklanmaz

    // Eşitlik ve sıra yalnız numaraya bağlıdır
    okul::Ogrenci ayniNumara("202612345", "Başka", "Biri");
    okul::Ogrenci sonraki("202612346", "Ali", "Ak");
    assert(ayse == ayniNumara);
    assert(ayse != sonraki);
    assert(ayse < sonraki);

    assert(yaz(ayse) == "Ayşe Yılmaz (202612345)");
}

void testDegerlendirme() {
    assert(yakin(okul::Sinav("Ara Sınav", 40, 78).puan(), 78));
    assert(yakin(okul::Odev("Lab", 20, 90, 1).puan(), 80));
    assert(yakin(okul::Odev("Lab", 20, 90, 0).puan(), 90));
    assert(yakin(okul::Odev("Lab", 20, 30, 5).puan(), 0)); // ceza 0'ın altına indirmez
    assert(yakin(okul::Proje("Dönem", 40, 85, 90).puan(), 88));

    // Sınır puanlar kabul edilir
    assert(yakin(okul::Sinav("S", 100, 0).puan(), 0));
    assert(yakin(okul::Sinav("S", 100, 100).puan(), 100));

    // Taban işaretçisi üzerinden her tür kendi kuralını uygular
    std::vector<std::unique_ptr<okul::Degerlendirme>> liste;
    liste.push_back(std::make_unique<okul::Sinav>("S", 40, 50));
    liste.push_back(std::make_unique<okul::Odev>("O", 20, 50, 2));
    liste.push_back(std::make_unique<okul::Proje>("P", 40, 50, 100));
    assert(yakin(liste[0]->puan(), 50) && liste[0]->tur() == "Sınav");
    assert(yakin(liste[1]->puan(), 30) && liste[1]->tur() == "Ödev");
    assert(yakin(liste[2]->puan(), 80) && liste[2]->tur() == "Proje");

    // Soyut taban örneklenemez, sanal yıkıcısı vardır
    static_assert(std::is_abstract_v<okul::Degerlendirme>);
    static_assert(std::has_virtual_destructor_v<okul::Degerlendirme>);
}

void testHatalar() {
    using okul::AgirlikHatasi;
    using okul::GecersizNot;
    assert(firlatirMi<GecersizNot>([] { okul::Sinav("S", 40, 101); }));
    assert(firlatirMi<GecersizNot>([] { okul::Sinav("S", 40, -1); }));
    assert(firlatirMi<GecersizNot>([] { okul::Odev("O", 20, 90, -1); }));
    assert(firlatirMi<GecersizNot>([] { okul::Proje("P", 40, 50, 120); }));
    assert(firlatirMi<AgirlikHatasi>([] { okul::Sinav("S", 0, 50); }));
    assert(firlatirMi<AgirlikHatasi>([] { okul::Sinav("S", 101, 50); }));
    // Ortak taban bütün hataları yakalar
    assert(firlatirMi<okul::NotDefteriHatasi>([] { okul::Sinav("S", 40, 101); }));
}

void testHarfNotu() {
    assert(okul::harfNotu(100) == "AA");
    assert(okul::harfNotu(90) == "AA");
    assert(okul::harfNotu(89.99) == "BA");
    assert(okul::harfNotu(82.4) == "BB");
    assert(okul::harfNotu(60) == "DD");
    assert(okul::harfNotu(50) == "FD");
    assert(okul::harfNotu(49.9) == "FF");
    assert(okul::harfNotu(0) == "FF");
    assert(okul::harfNotu(89.99999999) == "AA"); // double hatası harfi düşürmez
    assert(yakin(okul::harfKatsayisi(82.4), 3.0));
    assert(okul::kaldiMi("FD") && okul::kaldiMi("FF") && !okul::kaldiMi("DD"));
}

void testDersKaydi() {
    auto ders = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{"BILB2001", "Yazılım Geliştirme I", 5});
    okul::DersKaydi kayit(ders);

    // Boş kayıt
    assert(yakin(kayit.ortalama(), 0));
    assert(!kayit.tamamlandiMi());

    kayit += std::make_unique<okul::Sinav>("Ara Sınav", 40, 78);
    assert(yaz(kayit).find("UYARI") != std::string::npos); // toplam henüz 40
    kayit += std::make_unique<okul::Odev>("Lab Ödevleri", 20, 90, 1);
    kayit += std::make_unique<okul::Proje>("Dönem Projesi", 40, 85, 90);

    // Elle: 78*0.40 + 80*0.20 + 88*0.40 = 31.2 + 16 + 35.2 = 82.4
    assert(yakin(kayit.ortalama(), 82.4));
    assert(kayit.tamamlandiMi());
    assert(yaz(kayit).find("UYARI") == std::string::npos);

    // 100'ü aşan ekleme reddedilir ve kayıt hiç değişmez
    assert(firlatirMi<okul::AgirlikHatasi>(
        [&kayit] { kayit += std::make_unique<okul::Sinav>("Fazla", 10, 100); }));
    assert(kayit.bilesenSayisi() == 3);
    assert(yakin(kayit.ortalama(), 82.4));

    // Ders tanımı kopyalanmaz, paylaşılır
    okul::DersKaydi ikinci(ders);
    assert(&kayit.ders() == &ikinci.ders());
    assert(ders.use_count() == 3); // ders, kayit, ikinci

    assert(firlatirMi<okul::GecersizBilgi>([] { okul::DersKaydi bos(nullptr); }));
}

void testKarne() {
    okul::Ogrenci ayse("202612345", "Ayşe", "Yılmaz");
    okul::Karne karne(ayse);
    assert(yakin(karne.gano(), 0)); // ders yokken sıfıra bölme yok
    assert(karne.tamamlananDersSayisi() == 0);

    auto besKredi = std::make_shared<const okul::DersTanimi>(okul::DersTanimi{"A1", "A", 5});
    auto ucKredi = std::make_shared<const okul::DersTanimi>(okul::DersTanimi{"B1", "B", 3});
    auto yarim = std::make_shared<const okul::DersTanimi>(okul::DersTanimi{"C1", "C", 4});

    karne.dersEkle(besKredi) += std::make_unique<okul::Sinav>("Final", 100, 95); // AA = 4.0
    karne.dersEkle(ucKredi) += std::make_unique<okul::Sinav>("Final", 100, 72);  // CC = 2.0
    // Elle: (4.0*5 + 2.0*3) / 8 = 3.25
    assert(yakin(karne.gano(), 3.25));

    // Ağırlığı tamamlanmamış ders GANO'yu değiştirmez
    karne.dersEkle(yarim) += std::make_unique<okul::Sinav>("Ara Sınav", 40, 10);
    assert(yakin(karne.gano(), 3.25));
    assert(karne.tamamlananDersSayisi() == 2);

    assert(karne.kayitBul("A1") != nullptr);
    assert(karne.kayitBul("YOK") == nullptr);
    assert(firlatirMi<okul::KayitHatasi>([&] { karne.dersEkle(ucKredi); }));
}

// const listeyi gezebilmek const_iterator gerektirir.
int listeTopla(const okul::Liste<int>& liste) {
    int toplam = 0;
    for (const auto& x : liste) {
        toplam += x;
    }
    return toplam;
}

void testListe() {
    // Boş liste
    okul::Liste<int> liste;
    assert(liste.bosMu());
    assert(!(liste.begin() != liste.end()));
    assert(listeTopla(liste) == 0);

    // Tek eleman, sonra birkaç eleman: ekleme sırası korunur
    liste.ekleSona(1);
    assert(liste.boyut() == 1 && *liste.begin() == 1);
    liste.ekleSona(2);
    liste.ekleSona(3);
    int beklenen = 1;
    for (const auto& x : liste) {
        assert(x == beklenen);
        ++beklenen;
    }
    assert(beklenen == 4);

    // const olmayan yineleyici değeri değiştirebilir
    for (auto& x : liste) {
        x *= 10;
    }
    assert(listeTopla(liste) == 60);

    // ekleSona'nın verdiği adres, liste büyüse de geçerli kalır
    okul::Liste<std::string> metinler;
    const std::string& ilk = metinler.ekleSona("ilk");
    for (int i = 0; i < 100; ++i) {
        metinler.ekleSona("diğer");
    }
    assert(&ilk == &*metinler.begin());

    // Taşıma: kaynak boş ve kullanılabilir kalır
    okul::Liste<int> yeni = std::move(liste);
    assert(yeni.boyut() == 3 && listeTopla(yeni) == 60);
    assert(liste.bosMu());
    liste.ekleSona(7);
    assert(listeTopla(liste) == 7 && listeTopla(yeni) == 60);
    yeni = std::move(liste);
    assert(yeni.boyut() == 1 && listeTopla(yeni) == 7);

    // Liste kopyalanamaz
    static_assert(!std::is_copy_constructible_v<okul::Liste<int>>);

    // Çok uzun liste silinirken çağrı yığını taşmaz
    okul::Liste<int> uzun;
    for (int i = 0; i < 300000; ++i) {
        uzun.ekleSona(i);
    }
    uzun.temizle();
    assert(uzun.bosMu());
}

void testObek() {
    okul::Obek<int> obek;
    assert(obek.bosMu());
    assert(firlatirMi<std::out_of_range>([&obek] { obek.enBuyukCikar(); }));

    for (int x : {10, 30, 20, 50, 40, 15, 50}) {
        obek.ekle(x);
    }
    std::vector<int> cikan;
    while (!obek.bosMu()) {
        cikan.push_back(obek.enBuyukCikar());
    }
    assert((cikan == std::vector<int>{50, 50, 40, 30, 20, 15, 10}));
}

void testAramaAgaci() {
    okul::AramaAgaci<int> agac;
    assert(agac.bosMu() && !agac.ara(5));
    for (int x : {50, 30, 70, 20, 40, 60, 80}) {
        agac.ekle(x);
    }
    assert(agac.sayi() == 7);
    assert(agac.ara(40) && !agac.ara(55));
    std::vector<int> sirali;
    agac.inorder([&sirali](const int& x) { sirali.push_back(x); });
    assert((sirali == std::vector<int>{20, 30, 40, 50, 60, 70, 80}));

    // Soyad sırası; Ogrenci'nin numara sırasını etkilemez
    okul::Ogrenci kaya("100000001", "Ali", "Kaya");
    okul::Ogrenci celik("100000002", "Ali", "Çelik");
    okul::Ogrenci celik2("100000003", "Veli", "Çelik");
    assert(okul::SoyadKaydi{&celik} < okul::SoyadKaydi{&kaya});
    assert(okul::SoyadKaydi{&celik} < okul::SoyadKaydi{&celik2}); // soyad eşit: ada bakılır
    assert(kaya < celik);                                        // numara sırası
}

void testHashTablosu() {
    okul::HashTablosu<std::string, int> tablo;
    assert(tablo.bul("yok") == nullptr);
    for (int i = 1; i <= 6; ++i) {
        tablo.ekle("k" + std::to_string(i), i);
    }
    assert(tablo.kovaSayisi() == 8); // 6/8 = 0.75, eşik aşılmadı
    tablo.ekle("k7", 7);
    assert(tablo.kovaSayisi() == 16); // 7/8 > 0.75, tablo büyüdü
    for (int i = 1; i <= 7; ++i) {
        const int* deger = tablo.bul("k" + std::to_string(i));
        assert(deger != nullptr && *deger == i); // büyümeden sonra hepsi bulunuyor
    }
    tablo.ekle("k1", 100); // var olan anahtar güncellenir
    assert(*tablo.bul("k1") == 100 && tablo.boyut() == 7);
}

void testAlgoritmalar() {
    std::vector<int> v{5, 2, 9, 1, 7};
    okul::sirala(v.begin(), v.end(), [](int a, int b) { return a < b; });
    assert((v == std::vector<int>{1, 2, 5, 7, 9}));
    okul::sirala(v.begin(), v.end(), [](int a, int b) { return a > b; });
    assert((v == std::vector<int>{9, 7, 5, 2, 1}));

    auto cift = okul::bul(v.begin(), v.end(), [](int x) { return x % 2 == 0; });
    assert(cift != v.end() && *cift == 2);
    assert(okul::bul(v.begin(), v.end(), [](int x) { return x > 100; }) == v.end());

    std::vector<int> buyukler;
    okul::filtrele(v.begin(), v.end(), std::back_inserter(buyukler), [](int x) { return x > 4; });
    assert((buyukler == std::vector<int>{9, 7, 5}));
    assert(okul::topla(v.begin(), v.end(), 0) == 24);

    // Boş aralık
    std::vector<int> bos;
    okul::sirala(bos.begin(), bos.end(), [](int a, int b) { return a < b; });
    assert(okul::topla(bos.begin(), bos.end(), 0) == 0);

    // Aynı fonksiyonlar kendi listemizle de çalışır
    okul::Liste<int> liste;
    for (int x : {3, 1, 2}) {
        liste.ekleSona(x);
    }
    okul::sirala(liste.begin(), liste.end(), [](int a, int b) { return a < b; });
    assert(*liste.begin() == 1);
    assert(okul::topla(liste.begin(), liste.end(), 0) == 6);
}

int main() {
    testMetin();
    testOgrenci();
    testDegerlendirme();
    testHatalar();
    testHarfNotu();
    testDersKaydi();
    testKarne();
    testListe();
    testObek();
    testAramaAgaci();
    testHashTablosu();
    testAlgoritmalar();
    std::cout << "Tüm testler geçti\n";
    return 0;
}
