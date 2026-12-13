# Sistem Pengelolaan Kegiatan Donor Darah
### Tugas Besar Struktur Data – Multi Linked List MLL-02 + Binary Search Tree (C++)

Aplikasi console C++ untuk mengelola kegiatan donor darah, pendonor, dan donasi. Data disimpan dalam **Multi Linked List model MLL-02**. Indeks pendonor berdasarkan **tanggal donor terakhir** disimpan dalam **Binary Search Tree**. Studi kasus: Topik 15, Buku Panduan Tubes Struktur Data IF-49-REG11, Semester Ganjil 2026/2027.

**Kelompok: Dikerjakan dengan Doa**

| Nama | NIM |
|---|---|
| Salmin Zakki Bisyir | 103012530037 |
| Evan Faiqah Haryana | 103012500196 |
| Muhammad Faisol Aminnudin Syah | 103012500118 |

## Fitur

```
1. Kelola Kegiatan      tambah, cari, tampil beserta pendonor, hapus beserta donasi
2. Kelola Pendonor      tambah, cari, tampil beserta kegiatan, hapus beserta donasi dan node BST
3. Catat Donasi         cek jarak minimal 60 hari, simpan relasi, perbarui posisi BST
4. Pengelolaan Relasi   cek berelasi, hapus donasi, hitung, tampil list donasi (urutan fisik)
5. Laporan              boleh donor lagi, persentase target, stok golongan darah
6. Operasi BST          in/pre/post-order, min, max, tinggi, jumlah node, cari node, struktur pohon
7. Fitur Tambahan       pendonor darurat, piagam penghargaan, rekap per lokasi, data contoh
0. Keluar               seluruh memori dibebaskan
```

**Empat fungsionalitas wajib**

| Fungsi | Cara kerja |
|---|---|
| `catatDonasi` | Pilih kegiatan dan pendonor → tolak bila tidak ada atau sudah tercatat di kegiatan itu → `sisaTunggu`: boleh bila belum pernah donor atau `selisihHari(tglKegiatan, tglDonorTerakhir) >= 60` (tepat 60 boleh); bila belum boleh, tampilkan sisa hari tunggu → input kantong (1–2) dan skrining → `insertAfterDonasi`; bila lolos, `updateNode` (hapus key lama → ubah tanggal → insert ulang). |
| `tampilBolehDonorLagi` | `batas = mundurHari(acuan, 60)`. Penelusuran in-order menampilkan pendonor dengan key ≤ batas (termasuk 0), dan subtree kanan dilewati bila key node > batas. |
| `tampilPersentaseTarget` | Per kegiatan: total kantong donasi lolos, target, dan `persen = (double) total / target * 100`, dicetak dua desimal secara manual (tanpa `setprecision`), misalnya `1 / 3 kantong (33.33%)`. |
| `tampilStokGolonganDarah` | 8 kombinasi A+ … O- dari donasi lolos (golongan diambil lewat pointer `child`), beserta **semua** golongan terbanyak dan tersedikit (termasuk bila seri). |

**Fitur tambahan**: pencarian pendonor darurat per golongan dan rhesus (memakai penelusuran BST yang sama), piagam pada donasi lolos ke-10 lalu kelipatan 25, rekap kantong per lokasi, visualisasi pohon, jalur pencarian BST, status sinkron MLL–BST, dan data contoh untuk demo.

## Struktur data

| List | Jenis | Insert | Isi |
|---|---|---|---|
| Kegiatan (parent) | Singly, `first` + `last` | insert last | `kode[11]`, `lokasi[31]`, tanggal, targetKantong |
| Pendonor (child) | Doubly, `first` + `last` | insert first | `id[11]`, `nama[31]`, `golDarah[3]`, `rhesus[2]`, tglDonorTerakhir |
| Donasi (relasi) | Singly, `first` | insert after (berkelompok per kegiatan) | jumlahKantong, skriningLolos, `parent`, `child` |

