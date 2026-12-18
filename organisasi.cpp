#include "sistem_keanggotaan.h"

#include <iostream>
#include <memory>

using std::cout;
using std::string;
using std::unique_ptr;

AdrOrganisasi SistemKeanggotaan::cariElmOrganisasiGlobal(const string& kodeOrganisasi) const {
    for (AdrOrganisasi org = organisasiList.first; org != nullptr; org = org->next) {
        if (org->info.kodeOrganisasi == kodeOrganisasi) {
            return org;
        }
    }
    return nullptr;
}

AdrOrganisasi SistemKeanggotaan::cariElmOrganisasi(const ElmBenua& benua,
                                                   const string& kodeOrganisasi) {
    for (AdrRujukanOrg r = benua.rujukanOrg.first; r != nullptr; r = r->next) {
        if (r->organisasi->info.kodeOrganisasi == kodeOrganisasi) {
            return r->organisasi;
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

void SistemKeanggotaan::sambungkanRujukan(ElmBenua& benua, AdrOrganisasi organisasi) {
    AdrRujukanOrg rujukanBaru = new OrganizationRefNode{organisasi, nullptr};
    if (benua.rujukanOrg.first == nullptr) {
        benua.rujukanOrg.first = rujukanBaru;
        return;
    }
    AdrRujukanOrg terakhir = benua.rujukanOrg.first;
    while (terakhir->next != nullptr) {
        terakhir = terakhir->next;
    }
    terakhir->next = rujukanBaru;
}

bool SistemKeanggotaan::lepasRujukan(ElmBenua& benua, const ElmOrganisasi* organisasi) {
    AdrRujukanOrg sebelum = nullptr;
    AdrRujukanOrg rujukan = benua.rujukanOrg.first;
    while (rujukan != nullptr && rujukan->organisasi != organisasi) {
        sebelum = rujukan;
        rujukan = rujukan->next;
    }
    if (rujukan == nullptr) {
        return false;
    }
    if (sebelum == nullptr) {
        benua.rujukanOrg.first = rujukan->next;
    } else {
        sebelum->next = rujukan->next;
    }
    delete rujukan;
    return true;
}

bool SistemKeanggotaan::tambahOrganisasi(const string& kodeBenua, const Organisasi& info) {
    AdrBenua benua = cariElmBenua(kodeBenua);
    if (benua == nullptr || info.kodeOrganisasi.empty() || info.namaOrganisasi.empty() ||
        cariElmOrganisasiGlobal(info.kodeOrganisasi) != nullptr) {
        return false;
    }

    unique_ptr<ElmOrganisasi> baru(new ElmOrganisasi{info, nullptr, {}});
    sambungkanRujukan(*benua, baru.get());
    if (organisasiList.first == nullptr) {
        organisasiList.first = baru.release();
    } else {
        AdrOrganisasi terakhir = organisasiList.first;
        while (terakhir->next != nullptr) {
            terakhir = terakhir->next;
        }
        terakhir->next = baru.release();
    }
    return true;
}

bool SistemKeanggotaan::tambahRujukanOrganisasi(const string& kodeBenua,
                                               const string& kodeOrganisasi) {
    AdrBenua benua = cariElmBenua(kodeBenua);
    AdrOrganisasi organisasi = cariElmOrganisasiGlobal(kodeOrganisasi);
    if (benua == nullptr || organisasi == nullptr ||
        cariElmOrganisasi(*benua, kodeOrganisasi) != nullptr) {
        return false;
    }
    sambungkanRujukan(*benua, organisasi);
    return true;
}

bool SistemKeanggotaan::hapusRujukanOrganisasi(const string& kodeBenua,
                                              const string& kodeOrganisasi) {
    AdrBenua benua = cariElmBenua(kodeBenua);
    const ElmOrganisasi* organisasi = cariElmOrganisasiGlobal(kodeOrganisasi);
    return benua != nullptr && organisasi != nullptr && lepasRujukan(*benua, organisasi);
}

bool SistemKeanggotaan::hapusOrganisasi(const string& kodeOrganisasi) {
    AdrOrganisasi sebelum = nullptr;
    AdrOrganisasi organisasi = organisasiList.first;
    while (organisasi != nullptr && organisasi->info.kodeOrganisasi != kodeOrganisasi) {
        sebelum = organisasi;
        organisasi = organisasi->next;
    }
    if (organisasi == nullptr) {
        return false;
    }
    for (AdrBenua benua = benuaList.first; benua != nullptr; benua = benua->next) {
        lepasRujukan(*benua, organisasi);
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
    if (benua->rujukanOrg.first == nullptr) {
        cout << "  Belum ada rujukan organisasi di benua ini.\n";
    }
    for (const OrganizationRefNode* r = benua->rujukanOrg.first; r != nullptr; r = r->next) {
        const Organisasi& info = r->organisasi->info;
        cout << "  [" << info.kodeOrganisasi << "] " << info.namaOrganisasi << '\n';
    }
    return true;
}

void SistemKeanggotaan::tampilkanOrganisasiGlobal() const {
    if (organisasiList.first == nullptr) {
        cout << "Belum ada organisasi terdaftar.\n";
    }
    for (const ElmOrganisasi* org = organisasiList.first; org != nullptr; org = org->next) {
        cout << '[' << org->info.kodeOrganisasi << "] " << org->info.namaOrganisasi << '\n';
    }
}
