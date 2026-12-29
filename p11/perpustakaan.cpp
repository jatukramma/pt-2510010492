#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

const int MAKS_BUKU = 100;

// Prototipe fungsi
string bacaTeks(string label);
int bacaBulat(string label, int bawah, int atas);
void tampilkanDaftarBuku(const string judul[], const string pengarang[],
                         const bool tersedia[], int jumlah);
int cariIndeksJudul(const string judul[], int jumlah, string dicari);
void cariJudul(const string judul[], const string pengarang[],
               const bool tersedia[], int jumlah);
int tambahBuku(string judul[], string pengarang[], bool tersedia[],
               int kaliDipinjam[], int jumlah);
void layaniPeminjaman(const string judul[], const string pengarang[],
                      bool tersedia[], int kaliDipinjam[], int jumlah);
int cetakBuktiPinjam(const string judul[], const string pengarang[],
                     const bool dipilih[], int jumlah);
void kembalikanBuku(const string judul[], bool tersedia[], int jumlah);
void cetakRekap(const string judul[], const bool tersedia[],
                const int kaliDipinjam[], int jumlah);
int indeksTerpopuler(const int kaliDipinjam[], int jumlah);

int main()
{
    string judul[MAKS_BUKU] = {
        "Pemrograman C++",
        "Dasar-Dasar Algoritma",
        "Belajar HTML dan CSS",
        "Struktur Data",
        "Pengantar Teknologi Informasi"};

    string pengarang[MAKS_BUKU] = {
        "Budi Raharjo",
        "Rinaldi Munir",
        "Abdul Kadir",
        "Andi Prasetyo",
        "Sutarman"};

    bool tersedia[MAKS_BUKU] = {true, true, true, true, true};
    int kaliDipinjam[MAKS_BUKU] = {0};
    int jumlah_buku = 5;
    int pilihan = 0;

    do
    {
        cout << "\n====================================\n";
        cout << "       SISTEM PERPUSTAKAAN MINI\n";
        cout << "====================================\n";
        cout << "1. Daftar Buku\n";
        cout << "2. Pinjam Buku\n";
        cout << "3. Kembalikan Buku\n";
        cout << "4. Cari Judul Buku\n";
        cout << "5. Rekap\n";
        cout << "6. Tambah Buku\n";
        cout << "0. Keluar\n";
        cout << "====================================\n";

        pilihan = bacaBulat("Pilihan", 0, 6);

        switch (pilihan)
        {
        case 1:
            tampilkanDaftarBuku(judul, pengarang, tersedia, jumlah_buku);
            break;
        case 2:
            layaniPeminjaman(judul, pengarang, tersedia, kaliDipinjam, jumlah_buku);
            break;
        case 3:
            kembalikanBuku(judul, tersedia, jumlah_buku);
            break;
        case 4:
            cariJudul(judul, pengarang, tersedia, jumlah_buku);
            break;
        case 5:
            cetakRekap(judul, tersedia, kaliDipinjam, jumlah_buku);
            break;
        case 6:
            jumlah_buku = tambahBuku(judul, pengarang, tersedia, kaliDipinjam, jumlah_buku);
            break;
        case 0:
            cout << "\nProgram perpustakaan ditutup.\n";
            break;
        }
    } while (pilihan != 0);

    return 0;
}

string bacaTeks(string label)
{
    cout << label;
    string teks;

    if (!getline(cin, teks))
    {
        cout << "\nInput berakhir. Program ditutup.\n";
        exit(0);
    }

    size_t awal = teks.find_first_not_of(" \t\r");
    if (awal == string::npos)
    {
        return "";
    }

    size_t akhir = teks.find_last_not_of(" \t\r");
    return teks.substr(awal, akhir - awal + 1);
}

int bacaBulat(string label, int bawah, int atas)
{
    while (true)
    {
        string pesan = label + " (" + to_string(bawah) + "-" + to_string(atas) + "): ";
        stringstream ss(bacaTeks(pesan));
        int n;
        char sisa;

        if (ss >> n && !(ss >> sisa) && n >= bawah && n <= atas)
        {
            return n;
        }

        cout << "Input tidak valid. Silakan coba lagi.\n";
    }
}

void tampilkanDaftarBuku(const string judul[], const string pengarang[],
                         const bool tersedia[], int jumlah)
{
    cout << "\n========== DAFTAR BUKU ==========\n";
    cout << left << setw(5) << "No." << setw(32) << "Judul"
         << setw(22) << "Pengarang" << "Status\n";
    cout << string(67, '-') << '\n';

    for (int i = 0; i < jumlah; i++)
    {
        cout << left << setw(5) << i + 1
             << setw(31) << judul[i] << ' '
             << setw(21) << pengarang[i] << ' '
             << (tersedia[i] ? "Tersedia" : "Dipinjam") << '\n';
    }

    cout << string(67, '-') << '\n';
}

int cariIndeksJudul(const string judul[], int jumlah, string dicari)
{
    for (int i = 0; i < jumlah; i++)
    {
        if (judul[i] == dicari)
        {
            return i;
        }
    }
    return -1;
}

