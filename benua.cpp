#include "sistem_keanggotaan.h"

#include <iostream>

using std::cout;
using std::string;

SistemKeanggotaan::~SistemKeanggotaan() {
    while (benuaList.first != nullptr) {
        AdrBenua benua = benuaList.first;
        benuaList.first = benua->next;
        bebaskanBenua(benua);
    }
}

AdrBenua SistemKeanggotaan::cariElmBenua(const string& kodeBenua) const {
    for (AdrBenua benua = benuaList.first; benua != nullptr; benua = benua->next) {
        if (benua->info.kodeBenua == kodeBenua) {
            return benua;
        }
    }
    return nullptr;
}

bool SistemKeanggotaan::tambahBenua(const Benua& info) {
    if (info.kodeBenua.empty() || info.namaBenua.empty() ||
        cariElmBenua(info.kodeBenua) != nullptr) {
        return false;
    }

    AdrBenua benuaBaru = new ElmBenua{info, nullptr, {}, {}};
    if (benuaList.first == nullptr) {
        benuaList.first = benuaBaru;
    } else {
        AdrBenua terakhir = benuaList.first;
        while (terakhir->next != nullptr) {
            terakhir = terakhir->next;
        }
        terakhir->next = benuaBaru;
    }
    return true;
}

bool SistemKeanggotaan::hapusBenua(const string& kodeBenua) {
    AdrBenua sebelum = nullptr;
    AdrBenua benua = benuaList.first;
    while (benua != nullptr && benua->info.kodeBenua != kodeBenua) {
        sebelum = benua;
        benua = benua->next;
    }
    if (benua == nullptr) {
        return false;
    }

    if (sebelum == nullptr) {
        benuaList.first = benua->next;
    } else {
        sebelum->next = benua->next;
    }

    // Organisasi di benua lain bisa menunjuk negara dari benua yang dihapus.
    for (AdrNegara negara = benua->negara.first; negara != nullptr; negara = negara->next) {
        hapusRelasiKeNegara(negara);
    }
    bebaskanBenua(benua);
    return true;
}

void SistemKeanggotaan::bebaskanBenua(AdrBenua benua) {
    while (benua->organisasi.first != nullptr) {
        AdrOrganisasi organisasi = benua->organisasi.first;
        benua->organisasi.first = organisasi->next;
        bebaskanOrganisasi(organisasi);
    }
    while (benua->negara.first != nullptr) {
        AdrNegara negara = benua->negara.first;
        benua->negara.first = negara->next;
        delete negara;
    }
    delete benua;
}

bool SistemKeanggotaan::cariBenua(const string& kodeBenua, Benua& hasil) const {
    const ElmBenua* benua = cariElmBenua(kodeBenua);
    if (benua == nullptr) {
        return false;
    }
    hasil = benua->info;
    return true;
}

void SistemKeanggotaan::tampilkanBenua() const {
    if (benuaList.first == nullptr) {
        cout << "Belum ada benua.\n";
        return;
    }
    for (const ElmBenua* benua = benuaList.first; benua != nullptr; benua = benua->next) {
        cout << '[' << benua->info.kodeBenua << "] " << benua->info.namaBenua << '\n';
    }
}

void SistemKeanggotaan::tampilkanSemua() const {
    if (benuaList.first == nullptr) {
        tampilkanBenua();
        return;
    }

    for (const ElmBenua* benua = benuaList.first; benua != nullptr; benua = benua->next) {
        cout << '[' << benua->info.kodeBenua << "] " << benua->info.namaBenua << '\n';
        cout << "  Daftar negara (anggota benua):\n";
        cetakNegara(*benua);

        cout << "  Daftar organisasi:\n";
        if (benua->organisasi.first == nullptr) {
            cout << "    Belum ada organisasi.\n";
        }
        for (const ElmOrganisasi* organisasi = benua->organisasi.first;
             organisasi != nullptr; organisasi = organisasi->next) {
            cout << "    [" << organisasi->info.kodeOrganisasi << "] "
                 << organisasi->info.namaOrganisasi << '\n';
            cetakAnggota(*organisasi);
        }
    }
}
