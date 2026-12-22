#include "sistem_keanggotaan.h"

#include <iostream>

using namespace std;

AdrOrganisasi cariElmOrganisasi(SistemKeanggotaan &sistem, string kodeOrganisasi) {
    for (AdrOrganisasi org = sistem.organisasiList.first; org != nullptr; org = org->next) {
        if (org->info.kodeOrganisasi == kodeOrganisasi) {
            return org;
        }
    }
    return nullptr;
}

bool tambahOrganisasi(SistemKeanggotaan &sistem, Organisasi info) {
    if (info.kodeOrganisasi.empty() || info.namaOrganisasi.empty() ||
        cariElmOrganisasi(sistem, info.kodeOrganisasi) != nullptr) {
        return false;
    }

    AdrOrganisasi baru = new ElmOrganisasi{info, nullptr, {}};
    if (sistem.organisasiList.first == nullptr) {
        sistem.organisasiList.first = baru;
    } else {
        AdrOrganisasi terakhir = sistem.organisasiList.first;
        while (terakhir->next != nullptr) {
            terakhir = terakhir->next;
        }
        terakhir->next = baru;
    }
    return true;
}

bool hapusOrganisasi(SistemKeanggotaan &sistem, string kodeOrganisasi) {
    AdrOrganisasi sebelum = nullptr;
    AdrOrganisasi organisasi = sistem.organisasiList.first;
    while (organisasi != nullptr && organisasi->info.kodeOrganisasi != kodeOrganisasi) {
        sebelum = organisasi;
        organisasi = organisasi->next;
    }
    if (organisasi == nullptr) {
        return false;
    }
    if (sebelum == nullptr) {
        sistem.organisasiList.first = organisasi->next;
    } else {
        sebelum->next = organisasi->next;
    }
    bebaskanOrganisasi(organisasi);
    return true;
}

void bebaskanOrganisasi(AdrOrganisasi organisasi) {
    while (organisasi->relasi.first != nullptr) {
        AdrRelasi relasi = organisasi->relasi.first;
        organisasi->relasi.first = relasi->next;
        delete relasi;
    }
    delete organisasi;
}

bool cariOrganisasi(SistemKeanggotaan &sistem, string kodeOrganisasi, Organisasi &hasil) {
    ElmOrganisasi *organisasi = cariElmOrganisasi(sistem, kodeOrganisasi);
    if (organisasi == nullptr) {
        return false;
    }
    hasil = organisasi->info;
    return true;
}

void tampilkanOrganisasi(SistemKeanggotaan &sistem) {
    if (sistem.organisasiList.first == nullptr) {
        cout << "Belum ada organisasi terdaftar.\n";
    }
    for (ElmOrganisasi *org = sistem.organisasiList.first; org != nullptr; org = org->next) {
        cout << '[' << org->info.kodeOrganisasi << "] " << org->info.namaOrganisasi << '\n';
    }
}
