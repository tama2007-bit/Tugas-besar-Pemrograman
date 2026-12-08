#include <iostream>
#include <iomanip>
#include <cctype>
#include "sipus.h"

void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Anggota[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarAnggota& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static void perbesar(DaftarAnggota& d) {
    int kapBaru = d.kapasitas * 2;
    Anggota* baru = new Anggota[kapBaru];
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapBaru;
}

bool idAnggotaValid(const string& id) {
    if (id.size() != 6 || id.compare(0, 3, "AG-") != 0) return false;
    for (int i = 3; i < 6; i++)
        if (!isdigit((unsigned char)id[i])) return false;
    return true;
}

Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].id == id) return &d.data[i];
    return nullptr;
}

bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    if (!idAnggotaValid(a.id)) return false;
    if (!teksValid(a.nama) || !teksValid(a.prodi)) return false;
    if (a.sedangPinjam < 0 || a.sedangPinjam > MAKS_PINJAM) return false;
    if (cariAnggota(d, a.id) != nullptr) return false;  
    if (d.n == d.kapasitas) perbesar(d);
    d.data[d.n++] = a;
    return true;
}

bool ubahAnggota(DaftarAnggota& d, const string& id,
                 const string& nama, const string& prodi) {
    Anggota* a = cariAnggota(d, id);
    if (a == nullptr) return false;
    if (!teksValid(nama) || !teksValid(prodi)) return false;
    a->nama = nama;
    a->prodi = prodi;
    return true;
}

static string potong(const string& s, size_t lebar) {
    return (s.size() > lebar) ? s.substr(0, lebar - 1) + "~" : s;
}

void tampilAnggota(const DaftarAnggota& d) {
    if (d.n == 0) {
        cout << ">> Belum ada data anggota.\n";
        return;
    }
    cout << left << setw(8) << "ID" << setw(26) << "Nama" << setw(22)
         << "Divisi" << "Dipinjam\n" << string(64, '-') << "\n";
    for (int i = 0; i < d.n; i++) {
        const Anggota& a = d.data[i];
        cout << left << setw(8) << a.id << setw(26) << potong(a.nama, 25)
             << setw(22) << potong(a.prodi, 21) << a.sedangPinjam << "/"
             << MAKS_PINJAM << "\n";
    }
    cout << "Total: " << d.n << " anggota (kapasitas array " << d.kapasitas
         << ")\n";
}
