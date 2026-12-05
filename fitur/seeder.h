// seeder.h - Data awal otomatis (akun, kategori, buku, pemetaan prodi)
#pragma once
#include "data.h"
#include "utils.h"
#include "json_storage.h"

inline void runSeederAkun() {
    list_users = {
        {1, "A001",     "Admin Perpustakaan",  "admin@pnj.ac.id",    hashPassword("admin123"),    "admin"},
        {2, "P001",     "Penerbit Informatika", "penerbit1@mail.com", hashPassword("penulis123"),  "penulis_penerbit"},
        {3, "P002",     "Penulis Teknik",       "penulis2@mail.com",  hashPassword("penulis123"),  "penulis_penerbit"},
        {4, "26010101", "Izaz Laudza(TI)",    "izaz@pnj.ac.id",     hashPassword("user123"),     "user"},
        {5, "26020210", "Pascal Triarso (Telkom)", "Pascal@pnj.ac.id",  hashPassword("user123"),     "user"},
        {6, "26050101", "Malik Mahogany (Akuntansi)", "Malik@pnj.ac.id", hashPassword("user123"),     "user"},
        {7, "26030101", "Lazwardi Aulia (Mesin)",  "Lazwardi@pnj.ac.id",     hashPassword("user123"),     "user"},
        {8, "26040101", "Siti Maumunah (Sipil)",  "Siti@pnj.ac.id",     hashPassword("user123"),     "user"}

    };
    list_kategori = {
        {1, "Teknik Informatika"}, {2, "Multimedia dan Desain"}, {3, "Teknik Elektro"},
        {4, "Telekomunikasi"}, {5, "Teknik Mesin"}, {6, "Teknik Sipil"},
        {7, "Akuntansi dan Keuangan"}, {8, "Administrasi dan Bisnis"}, {9, "Grafika dan Penerbitan"}
    };
    list_buku = {
        {1, 1, 2, "Algoritma dan Pemrograman", 5, 2024, 320},
        {2, 1, 2, "Matematika Diskrit", 3, 2022, 280},
        {3, 1, 2, "Sistem Operasi", 4, 2023, 410},
        {4, 4, 3, "Dasar Telekomunikasi", 3, 2023, 250},
        {5, 4, 3, "Jaringan Komunikasi", 2, 2021, 300},
        {6, 4, 3, "Sistem Komunikasi Digital", 2, 2024, 340},
        {7, 3, 3, "Dasar Teknik Listrik", 4, 2020, 260},
        {8, 7, 2, "Pengantar Akuntansi", 6, 2022, 380},
        {9, 5, 3, "Mekanika Teknik", 3, 2019, 290},
        {10, 9, 2, "Desain Grafis Dasar", 5, 2025, 220}
    };
    list_peminjaman.clear();
}

inline void runSeederProdi() {
    struct Baris { const char *kj, *nj, *kp, *np; vector<int> kat; };
    vector<Baris> t = {
        {"01","Teknik Informatika dan Komputer","01","Teknik Informatika",{1}},
        {"01","Teknik Informatika dan Komputer","02","Teknik Multimedia Digital",{1,2}},
        {"01","Teknik Informatika dan Komputer","03","Teknik Multimedia dan Jaringan",{1,2,4}},
        {"02","Teknik Elektro","01","Teknik Listrik",{3}},
        {"02","Teknik Elektro","02","Telekomunikasi",{3,4}},
        {"02","Teknik Elektro","03","Elektronika Industri",{3}},
        {"03","Teknik Mesin","01","Teknik Mesin",{5}},
        {"03","Teknik Mesin","02","Teknologi Rekayasa Manufaktur",{5}},
        {"03","Teknik Mesin","03","Teknologi Rekayasa Konversi Energi",{5,3}},
        {"04","Teknik Sipil","01","Konstruksi Gedung",{6}},
        {"04","Teknik Sipil","02","Konstruksi Sipil",{6}},
        {"04","Teknik Sipil","03","Teknik Perancangan Jalan dan Jembatan",{6}},
        {"05","Akuntansi","01","Akuntansi",{7}},
        {"05","Akuntansi","02","Keuangan dan Perbankan",{7}},
        {"05","Akuntansi","03","Akuntansi Keuangan",{7}},
        {"06","Administrasi Niaga","01","Administrasi Bisnis",{8}},
        {"06","Administrasi Niaga","02","Administrasi Bisnis Terapan",{8}},
        {"06","Administrasi Niaga","03","MICE",{8}},
        {"07","Teknik Grafika dan Penerbitan","01","Desain Grafis",{9,2}},
        {"07","Teknik Grafika dan Penerbitan","02","Penerbitan",{9}},
        {"07","Teknik Grafika dan Penerbitan","03","Teknologi Industri Cetak Kemasan",{9}}
    };
    list_prodi.clear();
    for (size_t i = 0; i < t.size(); i++) {
        ProdiMapping p;
        p.kode_jurusan = t[i].kj; p.nama_jurusan = t[i].nj;
        p.kode_prodi = t[i].kp;   p.nama_prodi = t[i].np;
        p.kategori_relevan = t[i].kat;
        list_prodi.push_back(p);
    }
}
