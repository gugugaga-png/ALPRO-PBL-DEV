// admin_buku.h - Fitur Admin: Ubah Detail Buku (Pascal)
#pragma once
#include "data.h"
#include "utils.h"
#include "lookup.h"
#include "json_storage.h"

// Menu ubah detail buku berdasarkan ID (dipanggil dari menu.h milik Izaz)
inline void menuUbahDetailBuku() {
    tampilkanDaftarBuku();
    if (list_buku.empty()) return;

    int idBuku = inputAngkaAman("\nMasukkan ID buku yang ingin diubah (0 untuk batal): ");
    if (idBuku == 0) return;

    Buku* ptrBuku = cariBukuById(idBuku);
    if (ptrBuku == nullptr) {
        cout << "[!] Gagal: Buku dengan ID " << idBuku << " tidak ditemukan.\n";
        return;
    }

    // Referensi langsung ke data buku asli di list_buku agar penulisan kode lebih bersih
    Buku& buku = *ptrBuku;

    int pilihan;
    do {
        cout << "\n====================================\n";
        cout << "        UBAH DETAIL BUKU (ID " << buku.id << ")       \n";
        cout << "====================================\n";
        cout << "1. Judul          : " << buku.judul << "\n";
        cout << "2. Kategori       : " << getNamaKategori(buku.kategori_id)
             << " (ID: " << buku.kategori_id << ")\n";
        cout << "3. Stok           : " << buku.stok << "\n";
        cout << "4. Tahun Terbit   : " << buku.tahun_terbit << "\n";
        cout << "5. Jumlah Halaman : " << buku.jumlah_halaman << "\n";
        cout << "0. Selesai & Simpan\n";
        pilihan = inputAngkaAman("Pilih kolom yang ingin diubah (0-5): ");

        switch (pilihan) {
            case 1: {
                string judulBaru = inputTeks("Masukkan judul baru: ");
                if (judulBaru.empty()) {
                    cout << "[!] Gagal: Judul tidak boleh kosong.\n";
                } else {
                    buku.judul = judulBaru;
                    cout << "[OK] Judul berhasil diperbarui.\n";
                }
                break;
            }
            case 2: {
                tampilkanKategori();
                int katBaru = inputAngkaAman("Masukkan ID kategori baru: ");
                if (cariIndexKategori(katBaru) == -1) {
                    cout << "[!] Gagal: ID kategori tidak ditemukan.\n";
                } else {
                    buku.kategori_id = katBaru;
                    cout << "[OK] Kategori buku berhasil diperbarui.\n";
                }
                break;
            }
            case 3: {
                int stokBaru = inputAngkaAman("Masukkan stok baru (>= 0): ");
                if (stokBaru < 0) {
                    cout << "[!] Gagal: Stok tidak boleh negatif.\n";
                } else {
                    buku.stok = stokBaru;
                    cout << "[OK] Stok berhasil diperbarui.\n";
                }
                break;
            }
            case 4: {
                int tahunBaru = inputAngkaAman("Masukkan tahun terbit baru (1 - " + to_string(TAHUN_SEKARANG) + "): ");
                if (tahunBaru <= 0 || tahunBaru > TAHUN_SEKARANG) {
                    cout << "[!] Gagal: Tahun terbit harus di antara 1 sampai " << TAHUN_SEKARANG << ".\n";
                } else {
                    buku.tahun_terbit = tahunBaru;
                    cout << "[OK] Tahun terbit berhasil diperbarui.\n";
                }
                break;
            }
            case 5: {
                int halBaru = inputAngkaAman("Masukkan jumlah halaman baru (> 0): ");
                if (halBaru <= 0) {
                    cout << "[!] Gagal: Jumlah halaman harus lebih dari 0.\n";
                } else {
                    buku.jumlah_halaman = halBaru;
                    cout << "[OK] Jumlah halaman berhasil diperbarui.\n";
                }
                break;
            }
            case 0:
                saveBukuJSON();
                cout << "[OK] Perubahan buku disimpan ke buku.json.\n";
                break;
            default:
                cout << "[!] Pilihan tidak valid.\n";
                break;
        }
    } while (pilihan != 0);
}