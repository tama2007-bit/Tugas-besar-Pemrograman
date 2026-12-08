
#ifndef SIPUS_H
#define SIPUS_H

#include <string>
using namespace std;

const int JML_KATEGORI = 5;   
const int JML_BULAN = 12;     
const int MAKS_PINJAM = 3;    
const int DENDA_HARIAN = 1000; 
const int HARI_PINJAM = 7;    

const string NAMA_KATEGORI[JML_KATEGORI] = {
    "Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"};

struct Tanggal {
    int hari, bulan, tahun;
};

struct Buku {
    string kode;      
    string judul;
    string penulis;
    int kategori;     
    int tahun;
    int stok;         
    int totalDipinjam; 
};

struct Anggota {
    string id;        
    string nama;
    string prodi;
    int sedangPinjam; 
};

struct Transaksi {
    int nomor;
    string idAnggota;
    string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali; 
    bool selesai;
    int denda;
};


struct DaftarBuku {
    Buku* data; int n, kapasitas;
};
struct DaftarAnggota {
    Anggota* data; int n, kapasitas;
};
struct DaftarTransaksi {
    Transaksi* data; int n, kapasitas;
};


enum Kriteria { URUT_KODE, URUT_JUDUL, URUT_JUMLAH };


string keHurufKecil(const string& s);
string keHurufBesar(const string& s);
bool teksValid(const string& s);                
bool parseInt(const string& s, int& hasil);      
bool bacaBaris(const string& prompt, string& hasil);   
bool bacaInt(const string& prompt, int& hasil, int mn, int mx);
bool bacaTeks(const string& prompt, string& hasil);
bool bacaTanggal(const string& prompt, Tanggal& tgl);


void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool kodeBukuValid(const string& kode);
int indeksKode(const DaftarBuku& d, const string& kode); 
bool tambahBuku(DaftarBuku& d, const Buku& b);
bool hapusBuku(DaftarBuku& d, const string& kode);
bool ubahBuku(DaftarBuku& d, const string& kode, const string& judul,
              const string& penulis, int kategori, int tahun, int stok);
Buku* cariKode(DaftarBuku& d, const string& kode);
void cariJudul(const DaftarBuku& d, const string& kata);
int hitungJudulCocok(const DaftarBuku& d, const string& kata);
void tampilHeaderBuku();
void tampilBaris(const Buku& b);
void tampilBuku(const DaftarBuku& d);
void urutkanKode(DaftarBuku& d);
void urutkanJudul(DaftarBuku& d);
void urutkanJumlah(DaftarBuku& d);                
void urutSeleksi(DaftarBuku& d, Kriteria k, long& banding);
void urutMerge(DaftarBuku& d, Kriteria k, long& banding); 
int binarySearchKode(const Buku arr[], int kiri,
                     int kanan, const string& kode);


void inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void bebaskan(DaftarAnggota& d);
bool idAnggotaValid(const string& id);
bool tambahAnggota(DaftarAnggota& d, const Anggota& a);
bool ubahAnggota(DaftarAnggota& d, const string& id,
                 const string& nama, const string& prodi);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
void tampilAnggota(const DaftarAnggota& d);

void inisialisasi(DaftarTransaksi& d, int kapasitasAwal);
void bebaskan(DaftarTransaksi& d);
bool tambahTransaksi(DaftarTransaksi& t, const Transaksi& x);
Transaksi* cariTransaksi(DaftarTransaksi& t, int nomor);
bool tanggalValid(const Tanggal& t);
int selisihHari(const Tanggal& awal, const Tanggal& akhir);
Tanggal tambahHari(const Tanggal& t, int jumlah);
string formatTanggal(const Tanggal& t);

void hitungDenda(const Tanggal& pinjam, const Tanggal& kembali,
                 int& hariTerlambat, int& denda);
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a, const string& idAg,
                const string& kodeBk, const Tanggal& tgl);
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a, const string& idAg,
                const string& kodeBk, const Tanggal& tgl,
                string& pesan);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                    DaftarAnggota& a, int nomor,
                    const Tanggal& tgl);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                    DaftarAnggota& a, int nomor,
                    const Tanggal& tgl, string& pesan);
bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kode);
bool hapusBukuAman(DaftarBuku& b, const DaftarTransaksi& t,
                   const string& kode, string& pesan);
int totalDendaRekursif(const Transaksi arr[], int n);
int riwayatRekursif(const Transaksi arr[], int n,
                    const string& idAnggota, bool cetak);


void isiRekap(const DaftarTransaksi& t,
              const DaftarBuku& b, int rekap[][JML_BULAN],
              int tahun = 0);   
int kategoriTerpopuler(const int rekap[][JML_BULAN]); 
void tampilRekap(const int rekap[][JML_BULAN],
                 const string namaKategori[]);


bool simpanData(const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t, const string& berkas);
bool muatData(DaftarBuku& b, DaftarAnggota& a,
              DaftarTransaksi& t, const string& berkas);

#endif
