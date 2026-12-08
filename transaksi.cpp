#include <iostream>
#include "sipus.h"


void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Transaksi[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static void perbesar(DaftarTransaksi& d) {
    int kapBaru = d.kapasitas * 2;
    Transaksi* baru = new Transaksi[kapBaru];
    for (int i = 0; i < d.n; i++) baru[i] = d.data[i];
    delete[] d.data;
    d.data = baru;
    d.kapasitas = kapBaru;
}

Transaksi* cariTransaksi(DaftarTransaksi& t, int nomor) {
    for (int i = 0; i < t.n; i++)
        if (t.data[i].nomor == nomor) return &t.data[i];
    return nullptr;
}

bool tambahTransaksi(DaftarTransaksi& t, const Transaksi& x) {
    if (x.nomor < 1 || cariTransaksi(t, x.nomor) != nullptr) return false;
    if (!idAnggotaValid(x.idAnggota) || !kodeBukuValid(x.kodeBuku))
        return false;
    if (!tanggalValid(x.tglPinjam) || x.denda < 0) return false;
    if (x.selesai && (!tanggalValid(x.tglKembali) ||
                      selisihHari(x.tglPinjam, x.tglKembali) < 0))
        return false;
    if (t.n == t.kapasitas) perbesar(t);
    t.data[t.n++] = x;
    return true;
}

static bool kabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
}

static int hariDalamBulan(int bulan, int tahun) {
    static const int hari[12] = {31, 28, 31, 30, 31, 30,
                                 31, 31, 30, 31, 30, 31};
    if (bulan == 2 && kabisat(tahun)) return 29;
    return hari[bulan - 1];
}

bool tanggalValid(const Tanggal& t) {
    if (t.tahun < 1900 || t.tahun > 9999) return false;
    if (t.bulan < 1 || t.bulan > 12) return false;
    return t.hari >= 1 && t.hari <= hariDalamBulan(t.bulan, t.tahun);
}

static int nomorHari(const Tanggal& t) {
    int y = t.tahun, m = t.bulan, d = t.hari;
    if (m <= 2) y--;
    int era = y / 400;
    int yoe = y - era * 400;
    int mp = (m + 9) % 12;                 // Maret = 0
    int doy = (153 * mp + 2) / 5 + d - 1;
    int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe;
}

int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return nomorHari(akhir) - nomorHari(awal);
}

Tanggal tambahHari(const Tanggal& t, int jumlah) {
    Tanggal r = t;
    for (int i = 0; i < jumlah; i++) {
        r.hari++;
        if (r.hari > hariDalamBulan(r.bulan, r.tahun)) {
            r.hari = 1;
            r.bulan++;
            if (r.bulan > 12) {
                r.bulan = 1;
                r.tahun++;
            }
        }
    }
    return r;
}

string formatTanggal(const Tanggal& t) {
    return to_string(t.hari) + "/" + to_string(t.bulan) + "/" +
           to_string(t.tahun);
}

void hitungDenda(const Tanggal& pinjam, const Tanggal& kembali,
                 int& hariTerlambat, int& denda) {
    int lama = selisihHari(pinjam, kembali);
    hariTerlambat = (lama > HARI_PINJAM) ? lama - HARI_PINJAM : 0;
    denda = hariTerlambat * DENDA_HARIAN;
}

bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk,
                const Tanggal& tgl, string& pesan) {
    Anggota* ag = cariAnggota(a, idAg);
    if (ag == nullptr) {
        pesan = "Anggota " + idAg + " tidak ditemukan.";
        return false;
    }
    Buku* bk = cariKode(b, kodeBk);
    if (bk == nullptr) {
        pesan = "Buku " + kodeBk + " tidak ditemukan.";
        return false;
    }
    if (!tanggalValid(tgl)) {
        pesan = "Tanggal tidak valid.";
        return false;
    }
    if (ag->sedangPinjam >= MAKS_PINJAM) {
        pesan = "Anggota sudah meminjam " + to_string(MAKS_PINJAM) +
                " buku (batas maksimum).";
        return false;
    }
    if (bk->stok <= 0) {
        pesan = "Stok buku habis.";
        return false;
    }
    Transaksi baru = {t.n == 0 ? 1 : t.data[t.n - 1].nomor + 1,
                      idAg, kodeBk, tgl, {0, 0, 0}, false, 0};
    if (!tambahTransaksi(t, baru)) {
        pesan = "Transaksi gagal dicatat.";
        return false;
    }
    bk->stok--;           
    bk->totalDipinjam++;
    ag->sedangPinjam++;    
    pesan = "Berhasil.";
    return true;
}

bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk,
                const Tanggal& tgl) {
    string pesan;
    return pinjamBuku(t, b, a, idAg, kodeBk, tgl, pesan);
}

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl, string& pesan) {
    Transaksi* tr = cariTransaksi(t, nomor);
    if (tr == nullptr) {
        pesan = "Nomor transaksi tidak ditemukan.";
        return false;
    }
    if (tr->selesai) {
        pesan = "Buku pada transaksi ini sudah dikembalikan.";
        return false;
    }
    if (!tanggalValid(tgl)) {
        pesan = "Tanggal tidak valid.";
        return false;
    }
    if (selisihHari(tr->tglPinjam, tgl) < 0) {
        pesan = "Tanggal kembali lebih awal dari tanggal pinjam.";
        return false;
    }
    int terlambat;
    hitungDenda(tr->tglPinjam, tgl, terlambat, tr->denda);
    tr->tglKembali = tgl;
    tr->selesai = true;
    Buku* bk = cariKode(b, tr->kodeBuku);
    if (bk != nullptr) bk->stok++;
    Anggota* ag = cariAnggota(a, tr->idAnggota);
    if (ag != nullptr && ag->sedangPinjam > 0) ag->sedangPinjam--;
    if (terlambat > 0)
        pesan = "Terlambat " + to_string(terlambat) + " hari. Denda Rp" +
                to_string(tr->denda);
    else
        pesan = "Tepat waktu. Tidak ada denda.";
    return true;
}

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl) {
    string pesan;
    return kembalikanBuku(t, b, a, nomor, tgl, pesan);
}

bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kode) {
    for (int i = 0; i < t.n; i++)
        if (!t.data[i].selesai && t.data[i].kodeBuku == kode) return true;
    return false;
}

bool hapusBukuAman(DaftarBuku& b, const DaftarTransaksi& t,
                   const string& kode, string& pesan) {
    if (indeksKode(b, kode) == -1) {
        pesan = "Buku " + kode + " tidak ditemukan.";
        return false;
    }
    if (bukuSedangDipinjam(t, kode)) {
        pesan = "Buku masih dipinjam, tidak boleh dihapus.";
        return false;
    }
    hapusBuku(b, kode);
    pesan = "Buku berhasil dihapus.";
    return true;
}

int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) return 0;
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

int riwayatRekursif(const Transaksi arr[], int n, const string& idAnggota,
                    bool cetak) {
    if (n <= 0) return 0;
    int jml = riwayatRekursif(arr, n - 1, idAnggota, cetak);
    const Transaksi& x = arr[n - 1];
    if (x.idAnggota == idAnggota) {
        if (cetak) {
            cout << "  #" << x.nomor << "  " << x.kodeBuku << "  pinjam "
                 << formatTanggal(x.tglPinjam) << "  ";
            if (x.selesai)
                cout << "kembali " << formatTanggal(x.tglKembali)
                     << "  denda Rp" << x.denda << "\n";
            else
                cout << "(belum kembali)\n";
        }
        jml++;
    }
    return jml;
}
