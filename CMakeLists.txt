cmake_minimum_required(VERSION 3.20)
project(not_defteri CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cekirdek
    src/degerlendirme.cpp
    src/ders_kaydi.cpp
    src/ders_tanimi.cpp
    src/harf_notu.cpp
    src/karne.cpp
    src/metin.cpp
    src/not_defteri.cpp
    src/odev.cpp
    src/ogrenci.cpp
    src/proje.cpp
    src/sinav.cpp
    src/soyad_kaydi.cpp
)
target_include_directories(cekirdek PUBLIC include)
if(MSVC)
    # /utf-8: kaynak dosyalardaki Türkçe harfler doğru okunsun
    target_compile_options(cekirdek PUBLIC /W4 /utf-8)
else()
    target_compile_options(cekirdek PUBLIC -Wall -Wextra)
endif()

add_executable(uygulama src/main.cpp)
target_link_libraries(uygulama PRIVATE cekirdek)

enable_testing()
add_executable(testler tests/testler.cpp)
target_link_libraries(testler PRIVATE cekirdek)
add_test(NAME tum_testler COMMAND testler)
