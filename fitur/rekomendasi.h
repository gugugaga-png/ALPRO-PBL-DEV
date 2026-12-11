// rekomendasi.h - Smart Recommendation berbasis NIM 8 digit (rule-based) (Malik)
// Format NIM: [0..1 angkatan][2..3 jurusan][4..5 prodi][6..7 urut]
#pragma once
#include <algorithm>
#include "data.h"
#include "lookup.h"
#include "peminjaman.h"

// =========================================================================
// 1. TAMPILKAN KATALOG DENGAN PRIORITAS BERDASARKAN NIM
// Buku relevan (kategori cocok dengan prodi & stok > 0) ditampilkan lebih dulu,
// lalu sisa katalog di bagian "BUKU LAINNYA". Jika NIM/prodi tidak valid,
// katalog lengkap tetap ditampilkan.
// =========================================================================
inline void tampilkanRekomendasi(const string& nim) {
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

    // LAMBDA. (auto=tipe, direkomendasikan=nama variabel, [&kategori]=capture, (const Buku& buku)=parameter -> Buku=struct, &=akses objek tanpa edit, buku=nama parameter.)
    auto direkomendasikan = [&kategori](const Buku& buku) {
        return buku.stok > 0 &&
               std::find(kategori.begin(), kategori.end(), buku.kategori_id) != kategori.end(); //begin=awal vector kat, end=posisi setelah elemen terakhir vector, kategori.id=id kategori yg dicari dr kategori relevan
    };

    cout << "\n=== REKOMENDASI BUKU PRODI: " << prodi->nama_prodi
         << " (" << prodi->nama_jurusan << ") ===\n";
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

// =========================================================================
// 2. SMART RECOMMENDATION (USER)
// Tampilkan rekomendasi sesuai NIM user, lalu langsung tawarkan pengajuan pinjam
// =========================================================================
inline void tampilkanSmartRecommendation(const User& user) {
    tampilkanRekomendasi(user.nim);
    if (list_buku.empty()) return;

    int id = inputAngkaAman("\nMasukkan ID buku untuk diajukan (0 = lewati): ");
    if (id > 0) ajukanPeminjaman(user, id);
}
