#include <iostream>
#include "sipus.h"

static const string BERKAS_DATA = "data_sipus.txt";

static bool bacaKategori(int& kat) {
    for (int i = 0; i < JML_KATEGORI; i++)
        cout << "  " << (i + 1) << ". " << NAMA_KATEGORI[i] << "\n";
    if (!bacaInt("Kategori (1-" + to_string(JML_KATEGORI) + ") : ", kat, 1,
                 JML_KATEGORI))
        return false;
    kat--;
    return true;
}

static bool bacaKodeBuku(const string& prompt, string& kode) {
    while (true) {
        if (!bacaBaris(prompt, kode)) return false;
        kode = keHurufBesar(kode);
        if (kodeBukuValid(kode)) return true;
        cout << ">> Format kode harus BK-xxx (contoh: BK-001).\n";
    }
}

static bool bacaIdAnggota(const string& prompt, string& id) {
    while (true) {
        if (!bacaBaris(prompt, id)) return false;
        id = keHurufBesar(id);
        if (idAnggotaValid(id)) return true;
        cout << ">> Format ID harus AG-xxx (contoh: AG-001).\n";
    }
}

static void menuBuku(DaftarBuku& buku, const DaftarTransaksi& trx) {
    int p;
    do {
        cout << "\n--- Kelola Buku ---\n1. Tambah\n2. Ubah\n3. Hapus\n"
                "4. Tampilkan\n0. Kembali\n";
        if (!bacaInt("Pilihan: ", p, 0, 4)) return;
        string kode, judul, penulis, pesan;
        int kat, tahun, stok;
        switch (p) {
        case 1:
            if (!bacaKodeBuku("Kode buku (BK-xxx) : ", kode)) return;
            if (indeksKode(buku, kode) != -1) {
                cout << ">> GAGAL: kode " << kode << " sudah dipakai.\n";
                break;
            }
            if (!bacaTeks("Judul              : ", judul)) return;
            if (!bacaTeks("Penulis            : ", penulis)) return;
            if (!bacaKategori(kat)) return;
            if (!bacaInt("Tahun terbit       : ", tahun, 1900, 2100)) return;
            if (!bacaInt("Stok               : ", stok, 0, 9999)) return;
            if (tambahBuku(buku, {kode, judul, penulis, kat, tahun, stok, 0}))
                cout << ">> Buku berhasil ditambahkan.\n";
            else
                cout << ">> GAGAL menambahkan buku.\n";
            break;
        case 2: {
            if (!bacaKodeBuku("Kode buku yang diubah : ", kode)) return;
            Buku* b = cariKode(buku, kode);
            if (b == nullptr) {
                cout << ">> Buku tidak ditemukan.\n";
                break;
            }
            tampilHeaderBuku();
            tampilBaris(*b);
            if (!bacaTeks("Judul baru   : ", judul)) return;
            if (!bacaTeks("Penulis baru : ", penulis)) return;
            if (!bacaKategori(kat)) return;
            if (!bacaInt("Tahun baru   : ", tahun, 1900, 2100)) return;
            if (!bacaInt("Stok baru    : ", stok, 0, 9999)) return;
            if (ubahBuku(buku, kode, judul, penulis, kat, tahun, stok))
                cout << ">> Data buku diperbarui.\n";
            else
                cout << ">> GAGAL memperbarui buku.\n";
            break;
        }
        case 3:
            if (!bacaKodeBuku("Kode buku yang dihapus : ", kode)) return;
            hapusBukuAman(buku, trx, kode, pesan);
            cout << ">> " << pesan << "\n";
            break;
        case 4:
            tampilBuku(buku);
            break;
        }
    } while (p != 0);
}

