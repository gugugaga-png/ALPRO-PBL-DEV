// peminjaman.h - Sirkulasi: ajukan (user), proses pengajuan & serahkan buku (admin) (Malik)
#pragma once
#include "data.h"
#include "utils.h"
#include "lookup.h"
#include "json_storage.h"

// =========================================================================
// 1. VALIDASI SYARAT PEMINJAMAN (dipakai saat mengajukan DAN saat serah terima)
// - Tidak boleh ada denda belum lunas
// - Buku yang sama tidak boleh sedang diajukan/dipinjam oleh user yang sama
// - Pinjaman aktif (menunggu/disetujui/dipinjam) tidak boleh melebihi MAKS_PINJAM_AKTIF
// idPeminjamanDiabaikan: saat serah terima, transaksi itu sendiri tidak ikut dihitung
// =========================================================================
inline bool syaratPeminjamanTerpenuhi(int userId, int bukuId, int idPeminjamanDiabaikan = 0) {
    int jumlahAktif = 0;

    for (const Peminjaman& p : list_peminjaman) {
        if (p.user_id != userId) continue;

        if (p.status_denda == "belum_lunas") {
            cout << "[!] Gagal: Lunasi denda keterlambatan terlebih dahulu.\n";
            return false;
        }

        if (p.id == idPeminjamanDiabaikan) continue;

        if (p.status == "menunggu" || p.status == "disetujui" || p.status == "dipinjam") {
            ++jumlahAktif;
            if (p.buku_id == bukuId) {
                cout << "[!] Gagal: Buku ini sudah diajukan/dipinjam oleh user tersebut.\n";
                return false;
            }
        }
    }

    if (jumlahAktif >= MAKS_PINJAM_AKTIF) {
        cout << "[!] Gagal: Pinjaman aktif sudah mencapai batas maksimal (" << MAKS_PINJAM_AKTIF << " buku).\n";
        return false;
    }
    return true;
}

// =========================================================================
// 2. AJUKAN PEMINJAMAN (USER)
// =========================================================================

// Inti validasi + simpan pengajuan (stok TIDAK dikurangi di sini)
inline void ajukanPeminjaman(const User& user, int idBuku) {
    const Buku* buku = cariBukuById(idBuku);
    if (buku == nullptr) { cout << "[!] Gagal: Buku tidak ditemukan.\n"; return; }
    if (buku->stok <= 0) { cout << "[!] Gagal: Stok buku habis.\n"; return; }
    if (!syaratPeminjamanTerpenuhi(user.id, idBuku)) return;

    int idBaru = getMaxId(list_peminjaman) + 1;
    list_peminjaman.push_back({
        idBaru, user.id, idBuku, "", "", "", "menunggu", 0, "tidak_ada"
    });
    savePeminjamanJSON();
    cout << "[OK] Pengajuan #" << idBaru << " berhasil. Status: menunggu persetujuan admin.\n";
}

// Menu interaktif: tampilkan buku, pilih ID, lalu ajukan
inline void menuAjukanPeminjaman(const User& user) {
    tampilkanDaftarBuku();
    if (list_buku.empty()) return;

    int id = inputAngkaAman("\nMasukkan ID buku yang ingin dipinjam (0 = batal): ");
    if (id == 0) return;
    ajukanPeminjaman(user, id);
}

// Versi 1 argumen (kompatibilitas dengan pemanggilan ajukanPeminjaman(user) dari menu lama)
inline void ajukanPeminjaman(const User& user) {
    menuAjukanPeminjaman(user);
}

// =========================================================================
// 3. HELPER: PILIH PEMINJAMAN BERDASARKAN STATUS (ADMIN)
// Menampilkan daftar berstatus tertentu, lalu meminta ID. nullptr jika batal/tidak valid.
// =========================================================================
inline Peminjaman* pilihPeminjamanDenganStatus(const string& status) {
    bool ada = false;
    for (const Peminjaman& p : list_peminjaman) {
        if (p.status == status) {
            cetakPeminjaman(p);
            ada = true;
        }
    }
    if (!ada) {
        cout << "Tidak ada peminjaman berstatus " << status << ".\n";
        return nullptr;
    }

    int id = inputAngkaAman("\nMasukkan ID peminjaman (0 = batal): ");
    if (id == 0) return nullptr;

    Peminjaman* p = cariPeminjamanById(id);
    if (p == nullptr || p->status != status) {
        cout << "[!] ID peminjaman tidak sesuai dengan daftar.\n";
        return nullptr;
    }
    return p;
}

// =========================================================================
// 4. PROSES PENGAJUAN: SETUJUI / TOLAK (ADMIN)
// =========================================================================
inline void prosesPengajuan() {
    cout << "\n--- PENGAJUAN MENUNGGU ---\n";
    Peminjaman* p = pilihPeminjamanDenganStatus("menunggu");
    if (p == nullptr) return;

    const Buku* buku = cariBukuById(p->buku_id);
    if (buku == nullptr || buku->stok <= 0) {
        p->status = "ditolak";
        savePeminjamanJSON();
        cout << "[OK] Pengajuan otomatis ditolak: buku tidak tersedia / stok habis.\n";
        return;
    }

    cout << "1. Setujui\n2. Tolak\n";
    int pilihan = inputAngkaAman("Pilihan: ");
    if (pilihan != 1 && pilihan != 2) {
        cout << "[!] Pilihan tidak valid.\n";
        return;
    }

    p->status = (pilihan == 1) ? "disetujui" : "ditolak";
    savePeminjamanJSON();
    cout << "[OK] Pengajuan " << p->status << ".\n";
}

// =========================================================================
// 5. SERAHKAN BUKU (ADMIN)
// disetujui -> dipinjam, set tanggal pinjam & jatuh tempo, stok -1
// =========================================================================
inline void serahkanBuku() {
    cout << "\n--- PEMINJAMAN DISETUJUI (SIAP DISERAHKAN) ---\n";
    Peminjaman* p = pilihPeminjamanDenganStatus("disetujui");
    if (p == nullptr) return;

    Buku* buku = cariBukuById(p->buku_id);
    if (buku == nullptr || buku->stok <= 0) {
        cout << "[!] Gagal: Buku tidak ditemukan atau stok habis.\n";
        return;
    }
    if (cariUserById(p->user_id) == nullptr) {
        cout << "[!] Gagal: Data peminjam tidak ditemukan.\n";
        return;
    }
    if (!syaratPeminjamanTerpenuhi(p->user_id, p->buku_id, p->id)) return;

    p->status = "dipinjam";
    p->tanggal_pinjam = getTanggalHariIni();
    p->tanggal_jatuh_tempo = tambahHari(p->tanggal_pinjam, DURASI_PINJAM_HARI);
    buku->stok -= 1;
    saveBukuJSON();
    savePeminjamanJSON();

    cout << "[OK] Buku berhasil diserahkan.\n"
         << "Tanggal pinjam : " << p->tanggal_pinjam << "\n"
         << "Jatuh tempo    : " << p->tanggal_jatuh_tempo << "\n";
}