#include <iostream>
#include <iomanip>
#include "sipus.h"


void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN], int tahun) {
    for (int i = 0; i < JML_KATEGORI; i++)
        for (int j = 0; j < JML_BULAN; j++) rekap[i][j] = 0;

    for (int k = 0; k < t.n; k++) {
        const Transaksi& x = t.data[k];
        if (tahun != 0 && x.tglPinjam.tahun != tahun) continue;
        int idx = indeksKode(b, x.kodeBuku);
        if (idx == -1) continue;        
        int kat = b.data[idx].kategori;
        rekap[kat][x.tglPinjam.bulan - 1]++;
    }
}

int kategoriTerpopuler(const int rekap[][JML_BULAN]) {
    int terbaik = -1, maks = 0;
    for (int i = 0; i < JML_KATEGORI; i++) {
        int total = 0;
        for (int j = 0; j < JML_BULAN; j++) total += rekap[i][j];
        if (total > maks) {
            maks = total;
            terbaik = i;
        }
    }
    return terbaik;
}

void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]) {
    static const char* bln[JML_BULAN] = {"Jan", "Feb", "Mar", "Apr", "Mei",
                                         "Jun", "Jul", "Agu", "Sep", "Okt",
                                         "Nov", "Des"};
    int totalKolom[JML_BULAN] = {0};
    int totalSemua = 0;

    cout << "REKAP PEMINJAMAN\n" << left << setw(14) << "Kategori";
    for (int j = 0; j < JML_BULAN; j++) cout << right << setw(5) << bln[j];
    cout << right << setw(7) << "Total" << "\n"
         << string(14 + 5 * JML_BULAN + 7, '-') << "\n";

    for (int i = 0; i < JML_KATEGORI; i++) {
        int totalBaris = 0;
        cout << left << setw(14) << namaKategori[i];
        for (int j = 0; j < JML_BULAN; j++) {
            cout << right << setw(5) << rekap[i][j];
            totalBaris += rekap[i][j];
            totalKolom[j] += rekap[i][j];
        }
        totalSemua += totalBaris;
        cout << right << setw(7) << totalBaris << "\n";
    }
    cout << string(14 + 5 * JML_BULAN + 7, '-') << "\n"
         << left << setw(14) << "Total";
    for (int j = 0; j < JML_BULAN; j++)
        cout << right << setw(5) << totalKolom[j];
    cout << right << setw(7) << totalSemua << "\n" << left;

    int pop = kategoriTerpopuler(rekap);
    if (pop == -1) cout << ">> Belum ada data peminjaman.\n";
    else cout << ">> Kategori terpopuler: " << namaKategori[pop] << "\n";
}
