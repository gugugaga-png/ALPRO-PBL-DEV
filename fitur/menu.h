// menu.h - Menu dinamis per role
#pragma once
#include "admin_kategori.h"
#include "admin_buku.h"
#include "penulis.h"
#include "peminjaman.h"
#include "pengembalian.h"
#include "user_menu.h"
#include "rekomendasi.h"

inline void menuAdmin(User& u) {
    int p;
    do {
        cout << "\n===== MENU ADMIN (" << u.nama << ") =====\n"
             << "1. Kelola Kategori\n2. Ubah Isi Buku\n3. Proses Pengajuan\n4. Serahkan Buku\n"
             << "5. Proses Pengembalian\n6. Kelola Denda\n7. Lihat Semua Peminjaman\n0. Logout\n";
        p = inputAngkaAman("Pilih menu: ");
        switch (p) {
            case 1: menuKelolaKategori(); break;
            case 2: menuUbahDetailBuku(); break;
            case 3: prosesPengajuan(); break;           // peminjaman.h
            case 4: serahkanBuku(); break;              // peminjaman.h
            case 5: prosesPengembalianBuku(); break;    // pengembalian.h
            case 6: menuKelolaDenda(); break;           // pengembalian.h
            case 7: lihatSemuaPeminjaman(); break;      // pengembalian.h
            case 0: cout << "Logout...\n"; break;
            default: cout << "[!] Pilihan tidak valid.\n";
        }
    } while (p != 0);
}

inline void menuPenulis(User& u) {
    int p;
    do {
        cout << "\n===== MENU PENULIS/PENERBIT (" << u.nama << ") =====\n"
             << "1. Tambah Buku\n2. Lihat Buku Saya\n0. Logout\n";
        p = inputAngkaAman("Pilih menu: ");
        switch (p) {
            case 1: tambahBukuPenulis(u); break;
            case 2: lihatBukuSaya(u); break;
            case 0: cout << "Logout...\n"; break;
            default: cout << "[!] Pilihan tidak valid.\n";
        }
    } while (p != 0);
}

inline void menuUser(User& u) {
    int p;
    do {
        cout << "\n===== MENU USER (" << u.nama << ") =====\n"
             << "1. Lihat Buku\n2. Cari Buku\n3. Ajukan Peminjaman\n4. Status Peminjaman\n"
             << "5. Riwayat & Denda\n6. Rekomendasi Buku Prodi\n0. Logout\n";
        p = inputAngkaAman("Pilih menu: ");
        switch (p) {
            case 1: tampilkanDaftarBuku(); break;
            case 2: cariBuku(); break;
            case 3: menuAjukanPeminjaman(u); break;         // peminjaman.h
            case 4: statusPeminjaman(u); break;
            case 5: riwayatDanDenda(u); break;
            case 6: tampilkanSmartRecommendation(u); break; // rekomendasi.h
            case 0: cout << "Logout...\n"; break;
            default: cout << "[!] Pilihan tidak valid.\n";
        }
    } while (p != 0);
}