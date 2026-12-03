// pengembalian.h - Modul Pengembalian Buku, Kalkulasi Denda, Pelunasan Denda & Lihat Semua Peminjaman
#pragma once
#include "data.h"
#include "utils.h"
#include "lookup.h"
#include "json_storage.h"

// =========================================================================
// 1. FUNGSI HITUNG DENDA
// =========================================================================

// Jumlah hari terlambat (0 jika tepat waktu / lebih awal)
inline int hitungHariTelat(const string& jatuh_tempo, const string& kembali) {
    int s = hitungSelisihHari(jatuh_tempo, kembali);
    return s > 0 ? s : 0;
}

// Total denda = hari telat x tarif per hari (TARIF_DENDA_PER_HARI dari models.h)
inline int hitungDenda(int hari_telat) {
    return hari_telat * TARIF_DENDA_PER_HARI;
}

// Gabungan keduanya: mengisi hariTelat lewat referensi dan mengembalikan total denda
inline int hitungDendaOtomatis(const string& tglJatuhTempo, const string& tglKembali, int& hariTelat) {
    hariTelat = hitungHariTelat(tglJatuhTempo, tglKembali);
    return hitungDenda(hariTelat);
}

// =========================================================================
// 2. PROSES PENGEMBALIAN BUKU (ADMIN)
// Status dipinjam -> dikembalikan, hitung denda, stok buku +1
// =========================================================================
inline void prosesPengembalianBuku() {
    cout << "\n====================================\n";
    cout << "     PROSES PENGEMBALIAN BUKU       \n";
    cout << "====================================\n";

    // Tampilkan semua peminjaman berstatus "dipinjam"
    bool adaDipinjam = false;
    for (size_t i = 0; i < list_peminjaman.size(); i++) {
        if (list_peminjaman[i].status == "dipinjam") {
            cetakPeminjaman(list_peminjaman[i]);
            adaDipinjam = true;
        }
    }
    if (!adaDipinjam) {
        cout << "[INFO] Tidak ada buku yang sedang berstatus 'dipinjam'.\n";
        return;
    }

    // Pilih transaksi
    int idPinjam = inputAngkaAman("\nMasukkan ID peminjaman yang dikembalikan (0 untuk batal): ");
    if (idPinjam == 0) return;

    Peminjaman* p = cariPeminjamanById(idPinjam);
    if (p == nullptr) {
        cout << "[!] Gagal: ID peminjaman " << idPinjam << " tidak ditemukan.\n";
        return;
    }
    if (p->status != "dipinjam") {
        cout << "[!] Gagal: Transaksi ini tidak bisa dikembalikan (status saat ini: " << p->status << ").\n";
        return;
    }

    // Input tanggal kembali (Enter = hari ini), ulangi sampai valid
    cout << "Tanggal Pinjam      : " << p->tanggal_pinjam << "\n";
    cout << "Tanggal Jatuh Tempo : " << p->tanggal_jatuh_tempo << "\n";

    string tglKembali;
    while (true) {
        tglKembali = inputTeks("Tanggal Kembali Aktual YYYY-MM-DD (Enter = hari ini): ");
        if (tglKembali.empty()) tglKembali = getTanggalHariIni();

        if (!tanggalValid(tglKembali)) {
            cout << "[!] Format tanggal tidak valid. Contoh benar: 2026-12-08\n";
            continue;
        }
        if (hitungSelisihHari(p->tanggal_pinjam, tglKembali) < 0) {
            cout << "[!] Tanggal kembali tidak boleh sebelum tanggal pinjam (" << p->tanggal_pinjam << ").\n";
            continue;
        }
        break;
    }

    // Hitung denda
    int hariTelat = 0;
    int totalDenda = hitungDendaOtomatis(p->tanggal_jatuh_tempo, tglKembali, hariTelat);

    // Perbarui transaksi
    p->tanggal_kembali = tglKembali;
    p->status = "dikembalikan";
    p->denda = totalDenda;
    // status_denda: "tidak_ada", "belum_lunas", atau "lunas"
    // "belum_lunas" otomatis memblokir peminjaman baru (dicek di peminjaman.h)
    p->status_denda = (totalDenda > 0) ? "belum_lunas" : "tidak_ada";

    // Kembalikan stok buku
    Buku* buku = cariBukuById(p->buku_id);
    if (buku != nullptr) {
        buku->stok += 1;
    }

    // Simpan ke JSON
    saveBukuJSON();
    savePeminjamanJSON();

    // Ringkasan
    cout << "\n--- RINGKASAN PENGEMBALIAN BUKU ---\n";
    cout << "ID Peminjaman   : " << p->id << "\n";
    cout << "Peminjam        : " << getNamaUser(p->user_id) << "\n";
    cout << "Judul Buku      : " << getNamaBuku(p->buku_id) << "\n";
    if (buku != nullptr) {
        cout << "Stok Buku Baru  : " << buku->stok << "\n";
    }
    cout << "Jatuh Tempo     : " << p->tanggal_jatuh_tempo << "\n";
    cout << "Tanggal Kembali : " << p->tanggal_kembali << "\n";
    cout << "Keterlambatan   : " << hariTelat << " hari\n";
    cout << "Total Denda     : Rp" << p->denda << "\n";
    cout << "Status Denda    : " << (totalDenda > 0 ? "Belum Lunas" : "Tidak ada denda") << "\n";
    cout << "[OK] Pengembalian berhasil diproses dan disimpan ke JSON.\n";
}

