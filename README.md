# Perpustakaan Pintar (PBL Alpro Kelompok 4)

Kompilasi: `g++ -std=c++17 main.cpp -o perpustakaan`  (jalankan dari folder ini; data JSON dibuat otomatis di `data/`)

## Struktur
main.cpp              -> hanya include modul + alur utama
fitur/models.h        -> struct & konstanta
fitur/data.h          -> list global (users, kategori, buku, peminjaman, prodi)
fitur/utils.h         -> input aman, trim, hash, fungsi tanggal
fitur/lookup.h        -> cari by ID & tampilan daftar
fitur/json_storage.h  -> load/save JSON (Lazwardi)
fitur/seeder.h        -> akun, kategori, buku, 21 prodi awal (Lazwardi)
fitur/auth.h          -> login 3x percobaan (Izaz)
fitur/menu.h          -> menu per role (Izaz)
fitur/admin_kategori.h-> CRUD kategori (Pascal)
fitur/admin_buku.h    -> ubah detail buku (Pascal)
fitur/penulis.h       -> tambah buku & buku saya (Lazwardi)
fitur/peminjaman.h    -> ajukan, proses pengajuan, serahkan (Malik)
fitur/pengembalian.h  -> pengembalian, denda, lunas, lihat semua (Indra)
fitur/user_menu.h     -> cari buku, status, riwayat & denda
fitur/rekomendasi.h   -> smart recommendation NIM

## Akun seeder
admin: A001 / admin123
penulis: P001, P002 / penulis123
user: 26010101 (TI), 26020210 (Telekomunikasi), 26050101 (Akuntansi) / user123
