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

*rencananya, nanti end-user hanya perlu run .exe, gausah ngebuild sendiri. ini cuman untuk sekarang.*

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

## SFINAE, RAII 
Anggota Tim:
- Muhammad Athar Alfarisi - 140810250005
- Muhammad Faiz Hariy Nugroho - 140810250029
- Khaled Meshaal Ahmadinejad Mujaddid Thariq Mardova Fadhilah - 140810250056

## Latar Belakang

Dalam mempelajari struktur data seperti linked list, stack, queue, dan tree, banyak orang sering kali merasa kesulitan. Hal tersebut dapat mencakup, tetapi tidak terbatas pada, kesulitan memahami struktur data, kesulitan mencari pengaplikasian dari struktur data yang abstrak, dan kesulitan mengintegrasikan beberapa konsep dalam satu program. Oleh karena itu, dilaksanakanlah proyek ini sebagai aparatus untuk membantu orang-orang dalam mempelajari pemrograman. Dengan adanya proyek pembuatan game, pelaku proyek akan belajar bagaimana cara mengintegrasikan banyak konsep, seperti database, struktur data, dan UI design, ke dalam satu program atau game. Selain itu, pembuatan proyek game dapat menjadi insentif agar pelaku proyek dapat lebih semangat dalam belajar. Terakhir, dalam proyek ini juga para pelaku proyek dapat membangun *soft skill* dalam bekerja sama satu dengan yang lain, hal tersebut tentu akan berguna di dunia kerja.

## Tujuan dan Manfaat

Manfaat dari aplikasi ini antara lain:

- Membantu mahasiswa belajar mengintegrasikan beberapa konsep menjadi satu produk 
- Melatih kemampuan menulis program C++
- Melatih kemampuan menulis dengan database SQLite3
- Melatih kemampuan membuat desain *user interface*
- Menjadi media untuk menceritakan sebuah kisah
- Melatih kerja sama tim dalam pengembangan proyek perangkat lunak

## Penjelasan Aplikasi

Game visual novel ini mempergunakan SQLite3 sebagai database untuk menyimpan data-data visual novel dan juga save-file pemain.
Saat program di-compile, data-data dari database lokal akan dipanggil, dan kemudian digunakan untuk membuat struktur data yang akan digunakan dalam logika game.

Struktur data dan implementasi dalam program ini adalah:
- Tree, sebagai struktur data yang menyimpan scene. Setiap node adalah bagian cerita, dan setiap child adalah bagian cerita yang dapat dilewati berdasarkan pilihan player.
- Queue, untuk menyimpan urutan line dari setiap scene. Untuk setiap node, akan ada queue yang digunakan untuk menampilkan line dengan urutan yang benar.
- Stack, untuk menyimpan data pemain pada tiap awal node/ scene. Datum akan di push ke stack agar player bisa backtrack jika diinginkan.

Game akan di render dengan menggunakan RayLib (mungkin, belum pasti).

#### Database Design

![Entity Relationship Diagram](docs/database_design//erd.png)
![Table](docs/database_design//tables.png)

## Rancangan Antarmuka

![main menu](docs/interface_design/main_menu.png)
![load](docs/interface_design//load_menu.png)
![gameplay](docs/interface_design/gameplay.png)

Rancangan antarmuka interaktif dapat dilihat [disini](https://canva.link/h2myizki5b37h4b).

## Rancangan Pengerjaan Proyek

Pembagian tugas:
- Database-related works (faiz)
- Implementasi struktur data (athar)
- Implementasi raylib (mardova)