void cariJudul(const string judul[], const string pengarang[],
               const bool tersedia[], int jumlah)
{
    cout << "\n========== CARI JUDUL BUKU ==========\n";

    string dicari = bacaTeks("Masukkan judul buku: ");
    int indeks = cariIndeksJudul(judul, jumlah, dicari);

    if (indeks == -1)
    {
        cout << "Buku dengan judul tersebut tidak ditemukan.\n";
        return;
    }

    cout << "\nBuku ditemukan!\n";
    cout << "Judul     : " << judul[indeks] << '\n';
    cout << "Pengarang : " << pengarang[indeks] << '\n';
    cout << "Status    : " << (tersedia[indeks] ? "Tersedia" : "Dipinjam") << '\n';
}

int tambahBuku(string judul[], string pengarang[], bool tersedia[],
               int kaliDipinjam[], int jumlah)
{
    cout << "\n========== TAMBAH BUKU ==========\n";

    if (jumlah >= MAKS_BUKU)
    {
        cout << "Gagal: daftar buku sudah penuh.\n";
        return jumlah;
    }

    string judulBaru = bacaTeks("Judul buku : ");
    if (judulBaru == "")
    {
        cout << "Gagal: judul tidak boleh kosong.\n";
        return jumlah;
    }
    if (cariIndeksJudul(judul, jumlah, judulBaru) != -1)
    {
        cout << "Gagal: judul tersebut sudah ada.\n";
        return jumlah;
    }

    string pengarangBaru = bacaTeks("Pengarang  : ");
    if (pengarangBaru == "")
    {
        cout << "Gagal: pengarang tidak boleh kosong.\n";
        return jumlah;
    }

    judul[jumlah] = judulBaru;
    pengarang[jumlah] = pengarangBaru;
    tersedia[jumlah] = true;
    kaliDipinjam[jumlah] = 0;

    cout << "Buku berhasil ditambahkan.\n";
    return jumlah + 1;
}

void layaniPeminjaman(const string judul[], const string pengarang[],
                      bool tersedia[], int kaliDipinjam[], int jumlah)
{
    cout << "\n========== PINJAM BUKU ==========\n";
    tampilkanDaftarBuku(judul, pengarang, tersedia, jumlah);

    bool dipilih[MAKS_BUKU] = {false};

    while (true)
    {
        int nomor = bacaBulat("Nomor buku, 0 = selesai", 0, jumlah);
        if (nomor == 0)
        {
            break;
        }

        int indeks = nomor - 1;
        if (tersedia[indeks])
        {
            tersedia[indeks] = false;
            kaliDipinjam[indeks]++;
            dipilih[indeks] = true;
            cout << "Berhasil meminjam buku: " << judul[indeks] << '\n';
        }
        else
        {
            cout << "Maaf, buku tersebut sedang dipinjam.\n";
        }
    }

    cetakBuktiPinjam(judul, pengarang, dipilih, jumlah);
}

int cetakBuktiPinjam(const string judul[], const string pengarang[],
                     const bool dipilih[], int jumlah)
{
    int banyak = 0;

    for (int i = 0; i < jumlah; i++)
    {
        if (dipilih[i])
        {
            if (banyak == 0)
            {
                cout << "\n---------- BUKTI PINJAM ----------\n";
            }
            banyak++;
            cout << banyak << ". " << judul[i] << " - " << pengarang[i] << '\n';
        }
    }

    if (banyak == 0)
    {
        cout << "Tidak ada buku yang dipinjam.\n";
    }
    else
    {
        cout << "Total buku: " << banyak << '\n';
    }

    return banyak;
}

void kembalikanBuku(const string judul[], bool tersedia[], int jumlah)
{
    cout << "\n========== KEMBALIKAN BUKU ==========\n";

    int indeks = bacaBulat("Masukkan nomor buku", 1, jumlah) - 1;

    if (!tersedia[indeks])
    {
        tersedia[indeks] = true;
        cout << "Berhasil mengembalikan buku: " << judul[indeks] << '\n';
    }
    else
    {
        cout << "Buku tersebut sudah tersedia.\n";
    }
}

void cetakRekap(const string judul[], const bool tersedia[],
                const int kaliDipinjam[], int jumlah)
{
    cout << "\n========== REKAP ==========\n";

    int total = 0;
    int masihDipinjam = 0;

    for (int i = 0; i < jumlah; i++)
    {
        total += kaliDipinjam[i];
        if (!tersedia[i])
        {
            masihDipinjam++;
            cout << "Masih dipinjam: " << judul[i] << '\n';
        }
    }

    cout << "Total peminjaman      : " << total << '\n';
    cout << "Buku masih dipinjam   : " << masihDipinjam << '\n';

    int indeks = indeksTerpopuler(kaliDipinjam, jumlah);
    if (indeks == -1)
    {
        cout << "Buku terpopuler       : belum ada peminjaman\n";
    }
    else
    {
        cout << "Buku terpopuler       : " << judul[indeks]
             << " (" << kaliDipinjam[indeks] << " kali)\n";
    }
}

int indeksTerpopuler(const int kaliDipinjam[], int jumlah)
{
    int terbaik = -1;
    int terbanyak = 0;

    for (int i = 0; i < jumlah; i++)
    {
        if (kaliDipinjam[i] > terbanyak)
        {
            terbanyak = kaliDipinjam[i];
            terbaik = i;
        }
    }
    return terbaik;
}
