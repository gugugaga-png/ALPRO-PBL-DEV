// penulis.h - Modul Penulis/Penerbit: tambah buku & lihat buku saya
#pragma once
#include "data.h"
#include "lookup.h"
#include "json_storage.h"

inline void tambahBukuPenulis(User& user) {
    tampilkanKategori();
    if (list_kategori.empty()) { cout << "[!] Belum ada kategori. Hubungi admin.\n"; return; }
    int kat, stok, tahun, hal; string judul;
    while (true) {
        kat   = inputAngkaAman("\nID kategori      : ");
        judul = inputTeks("Judul            : ");
        stok  = inputAngkaAman("Stok             : ");
        tahun = inputAngkaAman("Tahun terbit     : ");
        hal   = inputAngkaAman("Jumlah halaman   : ");
        if (cariIndexKategori(kat) == -1 || judul.empty()) cout << "[!] Error: Kategori tidak valid atau judul kosong.\n";
        else if (stok < 0) cout << "[!] Error: Stok tidak boleh negatif.\n";
        else if (tahun <= 0 || tahun > TAHUN_SEKARANG) cout << "[!] Error: Tahun terbit tidak valid (maks " << TAHUN_SEKARANG << ").\n";
        else if (hal <= 0) cout << "[!] Error: Jumlah halaman harus lebih dari 0.\n";
        else break;
        cout << "Silakan isi ulang.\n";
    }
    Buku b = {getMaxId(list_buku) + 1, kat, user.id, judul, stok, tahun, hal};
    list_buku.push_back(b);
    saveBukuJSON();
    cout << "[OK] Buku '" << judul << "' berhasil ditambahkan (ID: " << b.id << ").\n";
}

inline void lihatBukuSaya(User& user) {
    cout << "\n--- BUKU SAYA ---\n";
    bool ada = false;
    for (size_t i = 0; i < list_buku.size(); i++)
        if (list_buku[i].user_id == user.id) { cetakBuku(list_buku[i]); ada = true; }
    if (!ada) cout << "Anda belum menambahkan buku.\n";
}
