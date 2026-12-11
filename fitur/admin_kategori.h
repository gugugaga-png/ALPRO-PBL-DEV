#pragma once
#include "data.h"         // list_kategori, list_buku (dan struct Kategori/Buku dari models.h)
#include "utils.h"        // keHurufKecil, inputTeks, inputAngkaAman, getMaxId
#include "lookup.h"       // tampilkanKategori, cariIndexKategori
#include "json_storage.h" // saveKategoriJSON

// Cek duplikat nama kategori (case-insensitive)
// abaikanId = -1 (default saat Tambah); diisi idTarget saat Ubah agar tidak mendeteksi diri sendiri
inline bool isKategoriDuplikat(const string& namaBaru, int abaikanId = -1) {
    string target = keHurufKecil(namaBaru); // [utils.h] ubah ke huruf kecil semua
    for (size_t i = 0; i < list_kategori.size(); i++) { // [data.h] loop vector list_kategori
        if (list_kategori[i].id != abaikanId &&
            keHurufKecil(list_kategori[i].nama_kategori) == target) { // [utils.h] bandingkan lowercase
            return true;  // Ketemu yang sama (duplikat)
        }
    }
    return false; // Aman, belum ada di list_kategori
}

// [CREATE] Tambah kategori baru -> simpan ke data/kategori.json
inline void tambahKategori() {
    cout << "\n--- TAMBAH KATEGORI BARU ---\n";
    string namaBaru = inputTeks("Masukkan nama kategori baru: "); // [utils.h] baca 1 baris + trim spasi

    if (namaBaru.empty()) { // Validasi: tolak jika kosong
        cout << "[!] Gagal: Nama kategori tidak boleh kosong.\n";
        return;
    }

    if (isKategoriDuplikat(namaBaru)) { // [lokal] tolak jika nama sudah terdaftar
        cout << "[!] Gagal: Kategori '" << namaBaru << "' sudah terdaftar.\n";
        return;
    }

    Kategori katBaru;                        // [models.h via data.h] buat objek struct Kategori
    katBaru.id = getMaxId(list_kategori) + 1; // [utils.h] cari ID terbesar di list_kategori + 1
    katBaru.nama_kategori = namaBaru;

    list_kategori.push_back(katBaru); // [data.h] masukkan ke belakang vector list_kategori
    saveKategoriJSON();               // [json_storage.h] tulis ulang data/kategori.json
    cout << "[OK] Kategori '" << katBaru.nama_kategori
         << "' berhasil ditambahkan (ID: " << katBaru.id << ").\n";
}

// [UPDATE] Ubah nama kategori berdasarkan ID
inline void ubahKategori() {
    tampilkanKategori();               // [lookup.h] cetak daftar ID & nama kategori
    if (list_kategori.empty()) return; // [data.h] stop jika belum ada kategori

    int idTarget = inputAngkaAman("\nMasukkan ID kategori yang ingin diubah (0 untuk batal): "); // [utils.h] input int anti-error
    if (idTarget == 0) return;

    int idx = cariIndexKategori(idTarget); // [lookup.h] cari posisi index di list_kategori (-1 jika tidak ada)
    if (idx == -1) {
        cout << "[!] Gagal: Kategori dengan ID " << idTarget << " tidak ditemukan.\n";
        return;
    }

    cout << "Nama saat ini : " << list_kategori[idx].nama_kategori << "\n";
    string namaBaru = inputTeks("Nama baru     : "); // [utils.h] input teks + trim

    if (namaBaru.empty()) { // Validasi: tolak jika kosong
        cout << "[!] Gagal: Nama kategori tidak boleh kosong.\n";
        return;
    }

    if (isKategoriDuplikat(namaBaru, idTarget)) { // [lokal] cek duplikat dengan kategori lain (abaikan idTarget)
        cout << "[!] Gagal: Nama kategori '" << namaBaru << "' sudah digunakan kategori lain.\n";
        return;
    }

    list_kategori[idx].nama_kategori = namaBaru; // [data.h] timpa nama lama di memori
    saveKategoriJSON();                          // [json_storage.h] simpan perubahan ke kategori.json
    cout << "[OK] Kategori ID " << idTarget << " berhasil diubah menjadi '" << namaBaru << "'.\n";
}

// [DELETE] Hapus kategori (ditolak jika masih dipakai buku)
inline void hapusKategori() {
    tampilkanKategori();               // [lookup.h] cetak daftar kategori
    if (list_kategori.empty()) return; // [data.h] stop jika kosong

    int idTarget = inputAngkaAman("\nMasukkan ID kategori yang ingin dihapus (0 untuk batal): "); // [utils.h]
    if (idTarget == 0) return;

    int idx = cariIndexKategori(idTarget); // [lookup.h] cari index (-1 jika tidak ketemu)
    if (idx == -1) {
        cout << "[!] Gagal: Kategori dengan ID " << idTarget << " tidak ditemukan.\n";
        return;
    }

    // Validasi Foreign Key: cek seluruh [data.h] list_buku agar tidak ada buku yang kehilangan kategori
    for (size_t i = 0; i < list_buku.size(); i++) {
        if (list_buku[i].kategori_id == idTarget) {
            cout << "[!] Gagal: Kategori masih digunakan oleh buku '" << list_buku[i].judul
                 << "'. Ubah kategori buku tersebut terlebih dahulu.\n";
            return;
        }
    }

    string namaTerhapus = list_kategori[idx].nama_kategori; // Simpan nama dulu buat pesan sukses
    list_kategori.erase(list_kategori.begin() + idx);       // [data.h] hapus elemen index ke-idx dari vector
    saveKategoriJSON();                                     // [json_storage.h] simpan ulang kategori.json
    cout << "[OK] Kategori '" << namaTerhapus << "' berhasil dihapus.\n";
}

// Sub-menu CRUD Kategori — dipanggil dari menuAdmin() di [menu.h] (pilihan 1)
inline void menuKelolaKategori() {
    int pilihan;
    do { // Loop terus sampai Admin pilih 0 (Kembali ke Menu Admin)
        cout << "\n====================================\n";
        cout << "     ADMIN - KELOLA KATEGORI BUKU   \n";
        cout << "====================================\n";
        cout << "1. Tambah Kategori (Create)\n";
        cout << "2. Lihat Daftar Kategori (Read)\n";
        cout << "3. Ubah Nama Kategori (Update)\n";
        cout << "4. Hapus Kategori (Delete)\n";
        cout << "0. Kembali ke Menu Admin\n";
        pilihan = inputAngkaAman("Pilih menu (0-4): "); // [utils.h] input angka aman

        switch (pilihan) {
            case 1: tambahKategori(); break;    // [lokal] Create
            case 2: tampilkanKategori(); break; // [lookup.h] Read
            case 3: ubahKategori(); break;      // [lokal] Update
            case 4: hapusKategori(); break;     // [lokal] Delete
            case 0: cout << "Kembali ke Menu Admin...\n"; break;
            default: cout << "[!] Pilihan tidak valid.\n"; break;
        }
    } while (pilihan != 0);
}