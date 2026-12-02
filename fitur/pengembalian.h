// pengembalian.h - Pengembalian, hitung denda otomatis, tandai lunas, lihat semua peminjaman
#include <iostream>
#include <string>

using namespace std;

const int MAX_DATA = 100;
const int TARIF_DENDA = 5000; // Rp5.000 per hari keterlambatan

// Tabel buku (array paralel)
int idBuku[MAX_DATA];
string judulBuku[MAX_DATA];
int stokBuku[MAX_DATA];
int jumlahBuku = 0;

// Tabel peminjaman (array paralel)
int idPinjam[MAX_DATA];
int idUserPinjam[MAX_DATA];
int idBukuPinjam[MAX_DATA];
string tglPinjam[MAX_DATA];
string tglJatuhTempo[MAX_DATA];
string tglKembali[MAX_DATA];
string statusPinjam[MAX_DATA]; // menunggu, disetujui, ditolak, dipinjam, dikembalikan
int dendaPinjam[MAX_DATA];
int statusLunas[MAX_DATA]; // 1 = lunas / tidak ada denda, 0 = belum lunas
int jumlahPinjam = 0;

// Mengecek apakah format tanggal YYYY-MM-DD valid
bool cekFormatTanggal(string tgl) {
    if (tgl.length() != 10) {
        return false;
    }
    if (tgl[4] != '-' || tgl[7] != '-') {
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (tgl[i] < '0' || tgl[i] > '9') {
            return false;
        }
    }
    return true;
}

// Mengambil tahun, bulan, dan hari dari string YYYY-MM-DD
int ambilTahun(string tgl) {
    return stoi(tgl.substr(0, 4));
}

int ambilBulan(string tgl) {
    return stoi(tgl.substr(5, 2));
}

int ambilHari(string tgl) {
    return stoi(tgl.substr(8, 2));
}

// Mengecek tahun kabisat
bool cekKabisat(int tahun) {
    if ((tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0)) {
        return true;
    }
    return false;
}

// Mengembalikan jumlah hari pada bulan tertentu
int hariDalamBulan(int bulan, int tahun) {
    if (bulan == 1 || bulan == 3 || bulan == 5 || bulan == 7 ||
        bulan == 8 || bulan == 10 || bulan == 12) {
        return 31;
    } else if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        return 30;
    } else if (bulan == 2) {
        if (cekKabisat(tahun)) {
            return 29;
        } else {
            return 28;
        }
    }
    return 30;
}

// Mengubah tanggal YYYY-MM-DD menjadi jumlah hari total
int tanggalKeHari(string tgl) {
    int tahun = ambilTahun(tgl);
    int bulan = ambilBulan(tgl);
    int hari = ambilHari(tgl);

    int total = 0;
    for (int y = 1; y < tahun; y++) {
        if (cekKabisat(y)) {
            total += 366;
        } else {
            total += 365;
        }
    }
    for (int m = 1; m < bulan; m++) {
        total += hariDalamBulan(m, tahun);
    }
    total += hari;
    return total;
}

// Menghitung jumlah hari keterlambatan
int hitungHariTelat(string jatuhTempo, string kembali) {
    int hariJT = tanggalKeHari(jatuhTempo);
    int hariKembali = tanggalKeHari(kembali);

    if (hariKembali > hariJT) {
        return hariKembali - hariJT;
    }
    return 0;
}

// Menghitung denda keterlambatan (Rp5.000 per hari)
int hitungDenda(int hariTelat) {
    return hariTelat * TARIF_DENDA;
}

// Mencari indeks buku berdasarkan ID
int cariIndexBuku(int idCari) {
    for (int i = 0; i < jumlahBuku; i++) {
        if (idBuku[i] == idCari) {
            return i;
        }
    }
    return -1;
}

// Mencari indeks peminjaman berdasarkan ID
int cariIndexPinjam(int idCari) {
    for (int i = 0; i < jumlahPinjam; i++) {
        if (idPinjam[i] == idCari) {
            return i;
        }
    }
    return -1;
}

