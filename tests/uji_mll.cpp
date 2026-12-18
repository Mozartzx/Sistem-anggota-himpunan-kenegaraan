#include "sistem_keanggotaan.h"

#include <iostream>
#include <sstream>
#include <stdexcept>

using std::cout;
using std::exception;
using std::ostringstream;
using std::runtime_error;
using std::streambuf;
using std::vector;

namespace {

void pastikan(bool kondisi, const char* pesan) {
    if (!kondisi) {
        throw runtime_error(pesan);
    }
}

void ujiBenuaDanOrganisasi(ostringstream& output) {
    SistemKeanggotaan sistem;
    Benua hasilBenua;
    Organisasi hasilOrg;

    pastikan(!sistem.cariBenua("ASIA", hasilBenua),
             "Pencarian benua pada list kosong");
    pastikan(!sistem.hapusBenua("ASIA"), "Penghapusan benua pada list kosong");
    sistem.tampilkanBenua();
    pastikan(output.str() == "Belum ada benua.\n", "Cetak list benua kosong");

    pastikan(!sistem.tambahBenua({"", "Asia"}), "Tolak kode benua kosong");
    pastikan(sistem.tambahBenua({"ASIA", "Asia"}), "Tambah benua pertama");
    pastikan(!sistem.tambahBenua({"ASIA", "Duplikat"}),
             "Tolak kode benua duplikat");
    pastikan(sistem.tambahBenua({"EROPA", "Eropa"}), "Tambah benua kedua");
    pastikan(sistem.tambahBenua({"GLOBAL", "Lintas Benua"}),
             "Tambah benua ketiga");

    pastikan(sistem.cariBenua("ASIA", hasilBenua) &&
                 hasilBenua.namaBenua == "Asia",
             "Temukan benua Asia");

    output.str("");
    sistem.tampilkanBenua();
    pastikan(output.str() ==
                 "[ASIA] Asia\n[EROPA] Eropa\n[GLOBAL] Lintas Benua\n",
             "Traversal benua sesuai urutan penambahan");

    pastikan(!sistem.tambahOrganisasi("TIDAK_ADA", {"ORG", "Org"}),
             "Tolak organisasi di benua yang tidak ada");
    pastikan(sistem.tambahOrganisasi("ASIA", {"ORG1", "Org 1"}),
             "Tambah organisasi pertama");
    pastikan(!sistem.tambahOrganisasi("ASIA", {"ORG1", "Duplikat"}),
             "Tolak kode organisasi duplikat di benua yang sama");
    pastikan(sistem.tambahOrganisasi("ASIA", {"ORG2", "Org 2"}),
             "Tambah organisasi kedua");
    pastikan(sistem.tambahOrganisasi("ASIA", {"ORG3", "Org 3"}),
             "Tambah organisasi ketiga");

    pastikan(sistem.cariOrganisasi("ASIA", "ORG2", hasilOrg) &&
                 hasilOrg.namaOrganisasi == "Org 2",
             "Cari organisasi mengikuti benua -> organisasi");
    pastikan(sistem.hapusOrganisasi("ORG2"), "Hapus organisasi tengah");
    pastikan(!sistem.cariOrganisasi("ASIA", "ORG2", hasilOrg),
             "Organisasi yang dihapus tidak ditemukan");
    pastikan(sistem.hapusOrganisasi("ORG1"), "Hapus organisasi kepala");
    pastikan(sistem.hapusOrganisasi("ORG3"), "Hapus organisasi tersisa");

    pastikan(sistem.hapusBenua("EROPA"), "Hapus benua tengah");
    pastikan(sistem.hapusBenua("ASIA"), "Hapus benua kepala");
    pastikan(sistem.hapusBenua("GLOBAL"), "Hapus benua tersisa");

    output.str("");
    sistem.tampilkanSemua();
    pastikan(output.str().find("Belum ada benua.\n") == 0, "List benua kembali kosong");
}

void ujiNegaraDanRelasi(ostringstream& output) {
    SistemKeanggotaan sistem;
    Negara hasilNegara{};
    Benua asalBenua{};
    InfoRelasi hasilRelasi{};

    pastikan(sistem.tambahBenua({"ASIA", "Asia"}), "Siapkan benua Asia");
    pastikan(sistem.tambahBenua({"GLOBAL", "Lintas Benua"}),
             "Siapkan benua Global");

    pastikan(!sistem.tambahNegara("ASIA", {"IDN", "Indonesia", -1}),
             "Tolak poin kontribusi negatif");
    pastikan(sistem.tambahNegara("ASIA", {"IDN", "Indonesia", 80}),
             "Tambah negara Indonesia satu kali");
    pastikan(!sistem.tambahNegara("GLOBAL", {"IDN", "Indonesia Duplikat", 50}),
             "Tolak penulisan negara duplikat meski di benua lain");
    pastikan(sistem.tambahNegara("ASIA", {"TLS", "Timor-Leste", 40}),
             "Negara tanpa organisasi tetap berdiri sebagai anggota benua");

    pastikan(sistem.cariNegara("ASIA", "TLS", hasilNegara) &&
                 hasilNegara.namaNegara == "Timor-Leste",
             "Negara mandiri ditemukan di benuanya");

    pastikan(sistem.tambahOrganisasi("ASIA", {"ASEAN", "ASEAN"}),
             "Tambah ASEAN di Asia");
    pastikan(sistem.tambahOrganisasi("GLOBAL", {"PBB", "PBB"}),
             "Tambah PBB di Global");

    pastikan(!sistem.tambahAnggota("ASIA", "ASEAN", "IDN", 0),
             "Tolak tahun bergabung nol");
    pastikan(!sistem.tambahAnggota("ASIA", "ASEAN", "XXX", 1967),
             "Tolak negara yang belum terdaftar di benua mana pun");
    pastikan(sistem.tambahAnggota("ASIA", "ASEAN", "IDN", 1967),
             "Tambahkan IDN ke ASEAN lewat relasi");
    pastikan(!sistem.tambahAnggota("ASIA", "ASEAN", "IDN", 1967),
             "Tolak duplikasi anggota di organisasi yang sama");
    pastikan(sistem.tambahAnggota("GLOBAL", "PBB", "IDN", 1950),
             "Hubungkan node IDN yang sama ke PBB tanpa duplikasi data negara");

    pastikan(sistem.ubahPoinKontribusi("ASIA", "IDN", 95),
             "Perbarui poin kontribusi pada satu node negara");
    pastikan(sistem.cariAnggota("GLOBAL", "PBB", "IDN", hasilNegara,
                                hasilRelasi) &&
                 hasilNegara.poinKontribusi == 95 &&
                 hasilRelasi.tahunBergabung == 1950,
             "Perubahan poin otomatis terlihat lewat relasi organisasi lain");

    pastikan(sistem.cariNegaraGlobal("IDN", hasilNegara, asalBenua) &&
                 asalBenua.kodeBenua == "ASIA",
             "Pencarian global menemukan asal benua");

    output.str("");
    pastikan(sistem.tampilkanAnggota("ASIA", "ASEAN"),
             "Tampilkan anggota ASEAN");

    pastikan(sistem.hapusNegara("ASIA", "IDN"),
             "Hapus negara juga membersihkan seluruh relasinya");
    pastikan(!sistem.cariAnggota("GLOBAL", "PBB", "IDN", hasilNegara,
                                 hasilRelasi),
             "Relasi di PBB ikut terhapus saat negara dihapus");
    pastikan(sistem.cariNegara("ASIA", "TLS", hasilNegara),
             "Negara lain di benua tetap utuh");

    pastikan(sistem.tambahNegara("ASIA", {"SGP", "Singapura", 70}),
             "Tambah Singapura untuk uji hapus benua lintas relasi");
    pastikan(sistem.tambahAnggota("GLOBAL", "PBB", "SGP", 1965),
             "Hubungkan SGP dari Asia ke PBB di Global");
    pastikan(sistem.hapusBenua("ASIA"),
             "Hapus benua Asia membersihkan relasi dari benua lain");
    pastikan(!sistem.cariAnggota("GLOBAL", "PBB", "SGP", hasilNegara,
                                 hasilRelasi),
             "Relasi di PBB ke negara dari benua terhapus ikut dibersihkan");
}

void ujiOrganisasiBersama(ostringstream& output) {
    SistemKeanggotaan sistem;
    Organisasi org;
    Negara negara;
    InfoRelasi relasi;

    pastikan(sistem.tambahBenua({"ASIA", "Asia"}), "Siapkan Asia");
    pastikan(sistem.tambahBenua({"EROPA", "Eropa"}), "Siapkan Eropa");
    pastikan(sistem.tambahBenua({"AFRIKA", "Afrika"}), "Siapkan Afrika");
    pastikan(sistem.tambahNegara("ASIA", {"IDN", "Indonesia", 90}), "Siapkan Indonesia");
    pastikan(sistem.tambahNegara("AFRIKA", {"ZAF", "Afrika Selatan", 72}), "Siapkan Afrika Selatan");
    pastikan(!sistem.hapusNegara("EROPA", "IDN"), "Tolak hapus negara dari benua yang salah");
    pastikan(sistem.tambahOrganisasi("ASIA", {"PBB", "PBB"}), "Buat satu PBB");
    pastikan(!sistem.tambahOrganisasi("EROPA", {"PBB", "Duplikat"}),
             "Kode organisasi unik lintas benua");
    pastikan(!sistem.cariOrganisasi("EROPA", "PBB", org), "Pencarian terikat rujukan benua");
    pastikan(sistem.tambahRujukanOrganisasi("EROPA", "PBB"), "Eropa merujuk ke PBB");
    pastikan(!sistem.tambahRujukanOrganisasi("EROPA", "PBB"), "Tolak rujukan duplikat");
    pastikan(sistem.tambahRujukanOrganisasi("AFRIKA", "PBB"), "Afrika merujuk ke PBB");
    pastikan(!sistem.tambahRujukanOrganisasi("AFRIKA", "XXX"), "Tolak rujukan tanpa master");

    output.str("");
    sistem.tampilkanOrganisasiGlobal();
    pastikan(output.str() == "[PBB] PBB\n", "Daftar master hanya memuat satu PBB");

    pastikan(sistem.tambahAnggota("ASIA", "PBB", "IDN", 1950), "Tambah anggota lewat Asia");
    pastikan(sistem.cariAnggota("EROPA", "PBB", "IDN", negara, relasi) &&
                 relasi.tahunBergabung == 1950, "Rujukan lain melihat relasi yang sama");
    pastikan(sistem.blacklistNegara("EROPA", "PBB", "IDN", "Simulasi"), "Blacklist lewat Eropa");
    pastikan(sistem.cariAnggota("ASIA", "PBB", "IDN", negara, relasi) && relasi.diblacklist,
             "Blacklist PBB berlaku di semua jalur pencarian PBB");
    pastikan(sistem.tambahAnggota("AFRIKA", "PBB", "ZAF", 1945), "Tambah anggota dari Afrika");

    pastikan(sistem.hapusRujukanOrganisasi("EROPA", "PBB"), "Lepas satu rujukan");
    pastikan(!sistem.cariOrganisasi("EROPA", "PBB", org), "PBB tidak tampil lewat Eropa");
    pastikan(sistem.cariAnggota("ASIA", "PBB", "IDN", negara, relasi) && relasi.diblacklist,
             "Lepas rujukan tidak mengubah relasi PBB");

    pastikan(sistem.hapusBenua("ASIA"), "Hapus benua asal Indonesia");
    pastikan(!sistem.cariAnggota("AFRIKA", "PBB", "IDN", negara, relasi),
             "Blacklisted IDN dibersihkan sebelum data negara dihapus");
    pastikan(sistem.cariAnggota("AFRIKA", "PBB", "ZAF", negara, relasi),
             "PBB dan anggota dari benua lain tetap ada");

    pastikan(sistem.hapusRujukanOrganisasi("AFRIKA", "PBB"), "Lepas rujukan terakhir");
    output.str("");
    sistem.tampilkanOrganisasiGlobal();
    pastikan(output.str() == "[PBB] PBB\n", "Master tetap ada tanpa rujukan");
    pastikan(sistem.tambahRujukanOrganisasi("AFRIKA", "PBB"), "Master dapat dirujuk lagi");
    pastikan(sistem.tambahRujukanOrganisasi("EROPA", "PBB"), "Siapkan rujukan kedua");
    pastikan(sistem.hapusOrganisasi("PBB"), "Hapus organisasi master");
    pastikan(!sistem.cariOrganisasi("AFRIKA", "PBB", org) &&
                 !sistem.cariOrganisasi("EROPA", "PBB", org), "Semua rujukan dibersihkan");
    pastikan(sistem.cariNegara("AFRIKA", "ZAF", negara), "Negara master masih tersimpan");
}

void ujiBlacklistDanSorting() {
    SistemKeanggotaan sistem;
    Negara hasilNegara{};
    InfoRelasi hasilRelasi{};

    pastikan(sistem.tambahBenua({"ASIA", "Asia"}), "Siapkan benua Asia");
    pastikan(sistem.tambahOrganisasi("ASIA", {"ORG", "Organisasi Uji"}),
             "Siapkan organisasi uji");
    pastikan(sistem.tambahNegara("ASIA", {"A", "Negara A", 50}), "Tambah A");
    pastikan(sistem.tambahNegara("ASIA", {"B", "Negara B", 90}), "Tambah B");
    pastikan(sistem.tambahNegara("ASIA", {"C", "Negara C", 70}), "Tambah C");

    pastikan(sistem.tambahAnggota("ASIA", "ORG", "A", 2000),
             "A masuk sebagai anggota aktif");
    pastikan(sistem.blacklistNegara("ASIA", "ORG", "A", "Pelanggaran aturan"),
             "Blacklist anggota aktif A");
    pastikan(!sistem.blacklistNegara("ASIA", "ORG", "A", "Duplikat"),
             "Tolak blacklist ganda");
    pastikan(!sistem.tambahAnggota("ASIA", "ORG", "A", 2024),
             "Negara yang diblacklist tidak bisa langsung jadi anggota");
    pastikan(!sistem.hapusAnggota("ASIA", "ORG", "A"),
             "Hapus anggota tidak menghapus status blacklist");
    pastikan(sistem.cariAnggota("ASIA", "ORG", "A", hasilNegara, hasilRelasi) &&
                 hasilRelasi.diblacklist &&
                 hasilRelasi.keterangan == "Pelanggaran aturan",
             "Status blacklist dan keterangan tersimpan");

    pastikan(sistem.blacklistNegara("ASIA", "ORG", "C", "Sanksi langsung"),
             "Blacklist negara yang belum menjadi anggota");
    pastikan(sistem.cabutBlacklist("ASIA", "ORG", "A"),
             "Cabut blacklist negara A");
    pastikan(sistem.tambahAnggota("ASIA", "ORG", "A", 2025),
             "Setelah blacklist dicabut, A bisa bergabung kembali");

    const vector<PeringkatNegara> peringkat = sistem.daftarNegaraTeraktif();
    pastikan(peringkat.size() == 3, "Jumlah peringkat sesuai jumlah negara");
    pastikan(peringkat[0].negara.kodeNegara == "B" &&
                 peringkat[1].negara.kodeNegara == "C" &&
                 peringkat[2].negara.kodeNegara == "A",
             "Sorting negara ter-aktif mengurutkan poin kontribusi descending");
}

}

int main() {
    ostringstream output;
    streambuf* bufferAsli = cout.rdbuf(output.rdbuf());

    try {
        ujiBenuaDanOrganisasi(output);
        output.str("");
        ujiNegaraDanRelasi(output);
        output.str("");
        output.str("");
        ujiOrganisasiBersama(output);
        ujiBlacklistDanSorting();
    } catch (const exception& error) {
        cout.rdbuf(bufferAsli);
        cout << "GAGAL: " << error.what() << '\n';
        return 1;
    }

    cout.rdbuf(bufferAsli);
    cout << "LULUS: operasi benua dan organisasi\n";
    cout << "LULUS: keunikan negara dan relasi lintas organisasi\n";
    cout << "LULUS: organisasi master dan rujukan lintas benua\n";
    cout << "LULUS: blacklist negara dan sorting negara ter-aktif\n";
}
