// user_menu.h - Fitur user: lihat/cari buku, status peminjaman, riwayat & denda
#pragma once
#include "data.h"
#include "lookup.h"

inline void cariBuku() {
    string kw = keHurufKecil(inputTeks("Cari berdasarkan judul atau kategori: "));
    if (kw.empty()) { cout << "[!] Kata kunci kosong.\n"; return; }
    bool ada = false;
    cout << "\n--- HASIL PENCARIAN ---\n";
    for (size_t i = 0; i < list_buku.size(); i++) {
        string judul = keHurufKecil(list_buku[i].judul);
        string kat = keHurufKecil(getNamaKategori(list_buku[i].kategori_id));
        if (judul.find(kw) != string::npos || kat.find(kw) != string::npos) { cetakBuku(list_buku[i]); ada = true; }
    }
    if (!ada) cout << "Buku tidak ditemukan.\n";
}

inline void statusPeminjaman(User& user) {
    cout << "\n--- STATUS PEMINJAMAN AKTIF ---\n";
    bool ada = false;
    for (size_t i = 0; i < list_peminjaman.size(); i++) {
        Peminjaman& p = list_peminjaman[i];
        if (p.user_id == user.id && (p.status == "menunggu" || p.status == "disetujui" || p.status == "dipinjam")) {
            cetakPeminjaman(p); ada = true;
        }
    }
    if (!ada) cout << "Tidak ada peminjaman aktif.\n";
}

inline void riwayatDanDenda(User& user) {
    cout << "\n--- RIWAYAT PEMINJAMAN & DENDA ---\n";
    bool ada = false; int total = 0;
    for (size_t i = 0; i < list_peminjaman.size(); i++) {
        Peminjaman& p = list_peminjaman[i];
        if (p.user_id != user.id) continue;
        cetakPeminjaman(p); ada = true;
        if (p.status_denda == "belum_lunas") total += p.denda;
    }
    if (!ada) cout << "Belum ada riwayat.\n";
    cout << "Total denda belum lunas: Rp" << total << "\n";
}
