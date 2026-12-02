// auth.h - Login & validasi kredensial (maks 3 percobaan)
#pragma once
#include "data.h"
#include "utils.h"

// Return pointer ke user yang berhasil login, atau nullptr (gagal 3x / pilih keluar)
inline User* login() {
    int percobaan = 0;
    cout << "\n=====================================\n";
    cout << "   PERPUSTAKAAN PINTAR - LOGIN\n";
    cout << "=====================================\n";
    cout << "(Ketik 0 pada nomor induk untuk keluar)\n";
    while (percobaan < MAKS_PERCOBAAN_LOGIN) {
        string nomor = inputTeks("Nomor induk (NIM / Nomor Admin / ID Penulis): ");
        if (nomor == "0") return nullptr;
        string pass = inputTeks("Password: ");
        string h = hashPassword(pass);
        for (size_t i = 0; i < list_users.size(); i++) {
            if (list_users[i].nim == nomor && list_users[i].password_hash == h) {
                cout << "Login berhasil. Selamat datang, " << list_users[i].nama << "\n";
                return &list_users[i];
            }
        }
        percobaan++;
        cout << "Nomor induk atau password salah. Sisa percobaan: " << (MAKS_PERCOBAAN_LOGIN - percobaan) << "\n";
    }
    cout << "Akses ditolak. Batas percobaan login habis.\n";
    return nullptr;
}
