#pragma once
#include "data.h"         // Sumber: list_buku (dan struct Buku + TAHUN_SEKARANG dari models.h)
#include "utils.h"        // Sumber: inputAngkaAman, inputTeks
#include "lookup.h"       // Sumber: tampilkanDaftarBuku, cariBukuById, getNamaKategori, tampilkanKategori, cariIndexKategori
#include "json_storage.h" // Sumber: saveBukuJSON

// Menu ubah detail buku — dipanggil dari menuAdmin() di [menu.h] (pilihan 2)
inline void menuUbahDetailBuku() {
    tampilkanDaftarBuku();         // [lookup.h] cetak semua buku di list_buku (lewat cetakBuku)
    if (list_buku.empty()) return; // [data.h] stop jika katalog masih kosong

    int idBuku = inputAngkaAman("\nMasukkan ID buku yang ingin diubah (0 untuk batal): "); // [utils.h]
    if (idBuku == 0) return;

    Buku* ptrBuku = cariBukuById(idBuku); // [lookup.h] cari buku by ID -> return pointer asli atau nullptr
    if (ptrBuku == nullptr) {
        cout << "[!] Gagal: Buku dengan ID " << idBuku << " tidak ditemukan.\n";
        return;
    }

    // Referensi langsung ke elemen asli di [data.h] list_buku (pakai titik '.', langsung ubah data asli)
    Buku& buku = *ptrBuku;

    int pilihan;
    do { // Loop agar bisa ubah banyak kolom sekaligus sebelum simpan (pilih 0)
        cout << "\n====================================\n";
        cout << "        UBAH DETAIL BUKU (ID " << buku.id << ")       \n";
        cout << "====================================\n";
        cout << "1. Judul          : " << buku.judul << "\n";
        cout << "2. Kategori       : " << getNamaKategori(buku.kategori_id) // [lookup.h] ambil nama kategori dari ID
             << " (ID: " << buku.kategori_id << ")\n";
        cout << "3. Stok           : " << buku.stok << "\n";
        cout << "4. Tahun Terbit   : " << buku.tahun_terbit << "\n";
        cout << "5. Jumlah Halaman : " << buku.jumlah_halaman << "\n";
        cout << "0. Selesai & Simpan\n";
        pilihan = inputAngkaAman("Pilih kolom yang ingin diubah (0-5): "); // [utils.h]

        switch (pilihan) {
            case 1: { // Ubah Judul
                string judulBaru = inputTeks("Masukkan judul baru: "); // [utils.h] input teks + trim
                if (judulBaru.empty()) { // Validasi: tidak boleh kosong
                    cout << "[!] Gagal: Judul tidak boleh kosong.\n";
                } else {
                    buku.judul = judulBaru;
                    cout << "[OK] Judul berhasil diperbarui.\n";
                }
                break;
            }
            case 2: { // Ubah Kategori
                tampilkanKategori(); // [lookup.h] tampilkan opsi kategori yang tersedia
                int katBaru = inputAngkaAman("Masukkan ID kategori baru: "); // [utils.h]
                if (cariIndexKategori(katBaru) == -1) { // [lookup.h] validasi ID kategori harus ada
                    cout << "[!] Gagal: ID kategori tidak ditemukan.\n";
                } else {
                    buku.kategori_id = katBaru;
                    cout << "[OK] Kategori buku berhasil diperbarui.\n";
                }
                break;
            }
            case 3: { // Ubah Stok
                int stokBaru = inputAngkaAman("Masukkan stok baru (>= 0): "); // [utils.h]
                if (stokBaru < 0) { // Validasi: stok tidak boleh minus
                    cout << "[!] Gagal: Stok tidak boleh negatif.\n";
                } else {
                    buku.stok = stokBaru;
                    cout << "[OK] Stok berhasil diperbarui.\n";
                }
                break;
            }
            case 4: { // Ubah Tahun Terbit
                // TAHUN_SEKARANG (2026) diambil dari [models.h via utils.h]
                int tahunBaru = inputAngkaAman("Masukkan tahun terbit baru (1 - " + to_string(TAHUN_SEKARANG) + "): "); // [utils.h]
                if (tahunBaru <= 0 || tahunBaru > TAHUN_SEKARANG) { // Validasi: rentang 1..2026
                    cout << "[!] Gagal: Tahun terbit harus di antara 1 sampai " << TAHUN_SEKARANG << ".\n";
                } else {
                    buku.tahun_terbit = tahunBaru;
                    cout << "[OK] Tahun terbit berhasil diperbarui.\n";
                }
                break;
            }
            case 5: { // Ubah Jumlah Halaman
                int halBaru = inputAngkaAman("Masukkan jumlah halaman baru (> 0): "); // [utils.h]
                if (halBaru <= 0) { // Validasi: minimal 1 halaman
                    cout << "[!] Gagal: Jumlah halaman harus lebih dari 0.\n";
                } else {
                    buku.jumlah_halaman = halBaru;
                    cout << "[OK] Jumlah halaman berhasil diperbarui.\n";
                }
                break;
            }
            case 0:
                saveBukuJSON(); // [json_storage.h] simpan semua perubahan ke data/buku.json
                cout << "[OK] Perubahan buku disimpan ke buku.json.\n";
                break;
            default:
                cout << "[!] Pilihan tidak valid.\n";
                break;
        }
    } while (pilihan != 0);
}