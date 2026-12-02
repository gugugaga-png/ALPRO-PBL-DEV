// rekomendasi.h - Smart Recommendation berbasis NIM 8 digit (rule-based)
// Format NIM: [0..1 angkatan][2..3 jurusan][4..5 prodi][6..7 urut]
//malik
// rekomendasi.h - Katalog dengan prioritas berdasarkan NIM
#pragma once
#include <algorithm>
#include "lookup.h"

inline void tampilkanRekomendasi(const string& nim) {
    // NIM: 2 digit angkatan, 2 jurusan, 2 prodi, 2 nomor urut.
    if (nim.size() != 8 || nim.find_first_not_of("0123456789") != string::npos) {
        cout << "[!] NIM harus terdiri dari 8 digit angka.\n";
        tampilkanDaftarBuku();
        return;
    }

    const string kodeJurusan = nim.substr(2, 2);
    const string kodeProdi = nim.substr(4, 2);
    const ProdiMapping* prodi = cariProdi(kodeJurusan, kodeProdi);

    if (prodi == nullptr) {
        cout << "[!] Program studi untuk NIM ini belum terdaftar.\n";
        tampilkanDaftarBuku();
        return;
    }

    const vector<int>& kategori = prodi->kategori_relevan;

    // Buku diprioritaskan jika stok ada dan kategorinya cocok.
    auto direkomendasikan = [&kategori](const Buku& buku) {
        return buku.stok > 0 &&
               std::find(kategori.begin(), kategori.end(), buku.kategori_id) != kategori.end();
    };

    cout << "\n--- REKOMENDASI BUKU UNTUK " << prodi->nama_prodi << " ---\n";
    bool adaRekomendasi = false;

    for (const Buku& buku : list_buku) {
        if (direkomendasikan(buku)) {
            cetakBuku(buku);
            adaRekomendasi = true;
        }
    }

    if (!adaRekomendasi) {
        cout << "Belum ada buku yang tersedia untuk program studi ini.\n";
    }

    bool adaBukuLain = false;

    for (const Buku& buku : list_buku) {
        if (direkomendasikan(buku)) continue;

        if (!adaBukuLain) {
            cout << "\n--- BUKU LAINNYA ---\n";
            adaBukuLain = true;
        }

        cetakBuku(buku);
    }
}