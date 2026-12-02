// utils.h - Fungsi bantu: input aman, string, hash, tanggal
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <cctype>
#include <ctime>
#include <cstdio>
#include <cstdlib>
#include "models.h"
using namespace std;

inline string trimTeks(const string& t) {
    size_t a = t.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = t.find_last_not_of(" \t\r\n");
    return t.substr(a, b - a + 1);
}

inline string keHurufKecil(string t) {
    for (size_t i = 0; i < t.size(); i++)
        t[i] = static_cast<char>(tolower(static_cast<unsigned char>(t[i])));
    return t;
}

inline int inputAngkaAman(const string& pesan) {
    int nilai;
    while (true) {
        cout << pesan;
        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        if (cin.eof()) { cout << "\n[Input berakhir]\n"; exit(0); }
        cout << "[!] Input harus berupa angka. Coba lagi.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

inline string inputTeks(const string& pesan) {
    cout << pesan;
    string s;
    if (!getline(cin, s)) { cout << "\n[Input berakhir]\n"; exit(0); }
    return trimTeks(s);
}

inline void tekanEnter() { inputTeks("\n(Tekan Enter untuk lanjut)"); }

// Hash FNV-1a 64-bit (cukup untuk tugas kuliah, BUKAN untuk produksi)
inline string hashPassword(const string& p) {
    unsigned long long h = 1469598103934665603ULL;
    for (size_t i = 0; i < p.size(); i++) {
        h ^= static_cast<unsigned char>(p[i]);
        h *= 1099511628211ULL;
    }
    char buf[32];
    snprintf(buf, sizeof buf, "%016llx", h);
    return string(buf);
}

template <typename T>
int getMaxId(const vector<T>& v) {
    int m = 0;
    for (size_t i = 0; i < v.size(); i++) if (v[i].id > m) m = v[i].id;
    return m;
}

// ---------------- Tanggal (YYYY-MM-DD) ----------------
inline bool cekKabisat(int y) { return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0); }

inline int hariDalamBulan(int m, int y) {
    if (m == 2) return cekKabisat(y) ? 29 : 28;
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    return 31;
}

inline bool tanggalValid(const string& t) {
    if (t.size() != 10 || t[4] != '-' || t[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (t[i] < '0' || t[i] > '9') return false;
    }
    int y = stoi(t.substr(0, 4)), m = stoi(t.substr(5, 2)), d = stoi(t.substr(8, 2));
    return y >= 1 && m >= 1 && m <= 12 && d >= 1 && d <= hariDalamBulan(m, y);
}

inline long long tanggalKeHari(const string& t) {
    long long y = stoi(t.substr(0, 4));
    long long m = stoi(t.substr(5, 2));
    long long d = stoi(t.substr(8, 2));
    y -= (m <= 2);
    long long era = (y >= 0 ? y : y - 399) / 400;
    long long yoe = y - era * 400;
    long long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

inline string hariKeTanggal(long long z) {
    z += 719468;
    long long era = (z >= 0 ? z : z - 146096) / 146097;
    long long doe = z - era * 146097;
    long long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long long y = yoe + era * 400;
    long long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    long long mp = (5 * doy + 2) / 153;
    long long d = doy - (153 * mp + 2) / 5 + 1;
    long long m = mp < 10 ? mp + 3 : mp - 9;
    y += (m <= 2);
    char buf[64];
    snprintf(buf, sizeof buf, "%04lld-%02lld-%02lld", y, m, d);
    return string(buf);
}

inline string tambahHari(const string& t, int n) { return hariKeTanggal(tanggalKeHari(t) + n); }

// hasil positif jika 'akhir' lebih lambat dari 'awal'
inline int hitungSelisihHari(const string& awal, const string& akhir) {
    return static_cast<int>(tanggalKeHari(akhir) - tanggalKeHari(awal));
}

inline string getTanggalHariIni() {
    time_t now = time(0);
    tm* l = localtime(&now);
    char buf[16];
    strftime(buf, sizeof buf, "%Y-%m-%d", l);
    return string(buf);
}
