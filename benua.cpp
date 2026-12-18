#include "sistem_keanggotaan.h"

#include <iostream>

using std::cout;
using std::string;

SistemKeanggotaan::~SistemKeanggotaan() {
    while (organisasiList.first != nullptr) {
        AdrOrganisasi organisasi = organisasiList.first;
        organisasiList.first = organisasi->next;
        bebaskanOrganisasi(organisasi);
    }
    while (negaraList.first != nullptr) {
        AdrNegara negara = negaraList.first;
        negaraList.first = negara->next;
        delete negara;
    }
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

    AdrBenua benuaBaru = new ElmBenua{info, nullptr, {}};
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

    AdrNegara sebelumNegara = nullptr;
    AdrNegara negara = negaraList.first;
    while (negara != nullptr) {
        AdrNegara berikut = negara->next;
        if (negara->benuaAsal == benua) {
            hapusRelasiKeNegara(negara);
            if (sebelumNegara == nullptr) {
                negaraList.first = berikut;
            } else {
                sebelumNegara->next = berikut;
            }
            delete negara;
        } else {
            sebelumNegara = negara;
        }
        negara = berikut;
    }
    bebaskanBenua(benua);
    return true;
}

void SistemKeanggotaan::bebaskanBenua(AdrBenua benua) {
    while (benua->rujukanOrg.first != nullptr) {
        AdrRujukanOrg rujukan = benua->rujukanOrg.first;
        benua->rujukanOrg.first = rujukan->next;
        delete rujukan;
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
    }

    for (const ElmBenua* benua = benuaList.first; benua != nullptr; benua = benua->next) {
        cout << '[' << benua->info.kodeBenua << "] " << benua->info.namaBenua << '\n';
        cout << "  Daftar negara (anggota benua):\n";
        cetakNegara(*benua);

        cout << "  Daftar organisasi:\n";
        if (benua->rujukanOrg.first == nullptr) {
            cout << "    Belum ada rujukan organisasi.\n";
        }
        for (const OrganizationRefNode* rujukan = benua->rujukanOrg.first;
             rujukan != nullptr; rujukan = rujukan->next) {
            const ElmOrganisasi* organisasi = rujukan->organisasi;
            cout << "    [" << organisasi->info.kodeOrganisasi << "] "
                 << organisasi->info.namaOrganisasi << '\n';
            cetakAnggota(*organisasi);
        }
    }
    cout << "\nDaftar organisasi master:\n";
    tampilkanOrganisasiGlobal();
}
