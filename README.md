# Visual Novel: Into the Depths of T-House

## Tech Stack

Bahasa
```
- C++
```

Library
```
- Raylib     (memuat window, gambar, musik, deteksi input keyboard)
- Dear ImGUI (memuat tombol, textbox, panel, pop up)
- rlImGui    (menghububgkan raylib dan ImGui)
- SQLite3    (database)
```

## Implementasi

Struktur Data
```
- Tree               (menyimpan node = scenes)
- Queue              (menyimpan node = dialog, next dialog)
- Stack              (menyimpan history dialog)
- Doubly Linked List (struktur queue dan stack)
```

Sistem Database
```
- SQLite3 (database)
```

## Tim: SFINAE, RAII 

Anggota Tim:
```
- Muhammad Athar Alfarisi - 140810250005
- Muhammad Faiz Hariy Nugroho - 140810250029
- Khaled Meshaal Ahmadinejad Mujaddid Thariq Mardova Fadhilah - 140810250056
```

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

