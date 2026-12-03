// admin_kategori.h - Fitur Admin: CRUD Kategori Buku (Pascal)
#pragma once
#include "data.h"
#include "utils.h"
#include "lookup.h"
#include "json_storage.h"

// Mengecek apakah nama kategori sudah terdaftar (case-insensitive)
// abaikanId dipakai saat proses Ubah agar tidak mendeteksi dirinya sendiri sebagai duplikat
inline bool isKategoriDuplikat(const string& namaBaru, int abaikanId = -1) {
    string target = keHurufKecil(namaBaru);
    for (size_t i = 0; i < list_kategori.size(); i++) {
        if (list_kategori[i].id != abaikanId &&
            keHurufKecil(list_kategori[i].nama_kategori) == target) {
            return true;
        }
    }
    return false;
}

// [CREATE] Menambah kategori baru dan langsung menyimpan ke kategori.json
inline void tambahKategori() {
    cout << "\n--- TAMBAH KATEGORI BARU ---\n";
    string namaBaru = inputTeks("Masukkan nama kategori baru: ");

    if (namaBaru.empty()) {
        cout << "[!] Gagal: Nama kategori tidak boleh kosong.\n";
        return;
    }

    if (isKategoriDuplikat(namaBaru)) {
        cout << "[!] Gagal: Kategori '" << namaBaru << "' sudah terdaftar.\n";
        return;
    }

    Kategori katBaru;
    katBaru.id = getMaxId(list_kategori) + 1;
    katBaru.nama_kategori = namaBaru;

    list_kategori.push_back(katBaru);
    saveKategoriJSON();
    cout << "[OK] Kategori '" << katBaru.nama_kategori
         << "' berhasil ditambahkan (ID: " << katBaru.id << ").\n";
}

// [UPDATE] Mengubah nama kategori berdasarkan ID
inline void ubahKategori() {
    tampilkanKategori();
    if (list_kategori.empty()) return;

    int idTarget = inputAngkaAman("\nMasukkan ID kategori yang ingin diubah (0 untuk batal): ");
    if (idTarget == 0) return;

    int idx = cariIndexKategori(idTarget);
    if (idx == -1) {
        cout << "[!] Gagal: Kategori dengan ID " << idTarget << " tidak ditemukan.\n";
        return;
    }

    cout << "Nama saat ini : " << list_kategori[idx].nama_kategori << "\n";
    string namaBaru = inputTeks("Nama baru     : ");

    if (namaBaru.empty()) {
        cout << "[!] Gagal: Nama kategori tidak boleh kosong.\n";
        return;
    }

    if (isKategoriDuplikat(namaBaru, idTarget)) {
        cout << "[!] Gagal: Nama kategori '" << namaBaru << "' sudah digunakan kategori lain.\n";
        return;
    }

    list_kategori[idx].nama_kategori = namaBaru;
    saveKategoriJSON();
    cout << "[OK] Kategori ID " << idTarget << " berhasil diubah menjadi '" << namaBaru << "'.\n";
}

// [DELETE] Menghapus kategori (ditolak jika masih dipakai oleh buku)
inline void hapusKategori() {
    tampilkanKategori();
    if (list_kategori.empty()) return;

    int idTarget = inputAngkaAman("\nMasukkan ID kategori yang ingin dihapus (0 untuk batal): ");
    if (idTarget == 0) return;

    int idx = cariIndexKategori(idTarget);
    if (idx == -1) {
        cout << "[!] Gagal: Kategori dengan ID " << idTarget << " tidak ditemukan.\n";
        return;
    }

    // Validasi Foreign Key: pastikan tidak ada buku yang masih memakai kategori ini
    for (size_t i = 0; i < list_buku.size(); i++) {
        if (list_buku[i].kategori_id == idTarget) {
            cout << "[!] Gagal: Kategori masih digunakan oleh buku '" << list_buku[i].judul
                 << "'. Ubah kategori buku tersebut terlebih dahulu.\n";
            return;
        }
    }

    string namaTerhapus = list_kategori[idx].nama_kategori;
    list_kategori.erase(list_kategori.begin() + idx);
    saveKategoriJSON();
    cout << "[OK] Kategori '" << namaTerhapus << "' berhasil dihapus.\n";
}

// Sub-menu navigasi CRUD Kategori (dipanggil dari menu.h milik Izaz)
inline void menuKelolaKategori() {
    int pilihan;
    do {
        cout << "\n====================================\n";
        cout << "     ADMIN - KELOLA KATEGORI BUKU   \n";
        cout << "====================================\n";
        cout << "1. Tambah Kategori (Create)\n";
        cout << "2. Lihat Daftar Kategori (Read)\n";
        cout << "3. Ubah Nama Kategori (Update)\n";
        cout << "4. Hapus Kategori (Delete)\n";
        cout << "0. Kembali ke Menu Admin\n";
        pilihan = inputAngkaAman("Pilih menu (0-4): ");

        switch (pilihan) {
            case 1: tambahKategori(); break;
            case 2: tampilkanKategori(); break;
            case 3: ubahKategori(); break;
            case 4: hapusKategori(); break;
            case 0: cout << "Kembali ke Menu Admin...\n"; break;
            default: cout << "[!] Pilihan tidak valid.\n"; break;
        }
    } while (pilihan != 0);
}