```
LIST KEGIATAN   first --> [K01] --> [K02] --> nullptr
LIST PENDONOR   first --> [P03] <--> [P02] <--> [P01] <-- last
LIST DONASI     first --> [D1] --> [D2] --> [D3] --> nullptr
                           |        |        +-- parent K02, child P01
                           |        +----------- parent K01, child P02
                           +-------------------- parent K01, child P01
```

**BST**: node berisi `adrPendonor info` (tanpa duplikasi data), `left`, dan `right`. Key-nya `tglDonorTerakhir` (YYYYMMDD; 0 = belum pernah donor). Key lebih kecil masuk ke kiri, lebih besar atau sama ke kanan. Pendonor tertentu dicari dengan key + id. Hapus node dua anak memakai successor in-order.

```
Contoh laporan 3.2:          P01 (20260915)
                            /              \
                 P03 (20260801)          P02 (20261010)
                                         /             \
                              P05 (20260915)       P04 (20261105)
in-order: P03 P01 P05 P02 P04
```

## Struktur folder

```
src/
  multilist.h / multilist.cpp   ADT MLL-02 + fungsi teks manual (37 subprogram)
  bstree.h    / bstree.cpp      ADT BST (19 subprogram)
  fitur.h     / fitur.cpp       fungsi tanggal, validasi input, 4 fungsionalitas khusus,
                                fitur tambahan (35 subprogram)
  main.cpp                      menu dan main (7 subprogram)
tests/                          uji unit, skenario S01-S09, demo, skrip uji, cek aturan
docs/                           analisis, rancangan, pengujian, commit, presentasi
```

Gaya kode: komentar **hanya** `// I.S.:` dan `// F.S.:` di awal badan setiap fungsi (dicek otomatis oleh `tests/tools/cek_aturan.py`). Total 1.562 baris (`main.cpp` 219 baris), 98 subprogram. Percabangan selalu ditulis dengan `if`–`else` (tanpa operator ternary `? :`).

**Implementasi manual**: library yang dipakai hanya `<iostream>`. Teks memakai `char[]` dengan fungsi buatan sendiri (`panjangTeks`, `salinTeks`, `samaTeks`, `hurufBesar`) sebagai pengganti `<string>`/`<cstring>`; tabel dirapikan dengan `cetakKolom` sebagai pengganti `<iomanip>`; input dibaca per baris dengan `cin.getline` sehingga tidak ada newline yang tertinggal. `#define` hanya dipakai untuk include guard header (`#ifndef`/`#define`/`#endif`, tanpa `#pragma once`); tidak ada `#define Nil NULL` maupun `#define` konstanta: pointer kosong ditulis `nullptr`, dan konstanta `JARAK_MIN_DONOR = 60` / `MAKS_KANTONG = 2` berupa `const int` lokal di fungsi yang memakainya.

## Kompilasi dan menjalankan

Program memakai `nullptr`, jadi wajib dikompilasi dengan standar **C++11 atau lebih baru**.

**Code::Blocks**: File → New → Project → *Empty project*, lalu Project → Add files… dan pilih **ketujuh** file di `src/`. Bila kompilernya g++ versi lama (di bawah 6), centang Settings → Compiler → *Have g++ follow the C++11 ISO C++ language standard [-std=c++11]*; g++ versi 6 ke atas sudah memakai C++14 secara bawaan. Setelah itu Build and run (F9).

**Dev-C++**: buat Console Application (C++ Project), hapus `main.cpp` bawaan dari project, lalu Project → Add to Project dan pilih ketujuh file di `src/`. Di Tools → Compiler Options centang *Add the following commands when calling the compiler* dan isi `-std=c++11`.

**Command line** (Windows MinGW / Linux / macOS):
```bash
g++ -std=c++11 -Wall src/main.cpp src/multilist.cpp src/bstree.cpp src/fitur.cpp -o donor_darah
./donor_darah            # Windows: donor_darah.exe
```
Kode terkompilasi tanpa warning sebagai C++11, C++14, C++17, dan C++20 (g++ dan clang++). Untuk demo cepat, pilih **7 → 4 (Muat Data Contoh)** saat data masih kosong.

## Contoh penggunaan

