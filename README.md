# NotDefteri: Öğrenci Not Yönetim Sistemi

Öğrencileri, dersleri ve notları tutan bir konsol uygulaması. Sınav, ödev ve proje
notlarını kendi kurallarıyla puanlar; ağırlıklı ortalamayı, harf notunu ve genel not
ortalamasını (GANO) hesaplar.

Karadeniz Teknik Üniversitesi, Bilgisayar Bilimleri
Yazılım Geliştirme I (BILB2001), 2026–2027 Güz dönem projesi (Proje 1)

## Ekip

| Ad Soyad | Öğrenci no |
|---|---|
| Kaan Efe Şen | 453747 |

Depo: https://github.com/kefesen/NotDefteri

## Gerekenler

- C++20 derleyici: Visual Studio 2022, g++ 11+ ya da clang++ 14+
- CMake 3.20+

## Derleme ve çalıştırma

### Windows (Visual Studio 2022)

Başlat menüsünden **Developer PowerShell for VS 2022**'yi açın, proje klasörüne geçin:

```powershell
cmake -S . -B build
cmake --build build
.\build\Debug\uygulama.exe
```

Testler:

```powershell
ctest --test-dir build -C Debug --output-on-failure
```

### macOS / Linux

```bash
cmake -S . -B build
cmake --build build
./build/uygulama
ctest --test-dir build --output-on-failure
```

Bellek denetimi (AddressSanitizer ve UndefinedBehaviorSanitizer):

```bash
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build-asan
./build-asan/testler
```

## Örnek veri

Menüde **7) Örnek veri yükle** seçeneği 5 öğrenci, 3 ders ve notları ekler. Yalnız boş
deftere yüklenir, bu yüzden programı açar açmaz seçin. Denemek için:

| Seçim | Girdi | Ne gösterir |
|---|---|---|
| 5 | `202612345` | Ayşe Yılmaz'ın karnesi: ortalama 82.4, BB, GANO 3.00 |
| 5 | `202612348` | Finali girilmemiş ders için ağırlık uyarısı |
| 6 | `BILB2001` | Ders ortalaması, en yüksek ve en düşük not |
| 10 | | Soyada göre alfabetik sınıf listesi |
| 11 | `3` | GANO'su en yüksek 3 öğrenci |
| 13 | `BILB2001` | Dersten kalanlar (FD ve FF) |

## Tamamlanan ek puan maddeleri

| Madde | Nerede | Menü |
|---|---|---|
| E1 Onur listesi (öbek) | `obek.hpp` | 11 |
| E2 Alfabetik sınıf listesi (ikili arama ağacı) | `arama_agaci.hpp`, `soyad_kaydi.hpp` | 10 |
| E3 Numaraya göre O(1) arama (hash tablosu) | `hash_tablosu.hpp` | 9 |
| E4 Hata sınıfları (istisnalar) | `hatalar.hpp` | hatalı her girişte |
| E5 Raporlar (generic algoritmalar) | `algoritmalar.hpp` | 12, 13, 14 |

## Klasörler

- `include/`: başlık dosyaları ve şablonlar
- `src/`: sınıfların gövdeleri ve menü (`main.cpp`)
- `tests/`: testler
- `docs/`: rapor ve sınıf diyagramı
