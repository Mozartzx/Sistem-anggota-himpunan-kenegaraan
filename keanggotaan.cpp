#include "sistem_keanggotaan.h"

#include <iostream>

using std::cout;
using std::string;

AdrRelasi SistemKeanggotaan::cariElmRelasi(const ElmOrganisasi& organisasi,
                                          const string& kodeNegara) {
    for (AdrRelasi relasi = organisasi.relasi.first; relasi != nullptr; relasi = relasi->next) {
        if (relasi->negara->info.kodeNegara == kodeNegara) {
            return relasi;
        }
    }
    return nullptr;
}

void SistemKeanggotaan::tambahRelasi(ElmOrganisasi& organisasi, AdrNegara negara,
                                    const InfoRelasi& info) {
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

void SistemKeanggotaan::hapusRelasi(ElmOrganisasi& organisasi, const ElmNegara* negara) {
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

void SistemKeanggotaan::hapusRelasiKeNegara(const ElmNegara* negara) {
    for (AdrBenua benua = benuaList.first; benua != nullptr; benua = benua->next) {
        for (AdrOrganisasi organisasi = benua->organisasi.first;
             organisasi != nullptr; organisasi = organisasi->next) {
            hapusRelasi(*organisasi, negara);
        }
    }
}

bool SistemKeanggotaan::tambahAnggota(const string& kodeBenua, const string& kodeOrganisasi,
                                     const string& kodeNegara, int tahunBergabung) {
    AdrOrganisasi organisasi = cariElmOrganisasi(kodeBenua, kodeOrganisasi);
    if (organisasi == nullptr || tahunBergabung <= 0) {
        return false;
    }
    AdrNegara negara = cariElmNegaraGlobal(kodeNegara);
    if (negara == nullptr || cariElmRelasi(*organisasi, kodeNegara) != nullptr) {
        return false;
    }
    tambahRelasi(*organisasi, negara, {tahunBergabung, false, ""});
    return true;
}

bool SistemKeanggotaan::hapusAnggota(const string& kodeBenua, const string& kodeOrganisasi,
                                    const string& kodeNegara) {
    AdrOrganisasi organisasi = cariElmOrganisasi(kodeBenua, kodeOrganisasi);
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

bool SistemKeanggotaan::cariAnggota(const string& kodeBenua, const string& kodeOrganisasi,
                                   const string& kodeNegara, Negara& hasilNegara,
                                   InfoRelasi& hasilRelasi) const {
    const ElmOrganisasi* organisasi = cariElmOrganisasi(kodeBenua, kodeOrganisasi);
    if (organisasi == nullptr) {
        return false;
    }
    const ElmRelasi* relasi = cariElmRelasi(*organisasi, kodeNegara);
    if (relasi == nullptr) {
        return false;
    }
    hasilNegara = relasi->negara->info;
    hasilRelasi = relasi->info;
    return true;
}

bool SistemKeanggotaan::blacklistNegara(const string& kodeBenua, const string& kodeOrganisasi,
                                       const string& kodeNegara, const string& keterangan) {
    AdrOrganisasi organisasi = cariElmOrganisasi(kodeBenua, kodeOrganisasi);
    if (organisasi == nullptr) {
        return false;
    }
    AdrNegara negara = cariElmNegaraGlobal(kodeNegara);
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

bool SistemKeanggotaan::cabutBlacklist(const string& kodeBenua, const string& kodeOrganisasi,
                                      const string& kodeNegara) {
    AdrOrganisasi organisasi = cariElmOrganisasi(kodeBenua, kodeOrganisasi);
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

bool SistemKeanggotaan::tampilkanAnggota(const string& kodeBenua,
                                        const string& kodeOrganisasi) const {
    const ElmOrganisasi* organisasi = cariElmOrganisasi(kodeBenua, kodeOrganisasi);
    if (organisasi == nullptr) {
        return false;
    }
    cetakAnggota(*organisasi);
    return true;
}

void SistemKeanggotaan::cetakAnggota(const ElmOrganisasi& organisasi) {
    if (organisasi.relasi.first == nullptr) {
        cout << "    Belum ada anggota maupun daftar blacklist.\n";
        return;
    }

    cout << "    Anggota aktif:\n";
    bool adaAnggota = false;
    for (const ElmRelasi* relasi = organisasi.relasi.first;
         relasi != nullptr; relasi = relasi->next) {
        if (!relasi->info.diblacklist) {
            const Negara& negara = relasi->negara->info;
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
    for (const ElmRelasi* relasi = organisasi.relasi.first;
         relasi != nullptr; relasi = relasi->next) {
        if (!relasi->info.diblacklist) {
            continue;
        }
        if (!adaBlacklist) {
            cout << "    Blacklist:\n";
            adaBlacklist = true;
        }
        const Negara& negara = relasi->negara->info;
        cout << "      - [" << negara.kodeNegara << "] " << negara.namaNegara
             << " | Poin: " << negara.poinKontribusi;
        if (!relasi->info.keterangan.empty()) {
            cout << " | Keterangan: " << relasi->info.keterangan;
        }
        cout << '\n';
    }
}
