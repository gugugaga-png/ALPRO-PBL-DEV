// admin_buku.h - Admin: ubah isi/detail buku (basis kode Pascal, disambung ke JSON)
#pragma once
#include "data.h"
#include "lookup.h"
#include "json_storage.h"

inline void menuUbahDetailBuku() {
    tampilkanDaftarBuku();
    if (list_buku.empty()) return;
    int id = inputAngkaAman("\nMasukkan ID buku yang ingin diubah (0 untuk batal): ");
    if (id == 0) return;
    Buku* buku = cariBukuById(id);
    if (!buku) { cout << "[!] Gagal: Buku ID " << id << " tidak ditemukan.\n"; return; }

    int p;
    do {
        cout << "\n====================================\n        UBAH DETAIL BUKU (ID " << buku->id << ")\n====================================\n"
             << "1. Judul          : " << buku->judul << "\n"
             << "2. Kategori       : " << getNamaKategori(buku->kategori_id) << " (ID: " << buku->kategori_id << ")\n"
             << "3. Stok           : " << buku->stok << "\n"
             << "4. Tahun Terbit   : " << buku->tahun_terbit << "\n"
             << "5. Jumlah Halaman : " << buku->jumlah_halaman << "\n"
             << "0. Selesai & Simpan\n";
        p = inputAngkaAman("Pilih kolom yang ingin diubah (0-5): ");
        switch (p) {
            case 1: {
                string j = inputTeks("Masukkan judul baru: ");
                if (j.empty()) cout << "[!] Gagal: Judul tidak boleh kosong.\n";
                else { buku->judul = j; cout << "[OK] Judul diperbarui.\n"; }
                break;
            }
            case 2: {
                tampilkanKategori();
                int k = inputAngkaAman("Masukkan ID kategori baru: ");
                if (cariIndexKategori(k) == -1) cout << "[!] Gagal: ID kategori tidak ditemukan.\n";
                else { buku->kategori_id = k; cout << "[OK] Kategori diperbarui.\n"; }
                break;
            }
            case 3: {
                int s = inputAngkaAman("Masukkan stok baru (>= 0): ");
                if (s < 0) cout << "[!] Gagal: Stok tidak boleh negatif.\n";
                else { buku->stok = s; cout << "[OK] Stok diperbarui.\n"; }
                break;
            }
            case 4: {
                int t = inputAngkaAman("Masukkan tahun terbit baru (1 - 2026): ");
                if (t <= 0 || t > TAHUN_SEKARANG) cout << "[!] Gagal: Tahun tidak boleh melebihi " << TAHUN_SEKARANG << ".\n";
                else { buku->tahun_terbit = t; cout << "[OK] Tahun terbit diperbarui.\n"; }
                break;
            }
            case 5: {
                int h = inputAngkaAman("Masukkan jumlah halaman baru (> 0): ");
                if (h <= 0) cout << "[!] Gagal: Jumlah halaman harus lebih dari 0.\n";
                else { buku->jumlah_halaman = h; cout << "[OK] Jumlah halaman diperbarui.\n"; }
                break;
            }
            case 0: saveBukuJSON(); cout << "[OK] Perubahan buku disimpan.\n"; break;
            default: cout << "[!] Pilihan tidak valid.\n";
        }
    } while (p != 0);
}
