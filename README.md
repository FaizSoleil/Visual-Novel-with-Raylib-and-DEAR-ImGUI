# "Into the Depths of T-House", a Thrilling Adventure Visual Novel

**Working title, subject to change

## How to Run?

### Pre-requisites

make sure cmake 3.16 and mingw is installed
```
cmake --version
g++ --version
```

### Building and Running

Building
```
cmake -B build -G "MinGW Makefiles"
cmake --build build
```

Running
```
.\build\visual_novel.exe
```

## Latar Belakang

Kenapa kelompok SFINAE, RAII memutuskan untuk membuat visual novel?
Karena bosen. Mau main game.

Makanya bikin game.

## Tujuan dan Manfaat

Dapat menurunkan kortisol dan menaikkan dopamin.
Bagus untuk latihan juga.

## Penjelasan Aplikasi

Program ini adalah game visual novel yang mengimplementasikan SQLite3 sebagai tempat penyimpanan scene.
Game akan memanggil data dari database dengan bantuan library SQLite dan membangun struktur data tree yang setiap node-nya akan berisi scene, dengan children-nya merupakan scene yang dapat dilewati tergantung pilihan player.

## Rancangan Antarmuka

[![rancangan_antarmuka](https://imgs.search.brave.com/inInRX7WVgjEgddItjDA9l_-MJ1ldFKCjslK5HI0uOc/rs:fit:860:0:0:0/g:ce/aHR0cHM6Ly9hLnRo/dW1icy5yZWRkaXRt/ZWRpYS5jb20vZFhQ/eWt2ZmhxTmpUWHZD/djBKVE52dVBiVnBy/SEJYQW5xeUx3X3Bm/NU5tOC5qcGc)]()

## Rancangan Pengerjaan Proyek

Athar ngerjain 80%