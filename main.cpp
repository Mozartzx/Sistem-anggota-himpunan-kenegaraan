#include "sistem_keanggotaan.h"

#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

using std::cin;
using std::cout;
using std::flush;
using std::istream;
using std::istringstream;
using std::string;
using std::string_view;

namespace {

string trimTeks(const string& teks) {
    const auto awal = teks.find_first_not_of(" \t\r");
    if (awal == string::npos) {
        return "";
    }
    return teks.substr(awal, teks.find_last_not_of(" \t\r") - awal + 1);
}

bool bacaTeks(istream& in, const char* label, string& hasil) {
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

bool bacaTeksOpsional(istream& in, const char* label, string& hasil) {
    cout << label << ": " << flush;
    if (!getline(in, hasil)) {
        return false;
    }
    hasil = trimTeks(hasil);
    return true;
}

bool bacaAngka(istream& in, const char* label, int& hasil) {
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
    cout << "\n=== MENU BENUA ===\n"
         << " 1. Tambah benua\n"
         << " 2. Hapus benua\n"
         << " 3. Cari benua\n"
         << " 4. Tampilkan semua benua\n"
         << "=== MENU NEGARA (Anggota Benua) ===\n"
         << " 5. Tambah negara ke benua\n"
         << " 6. Hapus negara dari benua\n"
         << " 7. Cari negara di benua\n"
         << " 8. Tampilkan negara di suatu benua\n"
         << " 9. Ubah poin kontribusi negara\n"
         << "=== MENU ORGANISASI DAN RUJUKAN ===\n"
         << "10. Daftarkan organisasi dan rujukan awal\n"
         << "11. Hapus organisasi dari sistem\n"
         << "12. Cari organisasi di benua\n"
         << "13. Tampilkan organisasi di suatu benua\n"
         << "=== MENU KEANGGOTAAN & BLACKLIST ===\n"
         << "14. Tambah anggota ke organisasi\n"
         << "15. Hapus anggota dari organisasi\n"
         << "16. Cari negara dalam organisasi\n"
         << "17. Tampilkan anggota & blacklist organisasi\n"
         << "18. Blacklist negara dari organisasi\n"
         << "19. Cabut blacklist negara dari organisasi\n"
         << "=== RINGKASAN & PERINGKAT ===\n"
         << "20. Tampilkan seluruh struktur (Benua -> Organisasi -> Negara)\n"
         << "21. Tampilkan daftar negara ter-aktif (sorting poin kontribusi)\n"
         << "22. Hubungkan organisasi yang sudah terdaftar ke benua\n"
         << "23. Lepas rujukan organisasi dari benua\n"
         << "24. Tampilkan daftar organisasi master\n"
         << " 0. Keluar\n";
}

bool menuBenua(SistemKeanggotaan& sistem, int pilihan, istream& in) {
    if (pilihan == 4) {
        sistem.tampilkanBenua();
        return true;
    }

    Benua benua;
    if (!bacaTeks(in, "Kode benua", benua.kodeBenua)) {
        return false;
    }

    switch (pilihan) {
        case 1: {
            if (!bacaTeks(in, "Nama benua", benua.namaBenua)) {
                return false;
            }
            cout << (sistem.tambahBenua(benua)
                         ? "Benua ditambahkan.\n"
                         : "Kode benua sudah terdaftar.\n");
            return true;
        }
        case 2:
            cout << (sistem.hapusBenua(benua.kodeBenua)
                         ? "Benua, negara asalnya, dan rujukan benua dihapus. Organisasi master tetap ada.\n"
                         : "Benua tidak ditemukan.\n");
            return true;
        case 3:
            if (sistem.cariBenua(benua.kodeBenua, benua)) {
                cout << "Benua ditemukan: [" << benua.kodeBenua << "] "
                     << benua.namaBenua << '\n';
            } else {
                cout << "Benua tidak ditemukan.\n";
            }
            return true;
        default:
            return true;
    }
}

bool menuNegara(SistemKeanggotaan& sistem, int pilihan, istream& in) {
    Benua benua;
    if (!bacaTeks(in, "Kode benua", benua.kodeBenua)) {
        return false;
    }
    if (!sistem.cariBenua(benua.kodeBenua, benua)) {
        cout << "Benua tidak ditemukan.\n";
        return true;
    }

    if (pilihan == 8) {
        cout << '[' << benua.kodeBenua << "] " << benua.namaBenua << '\n';
        sistem.tampilkanNegara(benua.kodeBenua);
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
                cout << (sistem.tambahNegara(benua.kodeBenua, negara)
                             ? "Negara ditambahkan ke benua.\n"
                             : "Kode negara sudah terdaftar.\n");
            }
            return true;
        }
        case 6:
            cout << (sistem.hapusNegara(benua.kodeBenua, negara.kodeNegara)
                         ? "Negara dan seluruh relasinya dihapus.\n"
                         : "Negara tidak ditemukan di benua ini.\n");
            return true;
        case 7:
            if (sistem.cariNegara(benua.kodeBenua, negara.kodeNegara, negara)) {
                cout << "Negara ditemukan: [" << negara.kodeNegara << "] "
                     << negara.namaNegara
                     << " | Poin kontribusi: " << negara.poinKontribusi << '\n';
            } else {
                cout << "Negara tidak ditemukan di benua ini.\n";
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
                cout << (sistem.ubahPoinKontribusi(benua.kodeBenua,
                                                   negara.kodeNegara, poinBaru)
                             ? "Poin kontribusi diperbarui.\n"
                             : "Negara tidak ditemukan di benua ini.\n");
            }
            return true;
        }
        default:
            return true;
    }
}

