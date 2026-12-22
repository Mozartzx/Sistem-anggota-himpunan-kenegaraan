#include "sistem_keanggotaan.h"

#include <iostream>

using namespace std;

void bersihkanSistem(SistemKeanggotaan &sistem) {
    while (sistem.organisasiList.first != nullptr) {
        AdrOrganisasi organisasi = sistem.organisasiList.first;
        sistem.organisasiList.first = organisasi->next;
        bebaskanOrganisasi(organisasi);
    }
    while (sistem.negaraList.first != nullptr) {
        AdrNegara negara = sistem.negaraList.first;
        sistem.negaraList.first = negara->next;
        delete negara;
    }
}

static AdrRelasi cariElmRelasi(ElmOrganisasi &organisasi, string kodeNegara) {
    for (AdrRelasi relasi = organisasi.relasi.first; relasi != nullptr; relasi = relasi->next) {
        if (relasi->negara->info.kodeNegara == kodeNegara) {
            return relasi;
        }
    }
    return nullptr;
}

static void tambahRelasi(ElmOrganisasi &organisasi, AdrNegara negara, InfoRelasi info) {
    AdrRelasi relasiBaru = new ElmRelasi{negara, info, nullptr};
    if (organisasi.relasi.first == nullptr) {
        organisasi.relasi.first = relasiBaru;
    } else {
        AdrRelasi terakhir = organisasi.relasi.first;
        while (terakhir->next != nullptr) {
            terakhir = terakhir->next;
        }
        terakhir->next = relasiBaru;
    }
}

static void hapusRelasi(ElmOrganisasi &organisasi, ElmNegara *negara) {
    AdrRelasi sebelum = nullptr;
    AdrRelasi relasi = organisasi.relasi.first;
    while (relasi != nullptr && relasi->negara != negara) {
        sebelum = relasi;
        relasi = relasi->next;
    }
    if (relasi == nullptr) {
        return;
    }

    if (sebelum == nullptr) {
        organisasi.relasi.first = relasi->next;
    } else {
        sebelum->next = relasi->next;
    }
    delete relasi;
}

void hapusRelasiKeNegara(SistemKeanggotaan &sistem, ElmNegara *negara) {
    for (AdrOrganisasi organisasi = sistem.organisasiList.first; organisasi != nullptr; organisasi = organisasi->next) {
        hapusRelasi(*organisasi, negara);
    }
}

bool tambahAnggota(SistemKeanggotaan &sistem, string kodeOrganisasi, string kodeNegara, int tahunBergabung) {
    AdrOrganisasi organisasi = cariElmOrganisasi(sistem, kodeOrganisasi);
    if (organisasi == nullptr || tahunBergabung <= 0) {
        return false;
    }
    AdrNegara negara = cariElmNegara(sistem, kodeNegara);
    if (negara == nullptr || cariElmRelasi(*organisasi, kodeNegara) != nullptr) {
        return false;
    }
    tambahRelasi(*organisasi, negara, {tahunBergabung, false, ""});
    return true;
}

bool hapusAnggota(SistemKeanggotaan &sistem, string kodeOrganisasi, string kodeNegara) {
    AdrOrganisasi organisasi = cariElmOrganisasi(sistem, kodeOrganisasi);
    if (organisasi == nullptr) {
        return false;
    }
    AdrRelasi relasi = cariElmRelasi(*organisasi, kodeNegara);
    if (relasi == nullptr || relasi->info.diblacklist) {
        return false;
    }
    hapusRelasi(*organisasi, relasi->negara);
    return true;
}

bool cariAnggota(SistemKeanggotaan &sistem, string kodeOrganisasi, string kodeNegara, Negara &hasilNegara, InfoRelasi &hasilRelasi) {
    ElmOrganisasi *organisasi = cariElmOrganisasi(sistem, kodeOrganisasi);
    if (organisasi == nullptr) {
        return false;
    }
    ElmRelasi *relasi = cariElmRelasi(*organisasi, kodeNegara);
    if (relasi == nullptr) {
        return false;
    }
    hasilNegara = relasi->negara->info;
    hasilRelasi = relasi->info;
    return true;
}

