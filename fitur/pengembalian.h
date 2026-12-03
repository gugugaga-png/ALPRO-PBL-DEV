// pengembalian.h - Modul Pengembalian Buku, Kalkulasi Denda & Pelunasan Denda (Indra Hadi Wibowo)
#pragma once
#include "data.h"
#include "utils.h"
#include "lookup.h"
#include "json_storage.h"

// =========================================================================
// 1. FUNGSI HITUNG DENDA OTOMATIS
// Menghitung selisih hari keterlambatan dan mengalikan dengan Rp5.000/hari
// =========================================================================
inline int hitungDendaOtomatis(const string& tglJatuhTempo, const string& tglKembali, int& hariTelat) {
    // hitungSelisihHari(awal, akhir) berasal dari utils.h:
    // Mengembalikan nilai positif jika tglKembali lebih lambat dari tglJatuhTempo
    int selisih = hitungSelisihHari(tglJatuhTempo, tglKembali);

    if (selisih > 0) {
        hariTelat = selisih;
        // TARIF_DENDA_PER_HARI = 5000 (diambil dari konstanta di models.h)
        return hariTelat * TARIF_DENDA_PER_HARI;
    } else {
        // Jika dikembalikan tepat waktu atau lebih awal, tidak ada keterlambatan maupun denda
        hariTelat = 0;
        return 0;
    }
}

// =========================================================================
// 2. FITUR PROSES PENGEMBALIAN BUKU (ADMIN)
// Mengubah status dipinjam -> dikembalikan, menghitung denda, dan menambah stok buku (+1)
// =========================================================================
inline void prosesPengembalianBuku() {
    cout << "\n====================================\n";
    cout << "     PROSES PENGEMBALIAN BUKU       \n";
    cout << "====================================\n";

    // Langkah 1: Tampilkan semua peminjaman yang saat ini berstatus "dipinjam"
    bool adaDipinjam = false;
    for (size_t i = 0; i < list_peminjaman.size(); i++) {
        if (list_peminjaman[i].status == "dipinjam") {
            cetakPeminjaman(list_peminjaman[i]); // Fungsi cetak dari lookup.h
            adaDipinjam = true;
        }
    }

    // Jika tidak ada buku yang sedang dipinjam, hentikan fungsi
    if (!adaDipinjam) {
        cout << "[INFO] Tidak ada buku yang sedang berstatus 'dipinjam'.\n";
        return;
    }

    // Langkah 2: Minta admin memasukkan ID peminjaman yang akan dikembalikan
    int idPinjam = inputAngkaAman("\nMasukkan ID peminjaman yang dikembalikan (0 untuk batal): ");
    if (idPinjam == 0) return;

    // Cari data peminjaman di list_peminjaman berdasarkan ID (fungsi dari lookup.h)
    Peminjaman* p = cariPeminjamanById(idPinjam);

    // Validasi: Pastikan ID ada dan statusnya benar-benar "dipinjam"
    if (p == nullptr) {
        cout << "[!] Gagal: ID peminjaman " << idPinjam << " tidak ditemukan.\n";
        return;
    }
    if (p->status != "dipinjam") {
        cout << "[!] Gagal: Transaksi ini tidak bisa dikembalikan (status saat ini: " << p->status << ").\n";
        return;
    }

    // Langkah 3: Input tanggal pengembalian aktual dan validasi format YYYY-MM-DD
    cout << "Tanggal Pinjam      : " << p->tanggal_pinjam << "\n";
    cout << "Tanggal Jatuh Tempo : " << p->tanggal_jatuh_tempo << "\n";

    string tglKembaliInput;
    while (true) {
        tglKembaliInput = inputTeks("Masukkan Tanggal Kembali Aktual (YYYY-MM-DD): ");

        // Cek format YYYY-MM-DD valid memakai tanggalValid() dari utils.h
        if (!tanggalValid(tglKembaliInput)) {
            cout << "[!] Format tanggal tidak valid. Contoh benar: 2026-12-08\n";
            continue;
        }
        // Cek agar tanggal kembali tidak lebih awal daripada tanggal pinjam
        if (hitungSelisihHari(p->tanggal_pinjam, tglKembaliInput) < 0) {
            cout << "[!] Tanggal kembali tidak boleh sebelum tanggal pinjam (" << p->tanggal_pinjam << ").\n";
            continue;
        }
        break;
    }

    // Langkah 4: Hitung hari keterlambatan dan total denda secara otomatis
    int hariTelat = 0;
    int totalDenda = hitungDendaOtomatis(p->tanggal_jatuh_tempo, tglKembaliInput, hariTelat);

    // Langkah 5: Perbarui data transaksi peminjaman
    p->tanggal_kembali = tglKembaliInput;
    p->status = "dikembalikan";
    p->denda = totalDenda;

    // Sesuai models.h, status_denda bernilai: "tidak_ada", "belum_lunas", atau "lunas"
    if (totalDenda > 0) {
        p->status_denda = "belum_lunas"; // Akun otomatis terblokir dari pinjam baru (dicek di peminjaman.h)
    } else {
        p->status_denda = "tidak_ada";
    }

    // Langkah 6: Kembalikan stok buku (+1) di list_buku
    Buku* buku = cariBukuById(p->buku_id);
    if (buku != nullptr) {
        buku->stok = buku->stok + 1;
    }

    // Langkah 7: Simpan perubahan ke file buku.json dan peminjaman.json (dari json_storage.h)
    saveBukuJSON();
    savePeminjamanJSON();

    // Langkah 8: Tampilkan ringkasan bukti pengembalian ke layar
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
    cout << "Status Denda    : " << p->status_denda << "\n";
    cout << "[OK] Pengembalian berhasil diproses dan disimpan ke JSON.\n";
}

