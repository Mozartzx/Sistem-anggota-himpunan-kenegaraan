#include "sistem_keanggotaan.h"

#include <iostream>
#include <string>
#include <string_view>

using namespace std;

namespace {

    bool isianKosong(string teks) {
        for (char karakter : teks) {
            if (karakter != ' ' && karakter != '\t' && karakter != '\r') {
                return false;
            }
        }
        return true;
    }

    void tampilkanMenu() {
        cout << "\n=== MENU UTAMA ===\n"
             << "1. Kelola organisasi\n"
             << "2. Kelola negara\n"
             << "3. Kelola keanggotaan\n"
             << "4. Lihat seluruh struktur\n"
             << "5. Lihat peringkat negara\n"
             << "0. Keluar\n\n";
    }

    int tampilkanSubmenu(int kategori) {
        switch (kategori) {
            case 1:
                cout << "\n=== KELOLA ORGANISASI ===\n"
                     << "1. Tambah organisasi\n"
                     << "2. Hapus organisasi\n"
                     << "3. Cari organisasi\n"
                     << "4. Lihat semua organisasi\n\n";
                return 4;
            case 2:
                cout << "\n=== KELOLA NEGARA ===\n"
                     << "1. Tambah negara\n"
                     << "2. Hapus negara\n"
                     << "3. Cari negara\n"
                     << "4. Lihat semua negara\n"
                     << "5. Ubah poin kontribusi\n\n";
                return 5;
            default:
                cout << "\n=== KELOLA KEANGGOTAAN ===\n"
                     << "1. Tambah anggota\n"
                     << "2. Hapus anggota\n"
                     << "3. Cari anggota\n"
                     << "4. Lihat anggota dan blacklist\n"
                     << "5. Blacklist negara\n"
                     << "6. Cabut blacklist\n\n";
                return 6;
        }
    }

    bool menuNegara(SistemKeanggotaan &sistem, int pilihan, istream &in) {
        if (pilihan == 4) {
            tampilkanNegara(sistem);
            return true;
        }

        Negara negara;
        cout << "Kode negara: ";
        if (!getline(in, negara.kodeNegara)) {
            return false;
        }
        if (isianKosong(negara.kodeNegara)) {
            cout << "Masukan tidak boleh kosong.\n";
            return true;
        }

        switch (pilihan) {
            case 1: {
                cout << "Nama negara: ";
                if (!getline(in, negara.namaNegara)) {
                    return false;
                }
                if (isianKosong(negara.namaNegara)) {
                    cout << "Masukan tidak boleh kosong.\n";
                    return true;
                }
                cout << "Poin kontribusi: ";
                string sisa;
                if (in >> negara.poinKontribusi) {
                    getline(in, sisa);
                } else {
                    if (in.eof()) {
                        return false;
                    }
                    in.clear();
                    getline(in, sisa);
                    cout << "Masukkan bilangan bulat.\n";
                    return true;
                }
                if (!isianKosong(sisa)) {
                    cout << "Masukkan bilangan bulat.\n";
                    return true;
                }
                if (negara.poinKontribusi < 0) {
                    cout << "Poin kontribusi tidak boleh negatif.\n";
                } else {
                    cout << (tambahNegara(sistem, negara) ? "Negara ditambahkan.\n"
                                                         : "Kode negara sudah terdaftar.\n");
                }
                return true;
            }
            case 2:
                cout << (hapusNegara(sistem, negara.kodeNegara) ? "Negara dan seluruh relasinya dihapus.\n"
                                                               : "Negara tidak ditemukan.\n");
                return true;
            case 3:
                if (cariNegara(sistem, negara.kodeNegara, negara)) {
                    cout << "Negara ditemukan: [" << negara.kodeNegara << "] " << negara.namaNegara
                         << " | Poin kontribusi: " << negara.poinKontribusi << '\n';
                } else {
                    cout << "Negara tidak ditemukan.\n";
                }
                return true;
            case 5: {
                int poinBaru = 0;
                cout << "Poin kontribusi baru: ";
                string sisa;
                if (in >> poinBaru) {
                    getline(in, sisa);
                } else {
                    if (in.eof()) {
                        return false;
                    }
                    in.clear();
                    getline(in, sisa);
                    cout << "Masukkan bilangan bulat.\n";
                    return true;
                }
                if (!isianKosong(sisa)) {
                    cout << "Masukkan bilangan bulat.\n";
                    return true;
                }
                if (poinBaru < 0) {
                    cout << "Poin kontribusi tidak boleh negatif.\n";
                } else {
                    cout << (ubahPoinKontribusi(sistem, negara.kodeNegara, poinBaru)
                                 ? "Poin kontribusi diperbarui.\n"
                                 : "Negara tidak ditemukan.\n");
                }
                return true;
            }
            default:
                return true;
        }
    }

