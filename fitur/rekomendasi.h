// rekomendasi.h - Smart Recommendation berbasis NIM 8 digit (rule-based)
// Format NIM: [0..1 angkatan][2..3 jurusan][4..5 prodi][6..7 urut]
#pragma once
#include <algorithm>
#include "data.h"
#include "lookup.h"
#include "peminjaman.h"

inline void tampilkanSmartRecommendation(User& user) {
    const string& nim = user.nim;
    if (nim.size() != 8) { cout << "\n[Rekomendasi] Format NIM tidak valid (harus 8 digit).\n"; return; }
    string kj = nim.substr(2, 2), kp = nim.substr(4, 2);
    ProdiMapping* prodi = cariProdi(kj, kp);
    if (!prodi) { cout << "\n[Rekomendasi] Program studi tidak terdaftar.\n"; return; }

    cout << "\n=== REKOMENDASI BUKU PRODI: " << prodi->nama_prodi << " (" << prodi->nama_jurusan << ") ===\n";
    bool ada = false;
    for (size_t i = 0; i < list_buku.size(); i++) {
        Buku& b = list_buku[i];
        bool relevan = find(prodi->kategori_relevan.begin(), prodi->kategori_relevan.end(), b.kategori_id)
                       != prodi->kategori_relevan.end();
        if (relevan && b.stok > 0) {
            cout << "[" << b.id << "] " << b.judul << " | Stok: " << b.stok << "\n";
            ada = true;
        }
    }
    if (!ada) { cout << "Belum ada buku tersedia untuk program studi Anda.\n"; return; }

    int id = inputAngkaAman("\nMasukkan ID buku untuk diajukan (0 = lewati): ");
    if (id > 0) ajukanPeminjaman(user, id);
}