static void menuAnggota(DaftarAnggota& anggota) {
    int p;
    do {
        cout << "\n--- Kelola Anggota ---\n1. Tambah\n2. Ubah\n"
                "3. Tampilkan\n0. Kembali\n";
        if (!bacaInt("Pilihan: ", p, 0, 3)) return;
        string id, nama, prodi;
        switch (p) {
        case 1:
            if (!bacaIdAnggota("ID anggota (AG-xxx) : ", id)) return;
            if (cariAnggota(anggota, id) != nullptr) {
                cout << ">> GAGAL: ID " << id << " sudah dipakai.\n";
                break;
            }
            if (!bacaTeks("Nama                : ", nama)) return;
            if (!bacaTeks("Program studi       : ", prodi)) return;
            if (tambahAnggota(anggota, {id, nama, prodi, 0}))
                cout << ">> Anggota berhasil ditambahkan.\n";
            else
                cout << ">> GAGAL menambahkan anggota.\n";
            break;
        case 2:
            if (!bacaIdAnggota("ID anggota yang diubah : ", id)) return;
            if (cariAnggota(anggota, id) == nullptr) {
                cout << ">> Anggota tidak ditemukan.\n";
                break;
            }
            if (!bacaTeks("Nama baru          : ", nama)) return;
            if (!bacaTeks("Program studi baru : ", prodi)) return;
            if (ubahAnggota(anggota, id, nama, prodi))
                cout << ">> Data anggota diperbarui.\n";
            else
                cout << ">> GAGAL memperbarui anggota.\n";
            break;
        case 3:
            tampilAnggota(anggota);
            break;
        }
    } while (p != 0);
}

static void menuDaftar(DaftarBuku& buku) {
    int p;
    do {
        cout << "\n--- Daftar Buku ---\n1. Tampilkan\n2. Urutkan berdasarkan kode\n"
                "3. Urutkan berdasarkan judul\n"
                "4. Urutkan berdasarkan jumlah dipinjam (terbanyak dulu)\n"
                "0. Kembali\n";
        if (!bacaInt("Pilihan: ", p, 0, 4)) return;
        if (p == 1) {
            tampilBuku(buku);
        } else if (p >= 2 && p <= 4) {
            Kriteria k = (p == 2) ? URUT_KODE
                         : (p == 3) ? URUT_JUDUL : URUT_JUMLAH;
            int algo;
            if (!bacaInt("Algoritma (1=Selection sort, 2=Merge sort rekursif): ",
                         algo, 1, 2))
                return;
            long banding;
            if (algo == 1) urutSeleksi(buku, k, banding);
            else urutMerge(buku, k, banding);
            cout << ">> Terurut. Jumlah perbandingan: " << banding << "\n";
            tampilBuku(buku);
        }
    } while (p != 0);
}

static void menuPinjam(DaftarTransaksi& trx, DaftarBuku& buku,
                       DaftarAnggota& anggota) {
    string id, kode, pesan;
    Tanggal tgl;
    if (!bacaIdAnggota("ID anggota : ", id)) return;
    if (!bacaKodeBuku("Kode buku  : ", kode)) return;
    if (!bacaTanggal("Tanggal (hari bulan tahun) : ", tgl)) return;
    if (pinjamBuku(trx, buku, anggota, id, kode, tgl, pesan)) {
        cout << ">> Berhasil. Nomor transaksi: " << trx.data[trx.n - 1].nomor
             << "\n>> Batas kembali: "
             << formatTanggal(tambahHari(tgl, HARI_PINJAM)) << " ("
             << HARI_PINJAM << " hari)\n";
    } else {
        cout << ">> GAGAL: " << pesan << "\n";
    }
}

static void menuKembali(DaftarTransaksi& trx, DaftarBuku& buku,
                        DaftarAnggota& anggota) {
    int nomor;
    Tanggal tgl;
    string pesan;
    cout << "Transaksi yang belum kembali:\n";
    int jml = 0;
    for (int i = 0; i < trx.n; i++) {
        const Transaksi& x = trx.data[i];
        if (!x.selesai) {
            cout << "  #" << x.nomor << "  " << x.idAnggota << "  "
                 << x.kodeBuku << "  pinjam " << formatTanggal(x.tglPinjam)
                 << "\n";
            jml++;
        }
    }
    if (jml == 0) {
        cout << "  (tidak ada)\n";
        return;
    }
    if (!bacaInt("Nomor transaksi : ", nomor, 1, 999999)) return;
    if (!bacaTanggal("Tanggal kembali (hari bulan tahun) : ", tgl)) return;
    if (kembalikanBuku(trx, buku, anggota, nomor, tgl, pesan))
        cout << ">> Berhasil. " << pesan << "\n";
    else
        cout << ">> GAGAL: " << pesan << "\n";
}

