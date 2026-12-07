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
- [ ] Tambah trayek, halte, dan relasi
- [ ] Hapus trayek, halte, dan relasi tertentu
- [ ] Cari trayek, halte, dan cek relasi
- [ ] Tampilkan trayek beserta haltenya dan halte beserta trayeknya
- [ ] Hitung jumlah halte per trayek dan jumlah trayek per halte

### Fungsionalitas Umum BST
- [ ] Insert, cari, dan hapus node
- [ ] Traversal in-order, pre-order, post-order
- [ ] Minimum, maksimum, tinggi pohon, jumlah node

### Fungsionalitas Khusus
- [ ] Menyusun urutan halte suatu trayek dan menampilkan rute dari halte awal ke akhir
- [ ] Mencari halte melalui BST dan menampilkan seluruh trayek yang melewatinya
- [ ] Menampilkan trayek langsung dari halte A ke halte B (tanpa transit)
- [ ] Menampilkan halte tersibuk dan halte yang tidak dilewati trayek mana pun

## Cara Menjalankan

**Code::Blocks**: buka folder project, build & run (F9).

**Terminal (g++)**:
```bash
g++ main.cpp mll.cpp -o trayek
./trayek
```

## Anggota Kelompok

| NIM | Nama |
|---|---|
| 103012500115 | Dennis Hernian Majid |
| 103012530022 | Rafli Arya Adiyatma |
| 103012530312 | Muhammad Zayid Yuslaifa Zumal |
