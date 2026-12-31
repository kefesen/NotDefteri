#pragma once

#include <cstddef>
#include <functional>
#include <memory>

namespace okul {

template <typename T>
struct AgacDugumu {
    T deger;
    std::unique_ptr<AgacDugumu<T>> sol;
    std::unique_ptr<AgacDugumu<T>> sag;
};

// İkili arama ağacı: her düğümde sol alt ağaç < kök <= sağ alt ağaç.
// T'den tek beklentisi operator<'tir.
template <typename T>
class AramaAgaci {
public:
    void ekle(const T& deger);
    bool ara(const T& deger) const;

    // İç sıra gezinme: değerleri küçükten büyüğe ziyaret eder.
    void inorder(const std::function<void(const T&)>& ziyaret) const;

    std::size_t sayi() const { return sayi_; }
    bool bosMu() const { return kok_ == nullptr; }

private:
    std::unique_ptr<AgacDugumu<T>> kok_;
    std::size_t sayi_ = 0;
};

template <typename T>
void agacaEkle(std::unique_ptr<AgacDugumu<T>>& dal, const T& deger) {
    if (dal == nullptr) { // taban durum: boş dal -> yeni yaprak
        dal = std::unique_ptr<AgacDugumu<T>>(new AgacDugumu<T>{deger, nullptr, nullptr});
        return;
    }
    if (deger < dal->deger) {
        agacaEkle(dal->sol, deger); // sola in
    } else {
        agacaEkle(dal->sag, deger); // sağa in
    }
}

template <typename T>
bool agactaAra(const AgacDugumu<T>* dal, const T& deger) {
    if (dal == nullptr) { // taban durum: boş dal -> yok
        return false;
    }
    if (deger < dal->deger) {
        return agactaAra(dal->sol.get(), deger);
    }
    if (dal->deger < deger) {
        return agactaAra(dal->sag.get(), deger);
    }
    return true; // ne küçük ne büyük -> eşit
}

template <typename T>
void icSira(const AgacDugumu<T>* dal, const std::function<void(const T&)>& ziyaret) {
    if (dal == nullptr) {
        return; // taban durum
    }
    icSira(dal->sol.get(), ziyaret); // önce küçükler
    ziyaret(dal->deger);             // sonra kök
    icSira(dal->sag.get(), ziyaret); // en son büyükler
}

template <typename T>
void AramaAgaci<T>::ekle(const T& deger) {
    agacaEkle(kok_, deger);
    ++sayi_;
}

template <typename T>
bool AramaAgaci<T>::ara(const T& deger) const {
    return agactaAra(kok_.get(), deger);
}

template <typename T>
void AramaAgaci<T>::inorder(const std::function<void(const T&)>& ziyaret) const {
    icSira(kok_.get(), ziyaret);
}

} // namespace okul
