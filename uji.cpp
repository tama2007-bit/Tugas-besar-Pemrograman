#include <iostream>
#include <cstdio>
#include "sipus.h"

int lulus = 0, gagal = 0;
void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << endl;
    kondisi ? lulus++ : gagal++;
}

// Kode buku "BK-" + 3 digit dari angka i
static string kodeBk(int i) {
    string s = to_string(i);
    return "BK-" + string(3 - s.size(), '0') + s;
}

// Data awal: 6 buku dan 2 anggota (kapasitas awal sengaja kecil)
static void siapkan(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t) {
    inisialisasi(b, 2);
    inisialisasi(a, 2);
    inisialisasi(t, 2);
    tambahBuku(b, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 0});
    tambahBuku(b, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 0});
    tambahBuku(b, {"BK-003", "Basis Data", "Sari", 1, 2022, 2, 0});
    tambahBuku(b, {"BK-004", "Jaringan Komputer", "Rudi", 2, 2021, 5, 0});
    tambahBuku(b, {"BK-005", "Kalkulus", "Dewi", 3, 2020, 4, 0});
    tambahBuku(b, {"BK-006", "Pengantar Umum", "Joko", 4, 2019, 1, 0});
    tambahAnggota(a, {"AG-001", "Ani", "Teknik Informatika", 0});
    tambahAnggota(a, {"AG-002", "Budi", "Sistem Informasi", 0});
}