// =========================================================================
// 3. KELOLA / TANDAI DENDA LUNAS (ADMIN)
// status_denda "belum_lunas" -> "lunas"
// =========================================================================
inline void menuKelolaDenda() {
    cout << "\n====================================\n";
    cout << "      KELOLA & LUNASI DENDA         \n";
    cout << "====================================\n";

    bool adaTunggakan = false;
    for (size_t i = 0; i < list_peminjaman.size(); i++) {
        if (list_peminjaman[i].status_denda == "belum_lunas" && list_peminjaman[i].denda > 0) {
            cetakPeminjaman(list_peminjaman[i]);
            adaTunggakan = true;
        }
    }
    if (!adaTunggakan) {
        cout << "[INFO] Tidak ada tagihan denda yang belum lunas.\n";
        return;
    }

    int idPinjam = inputAngkaAman("\nMasukkan ID peminjaman yang sudah dilunasi (0 untuk batal): ");
    if (idPinjam == 0) return;

    Peminjaman* p = cariPeminjamanById(idPinjam);
    if (p == nullptr) {
        cout << "[!] Gagal: ID peminjaman tidak ditemukan.\n";
        return;
    }
    if (p->status_denda != "belum_lunas" || p->denda <= 0) {
        cout << "[!] Gagal: Transaksi ID " << idPinjam << " tidak memiliki tunggakan denda aktif.\n";
        return;
    }

    string konfirmasi = inputTeks("Konfirmasi pembayaran tunai Rp" + to_string(p->denda) +
                                  " dari " + getNamaUser(p->user_id) + "? (y/n): ");
    if (konfirmasi == "y" || konfirmasi == "Y") {
        p->status_denda = "lunas";
        savePeminjamanJSON();
        cout << "[OK] Denda sebesar Rp" << p->denda << " berhasil ditandai LUNAS.\n";
    } else {
        cout << "[INFO] Pelunasan dibatalkan. Status denda tetap 'belum_lunas'.\n";
    }
}

// =========================================================================
// 4. LIHAT SEMUA PEMINJAMAN (ADMIN)
// =========================================================================
inline void lihatSemuaPeminjaman() {
    cout << "\n====================================\n";
    cout << "        SEMUA DATA PEMINJAMAN       \n";
    cout << "====================================\n";
    if (list_peminjaman.empty()) {
        cout << "[INFO] Belum ada data peminjaman.\n";
        return;
    }
    for (size_t i = 0; i < list_peminjaman.size(); i++) {
        cetakPeminjaman(list_peminjaman[i]);
    }
}

// =========================================================================
// 5. ALIAS NAMA LAMA (kompatibilitas dengan menu yang masih memakai versi ke-2)
// Hapus bagian ini kalau main/menu sudah memakai nama di atas.
// =========================================================================
inline void prosesPengembalian() { prosesPengembalianBuku(); }
inline void kelolaDenda()        { menuKelolaDenda(); }