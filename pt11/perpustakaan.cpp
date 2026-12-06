#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// konstanta
const int maks = 100;
const int batas_hari = 7;
const int denda_per_hari = 1000;
const int jumlah_jenis = 6;
const string daftar_jenis[jumlah_jenis] = {
    "teknologi", "fiksi", "sains", "sejarah", "pendidikan", "lainnya"};

// data
string judul[maks];
string penulis[maks];
string jenis[maks];
int tahun[maks];
int stok[maks];
int dipinjam[maks];
int jumlahpinjam[maks];
int jumlahbuku = 0;

// deklarasi fungsi
void garis(int panjang);
bool adalahangka(const string &teks);
string hurufkecil(string teks);
string potong(const string &teks, int makspanjang);
int bacaangka(const string &pesan, int minimum, int maksimum);
string bacateks(const string &pesan);
string pilihjenis();
int hitungdenda(int lamahari);
void tukarbuku(int a, int b);
void jeda();

// fitur utama
void isidataawal();
void tampilkanmenu();
void tambahbuku();
void tampilkanbuku();
void caribuku();
void pinjambuku();
void kembalikanbuku();
void editbuku();
void hapusbuku();
void urutkanbuku();
void tampilkanstatistik();

void garis(int panjang)
{
    for (int i = 0; i < panjang; i++)
    {
        cout << "=";
    }
    cout << endl;
}
// validasi string
bool adalahangka(const string &teks)
{
    if (teks.empty())
    {
        return false;
    }
    for (int i = 0; i < (int)teks.length(); i++)
    {
        if (teks[i] < '0' || teks[i] > '9')
        {
            return false;
        }
    }
    return true;
}

// mengubah semua huruf menjadi huruf kecil
string hurufkecil(string teks)
{
    for (int i = 0; i < (int)teks.length(); i++)
    {
        if (teks[i] >= 'A' && teks[i] <= 'Z')
        {
            teks[i] = teks[i] + 32;
        }
    }
    return teks;
}

// memotong teks agar muat ditabel
string potong(const string &teks, int makspanjang)
{
    if ((int)teks.length() > makspanjang)
    {
        return teks.substr(0, makspanjang - 3) + "...";
    }
    return teks;
}

// membaca angka dengan validasi berulang
int bacaangka(const string &pesan, int minimum, int maksimum)
{
    string masukan;
    while (true)
    {
        cout << pesan;
        getline(cin, masukan);

        if (!adalahangka(masukan) || masukan.length() > 6)
        {
            cout << " [!] input harus berupa angka bulat positif.\n";
            continue;
        }
        int nilai = stoi(masukan);
        if (nilai < minimum || nilai > maksimum)
        {
            cout << "[!] masukkan angka antara " << minimum << " dan " << maksimum << ".\n";
            continue;
        }
        return nilai;
    }
}

// membaca teks yang tidak boleh kosong
string bacateks(const string &pesan)
{
    string masukan;
    do
    {
        cout << pesan;
        getline(cin, masukan);
        if (masukan.empty())
        {
            cout << "[!] input tidak boleh kosong.\n";
        }
    } while (masukan.empty());
    return masukan;
}

// menampilkan daftar jenis
string pilihjenis()
{
    cout << "pilih jenis buku:\n";
    for (int i = 0; i < jumlah_jenis; i++)
    {
        cout << " " << (i + 1) << " . " << daftar_jenis[i] << endl;
    }
    int pilihan = bacaangka("jenis ( 1-6 ):", 1, jumlah_jenis);
    return daftar_jenis[pilihan - 1];
}

// menghitung denda
int hitungdenda(int lamahari)
{
    if (lamahari <= batas_hari)
    {
        return 0;
    }
    return (lamahari - batas_hari) * denda_per_hari;
}

/ menukar posisi buku void tukarbuku(int a, int b)
{
    string tmpteks;
    int tmpangka;

    tmpteks = judul[a];
    judul[a] = judul[b];
    judul[b] = tmpteks;
    tmpteks = penulis[a];
    penulis[a] = penulis[b];
    penulis[b] = tmpteks;
    tmpteks = jenis[a];
    jenis[a] = jenis[b];
    jenis[b] = tmpteks;

    tmpangka = tahun[a];
    tahun[a] = tahun[b];
    tahun[b] = tmpangka;
    tmpangka = stok[a];
    stok[a] = stok[b];
    stok[b] = tmpangka;
    tmpangka = dipinjam[a];
    dipinjam[a] = dipinjam[b];
    dipinjam[b] = tmpangka;
    tmpangka = jumlahpinjam[a];
    jumlahpinjam[a] = jumlahpinjam[b];
    jumlahpinjam[b] = tmpangka;
}

