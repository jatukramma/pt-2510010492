# Rancangan Top-Down: Perpustakaan Mini

## 1. Masalah dan pengguna

Petugas perpustakaan melayani anggota satu per satu: anggota memilih satu atau beberapa buku,
petugas mencatat peminjaman, mencetak bukti pinjam, dan status buku berubah. Petugas juga menerima
pengembalian, mencari buku, dan menambah buku baru. Di akhir hari petugas ingin tahu jumlah
peminjaman, buku yang masih dipinjam, dan buku terpopuler. Pengguna: satu petugas perpustakaan,
di satu komputer, lewat terminal.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu buku)

| Nama data                 | Tipe     | Isi                                       | Berubah selama program? |
| ------------------------- | -------- | ----------------------------------------- | ----------------------- |
| `judul[MAKS_BUKU]`        | `string` | judul buku                                | ya, saat buku ditambah  |
| `pengarang[MAKS_BUKU]`    | `string` | nama pengarang                            | ya, saat buku ditambah  |
| `tersedia[MAKS_BUKU]`     | `bool`   | `true` tersedia, `false` dipinjam         | ya, saat pinjam/kembali |
| `kaliDipinjam[MAKS_BUKU]` | `int`    | berapa kali dipinjam sejak program dibuka | ya, saat dipinjam       |
| `jumlah_buku`             | `int`    | banyaknya buku (awal 5, daya tampung 100) | ya, saat buku ditambah  |

## 3. Bagan hierarki

```
main
 |- bacaBulat               (tingkat 2, dipakai juga oleh fungsi lain)
 |    |- bacaTeks           (tingkat 3)
 |- tampilkanDaftarBuku     (tingkat 1)
 |- layaniPeminjaman        (tingkat 1)
 |    |- tampilkanDaftarBuku
 |    |- bacaBulat
 |    |- cetakBuktiPinjam   (tingkat 2)
 |- kembalikanBuku          (tingkat 1)
 |    |- bacaBulat
 |- cariJudul               (tingkat 1)
 |    |- bacaTeks
 |    |- cariIndeksJudul    (tingkat 2)
 |- cetakRekap              (tingkat 1)
 |    |- indeksTerpopuler   (tingkat 2)
 |- tambahBuku              (tingkat 1)
      |- bacaTeks
      |- cariIndeksJudul
```

## 4. Tabel fungsi

| Fungsi                                                               | Tugas                                                           | Parameter                         | Mengembalikan        | Tahap |
| -------------------------------------------------------------------- | --------------------------------------------------------------- | --------------------------------- | -------------------- | ----- |
| `main`                                                               | Menyiapkan data dan menjalankan menu berulang                   | -                                 | `int` 0              | 1     |
| `bacaTeks(label)`                                                    | Membaca satu baris dan membuang spasi tepi                      | label                             | `string`             | 2     |
| `bacaBulat(label, bawah, atas)`                                      | Membaca bilangan bulat dalam rentang sampai sah                 | label, batas bawah, batas atas    | `int`                | 2     |
| `tampilkanDaftarBuku(judul, pengarang, tersedia, jumlah)`            | Mencetak daftar buku dan statusnya                              | larik `const`, jumlah             | `void`               | 2     |
| `cariIndeksJudul(judul, jumlah, dicari)`                             | Mencari posisi judul                                            | larik `const`, jumlah, judul      | `int` indeks atau -1 | 2     |
| `cariJudul(judul, pengarang, tersedia, jumlah)`                      | Menampilkan informasi buku yang dicari                          | larik `const`, jumlah             | `void`               | 2     |
| `tambahBuku(judul, pengarang, tersedia, kaliDipinjam, jumlah)`       | Menambah buku; ditolak jika penuh, kosong, atau judul sudah ada | keempat larik diubah, jumlah      | `int` jumlah terbaru | 2     |
| `layaniPeminjaman(judul, pengarang, tersedia, kaliDipinjam, jumlah)` | Memilih buku sampai 0, lalu mencetak bukti                      | `tersedia`, `kaliDipinjam` diubah | `void`               | 3     |
| `cetakBuktiPinjam(judul, pengarang, dipilih, jumlah)`                | Mencetak buku yang dipinjam anggota                             | larik `const`, jumlah             | `int` banyak buku    | 3     |
| `kembalikanBuku(judul, tersedia, jumlah)`                            | Mengubah status menjadi tersedia                                | `tersedia` diubah                 | `void`               | 3     |
| `cetakRekap(judul, tersedia, kaliDipinjam, jumlah)`                  | Mencetak total, buku dipinjam, dan terpopuler                   | larik `const`, jumlah             | `void`               | 3     |
| `indeksTerpopuler(kaliDipinjam, jumlah)`                             | Buku paling sering dipinjam; jika seri, yang pertama            | larik `const`, jumlah             | `int` indeks atau -1 | 3     |

## 5. Rencana tahap

1. **Tahap 1 (kerangka):** `main` lengkap, fungsi lain masih stub. Dikompilasi, menu bisa dipilih.
2. **Tahap 2 (data buku):** `bacaTeks`, `bacaBulat`, `tampilkanDaftarBuku`, `cariIndeksJudul`,
   `cariJudul`, `tambahBuku`. Menu 1, 4, dan 6 sudah benar.
3. **Tahap 3 (transaksi):** `layaniPeminjaman`, `cetakBuktiPinjam`, `kembalikanBuku`,
   `cetakRekap`, `indeksTerpopuler`. Semua menu bekerja.

## 6. Uji yang direncanakan

| No. | Tindakan                                              | Hasil yang diharapkan                                          |
| --- | ----------------------------------------------------- | -------------------------------------------------------------- |
| 1   | Menu 1                                                | Lima buku tampil, semuanya Tersedia                            |
| 2   | Menu 2, pilih 1, 2, lalu 0                            | Bukti berisi 2 buku; status keduanya Dipinjam                  |
| 3   | Menu 2, pilih 1, lalu 0                               | Ditolak; tidak ada bukti                                       |
| 4   | Menu 3, pilih 1                                       | Buku 1 kembali Tersedia                                        |
| 5   | Menu 3, pilih 1 lagi                                  | Ditolak karena sudah tersedia                                  |
| 6   | Menu 4, ketik `Struktur Data`                         | Pengarang dan status tampil                                    |
| 7   | Menu 4, ketik `Buku Matematika`                       | Buku tidak ditemukan                                           |
| 8   | Menu 2, pilih 1, lalu 0; kemudian menu 5              | Total 3, masih dipinjam 2, terpopuler Pemrograman C++ (2 kali) |
| 9   | Menu 6, tambah `Basis Data` oleh `Fathansyah`; menu 1 | Buku nomor 6, Tersedia                                         |
| 10  | Menu 6, tambah `Basis Data` lagi                      | Ditolak karena judul sudah ada                                 |
| 11  | Ketik `abc` pada menu                                 | Ditolak, diminta mengisi lagi                                  |
| 12  | Ketik `9` pada menu                                   | Ditolak, di luar rentang                                       |
| 13  | Menu 0                                                | Pesan penutup, program berhenti                                |
