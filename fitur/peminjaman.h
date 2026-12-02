// peminjaman.h - Sirkulasi: ajukan (user), proses pengajuan & serahkan buku (admin)
#pragma once
#include "data.h"
#include "lookup.h"
#include "json_storage.h"

inline bool adaDendaBelumLunas(int user_id) {
    for (size_t i = 0; i < list_peminjaman.size(); i++)
        if (list_peminjaman[i].user_id == user_id && list_peminjaman[i].status_denda == "belum_lunas") return true;
    return false;
}

inline int hitungPinjamAktif(int user_id) {
    int n = 0;
    for (size_t i = 0; i < list_peminjaman.size(); i++) {
        Peminjaman& p = list_peminjaman[i];
        if (p.user_id == user_id && (p.status == "menunggu" || p.status == "disetujui" || p.status == "dipinjam")) n++;
    }
    return n;
}

inline bool bukuSedangDipinjamUser(int user_id, int buku_id, int abaikan_id = -1) {
    for (size_t i = 0; i < list_peminjaman.size(); i++) {
        Peminjaman& p = list_peminjaman[i];
        if (p.id == abaikan_id) continue;
        if (p.user_id == user_id && p.buku_id == buku_id &&
            (p.status == "menunggu" || p.status == "disetujui" || p.status == "dipinjam")) return true;
    }
    return false;
}

// Inti validasi + simpan pengajuan (stok TIDAK dikurangi di sini)
inline void ajukanPeminjaman(User& user, int id_buku) {
    Buku* b = cariBukuById(id_buku);
    if (!b)            { cout << "[!] Gagal: Buku tidak ditemukan.\n"; return; }
    if (b->stok <= 0)  { cout << "[!] Gagal: Stok buku habis.\n"; return; }
    if (adaDendaBelumLunas(user.id)) { cout << "[!] Gagal: Lunasi denda keterlambatan terlebih dahulu.\n"; return; }
    if (bukuSedangDipinjamUser(user.id, id_buku)) { cout << "[!] Gagal: Buku ini sudah Anda ajukan/pinjam.\n"; return; }
    if (hitungPinjamAktif(user.id) >= MAKS_PINJAM_AKTIF) {
        cout << "[!] Gagal: Pinjaman aktif sudah mencapai batas maksimal (" << MAKS_PINJAM_AKTIF << " buku).\n";
        return;
    }
    Peminjaman p = {getMaxId(list_peminjaman) + 1, user.id, id_buku, "", "", "", "menunggu", 0, "tidak_ada"};
    list_peminjaman.push_back(p);
    savePeminjamanJSON();
    cout << "[OK] Pengajuan berhasil. Status: menunggu persetujuan admin.\n";
}

inline void menuAjukanPeminjaman(User& user) {
    tampilkanDaftarBuku();
    int id = inputAngkaAman("\nMasukkan ID buku yang ingin dipinjam (0 = batal): ");
    if (id == 0) return;
    ajukanPeminjaman(user, id);
}

inline void prosesPengajuan() {
    cout << "\n--- PENGAJUAN MENUNGGU ---\n";
    bool ada = false;
    for (size_t i = 0; i < list_peminjaman.size(); i++)
        if (list_peminjaman[i].status == "menunggu") { cetakPeminjaman(list_peminjaman[i]); ada = true; }
    if (!ada) { cout << "Tidak ada pengajuan menunggu.\n"; return; }

    int id = inputAngkaAman("\nMasukkan ID peminjaman (0 = batal): ");
    if (id == 0) return;
    Peminjaman* p = cariPeminjamanById(id);
    if (!p || p->status != "menunggu") { cout << "[!] Pengajuan tidak valid.\n"; return; }
    Buku* b = cariBukuById(p->buku_id);
    if (!b || b->stok <= 0) {
        p->status = "ditolak"; savePeminjamanJSON();
        cout << "[OK] Pengajuan otomatis ditolak: stok habis.\n"; return;
    }
    cout << "1. Setujui\n2. Tolak\n";
    int pil = inputAngkaAman("Pilihan: ");
    if (pil == 1)      { p->status = "disetujui"; savePeminjamanJSON(); cout << "[OK] Pengajuan disetujui.\n"; }
    else if (pil == 2) { p->status = "ditolak";   savePeminjamanJSON(); cout << "[OK] Pengajuan ditolak.\n"; }
    else cout << "[!] Pilihan tidak valid.\n";
}

inline void serahkanBuku() {
    cout << "\n--- PEMINJAMAN DISETUJUI (SIAP DISERAHKAN) ---\n";
    bool ada = false;
    for (size_t i = 0; i < list_peminjaman.size(); i++)
        if (list_peminjaman[i].status == "disetujui") { cetakPeminjaman(list_peminjaman[i]); ada = true; }
    if (!ada) { cout << "Tidak ada peminjaman yang disetujui.\n"; return; }

    int id = inputAngkaAman("\nMasukkan ID peminjaman (0 = batal): ");
    if (id == 0) return;
    Peminjaman* p = cariPeminjamanById(id);
    if (!p || p->status != "disetujui") { cout << "[!] Peminjaman tidak valid.\n"; return; }
    Buku* b = cariBukuById(p->buku_id);
    if (!b || b->stok <= 0) { cout << "[!] Stok buku habis.\n"; return; }

    // Hitung pinjaman yang SUDAH berstatus dipinjam (tidak termasuk pengajuan ini sendiri)
    int dipinjam = 0;
    for (size_t i = 0; i < list_peminjaman.size(); i++)
        if (list_peminjaman[i].user_id == p->user_id && list_peminjaman[i].status == "dipinjam") dipinjam++;
    if (adaDendaBelumLunas(p->user_id) || dipinjam >= MAKS_PINJAM_AKTIF) {
        cout << "[!] Syarat peminjaman tidak terpenuhi (ada denda belum lunas / batas pinjaman tercapai).\n"; return;
    }
    p->status = "dipinjam";
    p->tanggal_pinjam = getTanggalHariIni();
    p->tanggal_jatuh_tempo = tambahHari(p->tanggal_pinjam, DURASI_PINJAM_HARI);
    b->stok -= 1;
    saveBukuJSON(); savePeminjamanJSON();
    cout << "[OK] Buku berhasil diserahkan.\nTanggal pinjam : " << p->tanggal_pinjam
         << "\nJatuh tempo    : " << p->tanggal_jatuh_tempo << "\n";
}
