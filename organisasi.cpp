#include "sistem_keanggotaan.h"

#include <iostream>

using std::cout;
using std::string;

AdrOrganisasi SistemKeanggotaan::cariElmOrganisasi(const ElmBenua& benua,
                                                  const string& kodeOrganisasi) {
    for (AdrOrganisasi organisasi = benua.organisasi.first;
         organisasi != nullptr; organisasi = organisasi->next) {
        if (organisasi->info.kodeOrganisasi == kodeOrganisasi) {
            return organisasi;
        }
    }
    return nullptr;
}

AdrOrganisasi SistemKeanggotaan::cariElmOrganisasi(const string& kodeBenua,
                                                  const string& kodeOrganisasi) const {
    const ElmBenua* benua = cariElmBenua(kodeBenua);
    if (benua == nullptr) {
        return nullptr;
    }
    return cariElmOrganisasi(*benua, kodeOrganisasi);
}

bool SistemKeanggotaan::tambahOrganisasi(const string& kodeBenua, const Organisasi& info) {
    AdrBenua benua = cariElmBenua(kodeBenua);
    if (benua == nullptr || info.kodeOrganisasi.empty() || info.namaOrganisasi.empty() ||
        cariElmOrganisasi(*benua, info.kodeOrganisasi) != nullptr) {
        return false;
    }

    AdrOrganisasi organisasiBaru = new ElmOrganisasi{info, nullptr, {}};
    if (benua->organisasi.first == nullptr) {
        benua->organisasi.first = organisasiBaru;
    } else {
        AdrOrganisasi terakhir = benua->organisasi.first;
        while (terakhir->next != nullptr) {
            terakhir = terakhir->next;
        }
        terakhir->next = organisasiBaru;
    }
    return true;
}

bool SistemKeanggotaan::hapusOrganisasi(const string& kodeBenua, const string& kodeOrganisasi) {
    AdrBenua benua = cariElmBenua(kodeBenua);
    if (benua == nullptr) {
        return false;
    }

    AdrOrganisasi sebelum = nullptr;
    AdrOrganisasi organisasi = benua->organisasi.first;
    while (organisasi != nullptr && organisasi->info.kodeOrganisasi != kodeOrganisasi) {
        sebelum = organisasi;
        organisasi = organisasi->next;
    }
    if (organisasi == nullptr) {
        return false;
    }

    if (sebelum == nullptr) {
        benua->organisasi.first = organisasi->next;
    } else {
        sebelum->next = organisasi->next;
    }
    bebaskanOrganisasi(organisasi);
    return true;
}

void SistemKeanggotaan::bebaskanOrganisasi(AdrOrganisasi organisasi) {
    // Organisasi memiliki node relasi. Node negara dimiliki oleh benua asal.
    while (organisasi->relasi.first != nullptr) {
        AdrRelasi relasi = organisasi->relasi.first;
        organisasi->relasi.first = relasi->next;
        delete relasi;
    }
    delete organisasi;
}

bool SistemKeanggotaan::cariOrganisasi(const string& kodeBenua, const string& kodeOrganisasi,
                                      Organisasi& hasil) const {
    const ElmOrganisasi* organisasi = cariElmOrganisasi(kodeBenua, kodeOrganisasi);
    if (organisasi == nullptr) {
        return false;
    }
    hasil = organisasi->info;
    return true;
}

bool SistemKeanggotaan::tampilkanOrganisasi(const string& kodeBenua) const {
    const ElmBenua* benua = cariElmBenua(kodeBenua);
    if (benua == nullptr) {
        return false;
    }
    if (benua->organisasi.first == nullptr) {
        cout << "  Belum ada organisasi di benua ini.\n";
        return true;
    }
    for (const ElmOrganisasi* organisasi = benua->organisasi.first;
         organisasi != nullptr; organisasi = organisasi->next) {
        cout << "  [" << organisasi->info.kodeOrganisasi << "] "
             << organisasi->info.namaOrganisasi << '\n';
    }
    return true;
}
