#include "ogrenci.hpp"

#include <iostream>

// Adım 1 denemesi: geçerli ve geçersiz öğrenci.
int main() {
    okul::Ogrenci ayse("202612345", "Ayşe", "Yılmaz");
    okul::Ogrenci hatali("12", "", "Yılmaz");
    std::cout << ayse << '\n';
    std::cout << "Ayşe geçerli mi: " << ayse.gecerliMi() << '\n';     // 1
    std::cout << "Hatalı geçerli mi: " << hatali.gecerliMi() << '\n'; // 0
    return 0;
}
