#include "sistem_keanggotaan.h"

#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

namespace {

void pastikan(bool kondisi, const char *pesan) {
    if (!kondisi) {
        throw runtime_error(pesan);
    }
}

void ujiOrganisasi(ostringstream &output) {
    SistemKeanggotaan sistem;
    Organisasi hasil;
    pastikan(!sistem.cariOrganisasi("PBB", hasil), "Cari organisasi pada list kosong");
    pastikan(!sistem.hapusOrganisasi("PBB"), "Hapus organisasi pada list kosong");
    sistem.tampilkanOrganisasi();
    pastikan(output.str() == "Belum ada organisasi terdaftar.\n", "Tampilkan list kosong");

    pastikan(!sistem.tambahOrganisasi({"", "PBB"}), "Tolak kode organisasi kosong");
    pastikan(sistem.tambahOrganisasi({"ASEAN", "ASEAN"}), "Tambah organisasi pertama");
    pastikan(sistem.tambahOrganisasi({"PBB", "Perserikatan Bangsa-Bangsa"}), "Tambah PBB");
    pastikan(!sistem.tambahOrganisasi({"PBB", "Duplikat"}), "Tolak organisasi duplikat");
    pastikan(sistem.tambahOrganisasi({"UA", "Uni Afrika"}), "Tambah Uni Afrika");
    pastikan(sistem.cariOrganisasi("PBB", hasil) &&
                 hasil.namaOrganisasi == "Perserikatan Bangsa-Bangsa",
             "Cari organisasi langsung berdasarkan kode");

    pastikan(sistem.hapusOrganisasi("PBB"), "Hapus organisasi tengah");
    pastikan(sistem.cariOrganisasi("UA", hasil), "Organisasi setelah node tengah tetap terhubung");
    pastikan(sistem.hapusOrganisasi("ASEAN"), "Hapus organisasi pertama");
    pastikan(sistem.hapusOrganisasi("UA"), "Hapus organisasi terakhir");
    pastikan(!sistem.cariOrganisasi("UA", hasil), "List organisasi kembali kosong");
}

void ujiNegaraDanRelasi() {
    SistemKeanggotaan sistem;
    Negara negara;
    InfoRelasi relasi;

    pastikan(!sistem.cariNegara("IDN", negara), "Cari negara pada list kosong");
    pastikan(!sistem.hapusNegara("IDN"), "Hapus negara pada list kosong");
    pastikan(!sistem.tambahNegara({"IDN", "Indonesia", -1}), "Tolak poin negatif");
    pastikan(sistem.tambahNegara({"MCO", "Monako", 35}), "Tambah negara tanpa organisasi");
    pastikan(sistem.tambahNegara({"IDN", "Indonesia", 90}), "Tambah Indonesia");
    pastikan(sistem.tambahNegara({"ZAF", "Afrika Selatan", 72}), "Tambah Afrika Selatan");
    pastikan(!sistem.tambahNegara({"IDN", "Duplikat", 50}), "Tolak negara duplikat");
    pastikan(sistem.cariNegara("MCO", negara), "Negara tanpa relasi tetap dapat ditemukan");
    pastikan(sistem.tambahOrganisasi({"ASEAN", "ASEAN"}), "Siapkan ASEAN");
    pastikan(sistem.tambahOrganisasi({"PBB", "PBB"}), "Siapkan PBB");
    pastikan(sistem.tambahOrganisasi({"UA", "Uni Afrika"}), "Siapkan Uni Afrika");
    pastikan(!sistem.tambahAnggota("PBB", "XXX", 1950), "Tolak negara yang belum terdaftar");
    pastikan(!sistem.tambahAnggota("PBB", "IDN", 0), "Tolak tahun yang tidak valid");
    pastikan(sistem.tambahAnggota("ASEAN", "IDN", 1967), "Hubungkan IDN ke ASEAN");
    pastikan(sistem.tambahAnggota("PBB", "IDN", 1950), "Hubungkan node negara yang sama ke PBB");
    pastikan(!sistem.tambahAnggota("PBB", "IDN", 1950), "Tolak relasi ganda");
    pastikan(sistem.ubahPoinKontribusi("IDN", 95), "Perbarui poin pada node negara");
    pastikan(sistem.cariAnggota("ASEAN", "IDN", negara, relasi) && negara.poinKontribusi == 95 &&
                 relasi.tahunBergabung == 1967,
             "ASEAN membaca poin baru dan tahun pada relasinya");
    pastikan(sistem.cariAnggota("PBB", "IDN", negara, relasi) && negara.poinKontribusi == 95 &&
                 relasi.tahunBergabung == 1950,
             "PBB membaca poin baru dan tahun pada relasinya");

    pastikan(sistem.tambahAnggota("UA", "ZAF", 2002), "Hubungkan Afrika Selatan ke Uni Afrika");
    pastikan(sistem.hapusOrganisasi("UA"), "Hapus organisasi yang punya anggota");
    pastikan(sistem.cariNegara("ZAF", negara), "Hapus organisasi tidak menghapus negara");
    pastikan(sistem.blacklistNegara("PBB", "IDN", "Simulasi"), "Blacklist khusus PBB");
    pastikan(sistem.cariAnggota("ASEAN", "IDN", negara, relasi) && !relasi.diblacklist,
             "Blacklist PBB tidak mengubah status di ASEAN");
    pastikan(sistem.hapusNegara("IDN"), "Hapus negara di tengah list");
    pastikan(!sistem.cariAnggota("PBB", "IDN", negara, relasi), "Blacklist ke node terhapus bersih");
    pastikan(!sistem.cariAnggota("ASEAN", "IDN", negara, relasi),
             "Relasi aktif ke node terhapus bersih");
    pastikan(sistem.cariNegara("ZAF", negara), "Negara setelah node terhapus tetap terhubung");
    pastikan(sistem.hapusNegara("MCO") && sistem.hapusNegara("ZAF"), "Hapus node awal dan terakhir");
    pastikan(sistem.daftarNegaraTeraktif().empty(), "Ranking kosong setelah semua negara dihapus");
}

void ujiBlacklistDanSorting() {
    SistemKeanggotaan sistem;
    Negara hasilNegara{};
    InfoRelasi hasilRelasi{};

    pastikan(sistem.tambahOrganisasi({"ORG", "Organisasi Uji"}), "Siapkan organisasi uji");
    pastikan(sistem.tambahNegara({"A", "Negara A", 50}), "Tambah A");
    pastikan(sistem.tambahNegara({"B", "Negara B", 90}), "Tambah B");
    pastikan(sistem.tambahNegara({"C", "Negara C", 70}), "Tambah C");

    pastikan(sistem.tambahAnggota("ORG", "A", 2000), "A masuk sebagai anggota aktif");
    pastikan(sistem.blacklistNegara("ORG", "A", "Pelanggaran aturan"), "Blacklist anggota aktif A");
    pastikan(!sistem.blacklistNegara("ORG", "A", "Duplikat"), "Tolak blacklist ganda");
    pastikan(!sistem.tambahAnggota("ORG", "A", 2024),
             "Negara yang diblacklist tidak bisa langsung jadi anggota");
    pastikan(!sistem.hapusAnggota("ORG", "A"), "Hapus anggota tidak menghapus status blacklist");
    pastikan(sistem.cariAnggota("ORG", "A", hasilNegara, hasilRelasi) && hasilRelasi.diblacklist &&
                 hasilRelasi.keterangan == "Pelanggaran aturan",
             "Status blacklist dan keterangan tersimpan");

    pastikan(sistem.blacklistNegara("ORG", "C", "Sanksi langsung"),
             "Blacklist negara yang belum menjadi anggota");
    pastikan(sistem.cabutBlacklist("ORG", "A"), "Cabut blacklist negara A");
    pastikan(sistem.tambahAnggota("ORG", "A", 2025),
             "Setelah blacklist dicabut, A bisa bergabung kembali");

    const vector<Negara> peringkat = sistem.daftarNegaraTeraktif();
    pastikan(peringkat.size() == 3, "Jumlah peringkat sesuai jumlah negara");
    pastikan(peringkat[0].kodeNegara == "B" && peringkat[1].kodeNegara == "C" &&
                 peringkat[2].kodeNegara == "A",
             "Sorting negara ter-aktif mengurutkan poin kontribusi descending");
}

}

int main() {
    ostringstream output;
    streambuf *bufferAsli = cout.rdbuf(output.rdbuf());

    try {
        ujiOrganisasi(output);
        ujiNegaraDanRelasi();
        ujiBlacklistDanSorting();
    } catch (const exception &error) {
        cout.rdbuf(bufferAsli);
        cout << "GAGAL: " << error.what() << '\n';
        return 1;
    }

    cout.rdbuf(bufferAsli);
    cout << "LULUS: operasi organisasi\n";
    cout << "LULUS: keunikan negara dan relasi lintas organisasi\n";
    cout << "LULUS: blacklist negara dan sorting negara ter-aktif\n";
}