bool menuOrganisasi(SistemKeanggotaan& sistem, int pilihan, istream& in) {
    if (pilihan == 11) {
        string kodeOrganisasi;
        if (!bacaTeks(in, "Kode organisasi yang akan dihapus dari seluruh sistem", kodeOrganisasi)) {
            return false;
        }
        cout << (sistem.hapusOrganisasi(kodeOrganisasi)
                     ? "Organisasi, rujukan, dan relasi keanggotaannya dihapus.\n"
                     : "Organisasi tidak ditemukan.\n");
        return true;
    }
    Benua benua;
    if (!bacaTeks(in, "Kode benua", benua.kodeBenua)) {
        return false;
    }
    if (!sistem.cariBenua(benua.kodeBenua, benua)) {
        cout << "Benua tidak ditemukan.\n";
        return true;
    }

    if (pilihan == 13) {
        cout << '[' << benua.kodeBenua << "] " << benua.namaBenua << '\n';
        sistem.tampilkanOrganisasi(benua.kodeBenua);
        return true;
    }

    Organisasi org;
    if (!bacaTeks(in, "Kode organisasi", org.kodeOrganisasi)) {
        return false;
    }

    switch (pilihan) {
        case 10: {
            if (!bacaTeks(in, "Nama organisasi", org.namaOrganisasi)) {
                return false;
            }
            cout << (sistem.tambahOrganisasi(benua.kodeBenua, org)
                         ? "Organisasi terdaftar dan benua merujuk ke organisasi tersebut.\n"
                         : "Kode organisasi sudah terdaftar. Gunakan menu 22 untuk menambah rujukan.\n");
            return true;
        }
        case 22:
            cout << (sistem.tambahRujukanOrganisasi(benua.kodeBenua, org.kodeOrganisasi)
                         ? "Rujukan organisasi ditambahkan.\n"
                         : "Organisasi belum terdaftar atau sudah dirujuk oleh benua ini.\n");
            return true;
        case 23:
            cout << (sistem.hapusRujukanOrganisasi(benua.kodeBenua, org.kodeOrganisasi)
                         ? "Rujukan dilepas. Organisasi master dan keanggotaannya tetap ada.\n"
                         : "Rujukan organisasi tidak ditemukan.\n");
            return true;
        case 12:
            if (sistem.cariOrganisasi(benua.kodeBenua, org.kodeOrganisasi, org)) {
                cout << "Organisasi ditemukan: [" << org.kodeOrganisasi << "] "
                     << org.namaOrganisasi << '\n';
            } else {
                cout << "Organisasi tidak ditemukan di benua ini.\n";
            }
            return true;
        default:
            return true;
    }
}

