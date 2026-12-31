#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace okul {

// Max-öbek: en büyük eleman hep köktedir (veri_[0]).
// Ağaç düz bir dizide durur; komşular indis hesabıyla bulunur.
template <typename T>
class Obek {
public:
    void ekle(const T& deger);  // O(log n)
    T enBuyukCikar();           // O(log n); boşsa std::out_of_range
    const T& enBuyuk() const;   // O(1); boşsa std::out_of_range

    std::size_t boyut() const { return veri_.size(); }
    bool bosMu() const { return veri_.empty(); }

private:
    static std::size_t ebeveyn(std::size_t i) { return (i - 1) / 2; }
    static std::size_t sol(std::size_t i) { return 2 * i + 1; }
    static std::size_t sag(std::size_t i) { return 2 * i + 2; }
    void asagiSiz(std::size_t i);

    std::vector<T> veri_;
};

template <typename T>
void Obek<T>::ekle(const T& deger) {
    veri_.push_back(deger);
    std::size_t i = veri_.size() - 1;
    while (i > 0 && veri_[ebeveyn(i)] < veri_[i]) { // yukarı sızma
        std::swap(veri_[ebeveyn(i)], veri_[i]);
        i = ebeveyn(i);
    }
}

template <typename T>
void Obek<T>::asagiSiz(std::size_t i) {
    std::size_t buyuk = i;
    if (sol(i) < veri_.size() && veri_[buyuk] < veri_[sol(i)]) {
        buyuk = sol(i);
    }
    if (sag(i) < veri_.size() && veri_[buyuk] < veri_[sag(i)]) {
        buyuk = sag(i);
    }
    if (buyuk != i) { // taban durum değilse: yer değiştir, devam et
        std::swap(veri_[i], veri_[buyuk]);
        asagiSiz(buyuk);
    }
}

template <typename T>
T Obek<T>::enBuyukCikar() {
    T sonuc = enBuyuk(); // boşsa burada hata fırlar
    veri_[0] = veri_.back();
    veri_.pop_back();
    if (!veri_.empty()) {
        asagiSiz(0);
    }
    return sonuc;
}

template <typename T>
const T& Obek<T>::enBuyuk() const {
    if (veri_.empty()) {
        throw std::out_of_range("Öbek boş");
    }
    return veri_[0];
}

} // namespace okul
