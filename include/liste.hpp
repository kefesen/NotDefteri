#pragma once

#include <cstddef>
#include <memory>
#include <utility>

namespace okul {

// Zincirin bir halkası: değer ve bir sonraki düğümün sahipliği.
template <typename T>
struct Dugum {
    T deger;
    std::unique_ptr<Dugum<T>> sonraki;
};

// Yineleyici: listede bir konumu gösterir. *it değeri verir, ++it ilerler.
template <typename T>
class ListeYineleyici {
public:
    explicit ListeYineleyici(Dugum<T>* dugum) : dugum_(dugum) {}

    T& operator*() const { return dugum_->deger; }
    ListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }
    bool operator!=(const ListeYineleyici& d) const { return dugum_ != d.dugum_; }

private:
    Dugum<T>* dugum_; // gözlemci, sahiplik almaz
};

// Salt-okur yineleyici: const bir liste gezilirken kullanılır.
template <typename T>
class ListeConstYineleyici {
public:
    explicit ListeConstYineleyici(const Dugum<T>* dugum) : dugum_(dugum) {}

    const T& operator*() const { return dugum_->deger; }
    ListeConstYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }
    bool operator!=(const ListeConstYineleyici& d) const { return dugum_ != d.dugum_; }

private:
    const Dugum<T>* dugum_; // gözlemci, sahiplik almaz
};

// Tek bağlı liste. Baştaki unique_ptr bütün zincirin sahibidir;
// son_ yalnız son düğüme bakar ve sona eklemeyi O(1) yapar.
template <typename T>
class Liste {
public:
    using iterator = ListeYineleyici<T>;
    using const_iterator = ListeConstYineleyici<T>;

    Liste() = default;
    ~Liste() { temizle(); }

    // Listenin kopyası olmaz; taşınabilir.
    Liste(const Liste&) = delete;
    Liste& operator=(const Liste&) = delete;
    Liste(Liste&& diger) noexcept;
    Liste& operator=(Liste&& diger) noexcept;

    // Değeri sona ekler ve listedeki yerine referans döndürür.
    T& ekleSona(T deger);
    void temizle();

    std::size_t boyut() const { return boyut_; }
    bool bosMu() const { return boyut_ == 0; }

    iterator begin() { return iterator(bas_.get()); }
    iterator end() { return iterator(nullptr); } // son elemandan sonrası
    const_iterator begin() const { return const_iterator(bas_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }

private:
    std::unique_ptr<Dugum<T>> bas_;
    Dugum<T>* son_ = nullptr; // gözlemci
    std::size_t boyut_ = 0;
};

template <typename T>
Liste<T>::Liste(Liste&& diger) noexcept
    : bas_(std::move(diger.bas_)),
      son_(std::exchange(diger.son_, nullptr)),
      boyut_(std::exchange(diger.boyut_, 0)) {}

template <typename T>
Liste<T>& Liste<T>::operator=(Liste&& diger) noexcept {
    if (this != &diger) {
        temizle();
        bas_ = std::move(diger.bas_);
        son_ = std::exchange(diger.son_, nullptr);
        boyut_ = std::exchange(diger.boyut_, 0);
    }
    return *this;
}

template <typename T>
T& Liste<T>::ekleSona(T deger) {
    std::unique_ptr<Dugum<T>> yeniDugum(new Dugum<T>{std::move(deger), nullptr});
    Dugum<T>* ham = yeniDugum.get(); // taşımadan ÖNCE al: taşınmış unique_ptr boştur
    if (bas_ == nullptr) {
        bas_ = std::move(yeniDugum); // ilk eleman
    } else {
        son_->sonraki = std::move(yeniDugum);
    }
    son_ = ham;
    ++boyut_;
    return ham->deger;
}

template <typename T>
void Liste<T>::temizle() {
    // Düğümler tek tek bırakılır. Zinciri kendi hâline bıraksaydık her düğüm
    // bir sonrakini iç içe silerdi ve çok uzun listede çağrı yığını taşardı.
    while (bas_ != nullptr) {
        bas_ = std::move(bas_->sonraki);
    }
    son_ = nullptr;
    boyut_ = 0;
}

} // namespace okul
