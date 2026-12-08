#include <iostream>
#include <sstream>
#include <cctype>
#include "sipus.h"

string keHurufKecil(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); i++)
        r[i] = (char)tolower((unsigned char)r[i]);
    return r;
}

string keHurufBesar(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); i++)
        r[i] = (char)toupper((unsigned char)r[i]);
    return r;
}


bool teksValid(const string& s) {
    if (s.empty()) return false;
    return s.find('|') == string::npos;
}

bool parseInt(const string& s, int& hasil) {
    if (s.empty() || s.size() > 9) return false;
    size_t i = 0;
    bool negatif = false;
    if (s[0] == '-') {
        negatif = true;
        i = 1;
        if (s.size() == 1) return false;
    }
    int nilai = 0;
    for (; i < s.size(); i++) {
        if (!isdigit((unsigned char)s[i])) return false;
        nilai = nilai * 10 + (s[i] - '0');
    }
    hasil = negatif ? -nilai : nilai;
    return true;
}

bool bacaBaris(const string& prompt, string& hasil) {
    cout << prompt;
    if (!getline(cin, hasil)) return false;
    size_t a = hasil.find_first_not_of(" \t\r\n");
    if (a == string::npos) {
        hasil = "";
        return true;
    }
    size_t b = hasil.find_last_not_of(" \t\r\n");
    hasil = hasil.substr(a, b - a + 1);
    return true;
}

bool bacaInt(const string& prompt, int& hasil, int mn, int mx) {
    string s;
    while (true) {
        if (!bacaBaris(prompt, s)) return false;
        int v;
        if (parseInt(s, v) && v >= mn && v <= mx) {
            hasil = v;
            return true;
        }
        cout << ">> Masukan tidak valid (harus angka " << mn << ".."
             << mx << ").\n";
    }
}

bool bacaTeks(const string& prompt, string& hasil) {
    while (true) {
        if (!bacaBaris(prompt, hasil)) return false;
        if (teksValid(hasil)) return true;
        cout << ">> Teks tidak boleh kosong dan tidak boleh memuat '|'.\n";
    }
}

bool bacaTanggal(const string& prompt, Tanggal& tgl) {
    string s;
    while (true) {
        if (!bacaBaris(prompt, s)) return false;
        for (size_t i = 0; i < s.size(); i++)
            if (s[i] == '/' || s[i] == '-') s[i] = ' ';
        istringstream iss(s);
        Tanggal t;
        string sisa;
        if ((iss >> t.hari >> t.bulan >> t.tahun) && !(iss >> sisa) &&
            tanggalValid(t)) {
            tgl = t;
            return true;
        }
        cout << ">> Tanggal tidak valid. Contoh: 3 11 2026\n";
    }
}