// Input data buku secara manual
void inputBuku() {
    int n;
    cout << "\n=== INPUT DATA BUKU ===\n";
    cout << "Jumlah buku yang akan diinput: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++) {
        if (jumlahBuku >= MAX_DATA) {
            cout << "Data buku sudah penuh.\n";
            break;
        }
        cout << "\nBuku ke-" << (jumlahBuku + 1) << "\n";
        cout << "ID Buku    : ";
        cin >> idBuku[jumlahBuku];
        cin.ignore();
        cout << "Judul Buku : ";
        getline(cin, judulBuku[jumlahBuku]);
        cout << "Stok Buku  : ";
        cin >> stokBuku[jumlahBuku];
        jumlahBuku++;
    }
    cout << "Data buku berhasil disimpan.\n";
}

// Input data peminjaman secara manual
void inputPeminjaman() {
    int n;
    cout << "\n=== INPUT DATA PEMINJAMAN ===\n";
    cout << "Jumlah data peminjaman yang akan diinput: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        if (jumlahPinjam >= MAX_DATA) {
            cout << "Data peminjaman sudah penuh.\n";
            break;
        }
        cout << "\nPeminjaman ke-" << (jumlahPinjam + 1) << "\n";
        cout << "ID Peminjaman               : ";
        cin >> idPinjam[jumlahPinjam];
        cout << "ID User                     : ";
        cin >> idUserPinjam[jumlahPinjam];
        cout << "ID Buku                     : ";
        cin >> idBukuPinjam[jumlahPinjam];
        cout << "Tanggal Pinjam (YYYY-MM-DD) : ";
        cin >> tglPinjam[jumlahPinjam];
        cout << "Jatuh Tempo (YYYY-MM-DD)    : ";
        cin >> tglJatuhTempo[jumlahPinjam];

        tglKembali[jumlahPinjam] = "-";
        statusPinjam[jumlahPinjam] = "dipinjam";
        dendaPinjam[jumlahPinjam] = 0;
        statusLunas[jumlahPinjam] = 1;
        jumlahPinjam++;
    }
    cout << "Data peminjaman berhasil disimpan.\n";
}

// Melihat seluruh data buku dan peminjaman
void lihatSemuaData() {
    cout << "\n=== DATA BUKU ===\n";
    if (jumlahBuku == 0) {
        cout << "Belum ada data buku.\n";
    } else {
        for (int i = 0; i < jumlahBuku; i++) {
            cout << "ID: " << idBuku[i]
                 << " | Judul: " << judulBuku[i]
                 << " | Stok: " << stokBuku[i] << "\n";
        }
    }

    cout << "\n=== DATA PEMINJAMAN ===\n";
    if (jumlahPinjam == 0) {
        cout << "Belum ada data peminjaman.\n";
    } else {
        for (int i = 0; i < jumlahPinjam; i++) {
            cout << "ID Pinjam: " << idPinjam[i]
                 << " | User: " << idUserPinjam[i]
                 << " | Buku: " << idBukuPinjam[i]
                 << " | Pinjam: " << tglPinjam[i]
                 << " | Jatuh Tempo: " << tglJatuhTempo[i]
                 << " | Kembali: " << tglKembali[i]
                 << " | Status: " << statusPinjam[i]
                 << " | Denda: Rp" << dendaPinjam[i]
                 << " | Bayar: " << (statusLunas[i] == 1 ? "Lunas" : "Belum Lunas") << "\n";
        }
    }
}