bool blacklistNegara(SistemKeanggotaan &sistem, string kodeOrganisasi, string kodeNegara, string keterangan) {
    AdrOrganisasi organisasi = cariElmOrganisasi(sistem, kodeOrganisasi);
    if (organisasi == nullptr) {
        return false;
    }
    AdrNegara negara = cariElmNegara(sistem, kodeNegara);
    if (negara == nullptr) {
        return false;
    }

    AdrRelasi relasi = cariElmRelasi(*organisasi, kodeNegara);
    if (relasi == nullptr) {
        tambahRelasi(*organisasi, negara, {0, true, keterangan});
        return true;
    }
    if (relasi->info.diblacklist) {
        return false;
    }
    relasi->info = {0, true, keterangan};
    return true;
}

bool cabutBlacklist(SistemKeanggotaan &sistem, string kodeOrganisasi, string kodeNegara) {
    AdrOrganisasi organisasi = cariElmOrganisasi(sistem, kodeOrganisasi);
    if (organisasi == nullptr) {
        return false;
    }
    AdrRelasi relasi = cariElmRelasi(*organisasi, kodeNegara);
    if (relasi == nullptr || !relasi->info.diblacklist) {
        return false;
    }
    hapusRelasi(*organisasi, relasi->negara);
    return true;
}

static void cetakAnggota(ElmOrganisasi &organisasi) {
    if (organisasi.relasi.first == nullptr) {
        cout << "    Belum ada anggota maupun daftar blacklist.\n";
        return;
    }

    cout << "    Anggota aktif:\n";
    bool adaAnggota = false;
    for (ElmRelasi *relasi = organisasi.relasi.first; relasi != nullptr; relasi = relasi->next) {
        if (!relasi->info.diblacklist) {
            Negara &negara = relasi->negara->info;
            cout << "      - [" << negara.kodeNegara << "] " << negara.namaNegara
                 << " | Tahun bergabung: " << relasi->info.tahunBergabung
                 << " | Poin: " << negara.poinKontribusi << '\n';
            adaAnggota = true;
        }
    }
    if (!adaAnggota) {
        cout << "      (kosong)\n";
    }

    bool adaBlacklist = false;
    for (ElmRelasi *relasi = organisasi.relasi.first; relasi != nullptr; relasi = relasi->next) {
        if (!relasi->info.diblacklist) {
            continue;
        }
        if (!adaBlacklist) {
            cout << "    Blacklist:\n";
            adaBlacklist = true;
        }
        Negara &negara = relasi->negara->info;
        cout << "      - [" << negara.kodeNegara << "] " << negara.namaNegara
             << " | Poin: " << negara.poinKontribusi;
        if (!relasi->info.keterangan.empty()) {
            cout << " | Keterangan: " << relasi->info.keterangan;
        }
        cout << '\n';
    }
}

bool tampilkanAnggota(SistemKeanggotaan &sistem, string kodeOrganisasi) {
    ElmOrganisasi *organisasi = cariElmOrganisasi(sistem, kodeOrganisasi);
    if (organisasi == nullptr) {
        return false;
    }
    cetakAnggota(*organisasi);
    return true;
}

void tampilkanSemua(SistemKeanggotaan &sistem) {
    cout << "Daftar organisasi dan keanggotaan:\n";
    if (sistem.organisasiList.first == nullptr) {
        cout << "Belum ada organisasi terdaftar.\n";
    }
    for (ElmOrganisasi *org = sistem.organisasiList.first; org != nullptr; org = org->next) {
        cout << '[' << org->info.kodeOrganisasi << "] " << org->info.namaOrganisasi << '\n';
        cetakAnggota(*org);
    }
    cout << "\nDaftar seluruh negara:\n";
    tampilkanNegara(sistem);
}
