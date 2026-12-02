// json_storage.h - Baca/tulis JSON tanpa library eksternal (format array of object)
#pragma once
#include <fstream>
#include <sstream>
#include <map>
#include <filesystem>
#include "data.h"
#include "utils.h"

const string DATA_DIR = "data/";

typedef map<string, string> JsonObj;

inline string jsonQ(const string& s) {
    string r = "\"";
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == '"') r += "\\\"";
        else if (c == '\\') r += "\\\\";
        else if (c == '\n') r += "\\n";
        else r += c;
    }
    return r + "\"";
}

inline string jsonParseStr(const string& s, size_t& i) {
    string out;
    i++; // lewati tanda kutip pembuka
    while (i < s.size() && s[i] != '"') {
        if (s[i] == '\\' && i + 1 < s.size()) {
            i++;
            out += (s[i] == 'n') ? '\n' : s[i];
        } else out += s[i];
        i++;
    }
    i++; // lewati tanda kutip penutup
    return out;
}

inline vector<JsonObj> parseJsonArray(const string& s) {
    vector<JsonObj> hasil;
    size_t i = 0, n = s.size();
    while (i < n && s[i] != '[') i++;
    i++;
    while (i < n) {
        if (s[i] == ']') break;
        if (s[i] != '{') { i++; continue; }
        i++;
        JsonObj obj;
        while (i < n && s[i] != '}') {
            if (s[i] == '"') {
                string key = jsonParseStr(s, i);
                while (i < n && s[i] != ':') i++;
                i++;
                while (i < n && isspace((unsigned char)s[i])) i++;
                string val;
                if (s[i] == '"') val = jsonParseStr(s, i);
                else if (s[i] == '[') {            // array angka -> "1,2,3"
                    i++;
                    while (i < n && s[i] != ']') {
                        if (!isspace((unsigned char)s[i])) val += s[i];
                        i++;
                    }
                    i++;
                } else {
                    while (i < n && s[i] != ',' && s[i] != '}' && !isspace((unsigned char)s[i])) val += s[i++];
                }
                obj[key] = val;
            } else i++;
        }
        i++;
        hasil.push_back(obj);
    }
    return hasil;
}

inline string bacaFile(const string& path) {
    ifstream f(path.c_str());
    if (!f) return "";
    stringstream ss; ss << f.rdbuf();
    return ss.str();
}
inline void tulisFile(const string& path, const string& isi) {
    ofstream f(path.c_str());
    f << isi;
}

inline string gs(JsonObj& o, const string& k) { return o.count(k) ? o[k] : ""; }
inline int gi(JsonObj& o, const string& k) {
    try { return o.count(k) ? stoi(o[k]) : 0; } catch (...) { return 0; }
}

