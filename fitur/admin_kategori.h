// admin_kategori.h - Admin: CRUD Kategori (basis kode Pascal, disambung ke JSON)
#pragma once
#include "data.h"
#include "lookup.h"
#include "json_storage.h"

inline bool isKategoriDuplikat(const string& namaBaru, int abaikanId = -1) {
    string target = keHurufKecil(namaBaru);
    for (size_t i = 0; i < list_kategori.size(); i++)
        if (list_kategori[i].id != abaikanId && keHurufKecil(list_kategori[i].nama_kategori) == target) return true;
    return false;
}

inline void tambahKategori() {
    cout << "\n--- TAMBAH KATEGORI BARU ---\n";
    string nama = inputTeks("Masukkan nama kategori baru: ");
    if (nama.empty()) { cout << "[!] Gagal: Nama kategori tidak boleh kosong.\n"; return; }
    if (isKategoriDuplikat(nama)) { cout << "[!] Gagal: Kategori '" << nama << "' sudah terdaftar.\n"; return; }
    Kategori k; k.id = getMaxId(list_kategori) + 1; k.nama_kategori = nama;
    list_kategori.push_back(k);
    saveKategoriJSON();
    cout << "[OK] Kategori '" << nama << "' berhasil ditambahkan (ID: " << k.id << ").\n";
}

inline void ubahKategori() {
    tampilkanKategori();
    if (list_kategori.empty()) return;
    int id = inputAngkaAman("\nMasukkan ID kategori yang ingin diubah: ");
    int idx = cariIndexKategori(id);
    if (idx == -1) { cout << "[!] Gagal: Kategori ID " << id << " tidak ditemukan.\n"; return; }
    cout << "Nama saat ini : " << list_kategori[idx].nama_kategori << "\n";
    string nama = inputTeks("Nama baru     : ");
    if (nama.empty()) { cout << "[!] Gagal: Nama kategori tidak boleh kosong.\n"; return; }
    if (isKategoriDuplikat(nama, id)) { cout << "[!] Gagal: Nama sudah dipakai kategori lain.\n"; return; }
    list_kategori[idx].nama_kategori = nama;
    saveKategoriJSON();
    cout << "[OK] Kategori ID " << id << " diubah menjadi '" << nama << "'.\n";
}

inline void hapusKategori() {
    tampilkanKategori();
    if (list_kategori.empty()) return;
    int id = inputAngkaAman("\nMasukkan ID kategori yang ingin dihapus: ");
    int idx = cariIndexKategori(id);
    if (idx == -1) { cout << "[!] Gagal: Kategori ID " << id << " tidak ditemukan.\n"; return; }
    for (size_t i = 0; i < list_buku.size(); i++) {      // proteksi foreign key
        if (list_buku[i].kategori_id == id) {
            cout << "[!] Gagal: Kategori masih dipakai buku '" << list_buku[i].judul
                 << "'. Ubah kategori buku tersebut dulu.\n";
            return;
        }
    }
    string nama = list_kategori[idx].nama_kategori;
    list_kategori.erase(list_kategori.begin() + idx);
    saveKategoriJSON();
    cout << "[OK] Kategori '" << nama << "' berhasil dihapus.\n";
}

inline void menuKelolaKategori() {
    int p;
    do {
        cout << "\n====================================\n     ADMIN - KELOLA KATEGORI BUKU\n====================================\n"
             << "1. Tambah Kategori\n2. Lihat Daftar Kategori\n3. Ubah Nama Kategori\n4. Hapus Kategori\n0. Kembali\n";
        p = inputAngkaAman("Pilih menu (0-4): ");
        switch (p) {
            case 1: tambahKategori(); break;
            case 2: tampilkanKategori(); break;
            case 3: ubahKategori(); break;
            case 4: hapusKategori(); break;
            case 0: break;
            default: cout << "[!] Pilihan tidak valid.\n";
        }
    } while (p != 0);
}