// menunggu pengguna menakena enter
void jeda()
{
    cout << "\ntekan enter untuk kembali ke menu";
    string sisa;
    getline(cin, sisa);
}

// data program
void isidataawal()
{
    string j[5] = {"pemrograman c++ dasar", "algoritma dan struktur data", "laskar pelangi", "fisika dasar", "sejarah indonesia modern"};
    string p[5] = {"budi raharjo", "rinaldi munir", "andrea hirata", "david halliday", "m.c. ricklefs"};
    string k[5] = {"teknologi", "teknologi", "fiksi", "sains", "sejarah"};
    int t[5] = {2019, 2016, 2005, 2018, 2008};
    int s[5] = {3, 2, 5, 2, 2};

    for (int i = 0; i < 5; i++)
    {
        judul[i] = j[i];
        penulis[i] = p[i];
        jenis[i] = k[i];
        tahun[i] = t[i];
        stok[i] = s[i];
        dipinjam[i] = 0;
        jumlahpinjam[i] = 0;
    }
    jumlahbuku = 5;
}

// menambah buku baru
void tampilkanmenu()
{
    cout << "\n";
    garis(40);
    cout << "Perpustakaan\n";
    garis(40);
    cout << "1. Tambah Buku\n";
    cout << "2. Lihat Daftar Buku\n";
    cout << "3. Cari Buku\n";
    cout << "4. Pinjam Buku\n";
    cout << "5. Kembalikan Buku (+Denda)\n";
    cout << "6. Edit Data Buku\n";
    cout << "7. Hapus Buku\n";
    cout << "8. Urutkan Buku (jenis/judul)\n";
    cout << "9. Statistik\n";
    cout << "0. Keluar\n";
    garis(40);
}

// menambah buku baru
void tambahbuku()
{
    cout << "\n--- Tambah Buku ---\n";
    if (jumlahbuku >= maks)
    {
        cout << "Perpustakaan penuh! Tidak bisa menambah Buku baru.\n";
        return;
    }
    judul[jumlahbuku] = bacateks("Judul Buku :");
    penulis[jumlahbuku] = bacateks("penulis :");
    jenis[jumlahbuku] = pilihjenis();
    tahun[jumlahbuku] = bacaangka("Tahun terbit (1900-2026):", 1900, 2026);
    stok[jumlahbuku] = bacaangka("jumlah stok 1-100 :", 1, 100);
    dipinjam[jumlahbuku] = 0;
    jumlahpinjam[jumlahbuku] = 0;
    jumlahbuku++;
    cout << "Buku berhasil ditambah\n";
}

// menampilkan buku
void tampilkanbuku()
{
    cout << "\n--- Daftar Buku ---\n";
    if (jumlahbuku == 0)
    {
        cout << "Belum ada buku di perpustakaan.\n";
        return;
    }
    garis(78);
    cout << left << setw(4) << "No"
         << setw(28) << "Judul"
         << setw(18) << "Penulis"
         << setw(12) << "Jenis"
         << setw(7) << "Tahun"
         << setw(8) << "Tersedia" << endl;
    garis(78);
    for (int i = 0; i < jumlahbuku; i++)
    {
        int tersedia = stok[i] - dipinjam[i];
        cout << left << setw(4) << (i + 1)
             << setw(28) << potong(judul[i], 26)
             << setw(18) << potong(penulis[i], 16)
             << setw(12) << jenis[i]
             << setw(7) << tahun[i]
             << tersedia << "/" << stok[i] << endl;
    }
    garis(78);
}

// mencari buku berdaarkan kata kunci
void caribuku()
{
    cout << "\n--- Cari Buku ---\n";
    string kunci = hurufkecil(bacateks("Kata kunci (judul/penulis/jenis):"));
    int ditemukan = 0;

    for (int i = 0; i < jumlahbuku; i++)
    {
        bool cocokjudul = hurufkecil(judul[i]).find(kunci) != string::npos;
        bool cocokpenulis = hurufkecil(penulis[i]).find(kunci) != string::npos;
        bool cocokjenis = hurufkecil(jenis[i]).find(kunci) != string::npos;

        if (cocokjudul || cocokpenulis || cocokjenis)
        {
            ditemukan++;
            cout << ditemukan << ". [No " << (i + 1) << "] " << judul[i]
                 << " - " << penulis[i] << " (" << jenis[i] << ", " << tahun[i]
                 << "), tersedia " << (stok[i] - dipinjam[i]) << endl;
        }
    }
    if (ditemukan == 0)
    {
        cout << "Buku tidak ditemukan.\n";
    }
}

