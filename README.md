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

### Pre-requisites

make sure cmake 3.16 (at least, above works just fine) and mingw is installed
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
.\build\visual_novel.exe
```

#### for Linux or macOS
Building
```
$ mkdir build && cd build
$ cmake
$ make
```

Running
```
$ ./visual_novel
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