    bool menuOrganisasi(SistemKeanggotaan &sistem, int pilihan, istream &in) {
        if (pilihan == 4) {
            tampilkanOrganisasi(sistem);
            return true;
        }

        Organisasi org;
        cout << "Kode organisasi: ";
        if (!getline(in, org.kodeOrganisasi)) {
            return false;
        }
        if (isianKosong(org.kodeOrganisasi)) {
            cout << "Masukan tidak boleh kosong.\n";
            return true;
        }

        switch (pilihan) {
            case 1:
                cout << "Nama organisasi: ";
                if (!getline(in, org.namaOrganisasi)) {
                    return false;
                }
                if (isianKosong(org.namaOrganisasi)) {
                    cout << "Masukan tidak boleh kosong.\n";
                    return true;
                }
                cout << (tambahOrganisasi(sistem, org) ? "Organisasi ditambahkan.\n"
                                                      : "Kode organisasi sudah terdaftar.\n");
                return true;
            case 2:
                cout << (hapusOrganisasi(sistem, org.kodeOrganisasi)
                             ? "Organisasi dan relasi keanggotaannya dihapus.\n"
                             : "Organisasi tidak ditemukan.\n");
                return true;
            case 3:
                if (cariOrganisasi(sistem, org.kodeOrganisasi, org)) {
                    cout << "Organisasi ditemukan: [" << org.kodeOrganisasi << "] " << org.namaOrganisasi << '\n';
                } else {
                    cout << "Organisasi tidak ditemukan.\n";
                }
                return true;
            default:
                return true;
        }
    }

