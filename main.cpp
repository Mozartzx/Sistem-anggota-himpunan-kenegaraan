#include "sistem_keanggotaan.h"

#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

using namespace std;

namespace {

string trimTeks(const string &teks) {
    const auto awal = teks.find_first_not_of(" \t\r");
    if (awal == string::npos) {
        return "";
    }
    return teks.substr(awal, teks.find_last_not_of(" \t\r") - awal + 1);
}

bool bacaTeks(istream &in, const char *label, string &hasil) {
    while (true) {
        cout << label << ": " << flush;
        if (!getline(in, hasil)) {
            return false;
        }
        hasil = trimTeks(hasil);
        if (!hasil.empty()) {
            return true;
        }
        cout << "Masukan tidak boleh kosong.\n";
    }
}

bool bacaTeksOpsional(istream &in, const char *label, string &hasil) {
    cout << label << ": " << flush;
    if (!getline(in, hasil)) {
        return false;
    }
    hasil = trimTeks(hasil);
    return true;
}

bool bacaAngka(istream &in, const char *label, int &hasil) {
    string teks;
    while (bacaTeks(in, label, teks)) {
        istringstream parser(teks);
        string sisa;
        if ((parser >> hasil) && !(parser >> sisa)) {
            return true;
        }
        cout << "Masukkan bilangan bulat.\n";
    }
    return false;
}

void tampilkanMenu() {
    cout << "\n=== MENU ORGANISASI ===\n"
         << " 1. Tambah organisasi\n"
         << " 2. Hapus organisasi\n"
         << " 3. Cari organisasi\n"
         << " 4. Tampilkan semua organisasi\n\n"
         << "=== MENU NEGARA ===\n"
         << " 5. Tambah negara\n"
         << " 6. Hapus negara\n"
         << " 7. Cari negara\n"
         << " 8. Tampilkan semua negara\n"
         << " 9. Ubah poin kontribusi negara\n\n"
         << "=== MENU KEANGGOTAAN & BLACKLIST ===\n"
         << "10. Tambah anggota ke organisasi\n"
         << "11. Hapus anggota dari organisasi\n"
         << "12. Cari negara dalam organisasi\n"
         << "13. Tampilkan anggota & blacklist organisasi\n"
         << "14. Blacklist negara dari organisasi\n"
         << "15. Cabut blacklist negara dari organisasi\n\n"
         << "=== RINGKASAN & PERINGKAT ===\n"
         << "16. Tampilkan seluruh struktur\n"
         << "17. Tampilkan peringkat negara berdasarkan poin kontribusi\n"
         << " 0. Keluar\n\n";
}

bool menuNegara(SistemKeanggotaan &sistem, int pilihan, istream &in) {
    if (pilihan == 8) {
        sistem.tampilkanNegara();
        return true;
    }

    Negara negara;
    if (!bacaTeks(in, "Kode negara", negara.kodeNegara)) {
        return false;
    }

    switch (pilihan) {
        case 5: {
            if (!bacaTeks(in, "Nama negara", negara.namaNegara) ||
                !bacaAngka(in, "Poin kontribusi", negara.poinKontribusi)) {
                return false;
            }
            if (negara.poinKontribusi < 0) {
                cout << "Poin kontribusi tidak boleh negatif.\n";
            } else {
                cout << (sistem.tambahNegara(negara) ? "Negara ditambahkan.\n"
                                                     : "Kode negara sudah terdaftar.\n");
            }
            return true;
        }
        case 6:
            cout << (sistem.hapusNegara(negara.kodeNegara) ? "Negara dan seluruh relasinya dihapus.\n"
                                                           : "Negara tidak ditemukan.\n");
            return true;
        case 7:
            if (sistem.cariNegara(negara.kodeNegara, negara)) {
                cout << "Negara ditemukan: [" << negara.kodeNegara << "] " << negara.namaNegara
                     << " | Poin kontribusi: " << negara.poinKontribusi << '\n';
            } else {
                cout << "Negara tidak ditemukan.\n";
            }
            return true;
        case 9: {
            int poinBaru = 0;
            if (!bacaAngka(in, "Poin kontribusi baru", poinBaru)) {
                return false;
            }
            if (poinBaru < 0) {
                cout << "Poin kontribusi tidak boleh negatif.\n";
            } else {
                cout << (sistem.ubahPoinKontribusi(negara.kodeNegara, poinBaru)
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
        sistem.tampilkanOrganisasi();
        return true;
    }

    Organisasi org;
    if (!bacaTeks(in, "Kode organisasi", org.kodeOrganisasi)) {
        return false;
    }

    switch (pilihan) {
        case 1:
            if (!bacaTeks(in, "Nama organisasi", org.namaOrganisasi)) {
                return false;
            }
            cout << (sistem.tambahOrganisasi(org) ? "Organisasi ditambahkan.\n"
                                                  : "Kode organisasi sudah terdaftar.\n");
            return true;
        case 2:
            cout << (sistem.hapusOrganisasi(org.kodeOrganisasi)
                         ? "Organisasi dan relasi keanggotaannya dihapus.\n"
                         : "Organisasi tidak ditemukan.\n");
            return true;
        case 3:
            if (sistem.cariOrganisasi(org.kodeOrganisasi, org)) {
                cout << "Organisasi ditemukan: [" << org.kodeOrganisasi << "] " << org.namaOrganisasi
                     << '\n';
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
    if (!bacaTeks(in, "Kode organisasi", org.kodeOrganisasi)) {
        return false;
    }
    if (!sistem.cariOrganisasi(org.kodeOrganisasi, org)) {
        cout << "Organisasi tidak ditemukan.\n";
        return true;
    }

    if (pilihan == 13) {
        cout << '[' << org.kodeOrganisasi << "] " << org.namaOrganisasi << '\n';
        sistem.tampilkanAnggota(org.kodeOrganisasi);
        return true;
    }

    string kodeNegara;
    if (!bacaTeks(in, "Kode negara", kodeNegara)) {
        return false;
    }

    switch (pilihan) {
        case 10: {
            Negara negaraTerdaftar;
            if (!sistem.cariNegara(kodeNegara, negaraTerdaftar)) {
                cout << "Negara belum terdaftar. "
                        "Tambahkan lewat menu 5 terlebih dahulu.\n";
                return true;
            }
            int tahun = 0;
            if (!bacaAngka(in, "Tahun bergabung", tahun)) {
                return false;
            }
            if (tahun <= 0) {
                cout << "Tahun bergabung harus lebih dari nol.\n";
                return true;
            }
            if (sistem.tambahAnggota(org.kodeOrganisasi, kodeNegara, tahun)) {
                cout << "Anggota [" << negaraTerdaftar.kodeNegara << "] "
                     << negaraTerdaftar.namaNegara << " ditambahkan ke organisasi.\n";
            } else {
                InfoRelasi relasiAda;
                if (sistem.cariAnggota(org.kodeOrganisasi, kodeNegara, negaraTerdaftar, relasiAda) &&
                    relasiAda.diblacklist) {
                    cout << "Negara sedang masuk daftar blacklist organisasi ini.\n";
                } else {
                    cout << "Negara sudah terdaftar sebagai anggota organisasi ini.\n";
                }
            }
            return true;
        }
        case 11:
            cout << (sistem.hapusAnggota(org.kodeOrganisasi, kodeNegara)
                         ? "Anggota dihapus dari organisasi.\n"
                         : "Anggota aktif tidak ditemukan pada organisasi ini.\n");
            return true;
        case 12: {
            Negara hasilNegara;
            InfoRelasi hasilRelasi;
            if (!sistem.cariAnggota(org.kodeOrganisasi, kodeNegara, hasilNegara, hasilRelasi)) {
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
        case 14: {
            Negara negaraTerdaftar;
            if (!sistem.cariNegara(kodeNegara, negaraTerdaftar)) {
                cout << "Negara belum terdaftar.\n";
                return true;
            }
            string keterangan;
            if (!bacaTeksOpsional(in, "Keterangan blacklist (opsional)", keterangan)) {
                return false;
            }
            cout << (sistem.blacklistNegara(org.kodeOrganisasi, kodeNegara, keterangan)
                         ? "Negara dimasukkan ke daftar blacklist organisasi.\n"
                         : "Negara sudah berada dalam daftar blacklist organisasi ini.\n");
            return true;
        }
        case 15:
            cout << (sistem.cabutBlacklist(org.kodeOrganisasi, kodeNegara)
                         ? "Status blacklist negara dicabut.\n"
                         : "Negara tidak berada dalam daftar blacklist organisasi ini.\n");
            return true;
        default:
            return true;
    }
}

void isiDataContoh(SistemKeanggotaan &sistem) {
    sistem.tambahNegara({"IDN", "Indonesia", 90});
    sistem.tambahNegara({"MYS", "Malaysia", 80});
    sistem.tambahNegara({"PHL", "Filipina", 75});
    sistem.tambahNegara({"SGP", "Singapura", 85});
    sistem.tambahNegara({"THA", "Thailand", 78});
    sistem.tambahNegara({"JPN", "Jepang", 95});
    sistem.tambahNegara({"IRN", "Iran", 65});
    sistem.tambahNegara({"IRQ", "Irak", 60});
    sistem.tambahNegara({"KWT", "Kuwait", 70});
    sistem.tambahNegara({"SAU", "Arab Saudi", 82});
    sistem.tambahNegara({"TLS", "Timor-Leste", 40});
    sistem.tambahNegara({"PRK", "Korea Utara", 20});

    sistem.tambahNegara({"CAN", "Kanada", 88});
    sistem.tambahNegara({"VEN", "Venezuela", 55});

    sistem.tambahNegara({"FRA", "Prancis", 92});
    sistem.tambahNegara({"DEU", "Jerman", 94});
    sistem.tambahNegara({"MCO", "Monako", 35});

    sistem.tambahNegara({"AUS", "Australia", 86});
    sistem.tambahNegara({"ZAF", "Afrika Selatan", 72});

    sistem.tambahOrganisasi({"ASEAN", "Perhimpunan Bangsa-Bangsa Asia Tenggara"});
    sistem.tambahAnggota("ASEAN", "IDN", 1967);
    sistem.tambahAnggota("ASEAN", "MYS", 1967);
    sistem.tambahAnggota("ASEAN", "PHL", 1967);
    sistem.tambahAnggota("ASEAN", "SGP", 1967);
    sistem.tambahAnggota("ASEAN", "THA", 1967);

    sistem.tambahOrganisasi({"UE", "Uni Eropa"});
    sistem.tambahAnggota("UE", "FRA", 1957);
    sistem.tambahAnggota("UE", "DEU", 1957);

    sistem.tambahOrganisasi({"PBB", "Perserikatan Bangsa-Bangsa"});
    sistem.tambahAnggota("PBB", "IDN", 1950);
    sistem.tambahAnggota("PBB", "MYS", 1957);
    sistem.tambahAnggota("PBB", "JPN", 1956);
    sistem.tambahAnggota("PBB", "CAN", 1945);
    sistem.tambahAnggota("PBB", "AUS", 1945);
    sistem.tambahAnggota("PBB", "FRA", 1945);
    sistem.tambahAnggota("PBB", "DEU", 1973);
    sistem.blacklistNegara("PBB", "PRK", "Contoh blacklist untuk simulasi");

    sistem.tambahOrganisasi({"OPEC", "Organisasi Negara-Negara Pengekspor Minyak"});
    sistem.tambahAnggota("OPEC", "IRN", 1960);
    sistem.tambahAnggota("OPEC", "IRQ", 1960);
    sistem.tambahAnggota("OPEC", "KWT", 1960);
    sistem.tambahAnggota("OPEC", "SAU", 1960);
    sistem.tambahAnggota("OPEC", "VEN", 1960);

    sistem.tambahOrganisasi({"UA", "Uni Afrika"});
    sistem.tambahAnggota("UA", "ZAF", 2002);
}

bool prosesPilihan(SistemKeanggotaan &sistem, int pilihan, istream &in) {
    switch (pilihan) {
        case 0:
            return false;
        case 1:
        case 2:
        case 3:
        case 4:
            return menuOrganisasi(sistem, pilihan, in);
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            return menuNegara(sistem, pilihan, in);
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            return menuRelasi(sistem, pilihan, in);
        case 16:
            sistem.tampilkanSemua();
            return true;
        case 17:
            sistem.tampilkanNegaraTeraktif();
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
        if (!bacaAngka(cin, "Pilihan", pilihan)) {
            break;
        }
        berjalan = prosesPilihan(sistem, pilihan, cin);
    }

    cout << "Program selesai.\n";
}
