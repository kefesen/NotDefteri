#pragma once

#include <utility>

namespace okul {

// Bu dosyadaki fonksiyonlar [bas, son) aralığında çalışır ve yineleyiciden
// yalnız *it, ++it, it != son bekler. Aynı kod std::vector'de de Liste'de de çalışır.

// Seçmeli sıralama. onceMi(a, b): "a, b'den önce mi gelmeli?"
template <typename It, typename Karsilastirici>
void sirala(It bas, It son, Karsilastirici onceMi) {
    for (It i = bas; i != son; ++i) {
        It enOndeki = i;
        It j = i;
        for (++j; j != son; ++j) {
            if (onceMi(*j, *enOndeki)) {
                enOndeki = j;
            }
        }
        if (enOndeki != i) {
            std::swap(*i, *enOndeki);
        }
    }
}

// Koşulu sağlayan ilk öğenin yineleyicisini döndürür; yoksa son döner.
template <typename It, typename Kosul>
It bul(It bas, It son, Kosul kosul) {
    for (It i = bas; i != son; ++i) {
        if (kosul(*i)) {
            return i;
        }
    }
    return son;
}

// Koşulu sağlayan her öğeyi çıkışa kopyalar (ör. std::back_inserter ile).
template <typename It, typename CikisIt, typename Kosul>
CikisIt filtrele(It bas, It son, CikisIt cikis, Kosul kosul) {
    for (It i = bas; i != son; ++i) {
        if (kosul(*i)) {
            *cikis = *i;
            ++cikis;
        }
    }
    return cikis;
}

// Aralıktaki değerleri ilk değerin üstüne toplar.
template <typename It, typename T>
T topla(It bas, It son, T ilk) {
    T toplam = ilk;
    for (It i = bas; i != son; ++i) {
        toplam = toplam + *i;
    }
    return toplam;
}

} // namespace okul