static void menuCari(DaftarBuku& buku) {
    int p;
    do {
        cout << "\n--- Cari Buku ---\n1. Berdasarkan potongan judul\n"
                "2. Berdasarkan kode (binary search)\n0. Kembali\n";
        if (!bacaInt("Pilihan: ", p, 0, 2)) return;
        if (p == 1) {
            string kata;
            if (!bacaTeks("Kata kunci judul : ", kata)) return;
            cariJudul(buku, kata);
        } else if (p == 2) {
            string kode;
            if (!bacaKodeBuku("Kode buku : ", kode)) return;
            urutkanKode(buku);  
            int pos = binarySearchKode(buku.data, 0, buku.n - 1, kode);
            if (pos == -1) {
                cout << ">> Kode " << kode << " tidak ditemukan.\n";
            } else {
                tampilHeaderBuku();
                tampilBaris(buku.data[pos]);
            }
        }
    } while (p != 0);
}

static void menuLaporan(const DaftarTransaksi& trx, const DaftarBuku& buku,
                        DaftarAnggota& anggota) {
    int p;
    do {
        cout << "\n--- Laporan ---\n1. Rekap peminjaman kategori x bulan\n"
                "2. Total denda seluruh transaksi\n"
                "3. Riwayat transaksi anggota\n0. Kembali\n";
        if (!bacaInt("Pilihan: ", p, 0, 3)) return;
        if (p == 1) {
            int tahun;
            if (!bacaInt("Tahun (0 = semua tahun) : ", tahun, 0, 9999))
                return;
            int rekap[JML_KATEGORI][JML_BULAN];
            isiRekap(trx, buku, rekap, tahun);
            if (tahun != 0) cout << "Tahun " << tahun << "\n";
            tampilRekap(rekap, NAMA_KATEGORI);
        } else if (p == 2) {
            cout << ">> Total denda: Rp"
                 << totalDendaRekursif(trx.data, trx.n) << "\n";
        } else if (p == 3) {
            string id;
            if (!bacaIdAnggota("ID anggota : ", id)) return;
            Anggota* a = cariAnggota(anggota, id);
            if (a == nullptr) {
                cout << ">> Anggota tidak ditemukan.\n";
                continue;
            }
            cout << "Riwayat " << a->id << " - " << a->nama << ":\n";
            int jml = riwayatRekursif(trx.data, trx.n, id, true);
            if (jml == 0) cout << "  (belum ada transaksi)\n";
            else cout << ">> " << jml << " transaksi.\n";
        }
    } while (p != 0);
}

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    inisialisasi(buku, 4);      
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);

    if (muatData(buku, anggota, transaksi, BERKAS_DATA))
        cout << ">> Data dimuat dari " << BERKAS_DATA << ".\n";

    int pilihan;
    do {
        cout << "\n===== SiPus: Perpustakaan Mini =====\n"
             << "1. Kelola Buku       5. Kembalikan Buku\n"
             << "2. Kelola Anggota    6. Cari Buku\n"
             << "3. Daftar Buku       7. Laporan Bulanan\n"
             << "4. Pinjam Buku       8. Simpan Data\n"
             << "9. Muat Data         0. Keluar\n";
        if (!bacaInt("Pilihan: ", pilihan, 0, 9)) pilihan = 0;  // EOF
        switch (pilihan) {
        case 1: menuBuku(buku, transaksi); break;
        case 2: menuAnggota(anggota); break;
        case 3: menuDaftar(buku); break;
        case 4: menuPinjam(transaksi, buku, anggota); break;
        case 5: menuKembali(transaksi, buku, anggota); break;
        case 6: menuCari(buku); break;
        case 7: menuLaporan(transaksi, buku, anggota); break;
        case 8:
            if (simpanData(buku, anggota, transaksi, BERKAS_DATA))
                cout << ">> Data disimpan ke " << BERKAS_DATA << ".\n";
            else
                cout << ">> GAGAL menyimpan data.\n";
            break;
        case 9:
            if (muatData(buku, anggota, transaksi, BERKAS_DATA))
                cout << ">> Data dimuat dari " << BERKAS_DATA << ".\n";
            else
                cout << ">> GAGAL memuat data (berkas tidak ada/rusak).\n";
            break;
        }
    } while (pilihan != 0);

    int simpan;
    cout << "Simpan data sebelum keluar? (1=ya, 0=tidak): ";
    cin.clear();
    string s;
    if (getline(cin, s) && parseInt(s, simpan) && simpan == 1) {
        if (simpanData(buku, anggota, transaksi, BERKAS_DATA))
            cout << ">> Data disimpan.\n";
    }
    cout << "\n";

    bebaskan(buku);       
    bebaskan(anggota);
    bebaskan(transaksi);
    return 0;
}
