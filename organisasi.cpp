#include "sistem_keanggotaan.h"

#include <iostream>

using namespace std;

AdrOrganisasi SistemKeanggotaan::cariElmOrganisasi(const string &kodeOrganisasi) const {
    for (AdrOrganisasi org = organisasiList.first; org != nullptr; org = org->next) {
        if (org->info.kodeOrganisasi == kodeOrganisasi) {
            return org;
        }
    }
    return nullptr;
}

bool SistemKeanggotaan::tambahOrganisasi(const Organisasi &info) {
    if (info.kodeOrganisasi.empty() || info.namaOrganisasi.empty() ||
        cariElmOrganisasi(info.kodeOrganisasi) != nullptr) {
        return false;
    }

    AdrOrganisasi baru = new ElmOrganisasi{info, nullptr, {}};
    if (organisasiList.first == nullptr) {
        organisasiList.first = baru;
    } else {
        AdrOrganisasi terakhir = organisasiList.first;
        while (terakhir->next != nullptr) {
            terakhir = terakhir->next;
        }
        terakhir->next = baru;
    }
    return true;
}

bool SistemKeanggotaan::hapusOrganisasi(const string &kodeOrganisasi) {
    AdrOrganisasi sebelum = nullptr;
    AdrOrganisasi organisasi = organisasiList.first;
    while (organisasi != nullptr && organisasi->info.kodeOrganisasi != kodeOrganisasi) {
        sebelum = organisasi;
        organisasi = organisasi->next;
    }
    if (organisasi == nullptr) {
        return false;
    }
    if (sebelum == nullptr) {
        organisasiList.first = organisasi->next;
    } else {
        sebelum->next = organisasi->next;
    }
    bebaskanOrganisasi(organisasi);
    return true;
}

void SistemKeanggotaan::bebaskanOrganisasi(AdrOrganisasi organisasi) {
    while (organisasi->relasi.first != nullptr) {
        AdrRelasi relasi = organisasi->relasi.first;
        organisasi->relasi.first = relasi->next;
        delete relasi;
    }
    delete organisasi;
}

bool SistemKeanggotaan::cariOrganisasi(const string &kodeOrganisasi, Organisasi &hasil) const {
    const ElmOrganisasi *organisasi = cariElmOrganisasi(kodeOrganisasi);
    if (organisasi == nullptr) {
        return false;
    }
    hasil = organisasi->info;
    return true;
}

void SistemKeanggotaan::tampilkanOrganisasi() const {
    if (organisasiList.first == nullptr) {
        cout << "Belum ada organisasi terdaftar.\n";
    }
    for (const ElmOrganisasi *org = organisasiList.first; org != nullptr; org = org->next) {
        cout << '[' << org->info.kodeOrganisasi << "] " << org->info.namaOrganisasi << '\n';
    }
}