// ---------------- SAVE ----------------
inline void saveUsersJSON() {
    ostringstream o; o << "[\n";
    for (size_t i = 0; i < list_users.size(); i++) {
        User& u = list_users[i];
        o << "  {\"id\": " << u.id << ", \"nim\": " << jsonQ(u.nim) << ", \"nama\": " << jsonQ(u.nama)
          << ", \"email\": " << jsonQ(u.email) << ", \"password_hash\": " << jsonQ(u.password_hash)
          << ", \"role\": " << jsonQ(u.role) << "}" << (i + 1 < list_users.size() ? "," : "") << "\n";
    }
    o << "]\n"; tulisFile(DATA_DIR + "users.json", o.str());
}
inline void saveKategoriJSON() {
    ostringstream o; o << "[\n";
    for (size_t i = 0; i < list_kategori.size(); i++) {
        o << "  {\"id\": " << list_kategori[i].id << ", \"nama_kategori\": " << jsonQ(list_kategori[i].nama_kategori)
          << "}" << (i + 1 < list_kategori.size() ? "," : "") << "\n";
    }
    o << "]\n"; tulisFile(DATA_DIR + "kategori.json", o.str());
}
inline void saveBukuJSON() {
    ostringstream o; o << "[\n";
    for (size_t i = 0; i < list_buku.size(); i++) {
        Buku& b = list_buku[i];
        o << "  {\"id\": " << b.id << ", \"kategori_id\": " << b.kategori_id << ", \"user_id\": " << b.user_id
          << ", \"judul\": " << jsonQ(b.judul) << ", \"stok\": " << b.stok << ", \"tahun_terbit\": " << b.tahun_terbit
          << ", \"jumlah_halaman\": " << b.jumlah_halaman << "}" << (i + 1 < list_buku.size() ? "," : "") << "\n";
    }
    o << "]\n"; tulisFile(DATA_DIR + "buku.json", o.str());
}
inline void savePeminjamanJSON() {
    ostringstream o; o << "[\n";
    for (size_t i = 0; i < list_peminjaman.size(); i++) {
        Peminjaman& p = list_peminjaman[i];
        o << "  {\"id\": " << p.id << ", \"user_id\": " << p.user_id << ", \"buku_id\": " << p.buku_id
          << ", \"tanggal_pinjam\": " << jsonQ(p.tanggal_pinjam)
          << ", \"tanggal_jatuh_tempo\": " << jsonQ(p.tanggal_jatuh_tempo)
          << ", \"tanggal_kembali\": " << jsonQ(p.tanggal_kembali)
          << ", \"status\": " << jsonQ(p.status) << ", \"denda\": " << p.denda
          << ", \"status_denda\": " << jsonQ(p.status_denda) << "}"
          << (i + 1 < list_peminjaman.size() ? "," : "") << "\n";
    }
    o << "]\n"; tulisFile(DATA_DIR + "peminjaman.json", o.str());
}
inline void saveProdiJSON() {
    ostringstream o; o << "[\n";
    for (size_t i = 0; i < list_prodi.size(); i++) {
        ProdiMapping& p = list_prodi[i];
        o << "  {\"kode_jurusan\": " << jsonQ(p.kode_jurusan) << ", \"nama_jurusan\": " << jsonQ(p.nama_jurusan)
          << ", \"kode_prodi\": " << jsonQ(p.kode_prodi) << ", \"nama_prodi\": " << jsonQ(p.nama_prodi)
          << ", \"kategori_relevan\": [";
        for (size_t k = 0; k < p.kategori_relevan.size(); k++) o << (k ? ", " : "") << p.kategori_relevan[k];
        o << "]}" << (i + 1 < list_prodi.size() ? "," : "") << "\n";
    }
    o << "]\n"; tulisFile(DATA_DIR + "prodi_mapping.json", o.str());
}
inline void saveAllDataJSON() {
    filesystem::create_directories(DATA_DIR);
    saveUsersJSON(); saveKategoriJSON(); saveBukuJSON(); savePeminjamanJSON(); saveProdiJSON();
}

// ---------------- LOAD ----------------
inline void loadAllDataJSON() {
    filesystem::create_directories(DATA_DIR);
    list_users.clear(); list_kategori.clear(); list_buku.clear(); list_peminjaman.clear(); list_prodi.clear();

    vector<JsonObj> r = parseJsonArray(bacaFile(DATA_DIR + "users.json"));
    for (size_t i = 0; i < r.size(); i++)
        list_users.push_back({gi(r[i],"id"), gs(r[i],"nim"), gs(r[i],"nama"), gs(r[i],"email"), gs(r[i],"password_hash"), gs(r[i],"role")});

    r = parseJsonArray(bacaFile(DATA_DIR + "kategori.json"));
    for (size_t i = 0; i < r.size(); i++) list_kategori.push_back({gi(r[i],"id"), gs(r[i],"nama_kategori")});

    r = parseJsonArray(bacaFile(DATA_DIR + "buku.json"));
    for (size_t i = 0; i < r.size(); i++)
        list_buku.push_back({gi(r[i],"id"), gi(r[i],"kategori_id"), gi(r[i],"user_id"), gs(r[i],"judul"),
                             gi(r[i],"stok"), gi(r[i],"tahun_terbit"), gi(r[i],"jumlah_halaman")});

    r = parseJsonArray(bacaFile(DATA_DIR + "peminjaman.json"));
    for (size_t i = 0; i < r.size(); i++)
        list_peminjaman.push_back({gi(r[i],"id"), gi(r[i],"user_id"), gi(r[i],"buku_id"), gs(r[i],"tanggal_pinjam"),
                                   gs(r[i],"tanggal_jatuh_tempo"), gs(r[i],"tanggal_kembali"), gs(r[i],"status"),
                                   gi(r[i],"denda"), gs(r[i],"status_denda")});

    r = parseJsonArray(bacaFile(DATA_DIR + "prodi_mapping.json"));
    for (size_t i = 0; i < r.size(); i++) {
        ProdiMapping p;
        p.kode_jurusan = gs(r[i],"kode_jurusan"); p.nama_jurusan = gs(r[i],"nama_jurusan");
        p.kode_prodi = gs(r[i],"kode_prodi");     p.nama_prodi = gs(r[i],"nama_prodi");
        stringstream ss(gs(r[i],"kategori_relevan")); string tok;
        while (getline(ss, tok, ',')) { try { p.kategori_relevan.push_back(stoi(tok)); } catch (...) {} }
        list_prodi.push_back(p);
    }
}
