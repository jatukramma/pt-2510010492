// daftar_berkas.cpp: menyimpan larik dari struct ke berkas teks (satu mahasiswa per
// baris) dan memuatnya kembali. Pola SiNilai v1.1. Pertemuan 14 Pemrograman Terstruktur.
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;

struct Mahasiswa
{
    string nama;
    string npm;
    double nilai_akhir;
    string huruf;
};

// Satu baris per mahasiswa: npm nilai_akhir huruf nama
// Nama ditaruh paling akhir karena boleh mengandung spasi.
bool simpanDaftar(const Mahasiswa daftar[], int jumlah, string nama_berkas)
{
    ofstream berkas(nama_berkas);
    if (!berkas.is_open())
    {
        return false;
    }
    for (int i = 0; i < jumlah; i++)
    {
        berkas << daftar[i].npm << " " << daftar[i].nilai_akhir << " "
               << daftar[i].huruf << " " << daftar[i].nama << "\n";
    }
    berkas.close();
    return true;
}

// Mengembalikan banyaknya kotak yang terisi; 0 kalau berkas tidak ada atau kosong.
int muatDaftar(Mahasiswa daftar[], string nama_berkas)
{
    ifstream berkas(nama_berkas);
    if (!berkas.is_open())
    {
        return 0;
    }
    int jumlah = 0;
    while (jumlah < MAKS && berkas >> daftar[jumlah].npm)
    { // gagal = berkas habis
        berkas >> daftar[jumlah].nilai_akhir >> daftar[jumlah].huruf;
        berkas.ignore();                      // buang satu spasi sebelum nama
        getline(berkas, daftar[jumlah].nama); // sisa baris = nama, boleh berspasi
        jumlah++;
    }
    berkas.close();
    return jumlah;
}

void cetakSemua(const Mahasiswa daftar[], int jumlah)
{
    for (int i = 0; i < jumlah; i++)
    {
        cout << "  [" << i << "] " << daftar[i].npm << "  " << left << setw(14)
             << daftar[i].nama << right << setw(7) << daftar[i].nilai_akhir
             << "  " << daftar[i].huruf << "\n";
    }
}

int main()
{
    cout << fixed << setprecision(2);

    Mahasiswa salinan[MAKS]; // larik lain, diisi dari berkas
    int n = muatDaftar(salinan, "coba.txt");
    cout << n << " mahasiswa dimuat dari coba.txt:\n";
    cetakSemua(salinan, n);

    return 0;
}
