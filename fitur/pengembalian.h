// pengembalian.h - Modul Pengembalian Buku, Kalkulasi Denda, Pelunasan Denda & Lihat Semua Peminjaman
#pragma once // Cegah header di-include berulang kali saat kompilasi
#include "data.h"         // Akses struktur data global (list_peminjaman, list_buku, dll.)
#include "utils.h"        // Fungsi bantu input, validasi tanggal, dan hitung selisih hari
#include "lookup.h"       // Fungsi pencarian data by ID & pencetakan data (cariPeminjamanById, cetakPeminjaman)
#include "json_storage.h" // Fungsi baca/tulis persistensi data ke file JSON

// =========================================================================
// 1. FUNGSI HITUNG DENDA
// Dipisah agar logika hitung hari telat, tarif denda, dan return ganda rapi
// =========================================================================

// Jumlah hari terlambat (0 jika tepat waktu / lebih awal)
// const string& dipakai agar tidak menyalin string besar & aman tidak terubah
inline int hitungHariTelat(const string& jatuh_tempo, const string& kembali) {
    int s = hitungSelisihHari(jatuh_tempo, kembali); // Positif jika kembali lewat dari jatuh tempo
    return s > 0 ? s : 0; // Cegah nilai negatif jika kembali lebih awal atau tepat waktu
}

// Total denda = hari telat x tarif per hari (TARIF_DENDA_PER_HARI dari models.h)
inline int hitungDenda(int hari_telat) {
    return hari_telat * TARIF_DENDA_PER_HARI; // Kalkulasi tarif denda sesuai aturan sistem
}