// meminjam buku
void pinjambuku()
{
    cout << "\n--- Pinjam Buku ---\n";
    if (jumlahbuku == 0)
    {
        cout << "Belum ada buku.\n";
        return;
    }
    tampilkanbuku();
    int nomor = bacaangka("Nomor Buku yang dipinjam (0 = batal): ", 0, jumlahbuku);
    if (nomor == 0)
    {
        cout << "Pinjaman dibatalkan.\n";
        return;
    }
    int i = nomor - 1;
    if (dipinjam[i] < stok[i])
    {
        dipinjam[i]++;
        jumlahpinjam[i]++;
        cout << "Berhasil dipinjam\"" << judul[i] << "\".\n";
        cout << "Batas Pengembalian " << batas_hari << " hari. denda Rp"
             << denda_per_hari << "/hari jika terlambat.\n";
    }
    else
    {
        cout << "Maaf, semua eksemplar sedang dipinjam.\n";
    }
}

// mengembalikan buku, sekaligus menghitung denda
void kembalikanbuku()
{
    cout << "\n-- Kembalikan Buku ---\n";
    if (jumlahbuku == 0)
    {
        cout << "Belum ada buku.\n";
        return;
    }
    tampilkanbuku();
    int nomor = bacaangka("Nomor buku yang dikembalikan (0 = batal):", 0, jumlahbuku);
    if (nomor == 0)
    {
        cout << "Pengembalian dibatalkan.\n";
        return;
    }
    int i = nomor - 1;
    if (dipinjam[i] <= 0)
    {
        cout << "Tidak ada eksemplar buku ini yang sedang dipinjam.\n";
        return;
    }
    int lama = bacaangka("Lama Peminjaman (hari, 1-365):", 1, 365);
    int denda = hitungdenda(lama);
    dipinjam[i]--;

    cout << "Terima kasih, \"" << judul[i] << "\" telah dikembalikan,\n";
    if (denda > 0)
    {
        cout << " Terlambat " << (lama - batas_hari) << " hari. Denda: Rp " << denda << endl;
    }
    else
    {
        cout << "Tepat waktu, tidak ada Denda.\n";
    }
}

// mengubah data buku yang sdh ada
void editbuku()
{
    cout << "\n--- Edit Data Buku ---\n";
    if (jumlahbuku == 0)
    {
        cout << "Belum ada BUku.\n";
        return;
    }
    tampilkanbuku();
    int nomor = bacaangka("Nomor buku yag diedit (0 = batal):", 0, jumlahbuku);
    if (nomor == 0)
    {
        cout << "Edit dibatalkan.\n";
        return;
    }
    int i = nomor - 1;
    cout << "\nApa yang ingin diubah?\n";
    cout << "1. Judul\n 2. Penulis\n 3. Jenis\n 4. Tahun Terbit\n 5. Stok\n";
    int pilihan = bacaangka("Pilih (1-5):", 1, 5);
    switch (pilihan)
    {
    case 1:
        judul[i] = bacateks("Judul Baru:");
        break;
    case 2:
        penulis[i] = bacateks("Penulis Baru:");
        break;
    case 3:
        jenis[i] = pilihjenis();
        break;
    case 4:
        tahun[i] = bacaangka("Tahun baru (1900-2026):", 1900, 2026);
        break;
    case 5:
    {
        int minimum = (dipinjam[i] > 1) ? dipinjam[i] : 1;
        stok[i] = bacaangka("Stok Baru:", minimum, 100);
        break;
    }
    }
    cout << "Data Buku berhasil diPerbarui.\n";
}

// menghapus buku
void hapusbuku()
{
    cout << "\n--- Hapus Buku ---\n";
    if (jumlahbuku == 0)
    {
        cout << "Belum ada buku.\n";
        return;
    }
    tampilkanbuku();
    int nomor = bacaangka("Nomor buku yang dihapus (0 = batal):", 0, jumlahbuku);
    if (nomor == 0)
    {
        cout << "Penghapus dibatalkan.\n";
        return;
    }
    int i = nomor - 1;
    if (dipinjam[i] > 0)
    {
        cout << "Buku tidak bisa dihapus kerena masih ada yang meminjam.\n";
        return;
    }
    string namadihapus = judul[i];
    for (int j = i; j < jumlahbuku - 1; j++)
    {
        judul[j] = judul[j + 1];
        penulis[j] = penulis[j + 1];
        jenis[j] = jenis[j + 1];
        tahun[j] = tahun[j + 1];
        stok[j] = stok[j + 1];
        dipinjam[j] = dipinjam[j + 1];
        jumlahpinjam[j] = jumlahpinjam[j + 1];
    }
    jumlahbuku--;
    cout << "buku \"" << namadihapus << "\" Berhasil dihapus.\n";
}

