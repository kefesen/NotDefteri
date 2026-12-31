#pragma once

#include <string>

namespace okul {

// Bir dersin tanımı. Derse kayıtlı bütün öğrenciler aynı nesneyi
// std::shared_ptr<const DersTanimi> ile paylaşır; kopyalanmaz.
struct DersTanimi {
    std::string kod;
    std::string ad;
    int kredi = 0;

    bool gecerliMi() const; // kod ve ad dolu, kredi 1-30 arası
};

} // namespace okul