// Pass-by-reference pada hariTelat agar fungsi bisa mengembalikan 2 nilai:
// 1) jumlah hari telat lewat parameter referensi, 2) total denda lewat return value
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

    // Filter dan tampilkan hanya transaksi yang masih berstatus "dipinjam"
    bool adaDipinjam = false;
    for (size_t i = 0; i < list_peminjaman.size(); i++) { // size_t sesuai tipe ukuran vector
        if (list_peminjaman[i].status == "dipinjam") {
            cetakPeminjaman(list_peminjaman[i]);
            adaDipinjam = true;
        }
    }
    if (!adaDipinjam) { // !adaDipinjam = tidak ada transaksi aktif yang bisa dikembalikan
        cout << "[INFO] Tidak ada buku yang sedang berstatus 'dipinjam'.\n";
        return; // Early return agar tidak lanjut memproses input jika daftar kosong
    }

    // Pilih transaksi (0 dipakai sebagai opsi batal/kembali ke menu)
    int idPinjam = inputAngkaAman("\nMasukkan ID peminjaman yang dikembalikan (0 untuk batal): ");
    if (idPinjam == 0) return;

    // Ambil pointer ke data asli di memori agar perubahan langsung berdampak
    Peminjaman* p = cariPeminjamanById(idPinjam);
    if (p == nullptr) { // nullptr = ID tidak ditemukan di data
        cout << "[!] Gagal: ID peminjaman " << idPinjam << " tidak ditemukan.\n";
        return;
    }
    if (p->status != "dipinjam") { // Cegah proses ulang transaksi yang sudah selesai/bukan 'dipinjam'
        cout << "[!] Gagal: Transaksi ini tidak bisa dikembalikan (status saat ini: " << p->status << ").\n";
        return;
    }

    // Tampilkan tanggal acuan sebelum admin memasukkan tanggal pengembalian aktual
    cout << "Tanggal Pinjam      : " << p->tanggal_pinjam << "\n";
    cout << "Tanggal Jatuh Tempo : " << p->tanggal_jatuh_tempo << "\n";

    string tglKembali;
    while (true) { // Loop validasi berulang hingga input tanggal memenuhi syarat
        tglKembali = inputTeks("Tanggal Kembali Aktual YYYY-MM-DD (Enter = hari ini): ");
        if (tglKembali.empty()) tglKembali = getTanggalHariIni(); // Jika kosong, pakai tanggal hari ini

        if (!tanggalValid(tglKembali)) { // Validasi format & kalender tanggal (misal bulan/hari sah)
            cout << "[!] Format tanggal tidak valid. Contoh benar: 2026-12-08\n";
            continue; // Minta ulang input tanggal
        }
        if (hitungSelisihHari(p->tanggal_pinjam, tglKembali) < 0) { // Cegah tanggal kembali sebelum pinjam
            cout << "[!] Tanggal kembali tidak boleh sebelum tanggal pinjam (" << p->tanggal_pinjam << ").\n";
            continue; // Minta ulang input tanggal
        }
        break; // Semua validasi lolos, keluar dari loop
    }

    // Hitung hari terlambat dan total denda berdasarkan jatuh tempo vs tanggal kembali
    int hariTelat = 0;
    int totalDenda = hitungDendaOtomatis(p->tanggal_jatuh_tempo, tglKembali, hariTelat);

    // Perbarui field transaksi lewat pointer p->
    p->tanggal_kembali = tglKembali;
    p->status = "dikembalikan";
    p->denda = totalDenda;
    // status_denda: "tidak_ada", "belum_lunas", atau "lunas"
    // "belum_lunas" otomatis memblokir peminjaman baru (dicek di peminjaman.h)
    p->status_denda = (totalDenda > 0) ? "belum_lunas" : "tidak_ada";

    // Kembalikan stok buku (+1) bila data buku ditemukan
    Buku* buku = cariBukuById(p->buku_id);
    if (buku != nullptr) {
        buku->stok += 1;
    }

    // Persistensi data: simpan perubahan stok dan transaksi ke file JSON
    saveBukuJSON();
    savePeminjamanJSON();

    // Tampilkan ringkasan hasil pengembalian untuk konfirmasi admin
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

    // Tampilkan hanya transaksi yang memiliki denda aktif dan belum lunas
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

    // Pilih ID tunggakan (0 untuk batal)
    int idPinjam = inputAngkaAman("\nMasukkan ID peminjaman yang sudah dilunasi (0 untuk batal): ");
    if (idPinjam == 0) return;

    Peminjaman* p = cariPeminjamanById(idPinjam);
    if (p == nullptr) {
        cout << "[!] Gagal: ID peminjaman tidak ditemukan.\n";
        return;
    }
    // Pastikan transaksi memang masih punya tagihan 'belum_lunas' dengan nominal > 0
    if (p->status_denda != "belum_lunas" || p->denda <= 0) {
        cout << "[!] Gagal: Transaksi ID " << idPinjam << " tidak memiliki tunggakan denda aktif.\n";
        return;
    }

    // Ubah int denda ke string lewat to_string() agar bisa digabung ke teks prompt
    string konfirmasi = inputTeks("Konfirmasi pembayaran tunai Rp" + to_string(p->denda) +
                                  " dari " + getNamaUser(p->user_id) + "? (y/n): ");
    if (konfirmasi == "y" || konfirmasi == "Y") { // Terima huruf kecil maupun kapital
        p->status_denda = "lunas"; // Membuka blokir tunggakan untuk peminjaman berikutnya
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
    if (list_peminjaman.empty()) { // Cek apakah list_peminjaman kosong sebelum looping
        cout << "[INFO] Belum ada data peminjaman.\n";
        return;
    }
    for (size_t i = 0; i < list_peminjaman.size(); i++) { // Cetak seluruh riwayat transaksi
        cetakPeminjaman(list_peminjaman[i]);
    }
}

// =========================================================================
// 5. ALIAS KOMPATIBILITAS NAMA LAMA
// Dipertahankan karena menu.h masih memanggil kelolaDenda()
// =========================================================================
inline void kelolaDenda() { menuKelolaDenda(); } // Wrapper ke menuKelolaDenda()