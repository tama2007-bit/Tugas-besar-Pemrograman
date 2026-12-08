#include <fstream>
#include "sipus.h"

bool simpanData(const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t, const string& berkas) {
    ofstream f(berkas.c_str());
    if (!f) return false;
    for (int i = 0; i < b.n; i++) {
        const Buku& x = b.data[i];
        f << "B|" << x.kode << "|" << x.judul << "|" << x.penulis << "|"
          << x.kategori << "|" << x.tahun << "|" << x.stok << "|"
          << x.totalDipinjam << "\n";
    }
    for (int i = 0; i < a.n; i++) {
        const Anggota& x = a.data[i];
        f << "A|" << x.id << "|" << x.nama << "|" << x.prodi << "|"
          << x.sedangPinjam << "\n";
    }
    for (int i = 0; i < t.n; i++) {
        const Transaksi& x = t.data[i];
        f << "T|" << x.nomor << "|" << x.idAnggota << "|" << x.kodeBuku
          << "|" << x.tglPinjam.hari << "|" << x.tglPinjam.bulan << "|"
          << x.tglPinjam.tahun << "|" << x.tglKembali.hari << "|"
          << x.tglKembali.bulan << "|" << x.tglKembali.tahun << "|"
          << (x.selesai ? 1 : 0) << "|" << x.denda << "\n";
    }
    return f.good();
}


static int pecah(const string& s, char pemisah, string bagian[], int maks) {
    int n = 0;
    size_t awal = 0;
    while (n < maks) {
        size_t p = s.find(pemisah, awal);
        if (p == string::npos) {
            bagian[n++] = s.substr(awal);
            break;
        }
        bagian[n++] = s.substr(awal, p - awal);
        awal = p + 1;
    }
    return n;
}


bool muatData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
              const string& berkas) {
    ifstream f(berkas.c_str());
    if (!f) return false;

    DaftarBuku nb;
    DaftarAnggota na;
    DaftarTransaksi nt;
    inisialisasi(nb, 4);
    inisialisasi(na, 4);
    inisialisasi(nt, 4);

    bool ok = true;
    string baris, p[14];
    while (ok && getline(f, baris)) {
        if (!baris.empty() && baris[baris.size() - 1] == '\r')
            baris.erase(baris.size() - 1);
        if (baris.empty()) continue;
        int n = pecah(baris, '|', p, 14);

        if (p[0] == "B" && n == 8) {
            int kat, thn, stk, tot;
            if (parseInt(p[4], kat) && parseInt(p[5], thn) &&
                parseInt(p[6], stk) && parseInt(p[7], tot)) {
                Buku x = {p[1], p[2], p[3], kat, thn, stk, tot};
                ok = tambahBuku(nb, x);
            } else ok = false;
        } else if (p[0] == "A" && n == 5) {
            int sed;
            if (parseInt(p[4], sed)) {
                Anggota x = {p[1], p[2], p[3], sed};
                ok = tambahAnggota(na, x);
            } else ok = false;
        } else if (p[0] == "T" && n == 12) {
            int v[9];
            bool angkaOk = parseInt(p[1], v[0]);
            for (int i = 0; i < 6 && angkaOk; i++)
                angkaOk = parseInt(p[4 + i], v[1 + i]);
            if (angkaOk) angkaOk = parseInt(p[10], v[7]);
            if (angkaOk) angkaOk = parseInt(p[11], v[8]);
            if (angkaOk) {
                Transaksi x = {v[0], p[2], p[3], {v[1], v[2], v[3]},
                               {v[4], v[5], v[6]}, v[7] != 0, v[8]};
                ok = tambahTransaksi(nt, x);
            } else ok = false;
        } else {
            ok = false;
        }
    }

    if (!ok) {
        bebaskan(nb);
        bebaskan(na);
        bebaskan(nt);
        return false;
    }
    bebaskan(b);
    bebaskan(a);
    bebaskan(t);
    b = nb;
    a = na;
    t = nt;
    return true;
}