// Fitur 1 & 2: Pengembalian Buku dan Hitung Denda Otomatis
void prosesPengembalianBuku() {
    int idCari;
    string tglKembaliInput;

    cout << "\n=== PROSES PENGEMBALIAN BUKU ===\n";
    cout << "Masukkan ID Peminjaman: ";
    cin >> idCari;

    int idx = cariIndexPinjam(idCari);
    if (idx == -1) {
        cout << "Data peminjaman tidak ditemukan.\n";
        return;
    }

    if (statusPinjam[idx] != "dipinjam") {
        cout << "Buku tidak bisa diproses karena statusnya '" << statusPinjam[idx] << "'.\n";
        return;
    }

    cout << "Tanggal Jatuh Tempo: " << tglJatuhTempo[idx] << "\n";
    cout << "Masukkan Tanggal Kembali (YYYY-MM-DD): ";
    cin >> tglKembaliInput;

    if (!cekFormatTanggal(tglKembaliInput)) {
        cout << "Format tanggal tidak valid. Gunakan YYYY-MM-DD.\n";
        return;
    }

    int hariTelat = hitungHariTelat(tglJatuhTempo[idx], tglKembaliInput);
    int totalDenda = hitungDenda(hariTelat);

    tglKembali[idx] = tglKembaliInput;
    statusPinjam[idx] = "dikembalikan";
    dendaPinjam[idx] = totalDenda;

    if (totalDenda > 0) {
        statusLunas[idx] = 0; // Belum lunas
    } else {
        statusLunas[idx] = 1; // Lunas / tidak ada denda
    }

    int idxBuku = cariIndexBuku(idBukuPinjam[idx]);
    if (idxBuku != -1) {
        stokBuku[idxBuku] = stokBuku[idxBuku] + 1;
    }

    cout << "\n--- Ringkasan Pengembalian ---\n";
    cout << "ID Peminjaman : " << idPinjam[idx] << "\n";
    if (idxBuku != -1) {
        cout << "Judul Buku    : " << judulBuku[idxBuku] << "\n";
        cout << "Stok Sekarang : " << stokBuku[idxBuku] << "\n";
    }
    cout << "Tanggal Pinjam: " << tglPinjam[idx] << "\n";
    cout << "Jatuh Tempo   : " << tglJatuhTempo[idx] << "\n";
    cout << "Tgl Kembali  : " << tglKembali[idx] << "\n";
    cout << "Status        : " << statusPinjam[idx] << "\n";
    cout << "Hari Terlambat: " << hariTelat << " hari\n";
    cout << "Total Denda   : Rp" << dendaPinjam[idx] << "\n";
    if (statusLunas[idx] == 1) {
        cout << "Status Bayar  : Lunas\n";
    } else {
        cout << "Status Bayar  : Belum Lunas\n";
    }
}

// Fitur 3: Tandai Denda Lunas
void tandaiDendaLunas() {
    cout << "\n=== TANDAI DENDA LUNAS ===\n";
    bool adaTunggakan = false;

    for (int i = 0; i < jumlahPinjam; i++) {
        if (dendaPinjam[i] > 0 && statusLunas[i] == 0) {
            adaTunggakan = true;
            cout << "ID Pinjam: " << idPinjam[i]
                 << " | User ID: " << idUserPinjam[i]
                 << " | Jatuh Tempo: " << tglJatuhTempo[i]
                 << " | Kembali: " << tglKembali[i]
                 << " | Denda: Rp" << dendaPinjam[i] << "\n";
        }
    }

    if (!adaTunggakan) {
        cout << "Tidak ada denda yang belum lunas.\n";
        return;
    }

    int idCari;
    char konfirmasi;
    cout << "Masukkan ID Peminjaman yang sudah dibayar: ";
    cin >> idCari;

    int idx = cariIndexPinjam(idCari);
    if (idx == -1) {
        cout << "ID Peminjaman tidak ditemukan.\n";
        return;
    }

    if (dendaPinjam[idx] == 0 || statusLunas[idx] == 1) {
        cout << "Transaksi ini tidak memiliki denda yang belum lunas.\n";
        return;
    }

    cout << "Konfirmasi pembayaran denda Rp" << dendaPinjam[idx] << " untuk ID " << idPinjam[idx] << "? (y/n): ";
    cin >> konfirmasi;

    if (konfirmasi == 'y' || konfirmasi == 'Y') {
        statusLunas[idx] = 1;
        cout << "Denda berhasil ditandai LUNAS.\n";
    } else {
        cout << "Dibatalkan. Status denda tetap Belum Lunas.\n";
    }
}

int main() {
    int menu;
    do {
        cout << "\n=== SISTEM PENGEMBALIAN BUKU & KALKULASI DENDA ===\n";
        cout << "1. Input Data Buku\n";
        cout << "2. Input Data Peminjaman\n";
        cout << "3. Lihat Data Buku & Peminjaman\n";
        cout << "4. Proses Pengembalian Buku & Hitung Denda\n";
        cout << "5. Tandai Denda Lunas\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> menu;

        if (menu == 1) {
            inputBuku();
        } else if (menu == 2) {
            inputPeminjaman();
        } else if (menu == 3) {
            lihatSemuaData();
        } else if (menu == 4) {
            prosesPengembalianBuku();
        } else if (menu == 5) {
            tandaiDendaLunas();
        } else if (menu == 0) {
            cout << "Program selesai.\n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    } while (menu != 0);

    return 0;
}