# TrayekAngkot

Tugas Besar Struktur Data - Kelas IF-49-REG11, Telkom University (Ganjil 2026/2027)

**Topik 9 - Trayek Angkot dan Halte**

## Deskripsi

Program console C++ untuk membantu dinas perhubungan mendata trayek angkutan kota dan halte. Satu trayek melewati banyak halte, dan satu halte dapat dilewati banyak trayek (relasi M-N).

## Struktur Data

| Struktur | Keterangan |
|---|---|
| Multi Linked List (MLL-01) | List parent **Trayek** dan list child **Halte** terpisah. Setiap trayek menyimpan list relasi yang menunjuk ke elemen halte; urutan elemen relasi = urutan halte pada rute. |
| Binary Search Tree | Indeks halte dengan key **kode halte** (string, dibandingkan alfabetis). Node BST menunjuk ke elemen di list halte. Kode halte kembar ditolak saat insert. |

- **Parent - Trayek**: kodeTrayek, namaRute, warnaAngkot, tarif
- **Child - Halte**: kodeHalte, nama, kelurahan
- **Relasi**: pointer ke halte, disusun sesuai urutan rute

## Fitur

### Fungsionalitas Umum MLL
- [x] Tambah trayek, halte, dan relasi
- [x] Hapus trayek, halte, dan relasi tertentu
- [x] Cari trayek, halte, dan cek relasi
- [x] Tampilkan trayek beserta haltenya dan halte beserta trayeknya
- [x] Hitung jumlah halte per trayek dan jumlah trayek per halte

### Fungsionalitas Umum BST
- [x] Insert, cari, dan hapus node
- [x] Traversal in-order, pre-order, post-order
- [x] Minimum, maksimum, tinggi pohon, jumlah node

### Fungsionalitas Khusus
- [x] Menyusun urutan halte suatu trayek dan menampilkan rute dari halte awal ke akhir
- [x] Mencari halte melalui BST dan menampilkan seluruh trayek yang melewatinya
- [x] Menampilkan trayek langsung dari halte A ke halte B (tanpa transit)
- [x] Menampilkan halte tersibuk dan halte yang tidak dilewati trayek mana pun

## Menu Program

| No | Menu | Isi |
|---|---|---|
| 1 | Kelola Data Halte | tambah, hapus, tampil halte (urut kode lewat BST), halte beserta trayeknya |
| 2 | Kelola Data Trayek | tambah, hapus, tampil trayek, trayek beserta haltenya |
| 3 | Atur Halte pada Trayek | tambah halte di akhir rute, sisipkan setelah halte tertentu, hapus dari rute, cek relasi |
| 4 | Tampilkan Rute Trayek | fitur khusus 1 |
| 5 | Cari Halte dan Trayek yang Melewatinya | fitur khusus 2 |
| 6 | Cari Trayek Langsung Halte A ke Halte B | fitur khusus 3 |
| 7 | Halte Tersibuk dan Halte Tanpa Trayek | fitur khusus 4 |
| 8 | Info BST Halte | traversal, minimum, maksimum, tinggi, jumlah node |
| 9 | Isi Data Contoh | mengisi 3 trayek dan 7 halte dari laporan (hanya saat data masih kosong) |

## Cara Menjalankan

**Code::Blocks**: buka folder project, build & run (F9).

## Anggota Kelompok

| NIM | Nama |
|---|---|
| 103012500115 | Dennis Hernian Majid |
| 103012530022 | Rafli Arya Adiyatma |
| 103012530312 | Muhammad Zayid Yuslaifa Zumal |