// =========================================================================
// 3. FITUR KELOLA / TANDAI DENDA LUNAS (ADMIN)
// Mengubah status_denda dari "belum_lunas" menjadi "lunas" setelah dibayar
// =========================================================================
inline void menuKelolaDenda() {
    cout << "\n====================================\n";
    cout << "      KELOLA & LUNASI DENDA         \n";
    cout << "====================================\n";

    // Langkah 1: Tampilkan daftar transaksi yang memiliki denda "belum_lunas"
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

    // Langkah 2: Pilih ID peminjaman yang dendanya sudah dibayar di perpustakaan
    int idPinjam = inputAngkaAman("\nMasukkan ID peminjaman yang sudah dilunasi (0 untuk batal): ");
    if (idPinjam == 0) return;

    Peminjaman* p = cariPeminjamanById(idPinjam);
    if (p == nullptr) {
        cout << "[!] Gagal: ID peminjaman tidak ditemukan.\n";
        return;
    }

    // Validasi: Pastikan transaksi tersebut memang berstatus "belum_lunas"
    if (p->status_denda != "belum_lunas" || p->denda <= 0) {
        cout << "[!] Gagal: Transaksi ID " << idPinjam << " tidak memiliki tunggakan denda aktif.\n";
        return;
    }

    // Langkah 3: Konfirmasi pelunasan dari admin
    string konfirmasi = inputTeks("Konfirmasi pembayaran tunai Rp" + to_string(p->denda) + " dari " + getNamaUser(p->user_id) + "? (y/n): ");

    if (konfirmasi == "y" || konfirmasi == "Y") {
        // Ubah status_denda menjadi "lunas" sehingga peminjam bisa meminjam buku lagi
        p->status_denda = "lunas";
        savePeminjamanJSON();
        cout << "[OK] Denda sebesar Rp" << p->denda << " berhasil ditandai LUNAS.\n";
    } else {
        cout << "[INFO] Pelunasan dibatalkan. Status denda tetap 'belum_lunas'.\n";
    }
}