    bool menuRelasi(SistemKeanggotaan &sistem, int pilihan, istream &in) {
        Organisasi org;
        cout << "Kode organisasi: ";
        if (!getline(in, org.kodeOrganisasi)) {
            return false;
        }
        if (isianKosong(org.kodeOrganisasi)) {
            cout << "Masukan tidak boleh kosong.\n";
            return true;
        }
        if (!cariOrganisasi(sistem, org.kodeOrganisasi, org)) {
            cout << "Organisasi tidak ditemukan.\n";
            return true;
        }

        if (pilihan == 4) {
            cout << '[' << org.kodeOrganisasi << "] " << org.namaOrganisasi << '\n';
            tampilkanAnggota(sistem, org.kodeOrganisasi);
            return true;
        }

        string kodeNegara;
        cout << "Kode negara: ";
        if (!getline(in, kodeNegara)) {
            return false;
        }
        if (isianKosong(kodeNegara)) {
            cout << "Masukan tidak boleh kosong.\n";
            return true;
        }

        switch (pilihan) {
            case 1: {
                Negara negaraTerdaftar;
                if (!cariNegara(sistem, kodeNegara, negaraTerdaftar)) {
                    cout << "Negara belum terdaftar. "
                            "Tambahkan lewat Kelola negara > Tambah negara.\n";
                    return true;
                }
                int tahun = 0;
                cout << "Tahun bergabung: ";
                string sisa;
                if (in >> tahun) {
                    getline(in, sisa);
                } else {
                    if (in.eof()) {
                        return false;
                    }
                    in.clear();
                    getline(in, sisa);
                    cout << "Masukkan bilangan bulat.\n";
                    return true;
                }
                if (!isianKosong(sisa)) {
                    cout << "Masukkan bilangan bulat.\n";
                    return true;
                }
                if (tahun <= 0) {
                    cout << "Tahun bergabung harus lebih dari nol.\n";
                    return true;
                }
                if (tambahAnggota(sistem, org.kodeOrganisasi, kodeNegara, tahun)) {
                    cout << "Anggota [" << negaraTerdaftar.kodeNegara << "] "
                         << negaraTerdaftar.namaNegara << " ditambahkan ke organisasi.\n";
                } else {
                    InfoRelasi relasiAda;
                    if (cariAnggota(sistem, org.kodeOrganisasi, kodeNegara, negaraTerdaftar, relasiAda) &&
                        relasiAda.diblacklist) {
                        cout << "Negara sedang masuk daftar blacklist organisasi ini.\n";
                    } else {
                        cout << "Negara sudah terdaftar sebagai anggota organisasi ini.\n";
                    }
                }
                return true;
            }
            case 2:
                cout << (hapusAnggota(sistem, org.kodeOrganisasi, kodeNegara)
                             ? "Anggota dihapus dari organisasi.\n"
                             : "Anggota aktif tidak ditemukan pada organisasi ini.\n");
                return true;
            case 3: {
                Negara hasilNegara;
                InfoRelasi hasilRelasi;
                if (!cariAnggota(sistem, org.kodeOrganisasi, kodeNegara, hasilNegara, hasilRelasi)) {
                    cout << "Negara tidak ditemukan pada organisasi ini.\n";
                } else if (hasilRelasi.diblacklist) {
                    cout << "Status: BLACKLIST | [" << hasilNegara.kodeNegara << "] "
                         << hasilNegara.namaNegara << " | Poin: " << hasilNegara.poinKontribusi;
                    if (!hasilRelasi.keterangan.empty()) {
                        cout << " | Keterangan: " << hasilRelasi.keterangan;
                    }
                    cout << '\n';
                } else {
                    cout << "Status: AKTIF | [" << hasilNegara.kodeNegara << "] "
                         << hasilNegara.namaNegara << " | Tahun bergabung: " << hasilRelasi.tahunBergabung
                         << " | Poin: " << hasilNegara.poinKontribusi << '\n';
                }
                return true;
            }
            case 5: {
                Negara negaraTerdaftar;
                if (!cariNegara(sistem, kodeNegara, negaraTerdaftar)) {
                    cout << "Negara belum terdaftar.\n";
                    return true;
                }
                string keterangan;
                cout << "Keterangan blacklist (opsional): ";
                if (!getline(in, keterangan)) {
                    return false;
                }
                cout << (blacklistNegara(sistem, org.kodeOrganisasi, kodeNegara, keterangan)
                             ? "Negara dimasukkan ke daftar blacklist organisasi.\n"
                             : "Negara sudah berada dalam daftar blacklist organisasi ini.\n");
                return true;
            }
            case 6:
                cout << (cabutBlacklist(sistem, org.kodeOrganisasi, kodeNegara)
                             ? "Status blacklist negara dicabut.\n"
                             : "Negara tidak berada dalam daftar blacklist organisasi ini.\n");
                return true;
            default:
                return true;
        }
    }

    void isiDataContoh(SistemKeanggotaan &sistem) {
        tambahNegara(sistem, {"IDN", "Indonesia", 90});
        tambahNegara(sistem, {"MYS", "Malaysia", 80});
        tambahNegara(sistem, {"PHL", "Filipina", 75});
        tambahNegara(sistem, {"SGP", "Singapura", 85});
        tambahNegara(sistem, {"THA", "Thailand", 78});
        tambahNegara(sistem, {"JPN", "Jepang", 95});
        tambahNegara(sistem, {"IRN", "Iran", 65});
        tambahNegara(sistem, {"IRQ", "Irak", 60});
        tambahNegara(sistem, {"KWT", "Kuwait", 70});
        tambahNegara(sistem, {"SAU", "Arab Saudi", 82});
        tambahNegara(sistem, {"TLS", "Timor-Leste", 40});
        tambahNegara(sistem, {"PRK", "Korea Utara", 20});

        tambahNegara(sistem, {"CAN", "Kanada", 88});
        tambahNegara(sistem, {"VEN", "Venezuela", 55});

        tambahNegara(sistem, {"FRA", "Prancis", 92});
        tambahNegara(sistem, {"DEU", "Jerman", 94});
        tambahNegara(sistem, {"MCO", "Monako", 35});

        tambahNegara(sistem, {"AUS", "Australia", 86});
        tambahNegara(sistem, {"ZAF", "Afrika Selatan", 72});

        tambahOrganisasi(sistem, {"ASEAN", "Perhimpunan Bangsa-Bangsa Asia Tenggara"});
        tambahAnggota(sistem, "ASEAN", "IDN", 1967);
        tambahAnggota(sistem, "ASEAN", "MYS", 1967);
        tambahAnggota(sistem, "ASEAN", "PHL", 1967);
        tambahAnggota(sistem, "ASEAN", "SGP", 1967);
        tambahAnggota(sistem, "ASEAN", "THA", 1967);

        tambahOrganisasi(sistem, {"UE", "Uni Eropa"});
        tambahAnggota(sistem, "UE", "FRA", 1957);
        tambahAnggota(sistem, "UE", "DEU", 1957);

        tambahOrganisasi(sistem, {"PBB", "Perserikatan Bangsa-Bangsa"});
        tambahAnggota(sistem, "PBB", "IDN", 1950);
        tambahAnggota(sistem, "PBB", "MYS", 1957);
        tambahAnggota(sistem, "PBB", "JPN", 1956);
        tambahAnggota(sistem, "PBB", "CAN", 1945);
        tambahAnggota(sistem, "PBB", "AUS", 1945);
        tambahAnggota(sistem, "PBB", "FRA", 1945);
        tambahAnggota(sistem, "PBB", "DEU", 1973);
        blacklistNegara(sistem, "PBB", "PRK", "Contoh blacklist untuk simulasi");

        tambahOrganisasi(sistem, {"OPEC", "Organisasi Negara-Negara Pengekspor Minyak"});
        tambahAnggota(sistem, "OPEC", "IRN", 1960);
        tambahAnggota(sistem, "OPEC", "IRQ", 1960);
        tambahAnggota(sistem, "OPEC", "KWT", 1960);
        tambahAnggota(sistem, "OPEC", "SAU", 1960);
        tambahAnggota(sistem, "OPEC", "VEN", 1960);

        tambahOrganisasi(sistem, {"UA", "Uni Afrika"});
        tambahAnggota(sistem, "UA", "ZAF", 2002);
    }