int main() {
    // ===== F1: kelola buku =====
    {
        DaftarBuku d;
        inisialisasi(d, 2);
        tambahBuku(d, {"BK-002", "Struktur Data", "Wati", 0, 2024, 3, 0});
        tambahBuku(d, {"BK-001", "Algoritma", "Budi", 0, 2023, 1, 0});
        tambahBuku(d, {"BK-003", "Basis Data", "Sari", 1, 2022, 2, 0});
        cek(d.n == 3 && d.kapasitas >= 3, "F1 array buku membesar");

        Buku ganda = {"BK-001", "X", "Y", 0, 2020, 1, 0};
        cek(!tambahBuku(d, ganda), "F1 kode ganda ditolak");
        Buku salah = {"BK-1", "X", "Y", 0, 2020, 1, 0};
        cek(!tambahBuku(d, salah), "F1 format kode salah ditolak");

        cek(hapusBuku(d, "BK-002") && d.n == 2 && indeksKode(d, "BK-002") == -1,
            "F1 hapus buku");
        cek(!hapusBuku(d, "BK-999"), "F1 hapus kode tidak ada ditolak");
        cek(ubahBuku(d, "BK-001", "Algoritma II", "Budi", 0, 2024, 7) &&
                cariKode(d, "BK-001")->judul == "Algoritma II" &&
                cariKode(d, "BK-001")->stok == 7,
            "F1 ubah buku");
        bebaskan(d);
        cek(d.data == nullptr, "memori buku dibebaskan");
    }

    // ===== F2: kelola anggota =====
    {
        DaftarAnggota a;
        inisialisasi(a, 1);
        tambahAnggota(a, {"AG-001", "Ani", "TI", 0});
        tambahAnggota(a, {"AG-002", "Budi", "SI", 0});
        tambahAnggota(a, {"AG-003", "Citra", "TI", 0});
        cek(a.n == 3 && a.kapasitas >= 3, "F2 array anggota membesar");
        cek(!tambahAnggota(a, {"AG-002", "Lain", "TI", 0}),
            "F2 ID ganda ditolak");
        cek(!tambahAnggota(a, {"AGX-04", "Dodi", "TI", 0}),
            "F2 format ID salah ditolak");
        cek(ubahAnggota(a, "AG-003", "Citra Lestari", "SI") &&
                cariAnggota(a, "AG-003")->nama == "Citra Lestari",
            "F2 ubah anggota");
        bebaskan(a);
        cek(a.data == nullptr, "memori anggota dibebaskan");
    }

    // ===== F3: peminjaman =====
    {
        DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
        siapkan(b, a, t);
        Tanggal tg = {1, 11, 2026};
        cek(pinjamBuku(t, b, a, "AG-001", "BK-002", tg) &&
                cariKode(b, "BK-002")->stok == 2 &&
                cariKode(b, "BK-002")->totalDipinjam == 1 &&
                cariAnggota(a, "AG-001")->sedangPinjam == 1 && t.n == 1,
            "F3 pinjam berhasil mengubah stok, anggota, transaksi");

        cek(pinjamBuku(t, b, a, "AG-002", "BK-001", tg) &&
                cariKode(b, "BK-001")->stok == 0,
            "F3 meminjam stok terakhir");
        cek(!pinjamBuku(t, b, a, "AG-001", "BK-001", tg),
            "F3 stok 0 ditolak");

        pinjamBuku(t, b, a, "AG-001", "BK-003", tg);
        pinjamBuku(t, b, a, "AG-001", "BK-004", tg);   // buku ke-3
        cek(cariAnggota(a, "AG-001")->sedangPinjam == MAKS_PINJAM,
            "F3 anggota mencapai 3 buku");
        cek(!pinjamBuku(t, b, a, "AG-001", "BK-005", tg) &&
                cariKode(b, "BK-005")->stok == 4,
            "F3 buku ke-4 ditolak, stok tidak berubah");

        cek(!pinjamBuku(t, b, a, "AG-009", "BK-005", tg),
            "F3 anggota tidak ada ditolak");
        cek(!pinjamBuku(t, b, a, "AG-002", "BK-999", tg),
            "F3 buku tidak ada ditolak");
        cek(!pinjamBuku(t, b, a, "AG-002", "BK-005", {31, 2, 2026}),
            "F3 tanggal tidak valid ditolak");

        string pesan;
        cek(!hapusBukuAman(b, t, "BK-002", pesan) &&
                indeksKode(b, "BK-002") != -1,
            "F1 buku yang sedang dipinjam tidak boleh dihapus");
        cek(hapusBukuAman(b, t, "BK-005", pesan),
            "F1 buku yang tidak dipinjam boleh dihapus");
        bebaskan(b); bebaskan(a); bebaskan(t);
        cek(b.data == nullptr && a.data == nullptr && t.data == nullptr,
            "memori semua daftar dibebaskan");
    }

    // ===== F4: pengembalian & denda =====
    {
        DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
        siapkan(b, a, t);
        pinjamBuku(t, b, a, "AG-001", "BK-002", {1, 11, 2026});  // #1
        pinjamBuku(t, b, a, "AG-002", "BK-006", {1, 11, 2026});  // #2

        cek(kembalikanBuku(t, b, a, 1, {8, 11, 2026}) &&
                t.data[0].denda == 0 && t.data[0].selesai &&
                cariKode(b, "BK-002")->stok == 3 &&
                cariAnggota(a, "AG-001")->sedangPinjam == 0,
            "F4 kembali tepat waktu (hari ke-7) tanpa denda");
        cek(kembalikanBuku(t, b, a, 2, {11, 11, 2026}) &&
                t.data[1].denda == 3 * DENDA_HARIAN,
            "F4 kembali terlambat 3 hari denda Rp3000");
        cek(!kembalikanBuku(t, b, a, 2, {12, 11, 2026}),
            "F4 pengembalian ganda ditolak");
        cek(!kembalikanBuku(t, b, a, 77, {12, 11, 2026}),
            "F4 nomor transaksi tidak ada ditolak");

        int terlambat, denda;
        hitungDenda({25, 12, 2026}, {10, 1, 2027}, terlambat, denda);
        cek(terlambat == 9 && denda == 9000,
            "F4 hitungDenda lintas tahun (parameter keluaran)");
        bebaskan(b); bebaskan(a); bebaskan(t);
    }

    // ===== Tanggal =====
    cek(selisihHari({28, 2, 2024}, {1, 3, 2024}) == 2 &&
            selisihHari({28, 2, 2026}, {1, 3, 2026}) == 1 &&
            selisihHari({31, 12, 2026}, {1, 1, 2027}) == 1,
        "selisihHari kabisat, non-kabisat, lintas tahun");
    cek(tanggalValid({29, 2, 2024}) && !tanggalValid({29, 2, 2026}) &&
            !tanggalValid({0, 1, 2026}) && !tanggalValid({1, 13, 2026}),
        "tanggalValid kasus batas");
    {
        Tanggal r = tambahHari({30, 12, 2026}, 7);
        cek(r.hari == 6 && r.bulan == 1 && r.tahun == 2027,
            "tambahHari lintas tahun");
    }

    // ===== F5: pencarian =====
    {
        DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
        siapkan(b, a, t);
        cek(hitungJudulCocok(b, "DATA") == 2 && hitungJudulCocok(b, "data") == 2,
            "F5 cari judul tidak peka huruf besar/kecil");
        cek(hitungJudulCocok(b, "zzz") == 0, "F5 judul tidak ada");
        cek(cariKode(b, "BK-003") != nullptr &&
                cariKode(b, "BK-003")->judul == "Basis Data",
            "F5 cari kode ada");
        cek(cariKode(b, "BK-777") == nullptr, "F5 cari kode tidak ada");
        urutkanKode(b);
        cek(binarySearchKode(b.data, 0, b.n - 1, "BK-004") == 3 &&
                binarySearchKode(b.data, 0, b.n - 1, "BK-001") == 0 &&
                binarySearchKode(b.data, 0, b.n - 1, "BK-006") == 5,
            "F5 binary search rekursif menemukan kode");
        cek(binarySearchKode(b.data, 0, b.n - 1, "BK-777") == -1,
            "F5 binary search kode tidak ada = -1");
        bebaskan(b); bebaskan(a); bebaskan(t);
    }

    // ===== F6: pengurutan =====
    {
        DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
        siapkan(b, a, t);
        urutkanJudul(b);
        cek(b.data[0].judul == "Algoritma" && b.data[1].judul == "Basis Data" &&
                b.data[5].judul == "Struktur Data",
            "F6 urut judul");
        cariKode(b, "BK-005")->totalDipinjam = 9;
        cariKode(b, "BK-003")->totalDipinjam = 4;
        urutkanJumlah(b);
        cek(b.data[0].kode == "BK-005" && b.data[1].kode == "BK-003",
            "F6 urut jumlah dipinjam menurun");
        urutkanKode(b);
        bool terurut = true;
        for (int i = 1; i < b.n; i++)
            if (b.data[i - 1].kode > b.data[i].kode) terurut = false;
        cek(terurut && b.data[0].judul == "Algoritma",
            "F6 urut kode menukar record utuh");
        bebaskan(b); bebaskan(a); bebaskan(t);
    }

    // ===== Fitur tambahan: merge sort vs seleksi =====
    {
        DaftarBuku s, m;
        inisialisasi(s, 4);
        inisialisasi(m, 4);
        for (int i = 20; i >= 1; i--) {   // urutan terbalik
            Buku x = {kodeBk(i), "Judul " + to_string(i), "Penulis", i % 5,
                      2000 + i, 1, i % 7};
            tambahBuku(s, x);
            tambahBuku(m, x);
        }
        long bs, bm;
        urutSeleksi(s, URUT_KODE, bs);
        urutMerge(m, URUT_KODE, bm);
        bool sama = (s.n == m.n);
        for (int i = 0; sama && i < s.n; i++)
            sama = (s.data[i].kode == m.data[i].kode &&
                    s.data[i].kode == kodeBk(i + 1));
        cek(sama, "merge sort dan seleksi menghasilkan urutan sama");
        cek(bs == 190 && bm < bs,
            "merge sort lebih sedikit perbandingan (" + to_string(bm) +
                " < " + to_string(bs) + ")");
        bebaskan(s);
        bebaskan(m);
    }

    // ===== F7: rekap =====
    {
        DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
        siapkan(b, a, t);
        pinjamBuku(t, b, a, "AG-001", "BK-001", {5, 11, 2026});
        pinjamBuku(t, b, a, "AG-001", "BK-002", {6, 11, 2026});
        pinjamBuku(t, b, a, "AG-001", "BK-003", {7, 1, 2026});
        pinjamBuku(t, b, a, "AG-002", "BK-004", {7, 1, 2025});
        int rekap[JML_KATEGORI][JML_BULAN];
        isiRekap(t, b, rekap, 2026);
        int total = 0;
        for (int i = 0; i < JML_KATEGORI; i++)
            for (int j = 0; j < JML_BULAN; j++) total += rekap[i][j];
        cek(rekap[0][10] == 2 && rekap[1][0] == 1 && rekap[2][0] == 0 &&
                total == 3,
            "F7 isiRekap per kategori x bulan (filter tahun)");
        cek(kategoriTerpopuler(rekap) == 0, "F7 kategori terpopuler");
        isiRekap(t, b, rekap);
        cek(rekap[2][0] == 1, "F7 isiRekap semua tahun");
        int kosong[JML_KATEGORI][JML_BULAN] = {{0}};
        cek(kategoriTerpopuler(kosong) == -1, "F7 rekap kosong tanpa terpopuler");
        bebaskan(b); bebaskan(a); bebaskan(t);
    }

    // ===== F8: total denda & riwayat rekursif =====
    {
        DaftarBuku b; DaftarAnggota a; DaftarTransaksi t;
        siapkan(b, a, t);
        pinjamBuku(t, b, a, "AG-001", "BK-002", {1, 11, 2026});   // #1
        pinjamBuku(t, b, a, "AG-002", "BK-004", {1, 11, 2026});   // #2
        pinjamBuku(t, b, a, "AG-001", "BK-005", {2, 11, 2026});   // #3
        kembalikanBuku(t, b, a, 1, {12, 11, 2026});  // 11 hari -> 4000
        kembalikanBuku(t, b, a, 2, {10, 11, 2026});  // 9 hari  -> 2000
        cek(totalDendaRekursif(t.data, t.n) == 6000,
            "F8 total denda rekursif");
        cek(totalDendaRekursif(t.data, 0) == 0, "F8 total denda daftar kosong");
        cek(riwayatRekursif(t.data, t.n, "AG-001", false) == 2 &&
                riwayatRekursif(t.data, t.n, "AG-002", false) == 1 &&
                riwayatRekursif(t.data, t.n, "AG-009", false) == 0,
            "F8 riwayat transaksi anggota rekursif");

        // ===== Fitur tambahan: simpan & muat berkas =====
        const string berkas = "uji_data.tmp";
        cek(simpanData(b, a, t, berkas), "berkas: simpan berhasil");
        DaftarBuku b2; DaftarAnggota a2; DaftarTransaksi t2;
        inisialisasi(b2, 4); inisialisasi(a2, 4); inisialisasi(t2, 4);
        bool ok = muatData(b2, a2, t2, berkas);
        cek(ok && b2.n == b.n && a2.n == a.n && t2.n == t.n &&
                totalDendaRekursif(t2.data, t2.n) == 6000 &&
                cariKode(b2, "BK-002")->stok == 3 &&
                cariAnggota(a2, "AG-001")->sedangPinjam == 1 &&
                t2.data[2].selesai == false,
            "berkas: data identik setelah dimuat");
        cek(!muatData(b2, a2, t2, "berkas_tidak_ada.tmp"),
            "berkas: berkas tidak ada ditolak, data lama utuh");
        cek(b2.n == b.n, "berkas: data lama tetap utuh setelah gagal muat");
        remove(berkas.c_str());
        bebaskan(b2); bebaskan(a2); bebaskan(t2);
        bebaskan(b); bebaskan(a); bebaskan(t);
    }

    cout << lulus << " lulus, " << gagal << " gagal\n";
    return gagal == 0 ? 0 : 1;
}