bool menuRelasi(SistemKeanggotaan& sistem, int pilihan, istream& in) {
    Benua benua;
    if (!bacaTeks(in, "Kode benua", benua.kodeBenua)) {
        return false;
    }
    if (!sistem.cariBenua(benua.kodeBenua, benua)) {
        cout << "Benua tidak ditemukan.\n";
        return true;
    }

    Organisasi org;
    if (!bacaTeks(in, "Kode organisasi", org.kodeOrganisasi)) {
        return false;
    }
    if (!sistem.cariOrganisasi(benua.kodeBenua, org.kodeOrganisasi, org)) {
        cout << "Organisasi tidak ditemukan di benua ini.\n";
        return true;
    }

    if (pilihan == 17) {
        cout << '[' << benua.kodeBenua << " -> " << org.kodeOrganisasi << "] "
             << org.namaOrganisasi << '\n';
        sistem.tampilkanAnggota(benua.kodeBenua, org.kodeOrganisasi);
        return true;
    }

    string kodeNegara;
    if (!bacaTeks(in, "Kode negara", kodeNegara)) {
        return false;
    }

    switch (pilihan) {
        case 14: {
            Negara negaraTerdaftar;
            Benua asalBenua;
            if (!sistem.cariNegaraGlobal(kodeNegara, negaraTerdaftar, asalBenua)) {
                cout << "Negara belum terdaftar di benua mana pun. "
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
            if (sistem.tambahAnggota(benua.kodeBenua, org.kodeOrganisasi,
                                     kodeNegara, tahun)) {
                cout << "Anggota [" << negaraTerdaftar.kodeNegara << "] "
                     << negaraTerdaftar.namaNegara
                     << " ditambahkan ke organisasi.\n";
            } else {
                InfoRelasi relasiAda;
                if (sistem.cariAnggota(benua.kodeBenua, org.kodeOrganisasi,
                                       kodeNegara, negaraTerdaftar, relasiAda) &&
                    relasiAda.diblacklist) {
                    cout << "Negara sedang masuk daftar blacklist organisasi ini.\n";
                } else {
                    cout << "Negara sudah terdaftar sebagai anggota organisasi ini.\n";
                }
            }
            return true;
        }
        case 15:
            cout << (sistem.hapusAnggota(benua.kodeBenua, org.kodeOrganisasi,
                                         kodeNegara)
                         ? "Anggota dihapus dari organisasi.\n"
                         : "Anggota aktif tidak ditemukan pada organisasi ini.\n");
            return true;
        case 16: {
            Negara hasilNegara;
            InfoRelasi hasilRelasi;
            if (!sistem.cariAnggota(benua.kodeBenua, org.kodeOrganisasi,
                                    kodeNegara, hasilNegara, hasilRelasi)) {
                cout << "Negara tidak ditemukan pada organisasi ini.\n";
            } else if (hasilRelasi.diblacklist) {
                cout << "Status: BLACKLIST | [" << hasilNegara.kodeNegara << "] "
                     << hasilNegara.namaNegara
                     << " | Poin: " << hasilNegara.poinKontribusi;
                if (!hasilRelasi.keterangan.empty()) {
                    cout << " | Keterangan: " << hasilRelasi.keterangan;
                }
                cout << '\n';
            } else {
                cout << "Status: AKTIF | [" << hasilNegara.kodeNegara << "] "
                     << hasilNegara.namaNegara
                     << " | Tahun bergabung: " << hasilRelasi.tahunBergabung
                     << " | Poin: " << hasilNegara.poinKontribusi << '\n';
            }
            return true;
        }
        case 18: {
            Negara negaraTerdaftar;
            Benua asalBenua;
            if (!sistem.cariNegaraGlobal(kodeNegara, negaraTerdaftar, asalBenua)) {
                cout << "Negara belum terdaftar di benua mana pun.\n";
                return true;
            }
            string keterangan;
            if (!bacaTeksOpsional(in, "Keterangan blacklist (opsional)",
                                  keterangan)) {
                return false;
            }
            cout << (sistem.blacklistNegara(benua.kodeBenua, org.kodeOrganisasi,
                                            kodeNegara, keterangan)
                         ? "Negara dimasukkan ke daftar blacklist organisasi.\n"
                         : "Negara sudah berada dalam daftar blacklist organisasi ini.\n");
            return true;
        }
        case 19:
            cout << (sistem.cabutBlacklist(benua.kodeBenua, org.kodeOrganisasi,
                                           kodeNegara)
                         ? "Status blacklist negara dicabut.\n"
                         : "Negara tidak berada dalam daftar blacklist organisasi ini.\n");
            return true;
        default:
            return true;
    }
}

void isiDataContoh(SistemKeanggotaan& sistem) {
    sistem.tambahBenua({"ASIA", "Asia"});
    sistem.tambahBenua({"AMERIKA", "Amerika"});
    sistem.tambahBenua({"EROPA", "Eropa"});
    sistem.tambahBenua({"OSEANIA", "Oseania"});
    sistem.tambahBenua({"AFRIKA", "Afrika"});

    sistem.tambahNegara("ASIA", {"IDN", "Indonesia", 90});
    sistem.tambahNegara("ASIA", {"MYS", "Malaysia", 80});
    sistem.tambahNegara("ASIA", {"PHL", "Filipina", 75});
    sistem.tambahNegara("ASIA", {"SGP", "Singapura", 85});
    sistem.tambahNegara("ASIA", {"THA", "Thailand", 78});
    sistem.tambahNegara("ASIA", {"JPN", "Jepang", 95});
    sistem.tambahNegara("ASIA", {"IRN", "Iran", 65});
    sistem.tambahNegara("ASIA", {"IRQ", "Irak", 60});
    sistem.tambahNegara("ASIA", {"KWT", "Kuwait", 70});
    sistem.tambahNegara("ASIA", {"SAU", "Arab Saudi", 82});
    sistem.tambahNegara("ASIA", {"TLS", "Timor-Leste", 40});
    sistem.tambahNegara("ASIA", {"PRK", "Korea Utara", 20});

    sistem.tambahNegara("AMERIKA", {"CAN", "Kanada", 88});
    sistem.tambahNegara("AMERIKA", {"VEN", "Venezuela", 55});

    sistem.tambahNegara("EROPA", {"FRA", "Prancis", 92});
    sistem.tambahNegara("EROPA", {"DEU", "Jerman", 94});
    sistem.tambahNegara("EROPA", {"MCO", "Monako", 35});

    sistem.tambahNegara("OSEANIA", {"AUS", "Australia", 86});
    sistem.tambahNegara("AFRIKA", {"ZAF", "Afrika Selatan", 72});

    sistem.tambahOrganisasi("ASIA", {"ASEAN", "Perhimpunan Bangsa-Bangsa Asia Tenggara"});
    sistem.tambahAnggota("ASIA", "ASEAN", "IDN", 1967);
    sistem.tambahAnggota("ASIA", "ASEAN", "MYS", 1967);
    sistem.tambahAnggota("ASIA", "ASEAN", "PHL", 1967);
    sistem.tambahAnggota("ASIA", "ASEAN", "SGP", 1967);
    sistem.tambahAnggota("ASIA", "ASEAN", "THA", 1967);

    sistem.tambahOrganisasi("EROPA", {"UE", "Uni Eropa"});
    sistem.tambahAnggota("EROPA", "UE", "FRA", 1957);
    sistem.tambahAnggota("EROPA", "UE", "DEU", 1957);

    sistem.tambahOrganisasi("ASIA", {"PBB", "Perserikatan Bangsa-Bangsa"});
    sistem.tambahRujukanOrganisasi("AMERIKA", "PBB");
    sistem.tambahRujukanOrganisasi("EROPA", "PBB");
    sistem.tambahRujukanOrganisasi("OSEANIA", "PBB");
    sistem.tambahRujukanOrganisasi("AFRIKA", "PBB");
    sistem.tambahAnggota("ASIA", "PBB", "IDN", 1950);
    sistem.tambahAnggota("ASIA", "PBB", "MYS", 1957);
    sistem.tambahAnggota("ASIA", "PBB", "JPN", 1956);
    sistem.tambahAnggota("ASIA", "PBB", "CAN", 1945);
    sistem.tambahAnggota("ASIA", "PBB", "AUS", 1945);
    sistem.tambahAnggota("ASIA", "PBB", "FRA", 1945);
    sistem.tambahAnggota("ASIA", "PBB", "DEU", 1973);
    sistem.blacklistNegara("ASIA", "PBB", "PRK", "Contoh blacklist untuk simulasi");

    sistem.tambahOrganisasi("ASIA", {"OPEC", "Organisasi Negara-Negara Pengekspor Minyak"});
    sistem.tambahRujukanOrganisasi("AMERIKA", "OPEC");
    sistem.tambahAnggota("ASIA", "OPEC", "IRN", 1960);
    sistem.tambahAnggota("ASIA", "OPEC", "IRQ", 1960);
    sistem.tambahAnggota("ASIA", "OPEC", "KWT", 1960);
    sistem.tambahAnggota("ASIA", "OPEC", "SAU", 1960);
    sistem.tambahAnggota("AMERIKA", "OPEC", "VEN", 1960);

    sistem.tambahOrganisasi("AFRIKA", {"UA", "Uni Afrika"});
    sistem.tambahAnggota("AFRIKA", "UA", "ZAF", 2002);
}

bool prosesPilihan(SistemKeanggotaan& sistem, int pilihan, istream& in) {
    switch (pilihan) {
        case 0:
            return false;
        case 1:
        case 2:
        case 3:
        case 4:
            return menuBenua(sistem, pilihan, in);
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
        case 22:
        case 23:
            return menuOrganisasi(sistem, pilihan, in);
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
            return menuRelasi(sistem, pilihan, in);
        case 20:
            sistem.tampilkanSemua();
            return true;
        case 21:
            sistem.tampilkanNegaraTeraktif();
            return true;
        case 24:
            sistem.tampilkanOrganisasiGlobal();
            return true;
        default:
            cout << "Pilihan tidak tersedia.\n";
            return true;
    }
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc > 2 || (argc == 2 && string_view{argv[1]} != "--demo")) {
        cout << "Penggunaan: kenegaraan [--demo]\n";
        return 1;
    }

    SistemKeanggotaan sistem;
    cout << "Sistem Anggota Himpunan Kenegaraan\n";
    if (argc == 2) {
        isiDataContoh(sistem);
        cout << "Data demo dimuat.\n";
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
