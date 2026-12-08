#include <iostream>
#include <iomanip>
#include <cctype>
#include "sipus.h"

void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static void perbesar(DaftarBuku& d) {
    int kapBaru = d.kapasitas * 2;
    Buku* baru = new Buku[kapBaru];
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapBaru;
}

bool kodeBukuValid(const string& k) {
    if (k.size() != 6 || k.compare(0, 3, "BK-") != 0) return false;
    for (int i = 3; i < 6; i++)
        if (!isdigit((unsigned char)k[i])) return false;
    return true;
}

int indeksKode(const DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) return i;
    return -1;
}

Buku* cariKode(DaftarBuku& d, const string& kode) {
    int i = indeksKode(d, kode);
    return (i == -1) ? nullptr : &d.data[i];
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!kodeBukuValid(b.kode)) return false;
    if (!teksValid(b.judul) || !teksValid(b.penulis)) return false;
    if (b.kategori < 0 || b.kategori >= JML_KATEGORI) return false;
    if (b.tahun < 1900 || b.tahun > 2100) return false;
    if (b.stok < 0 || b.totalDipinjam < 0) return false;
    if (indeksKode(d, b.kode) != -1) return false;  // kode harus unik
    if (d.n == d.kapasitas) perbesar(d);
    d.data[d.n++] = b;
    return true;
}

bool hapusBuku(DaftarBuku& d, const string& kode) {
    int i = indeksKode(d, kode);
    if (i == -1) return false;
    for (int j = i; j < d.n - 1; j++) d.data[j] = d.data[j + 1];
    d.n--;
    return true;
}

bool ubahBuku(DaftarBuku& d, const string& kode, const string& judul,
              const string& penulis, int kategori, int tahun, int stok) {
    Buku* b = cariKode(d, kode);
    if (b == nullptr) return false;
    if (!teksValid(judul) || !teksValid(penulis)) return false;
    if (kategori < 0 || kategori >= JML_KATEGORI) return false;
    if (tahun < 1900 || tahun > 2100 || stok < 0) return false;
    b->judul = judul;
    b->penulis = penulis;
    b->kategori = kategori;
    b->tahun = tahun;
    b->stok = stok;
    return true;
}

static string potong(const string& s, size_t lebar) {
    return (s.size() > lebar) ? s.substr(0, lebar - 1) + "~" : s;
}

void tampilHeaderBuku() {
    cout << left << setw(8) << "Kode" << setw(28) << "Judul"
         << setw(18) << "Penulis" << setw(13) << "Kategori"
         << setw(6) << "Thn" << setw(6) << "Stok" << "Dipinjam\n"
         << string(86, '-') << "\n";
}

void tampilBaris(const Buku& b) {
    cout << left << setw(8) << b.kode << setw(28) << potong(b.judul, 27)
         << setw(18) << potong(b.penulis, 17) << setw(13)
         << NAMA_KATEGORI[b.kategori] << setw(6) << b.tahun << setw(6)
         << b.stok << b.totalDipinjam << "\n";
}

void tampilBuku(const DaftarBuku& d) {
    if (d.n == 0) {
        cout << ">> Belum ada data buku.\n";
        return;
    }
    tampilHeaderBuku();
    for (int i = 0; i < d.n; i++) tampilBaris(d.data[i]);
    cout << "Total: " << d.n << " judul (kapasitas array " << d.kapasitas
         << ")\n";
}

static bool judulCocok(const Buku& b, const string& kataKecil) {
    return keHurufKecil(b.judul).find(kataKecil) != string::npos;
}

int hitungJudulCocok(const DaftarBuku& d, const string& kata) {
    string k = keHurufKecil(kata);
    int jml = 0;
    for (int i = 0; i < d.n; i++)
        if (judulCocok(d.data[i], k)) jml++;
    return jml;
}

void cariJudul(const DaftarBuku& d, const string& kata) {
    string k = keHurufKecil(kata);
    int jml = 0;
    for (int i = 0; i < d.n; i++) {
        if (judulCocok(d.data[i], k)) {
            if (jml == 0) tampilHeaderBuku();
            tampilBaris(d.data[i]);
            jml++;
        }
    }
    if (jml == 0) cout << ">> Tidak ada judul yang memuat \"" << kata << "\".\n";
    else cout << ">> Ditemukan " << jml << " buku.\n";
}

int binarySearchKode(const Buku arr[], int kiri, int kanan,
                     const string& kode) {
    if (kiri > kanan) return -1;                  
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah;  
    if (kode < arr[tengah].kode)
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

static bool lebihKecil(const Buku& a, const Buku& b, Kriteria k) {
    switch (k) {
    case URUT_KODE:
        return a.kode < b.kode;
    case URUT_JUDUL: {
        string ja = keHurufKecil(a.judul), jb = keHurufKecil(b.judul);
        if (ja != jb) return ja < jb;
        return a.kode < b.kode;
    }
    case URUT_JUMLAH:
        if (a.totalDipinjam != b.totalDipinjam)
            return a.totalDipinjam > b.totalDipinjam;  
        return a.kode < b.kode;
    }
    return false;
}

void urutSeleksi(DaftarBuku& d, Kriteria k, long& banding) {
    banding = 0;
    for (int i = 0; i < d.n - 1; i++) {
        int terkecil = i;
        for (int j = i + 1; j < d.n; j++) {
            banding++;
            if (lebihKecil(d.data[j], d.data[terkecil], k)) terkecil = j;
        }
        if (terkecil != i) {
            Buku tmp = d.data[i];
            d.data[i] = d.data[terkecil];
            d.data[terkecil] = tmp;
        }
    }
}

void urutkanKode(DaftarBuku& d) {
    long b;
    urutSeleksi(d, URUT_KODE, b);
}
void urutkanJudul(DaftarBuku& d) {
    long b;
    urutSeleksi(d, URUT_JUDUL, b);
}
void urutkanJumlah(DaftarBuku& d) {
    long b;
    urutSeleksi(d, URUT_JUMLAH, b);
}

// Merge sort rekursif
static void gabung(Buku* a, Buku* tmp, int l, int m, int r, Kriteria k,
                   long& banding) {
    int i = l, j = m + 1, p = l;
    while (i <= m && j <= r) {
        banding++;
        if (lebihKecil(a[j], a[i], k)) tmp[p++] = a[j++];
        else tmp[p++] = a[i++];
    }
    while (i <= m) tmp[p++] = a[i++];
    while (j <= r) tmp[p++] = a[j++];
    for (p = l; p <= r; p++) a[p] = tmp[p];
}

static void msort(Buku* a, Buku* tmp, int l, int r, Kriteria k,
                  long& banding) {
    if (l >= r) return;                
    int m = l + (r - l) / 2;
    msort(a, tmp, l, m, k, banding);
    msort(a, tmp, m + 1, r, k, banding);
    gabung(a, tmp, l, m, r, k, banding);
}

void urutMerge(DaftarBuku& d, Kriteria k, long& banding) {
    banding = 0;
    if (d.n < 2) return;
    Buku* tmp = new Buku[d.n];
    msort(d.data, tmp, 0, d.n - 1, k, banding);
    delete[] tmp;
}
