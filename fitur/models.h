// models.h - Struktur data inti & konstanta (acuan pseudocode bab 4.1)
#pragma once
#include <string>
#include <vector>
using namespace std;

const int MAKS_PERCOBAAN_LOGIN = 3;
const int MAKS_PINJAM_AKTIF    = 3;
const int DURASI_PINJAM_HARI   = 7;
const int TARIF_DENDA_PER_HARI = 5000;
const int TAHUN_SEKARANG       = 2026;

struct User {
    int id;
    string nim;            // nomor induk: NIM / nomor induk admin / ID penulis
    string nama;
    string email;
    string password_hash;
    string role;           // "user", "admin", "penulis_penerbit"
};

struct Kategori {
    int id;
    string nama_kategori;
};

struct Buku {
    int id;
    int kategori_id;
    int user_id;           // penulis/penerbit yang menambahkan
    string judul;
    int stok;
    int tahun_terbit;
    int jumlah_halaman;
};

struct Peminjaman {
    int id;
    int user_id;
    int buku_id;
    string tanggal_pinjam;        // YYYY-MM-DD, kosong saat menunggu
    string tanggal_jatuh_tempo;   // YYYY-MM-DD
    string tanggal_kembali;       // YYYY-MM-DD, kosong sebelum kembali
    string status;                // menunggu, disetujui, ditolak, dipinjam, dikembalikan
    int denda;                    // default 0
    string status_denda;          // tidak_ada, belum_lunas, lunas
};

struct ProdiMapping {
    string kode_jurusan;
    string nama_jurusan;
    string kode_prodi;
    string nama_prodi;
    vector<int> kategori_relevan;
};
