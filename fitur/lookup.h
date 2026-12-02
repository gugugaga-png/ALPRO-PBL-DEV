// lookup.h - Fungsi pencarian data berdasarkan ID + tampilan katalog
#pragma once
#include "data.h"
#include "utils.h"

inline Buku* cariBukuById(int id) {
    for (size_t i = 0; i < list_buku.size(); i++) if (list_buku[i].id == id) return &list_buku[i];
    return nullptr;
}
inline User* cariUserById(int id) {
    for (size_t i = 0; i < list_users.size(); i++) if (list_users[i].id == id) return &list_users[i];
    return nullptr;
}
inline Peminjaman* cariPeminjamanById(int id) {
    for (size_t i = 0; i < list_peminjaman.size(); i++) if (list_peminjaman[i].id == id) return &list_peminjaman[i];
    return nullptr;
}
inline int cariIndexKategori(int id) {
    for (size_t i = 0; i < list_kategori.size(); i++) if (list_kategori[i].id == id) return (int)i;
    return -1;
}
inline string getNamaKategori(int id) {
    int i = cariIndexKategori(id);
    return i == -1 ? "(Tidak Diketahui)" : list_kategori[i].nama_kategori;
}
inline string getNamaBuku(int id) {
    Buku* b = cariBukuById(id);
    return b ? b->judul : "(Buku dihapus)";
}
inline string getNamaUser(int id) {
    User* u = cariUserById(id);
    return u ? u->nama : "(User tidak ada)";
}
inline ProdiMapping* cariProdi(const string& kj, const string& kp) {
    for (size_t i = 0; i < list_prodi.size(); i++)
        if (list_prodi[i].kode_jurusan == kj && list_prodi[i].kode_prodi == kp) return &list_prodi[i];
    return nullptr;
}

inline void tampilkanKategori() {
    cout << "\n--- DAFTAR KATEGORI BUKU ---\n";
    if (list_kategori.empty()) { cout << "Belum ada data kategori.\n"; return; }
    cout << "ID\t| Nama Kategori\n------------------------------------\n";
    for (size_t i = 0; i < list_kategori.size(); i++)
        cout << list_kategori[i].id << "\t| " << list_kategori[i].nama_kategori << "\n";
}

inline void cetakBuku(const Buku& b) {
    cout << "[" << b.id << "] " << b.judul
         << " | Kategori: " << getNamaKategori(b.kategori_id)
         << " | Stok: " << b.stok
         << " | Tahun: " << b.tahun_terbit
         << " | Hal: " << b.jumlah_halaman << "\n";
}

inline void tampilkanDaftarBuku() {
    cout << "\n--- DAFTAR BUKU ---\n";
    if (list_buku.empty()) { cout << "Belum ada data buku.\n"; return; }
    for (size_t i = 0; i < list_buku.size(); i++) cetakBuku(list_buku[i]);
}

inline void cetakPeminjaman(const Peminjaman& p) {
    cout << "[" << p.id << "] " << getNamaBuku(p.buku_id) << " | Peminjam: " << getNamaUser(p.user_id)
         << " | Status: " << p.status;
    if (!p.tanggal_pinjam.empty())       cout << " | Pinjam: " << p.tanggal_pinjam;
    if (!p.tanggal_jatuh_tempo.empty())  cout << " | Jatuh tempo: " << p.tanggal_jatuh_tempo;
    if (!p.tanggal_kembali.empty())      cout << " | Kembali: " << p.tanggal_kembali;
    if (p.denda > 0) cout << " | Denda: Rp" << p.denda << " (" << p.status_denda << ")";
    cout << "\n";
}