// mengurutkan buku a-z dengan dubble sort
void urutkanbuku()
{
    cout << "\n--- Urutan Buku ---\n";
    if (jumlahbuku < 2)
    {
        cout << "Buku kurang dari 2, tidak perlu diurtkan.\n";
        return;
    }
    cout << "1. Jenis buku (A-Z), lalu judul (A-Z)\n";
    cout << "2. Judul (A-Z)";
    int pilihan = bacaangka("Pilih (1-2):", 1, 2);

    for (int i = 0; i < jumlahbuku - 1; i++)
    {
        for (int j = 0; j < jumlahbuku - 1 - i; j++)
        {
            bool tukar;
            string judulA = hurufkecil(judul[j]);
            string judulB = hurufkecil(judul[j + 1]);
            if (pilihan == 1)
            {
                string jenisA = hurufkecil(jenis[j]);
                string jenisB = hurufkecil(jenis[j + 1]);
                if (jenisA != jenisB)
                {
                    tukar = jenisA > jenisB;
                }
                else
                {
                    tukar = judulA > judulB;
                }
            }
            else
            {
                tukar = judulA > judulB;
            }
            if (tukar)
            {
                tukarbuku(j, j + 1);
            }
        }
    }
    cout << "Buku berhasil diurutkan.\n";
    tampilkanbuku();
}

// statistik sederhana
void tampilkanstatistik()
{
    cout << "\n--- Statistik Perpustakaan ---\n";
    if (jumlahbuku == 0)
    {
        cout << "Belum ada Data.\n";
        return;
    }
    int totalstok = 0, totalpinjam = 0;
    int terlama = 0, terbaru = 0, terpopuler = 0;

    for (int i = 0; i < jumlahbuku; i++)
    {
        totalstok += stok[i];
        totalpinjam += dipinjam[i];
        if (tahun[i] < tahun[terlama])
            terlama = i;
        if (tahun[i] > tahun[terbaru])
            terbaru = i;
        if (jumlahpinjam[i] > jumlahpinjam[terpopuler])
            terpopuler = i;
    }
    double persen = (double)totalpinjam / totalstok * 100;
    cout << "Judul buku :" << jumlahbuku << endl;
    cout << "Total eksemplar :" << totalstok << endl;
    cout << "Sedang dipinjam :" << totalpinjam << endl;
    cout << "Tersedia :" << (totalstok - totalpinjam) << endl;
    cout << fixed << setprecision(1);
    cout << "Persentasi dipinjam :" << persen << "%" << endl;
    cout << "Buku tertua :" << judul[terlama] << " (" << tahun[terlama] << ")\n";
    cout << "Buku terbaru :" << judul[terbaru] << "(" << tahun[terbaru] << ")\n";

    if (jumlahpinjam[terpopuler] > 0)
    {
        cout << "Buku terpopuler :" << judul[terpopuler] << "(dipijam " << jumlahpinjam[terpopuler] << "x)\n";
    }
    else
    {
        cout << "Buku terpopuler : belum ada pinjaman\n";
    }
    cout << "\nJumlah judul per jenis:\n";
    for (int k = 0; k < jumlah_jenis; k++)
    {
        int hitung = 0;
        for (int i = 0; i < jumlahbuku; i++)
        {
            if (jenis[i] == daftar_jenis[k])
            {
                hitung++;
            }
        }
        if (hitung > 0)
        {
            cout << "-" << left << setw(12) << daftar_jenis[k] << ":" << hitung << endl;
        }
    }
}

// program utama
int main()
{
    isidataawal();
    int pilihan;
    do
    {
        tampilkanmenu();
        pilihan = bacaangka("Pilih menu:", 0, 9);
        switch (pilihan)
        {
        case 1:
            tambahbuku();
            break;
        case 2:
            tampilkanbuku();
            break;
        case 3:
            caribuku();
            break;
        case 4:
            pinjambuku();
            break;
        case 5:
            kembalikanbuku();
            break;
        case 6:
            editbuku();
            break;
        case 7:
            hapusbuku();
            break;
        case 8:
            urutkanbuku();
            break;
        case 9:
            tampilkanstatistik();
            break;
        case 0:
            cout << "\nTerimakasih telah mengunakan program ini\n";
        }
        if (pilihan != 0)
        {
            jeda();
        }
    } while (pilihan != 0);
    return 0;
}