```
Kode kegiatan : K11
ID pendonor   : P02
Selisih 132 hari, boleh donor.
Jumlah kantong (1-2)  : 1
Skrining lolos? (Y/N) : y
Donasi dicatat (insert after). Progres K11: 4/5 kantong lolos.
Tanggal donor terakhir P02: 20260620 -> 20261030, node BST dihapus (kasus dua anak, diganti successor in-order) lalu di-insert ulang.
*** PIAGAM PENGHARGAAN: Budi Santoso (P02) donor ke-10 ***
```
```
Kode kegiatan : K12
ID pendonor   : P05
DITOLAK: selisih donor terakhir 20261030 ke kegiatan 20261222 = 53 hari (minimal 60).
Harus menunggu 7 hari lagi, boleh donor mulai 20261229.
```

## Aturan dan asumsi

| Aturan | Keterangan |
|---|---|
| Jarak donor | minimal 60 hari, tepat 60 boleh; tanggal donor terakhir 0 selalu boleh |
| Satu donasi per kegiatan | satu pendonor hanya dapat tercatat sekali pada satu kegiatan |
| Skrining | hanya donasi lolos yang mengubah tanggal donor terakhir, stok, persentase, dan piagam; donasi tidak lolos tetap tersimpan |
| Hapus | hapus kegiatan/pendonor ikut menghapus relasinya; hapus pendonor juga menghapus node BST; tanggal donor terakhir tidak berubah ketika donasi atau kegiatan dihapus |
| Validasi | tanggal YYYYMMDD valid (1900–2100, kabisat), kode/ID unik (maks. 10 huruf/angka), nama/lokasi maks. 30 karakter, target 1–10000, kantong 1–2, golongan A/B/AB/O, rhesus +/-, Y/N |

Alasan setiap keputusan ada di [`docs/01_analisis.md`](docs/01_analisis.md).

## Pengujian

```bash
bash tests/jalankan_uji.sh      # Linux / macOS / Git Bash
tests\jalankan_uji.bat          # Windows
```

Hasil di Linux (g++ 13.3): **78 lulus, 0 gagal**. Isinya: uji fungsi tanggal dan input (47 asersi + 4018 tanggal), uji fungsi teks + MLL + BST (48 asersi), uji acak BST 20.000 operasi, 9 skenario + demo (termasuk kasus tepi `cin.getline`), valgrind (0 kebocoran), dan cek aturan (tanpa `break`/`return` di loop, library hanya `<iostream>`, `#define` hanya untuk include guard, tanpa `#pragma`/`Nil`/`string`/`setw`/fungsi `<cstring>`, tanpa variabel global, tanpa operator ternary, komentar hanya I.S./F.S.). Rincian ada di [`docs/04_pengujian.md`](docs/04_pengujian.md).

## Batasan teknis yang dipatuhi

* ADT dipisah ke `.h` dan `.cpp`; nama tipe, field, dan pointer sama dengan laporan (field teks berupa `char[]`).
* Tanpa variabel global; semua list dan root dideklarasikan di `main()`.
* Tanpa `break`/`return` di dalam perulangan (Buku Panduan 2.4); menu memakai `if–else`.
* Tanpa container/algoritma STL; library hanya `<iostream>` (tanpa `<string>`, `<iomanip>`, `<cstring>`); `#define` hanya untuk include guard.
* Alokasi dinamis `new`/`delete`; semua memori dibebaskan saat keluar.

## Dokumen

| Dokumen | Isi |
|---|---|
| [`docs/01_analisis.md`](docs/01_analisis.md) | ketentuan, temuan laporan, keputusan asumsi |
| [`docs/02_rancangan.md`](docs/02_rancangan.md) | diagram, ADT, fungsi teks manual, daftar 98 subprogram, alur |
| [`docs/04_pengujian.md`](docs/04_pengujian.md) | skenario dan hasil uji |
| [`docs/05_pembagian_kerja_dan_commit.md`](docs/05_pembagian_kerja_dan_commit.md) | pembagian kerja dan urutan commit |
| [`docs/06_persiapan_presentasi.md`](docs/06_persiapan_presentasi.md) | tanya jawab dan naskah demo |
