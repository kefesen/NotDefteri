#include "algoritmalar.hpp"

#include <iostream>
#include <iterator>
#include <vector>

// Adım 7 denemesi: sıralama ölçütünü ve koşulu lambda ile vermek.
int main() {
    std::vector<int> notlar{55, 90, 42, 78};
    okul::sirala(notlar.begin(), notlar.end(), [](int a, int b) { return a > b; });
    std::cout << "Yüksekten düşüğe:";
    for (int n : notlar) {
        std::cout << ' ' << n;
    }
    std::vector<int> kalan;
    okul::filtrele(notlar.begin(), notlar.end(), std::back_inserter(kalan),
                   [](int n) { return n < 60; });
    std::cout << "\n60 altı: " << kalan.size() << " not\n";
    return 0;
}
