#include "ders_tanimi.hpp"

namespace okul {

bool DersTanimi::gecerliMi() const {
    return !kod.empty() && !ad.empty() && kredi >= 1 && kredi <= 30;
}

} // namespace okul
