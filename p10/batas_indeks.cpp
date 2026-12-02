// Compiler TIDAK menjaga batas larik. Indeks di luar 0 sampai JUMLAH - 1 tetap lolos compile,
// tetapi membaca kotak milik orang lain: hasilnya sampah, atau program mati tanpa pesan.
// Yang menjaga batas adalah kamu: periksa indeks sebelum dipakai.

#include <iostream>

using namespace std;

int main()
{
    const int JUMLAH = 16;
    int hadir[JUMLAH] = {};

    int pertemuan = 0;

    cout << "Nomor pertemuan yang dihadiri (1 sampai " << JUMLAH << "): ";
    cin >> pertemuan;

    if (pertemuan < 1 || pertemuan > JUMLAH)
    {
        cout << "Pertemuan " << pertemuan
             << " di luar batas.\n";
    }
    else
    {
        hadir[pertemuan - 1] = 1;
        cout << "Kehadiran pertemuan "
             << pertemuan << " berhasil ditandai.\n";
    }

    cout << "\nDeretan kehadiran:\n";

    for (int i = 0; i < JUMLAH; i++)
    {
        cout << hadir[i] << " ";
    }

    cout << "\n";

    return 0;
}
