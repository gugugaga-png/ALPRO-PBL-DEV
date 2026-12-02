// pengembalian.h - Pengembalian, hitung denda otomatis, tandai lunas, lihat semua peminjaman
#pragma once
#include "data.h"
#include "lookup.h"
#include "json_storage.h"

inline int hitungHariTelat(const string& jatuh_tempo, const string& kembali) {
    int s = hitungSelisihHari(jatuh_tempo, kembali);
    return s > 0 ? s : 0;
}
inline int hitungDenda(int hari_telat) { return hari_telat * TARIF_DENDA_PER_HARI; }

inline void prosesPengembalian() {
    cout << "\n--- BUKU YANG SEDANG DIPINJAM ---\n";
    bool ada = false;
    for (size_t i = 0; i < list_peminjaman.size(); i++)
        if (list_peminjaman[i].status == "dipinjam") { cetakPeminjaman(list_peminjaman[i]); ada = true; }
    if (!ada) { cout << "Tidak ada buku yang sedang dipinjam.\n"; return; }

    int id = inputAngkaAman("\nMasukkan ID peminjaman (0 = batal): ");
    if (id == 0) return;
    Peminjaman* p = cariPeminjamanById(id);
    if (!p) { cout << "[!] Data peminjaman tidak ditemukan.\n"; return; }
    if (p->status != "dipinjam") { cout << "[!] Tidak bisa diproses, status transaksi '" << p->status << "'.\n"; return; }

    string tgl = inputTeks("Tanggal kembali YYYY-MM-DD (Enter = hari ini): ");
    if (tgl.empty()) tgl = getTanggalHariIni();
    if (!tanggalValid(tgl)) { cout << "[!] Format/tanggal tidak valid. Gunakan YYYY-MM-DD.\n"; return; }
    if (hitungSelisihHari(p->tanggal_pinjam, tgl) < 0) { cout << "[!] Tanggal kembali tidak boleh sebelum tanggal pinjam.\n"; return; }

    int telat = hitungHariTelat(p->tanggal_jatuh_tempo, tgl);
    p->tanggal_kembali = tgl;
    p->status = "dikembalikan";
    p->denda = hitungDenda(telat);
    p->status_denda = telat > 0 ? "belum_lunas" : "tidak_ada";
    Buku* b = cariBukuById(p->buku_id);
    if (b) b->stok += 1;
    saveBukuJSON(); savePeminjamanJSON();

    cout << "\n--- Ringkasan Pengembalian ---\n"
         << "Buku          : " << getNamaBuku(p->buku_id) << "\n"
         << "Jatuh tempo   : " << p->tanggal_jatuh_tempo << "\n"
         << "Tgl kembali   : " << p->tanggal_kembali << "\n"
         << "Hari terlambat: " << telat << " hari\n"
         << "Total denda   : Rp" << p->denda << "\n"
         << "Status bayar  : " << (telat > 0 ? "Belum Lunas" : "Tidak ada denda") << "\n";
}

inline void kelolaDenda() {
    cout << "\n--- DENDA BELUM LUNAS ---\n";
    bool ada = false;
    for (size_t i = 0; i < list_peminjaman.size(); i++)
        if (list_peminjaman[i].status_denda == "belum_lunas") { cetakPeminjaman(list_peminjaman[i]); ada = true; }
    if (!ada) { cout << "Tidak ada denda yang belum lunas.\n"; return; }

    int id = inputAngkaAman("\nMasukkan ID peminjaman yang sudah dibayar (0 = batal): ");
    if (id == 0) return;
    Peminjaman* p = cariPeminjamanById(id);
    if (!p || p->status_denda != "belum_lunas") { cout << "[!] Tidak ada denda belum lunas pada transaksi ini.\n"; return; }
    string k = inputTeks("Konfirmasi pembayaran Rp" + to_string(p->denda) + "? (y/n): ");
    if (k == "y" || k == "Y") {
        p->status_denda = "lunas"; savePeminjamanJSON();
        cout << "[OK] Denda Rp" << p->denda << " ditandai LUNAS.\n";
    } else cout << "Dibatalkan. Denda tetap belum lunas.\n";
}

inline void lihatSemuaPeminjaman() {
    cout << "\n--- SEMUA PEMINJAMAN ---\n";
    if (list_peminjaman.empty()) { cout << "Belum ada data peminjaman.\n"; return; }
    for (size_t i = 0; i < list_peminjaman.size(); i++) cetakPeminjaman(list_peminjaman[i]);
}
