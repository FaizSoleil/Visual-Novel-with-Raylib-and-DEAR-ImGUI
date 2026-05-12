# "Into the Depths of T-House", a Thrilling Adventure Visual Novel

**Working title, subject to change**

## For contributors:
Direkomendasikan menggunakan Git Message Convention ketika melakukan commit.

### Types
- Changes relevant to the API or UI:
    - `feat` Commits that add, adjust or remove a feature to/of/from the API or UI
    - `fix` Commits that fix an API or UI bug of a preceded `feat` commit
- `refactor` Commits that rewrite or restructure code without altering API or UI behavior
    - `perf` Commits are special type of `refactor` commits that specifically improve performance
- `style` Commits that address code style (e.g., white-space, formatting, missing semi-colons) and do not affect application behavior
- `test` Commits that add missing tests or correct existing ones
- `docs` Commits that exclusively affect documentation
- `build` Commits that affect build-related components such as build tools, dependencies, project version, ...
- `ops` Commits that affect operational aspects like infrastructure (IaC), deployment scripts, CI/CD pipelines, backups, monitoring, or recovery procedures, ...
- `chore` Commits that represent tasks like initial commit, modifying `.gitignore`, ...

Full Cheat Sheet: https://gist.github.com/qoomon/5dfcdf8eec66a051ecd85625518cfd13

## How to Run?

*rencananya, nanti end-user hanya perlu run .exe, gausah ngebuild sendiri. ini cuman untuk sekarang.

### Pre-requisites

make sure cmake 3.16 (at least, above works just fine) and mingw is installed

check if it's installed:
```
cmake --version
g++ --version
```

### Installing Pre-requisites

#### for Windows

https://github.com/niXman/mingw-builds-binaries/releases
https://cmake.org/download/ 


#### for Linux or MacOS

```
# Debian/Ubuntu
sudo apt install cmake g++ make

# macOS
brew install cmake
```

### Building and Running

#### for Windows

Building
```
cmake -B build -G "MinGW Makefiles"
cmake --build build
```

Running
```
./build/visual_novel.exe
```

#### for Linux or macOS
Building
```
mkdir build && cd build
cmake
make
```

Running
```
./build/visual_novel
```

---

# Garis Besar Rancangan Proyek

## Latar Belakang

Kenapa kelompok SFINAE, RAII memutuskan untuk membuat visual novel?
Karena bosen. Mau main game.

Makanya bikin game.

## Tujuan dan Manfaat

Dapat menurunkan kortisol dan menaikkan dopamin.
Bagus untuk latihan juga.

## Penjelasan Aplikasi

Game visual novel ini mempergunakan SQLite3 sebagai database untuk menyimpan data-data visual novel dan juga save-file pemain.
Saat program di-compile, data-data dari database lokal akan dipanggil, dan kemudian digunakan untuk membuat struktur data yang akan digunakan dalam logika game.

Struktur data dan implementasi dalam program ini adalah:
- Tree, sebagai struktur data yang menyimpan scene. Setiap node adalah bagian cerita, dan setiap child adalah bagian cerita yang dapat dilewati berdasarkan pilihan player.
- Queue, untuk menyimpan urutan line dari setiap scene. Untuk setiap node, akan ada queue yang digunakan untuk menampilkan line dengan urutan yang benar.
- Stack, untuk menyimpan player save file. Jika player men-save ditengah permainan, maka akan dibuat node baru yang nanti akan di push ke stack.

Game akan di render dengan menggunakan RayLib (mungkin, belum pasti).

## Rancangan Antarmuka

Rancangan antarmuka dapat dilihat [disini](https://canva.link/h2myizki5b37h4b).

## Rancangan Pengerjaan Proyek

Claude Opus 4.7
$20 per-bulan