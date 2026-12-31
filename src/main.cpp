#include "liste.hpp"
#include "ogrenci.hpp"

#include <iostream>

// Adım 5 denemesi: kendi listemizi for döngüsüyle gezmek.
int main() {
    okul::Liste<okul::Ogrenci> ogrenciler;
    ogrenciler.ekleSona(okul::Ogrenci("202612345", "Ayşe", "Yılmaz"));
    ogrenciler.ekleSona(okul::Ogrenci("202612346", "Mehmet", "Kaya"));
    ogrenciler.ekleSona(okul::Ogrenci("202612347", "Elif", "Çelik"));
    for (const auto& o : ogrenciler) {
        std::cout << o << '\n';
    }
    std::cout << "Toplam: " << ogrenciler.boyut() << '\n';
    return 0;
}
