#include "not_defteri.hpp"

#include <iostream>

// Adım 8 denemesi: örnek veriyi yükleyip bir karne yazdırmak.
int main() {
    okul::NotDefteri defter;
    defter.ornekVeriEkle();
    std::cout << defter.karne("202612345");
    std::cout << "Sınıf listesi:\n";
    for (const okul::Ogrenci* o : defter.sinifListesi()) {
        std::cout << "  " << *o << '\n';
    }
    return 0;
}
