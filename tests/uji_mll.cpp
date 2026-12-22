#include "sistem_keanggotaan.h"

#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

namespace {

void pastikan(bool kondisi, string pesan) {
    if (!kondisi) {
        throw runtime_error(pesan);
    }
}

void ujiOrganisasi(SistemKeanggotaan &sistem, ostringstream &output) {
    Organisasi hasil;
    pastikan(!cariOrganisasi(sistem, "PBB", hasil), "Cari organisasi pada list kosong");
    pastikan(!hapusOrganisasi(sistem, "PBB"), "Hapus organisasi pada list kosong");
    tampilkanOrganisasi(sistem);
    pastikan(output.str() == "Belum ada organisasi terdaftar.\n", "Tampilkan list kosong");

    pastikan(!tambahOrganisasi(sistem, {"", "PBB"}), "Tolak kode organisasi kosong");
    pastikan(tambahOrganisasi(sistem, {"ASEAN", "ASEAN"}), "Tambah organisasi pertama");
    pastikan(tambahOrganisasi(sistem, {"PBB", "Perserikatan Bangsa-Bangsa"}), "Tambah PBB");
    pastikan(!tambahOrganisasi(sistem, {"PBB", "Duplikat"}), "Tolak organisasi duplikat");
    pastikan(tambahOrganisasi(sistem, {"UA", "Uni Afrika"}), "Tambah Uni Afrika");
    pastikan(cariOrganisasi(sistem, "PBB", hasil) &&
                 hasil.namaOrganisasi == "Perserikatan Bangsa-Bangsa",
             "Cari organisasi langsung berdasarkan kode");

    pastikan(hapusOrganisasi(sistem, "PBB"), "Hapus organisasi tengah");
    pastikan(cariOrganisasi(sistem, "UA", hasil), "Organisasi setelah node tengah tetap terhubung");
    pastikan(hapusOrganisasi(sistem, "ASEAN"), "Hapus organisasi pertama");
    pastikan(hapusOrganisasi(sistem, "UA"), "Hapus organisasi terakhir");
    pastikan(!cariOrganisasi(sistem, "UA", hasil), "List organisasi kembali kosong");
}

void ujiNegaraDanRelasi(SistemKeanggotaan &sistem) {
    Negara negara;
    InfoRelasi relasi;

    pastikan(!cariNegara(sistem, "IDN", negara), "Cari negara pada list kosong");
    pastikan(!hapusNegara(sistem, "IDN"), "Hapus negara pada list kosong");
    pastikan(!tambahNegara(sistem, {"IDN", "Indonesia", -1}), "Tolak poin negatif");
    pastikan(tambahNegara(sistem, {"MCO", "Monako", 35}), "Tambah negara tanpa organisasi");
    pastikan(tambahNegara(sistem, {"IDN", "Indonesia", 90}), "Tambah Indonesia");
    pastikan(tambahNegara(sistem, {"ZAF", "Afrika Selatan", 72}), "Tambah Afrika Selatan");
    pastikan(!tambahNegara(sistem, {"IDN", "Duplikat", 50}), "Tolak negara duplikat");
    pastikan(cariNegara(sistem, "MCO", negara), "Negara tanpa relasi tetap dapat ditemukan");
    pastikan(tambahOrganisasi(sistem, {"ASEAN", "ASEAN"}), "Siapkan ASEAN");
    pastikan(tambahOrganisasi(sistem, {"PBB", "PBB"}), "Siapkan PBB");
    pastikan(tambahOrganisasi(sistem, {"UA", "Uni Afrika"}), "Siapkan Uni Afrika");
    pastikan(!tambahAnggota(sistem, "PBB", "XXX", 1950), "Tolak negara yang belum terdaftar");
    pastikan(!tambahAnggota(sistem, "PBB", "IDN", 0), "Tolak tahun yang tidak valid");
    pastikan(tambahAnggota(sistem, "ASEAN", "IDN", 1967), "Hubungkan IDN ke ASEAN");
    pastikan(tambahAnggota(sistem, "PBB", "IDN", 1950), "Hubungkan node negara yang sama ke PBB");
    pastikan(!tambahAnggota(sistem, "PBB", "IDN", 1950), "Tolak relasi ganda");
    pastikan(ubahPoinKontribusi(sistem, "IDN", 95), "Perbarui poin pada node negara");
    pastikan(cariAnggota(sistem, "ASEAN", "IDN", negara, relasi) && negara.poinKontribusi == 95 &&
                 relasi.tahunBergabung == 1967,
             "ASEAN membaca poin baru dan tahun pada relasinya");
    pastikan(cariAnggota(sistem, "PBB", "IDN", negara, relasi) && negara.poinKontribusi == 95 &&
                 relasi.tahunBergabung == 1950,
             "PBB membaca poin baru dan tahun pada relasinya");

    pastikan(tambahAnggota(sistem, "UA", "ZAF", 2002), "Hubungkan Afrika Selatan ke Uni Afrika");
    pastikan(hapusOrganisasi(sistem, "UA"), "Hapus organisasi yang punya anggota");
    pastikan(cariNegara(sistem, "ZAF", negara), "Hapus organisasi tidak menghapus negara");
    pastikan(blacklistNegara(sistem, "PBB", "IDN", "Simulasi"), "Blacklist khusus PBB");
    pastikan(cariAnggota(sistem, "ASEAN", "IDN", negara, relasi) && !relasi.diblacklist,
             "Blacklist PBB tidak mengubah status di ASEAN");
    pastikan(hapusNegara(sistem, "IDN"), "Hapus negara di tengah list");
    pastikan(!cariAnggota(sistem, "PBB", "IDN", negara, relasi), "Blacklist ke node terhapus bersih");
    pastikan(!cariAnggota(sistem, "ASEAN", "IDN", negara, relasi), "Relasi aktif ke node terhapus bersih");
    pastikan(cariNegara(sistem, "ZAF", negara), "Negara setelah node terhapus tetap terhubung");
    pastikan(hapusNegara(sistem, "MCO") && hapusNegara(sistem, "ZAF"), "Hapus node awal dan terakhir");
    pastikan(daftarNegaraTeraktif(sistem).empty(), "Ranking kosong setelah semua negara dihapus");
}

void ujiBlacklistDanSorting(SistemKeanggotaan &sistem) {
    Negara hasilNegara{};
    InfoRelasi hasilRelasi{};

    pastikan(tambahOrganisasi(sistem, {"ORG", "Organisasi Uji"}), "Siapkan organisasi uji");
    pastikan(tambahNegara(sistem, {"A", "Negara A", 50}), "Tambah A");
    pastikan(tambahNegara(sistem, {"B", "Negara B", 90}), "Tambah B");
    pastikan(tambahNegara(sistem, {"C", "Negara C", 70}), "Tambah C");

    pastikan(tambahAnggota(sistem, "ORG", "A", 2000), "A masuk sebagai anggota aktif");
    pastikan(blacklistNegara(sistem, "ORG", "A", "Pelanggaran aturan"), "Blacklist anggota aktif A");
    pastikan(!blacklistNegara(sistem, "ORG", "A", "Duplikat"), "Tolak blacklist ganda");
    pastikan(!tambahAnggota(sistem, "ORG", "A", 2024), "Negara yang diblacklist tidak bisa langsung jadi anggota");
    pastikan(!hapusAnggota(sistem, "ORG", "A"), "Hapus anggota tidak menghapus status blacklist");
    pastikan(cariAnggota(sistem, "ORG", "A", hasilNegara, hasilRelasi) && hasilRelasi.diblacklist &&
                 hasilRelasi.keterangan == "Pelanggaran aturan",
             "Status blacklist dan keterangan tersimpan");

    pastikan(blacklistNegara(sistem, "ORG", "C", "Sanksi langsung"), "Blacklist negara yang belum menjadi anggota");
    pastikan(cabutBlacklist(sistem, "ORG", "A"), "Cabut blacklist negara A");
    pastikan(tambahAnggota(sistem, "ORG", "A", 2025), "Setelah blacklist dicabut, A bisa bergabung kembali");

    vector<Negara> peringkat = daftarNegaraTeraktif(sistem);
    pastikan(peringkat.size() == 3, "Jumlah peringkat sesuai jumlah negara");
    pastikan(peringkat[0].kodeNegara == "B" && peringkat[1].kodeNegara == "C" &&
                 peringkat[2].kodeNegara == "A",
             "Sorting negara ter-aktif mengurutkan poin kontribusi descending");
}

}

int main() {
    SistemKeanggotaan sistem;
    ostringstream output;
    streambuf *bufferAsli = cout.rdbuf(output.rdbuf());

    try {
        ujiOrganisasi(sistem, output);
        bersihkanSistem(sistem);
        ujiNegaraDanRelasi(sistem);
        bersihkanSistem(sistem);
        ujiBlacklistDanSorting(sistem);
        bersihkanSistem(sistem);
    } catch (exception &error) {
        bersihkanSistem(sistem);
        cout.rdbuf(bufferAsli);
        cout << "GAGAL: " << error.what() << '\n';
        return 1;
    }

    cout.rdbuf(bufferAsli);
    cout << "LULUS: operasi organisasi\n";
    cout << "LULUS: keunikan negara dan relasi lintas organisasi\n";
    cout << "LULUS: blacklist negara dan sorting negara ter-aktif\n";
}
