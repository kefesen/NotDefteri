#pragma once

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace okul {

// Ayrık zincirlemeli hash tablosu: anahtardan değere ortalama O(1) erişim.
template <typename K, typename V>
class HashTablosu {
public:
    HashTablosu() : kovalar_(8) {}

    // Anahtar zaten varsa değerini günceller, yoksa yeni çift ekler.
    void ekle(const K& anahtar, const V& deger);

    // Değere işaretçi döndürür; anahtar yoksa nullptr.
    const V* bul(const K& anahtar) const;

    std::size_t boyut() const { return boyut_; }
    std::size_t kovaSayisi() const { return kovalar_.size(); }
    double yukFaktoru() const;

private:
    std::size_t kovaIndisi(const K& anahtar) const {
        return std::hash<K>{}(anahtar) % kovalar_.size();
    }
    void yenidenBoyutlandir();

    std::vector<std::vector<std::pair<K, V>>> kovalar_;
    std::size_t boyut_ = 0;
};

template <typename K, typename V>
void HashTablosu<K, V>::ekle(const K& anahtar, const V& deger) {
    for (auto& cift : kovalar_[kovaIndisi(anahtar)]) {
        if (cift.first == anahtar) {
            cift.second = deger; // anahtar zaten var: güncelle
            return;
        }
    }
    kovalar_[kovaIndisi(anahtar)].push_back({anahtar, deger});
    ++boyut_;
    if (yukFaktoru() > 0.75) {
        yenidenBoyutlandir();
    }
}

template <typename K, typename V>
const V* HashTablosu<K, V>::bul(const K& anahtar) const {
    for (const auto& cift : kovalar_[kovaIndisi(anahtar)]) {
        if (cift.first == anahtar) {
            return &cift.second;
        }
    }
    return nullptr;
}

template <typename K, typename V>
double HashTablosu<K, V>::yukFaktoru() const {
    return static_cast<double>(boyut_) / static_cast<double>(kovalar_.size());
}

template <typename K, typename V>
void HashTablosu<K, V>::yenidenBoyutlandir() {
    // Kova sayısı değişince "hash % kova sayısı" da değişir; bu yüzden
    // her çiftin yeri yeniden hesaplanır.
    std::vector<std::vector<std::pair<K, V>>> yeni(kovalar_.size() * 2);
    for (const auto& kova : kovalar_) {
        for (const auto& cift : kova) {
            yeni[std::hash<K>{}(cift.first) % yeni.size()].push_back(cift);
        }
    }
    kovalar_ = std::move(yeni);
}

} // namespace okul