    bool jalankanSubmenu(SistemKeanggotaan &sistem, int kategori, istream &in) {
        bool berjalan = true;
        while (berjalan) {
            int batasPilihan = tampilkanSubmenu(kategori);
            string baris;
            cout << "Pilihan (Blank Enter untuk kembali): ";
            if (!getline(in, baris)) {
                return false;
            }
            if (baris == "") {
                return true;
            }
            if (baris.length() != 1) {
                cout << "Pilihan tidak tersedia.\n";
                continue;
            }
            int pilihan = baris[0] - '0';
            if (pilihan < 1 || pilihan > batasPilihan) {
                cout << "Pilihan tidak tersedia.\n";
                continue;
            }

            switch (kategori) {
                case 1:
                    berjalan = menuOrganisasi(sistem, pilihan, in);
                    break;
                case 2:
                    berjalan = menuNegara(sistem, pilihan, in);
                    break;
                case 3:
                    berjalan = menuRelasi(sistem, pilihan, in);
                    break;
            }
        }
        return false;
    }

    bool prosesPilihan(SistemKeanggotaan &sistem, int pilihan, istream &in) {
        switch (pilihan) {
            case 0:
                return false;
            case 1:
            case 2:
            case 3:
                return jalankanSubmenu(sistem, pilihan, in);
            case 4:
                tampilkanSemua(sistem);
                return true;
            case 5:
                tampilkanNegaraTeraktif(sistem);
                return true;
            default:
                cout << "Pilihan tidak tersedia.\n";
                return true;
        }
    }

}

int main(int argc, char *argv[]) {
    if (argc > 2 || (argc == 2 && string_view{argv[1]} != "--demo")) {
        cout << "Penggunaan: kenegaraan [--demo]\n";
        return 1;
    }

    SistemKeanggotaan sistem;
    cout << "Sistem Anggota Himpunan Kenegaraan\n";
    if (argc == 2) {
        isiDataContoh(sistem);
        cout << "Pake data demo.\n";
    }

    bool berjalan = true;
    while (berjalan) {
        tampilkanMenu();
        int pilihan = -1;
        cout << "Pilihan: ";
        string sisa;
        if (cin >> pilihan) {
            getline(cin, sisa);
        } else {
            if (cin.eof()) {
                break;
            }
            cin.clear();
            getline(cin, sisa);
            cout << "Masukkan bilangan bulat.\n";
            continue;
        }
        if (!isianKosong(sisa)) {
            cout << "Masukkan bilangan bulat.\n";
            continue;
        }
        berjalan = prosesPilihan(sistem, pilihan, cin);
    }

    bersihkanSistem(sistem);
    cout << "Program selesai.\n";
}
