// peminjaman.h - Sirkulasi: ajukan (user), proses pengajuan & serahkan buku (admin) Malik
// peminjaman.h - Pengajuan, persetujuan, dan penyerahan buku
#pragma once
#include "lookup.h"
#include "json_storage.h"

inline bool syaratPeminjamanTerpenuhi(int userId, int bukuId,
                                     int idPeminjamanDiabaikan = 0) {
    int jumlahAktif = 0;

    for (const Peminjaman& p : list_peminjaman) {
        if (p.user_id != userId) continue;

        if (p.status_denda == "belum_lunas") {
            cout << "[!] Lunasi denda sebelum meminjam buku.\n";
            return false;
        }

        // Saat serah terima, hitung pinjaman aktif lainnya saja.
        if (p.id == idPeminjamanDiabaikan) continue;

        if (p.status == "menunggu" || p.status == "disetujui" || p.status == "dipinjam") {
            ++jumlahAktif;
            if (p.buku_id == bukuId) {
                cout << "[!] Buku ini masih diajukan atau dipinjam oleh user tersebut.\n";
                return false;
            }
        }
    }

    if (jumlahAktif >= MAKS_PINJAM_AKTIF) {
        cout << "[!] Batas " << MAKS_PINJAM_AKTIF << " pinjaman aktif sudah tercapai.\n";
        return false;
    }
    return true;
}

inline void ajukanPeminjaman(const User& user) {
    tampilkanDaftarBuku();
    if (list_buku.empty()) return;

    int bukuId = inputAngkaAman("ID buku yang ingin dipinjam: ");
    const Buku* buku = cariBukuById(bukuId);
    if (buku == nullptr || buku->stok <= 0) {
        cout << "[!] Buku tidak ditemukan atau stok habis.\n";
        return;
    }
    if (!syaratPeminjamanTerpenuhi(user.id, bukuId)) return;

    int idBaru = getMaxId(list_peminjaman) + 1;
    list_peminjaman.push_back({
        idBaru, user.id, bukuId, "", "", "", "menunggu", 0, "tidak_ada"
    });
    savePeminjamanJSON();
    cout << "[OK] Pengajuan #" << idBaru << " menunggu persetujuan admin.\n";
}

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

    int id = inputAngkaAman("ID peminjaman: ");
    Peminjaman* p = cariPeminjamanById(id);
    if (p == nullptr || p->status != status) {
        cout << "[!] ID peminjaman tidak sesuai dengan daftar.\n";
        return nullptr;
    }
    return p;
}

inline void prosesPengajuan() {
    cout << "\n--- PROSES PENGAJUAN ---\n";
    Peminjaman* p = pilihPeminjamanDenganStatus("menunggu");
    if (p == nullptr) return;

    const Buku* buku = cariBukuById(p->buku_id);
    if (buku == nullptr || buku->stok <= 0) {
        p->status = "ditolak";
        savePeminjamanJSON();
        cout << "[!] Pengajuan ditolak karena buku tidak tersedia.\n";
        return;
    }

    cout << "1. Setujui\n2. Tolak\n";
    int pilihan = inputAngkaAman("Keputusan: ");
    if (pilihan != 1 && pilihan != 2) {
        cout << "[!] Pilihan tidak valid.\n";
        return;
    }

    p->status = pilihan == 1 ? "disetujui" : "ditolak";
    savePeminjamanJSON();
    cout << "[OK] Pengajuan " << p->status << ".\n";
}

inline void serahkanBuku() {
    cout << "\n--- SERAHKAN BUKU ---\n";
    Peminjaman* p = pilihPeminjamanDenganStatus("disetujui");
    if (p == nullptr) return;

    Buku* buku = cariBukuById(p->buku_id);
    if (buku == nullptr || buku->stok <= 0) {
        cout << "[!] Buku tidak ditemukan atau stok habis.\n";
        return;
    }
    if (cariUserById(p->user_id) == nullptr) {
        cout << "[!] Data peminjam tidak ditemukan.\n";
        return;
    }
    if (!syaratPeminjamanTerpenuhi(p->user_id, p->buku_id, p->id)) return;

    p->tanggal_pinjam = getTanggalHariIni();
    p->tanggal_jatuh_tempo = tambahHari(p->tanggal_pinjam, DURASI_PINJAM_HARI);
    p->status = "dipinjam";
    --buku->stok;
    saveBukuJSON();
    savePeminjamanJSON();

    cout << "[OK] Buku diserahkan pada " << p->tanggal_pinjam
         << ". Jatuh tempo: " << p->tanggal_jatuh_tempo << ".\n";
}