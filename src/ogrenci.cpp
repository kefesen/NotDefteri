#include "ogrenci.hpp"

#include "metin.hpp"

#include <ostream>

namespace okul {

Ogrenci::Ogrenci(const std::string& no, const std::string& ad, const std::string& soyad)
    : no_(kirp(no)), ad_(kirp(ad)), soyad_(kirp(soyad)) {
    if (!numaraGecerliMi(no_) || ad_.empty() || soyad_.empty()) {
        no_.clear();
        ad_.clear();
        soyad_.clear();
    }
}

bool Ogrenci::numaraGecerliMi(const std::string& no) {
    if (no.size() != 9) {
        return false;
    }
    for (char c : no) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    return true;
}

std::ostream& operator<<(std::ostream& os, const Ogrenci& o) {
    return os << o.ad_ << ' ' << o.soyad_ << " (" << o.no_ << ')';
}

} // namespace okul
