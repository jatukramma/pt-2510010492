## Rancangan program perpustakaan

# 1. penjelasan

program ini untuk mengelola data buku yaitu: menambah, menamilkan, mencari, meminjam, mengembalikan, mengedit, menghapus, mengurutkan, dan melihat statistik, data disimpan daalam larik(aray) sema prgram berjalan.

# 2. bagan hierarki (top-down)

main
|-- isidataawal
|-- tampilkanmenu
| `-- garis
|-- bacaangka
| `--adalahangka
|-- tambahbuku
| |-- bacateks
| |-- pilihjenis -> bacaangka
| `-- bacaangka
|-- tampilkanbuku
|   |--garis
|   `-- potong
|-- caribuku
| |-- bacateks
| `hurufkecil
|-- pinjambuku
|   |-- tampilkanbuku
|   `-- bacaangka
|-- kembalikanbuku
| |-- tampilkanbuku
| |-- bacangka
| `-- hitungdenda
|-- editbuku
|   |-- tampilkanbuku
|   |-- bacateks
|   |-- pilihjenis -> bacaangka
|   `--bacaangka
|-- hapusbuku
| |-- tampilkanbuku
| `--bacaangka
|-- urutkanbuku
|   |--bacaangka
|   |-- hurufkecil
|   |-- tukarbuku
|   `-- tampilkanbuku
|-- tampilkanstatistik
|-- denda

# deklarasi AI

saya mengunakan AI, yang dimana membimbing saya seperti merancang dan lain sebagainya
