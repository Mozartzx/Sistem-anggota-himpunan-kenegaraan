#include "sistem_keanggotaan.hpp"

SistemKeanggotaan::~SistemKeanggotaan() {
    while (benuaList.first != nullptr) {
        AdrBenua b = deleteBenua(benuaList, benuaList.first->info.kodeBenua);
        destroyBenua(b);
    }
}

AdrNegara SistemKeanggotaan::cariNodeNegaraUntukRelasi(
    const ElmBenua& benuaUtama, const string& kodeNegara) const {
    if (AdrNegara lokal = findNegara(benuaUtama, kodeNegara); lokal != nullptr) {
        return lokal;
    }
    return findNegaraGlobal(benuaList, kodeNegara);
}

bool SistemKeanggotaan::tambahBenua(const Benua& info) {
    if (info.kodeBenua.empty() || info.namaBenua.empty() ||
        findBenua(benuaList, info.kodeBenua) != nullptr) {
        return false;
    }
    insertBenua(benuaList, createBenua(info));
    return true;
}

bool SistemKeanggotaan::hapusBenua(const string& kodeBenua) {
    AdrBenua b = deleteBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    for (AdrNegara n = b->negara.first; n != nullptr; n = n->next) {
        hapusRelasiKeNegara(benuaList, n);
    }
    destroyBenua(b);
    return true;
}

bool SistemKeanggotaan::cariBenua(const string& kodeBenua, Benua& hasil) const {
    const ElmBenua* b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    hasil = b->info;
    return true;
}

void SistemKeanggotaan::tampilkanBenua() const {
    printBenua(benuaList);
}

bool SistemKeanggotaan::tambahNegara(const string& kodeBenua, const Negara& info) {
    AdrBenua b = findBenua(benuaList, kodeBenua);
    if (b == nullptr || info.kodeNegara.empty() || info.namaNegara.empty() ||
        info.poinKontribusi < 0 ||
        findNegaraGlobal(benuaList, info.kodeNegara) != nullptr) {
        return false;
    }
    insertNegara(*b, createNegara(info));
    return true;
}

bool SistemKeanggotaan::hapusNegara(const string& kodeBenua,
                                    const string& kodeNegara) {
    AdrBenua b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    AdrNegara n = deleteNegara(*b, kodeNegara);
    if (n == nullptr) {
        return false;
    }
    hapusRelasiKeNegara(benuaList, n);
    delete n;
    return true;
}

bool SistemKeanggotaan::cariNegara(const string& kodeBenua,
                                   const string& kodeNegara,
                                   Negara& hasil) const {
    const ElmBenua* b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    const ElmNegara* n = findNegara(*b, kodeNegara);
    if (n == nullptr) {
        return false;
    }
    hasil = n->info;
    return true;
}

bool SistemKeanggotaan::cariNegaraGlobal(const string& kodeNegara, Negara& hasil,
                                         Benua& asalBenua) const {
    AdrBenua benuaPtr = nullptr;
    const ElmNegara* n = findNegaraGlobal(benuaList, kodeNegara, &benuaPtr);
    if (n == nullptr || benuaPtr == nullptr) {
        return false;
    }
    hasil = n->info;
    asalBenua = benuaPtr->info;
    return true;
}

bool SistemKeanggotaan::tampilkanNegara(const string& kodeBenua) const {
    const ElmBenua* b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    printNegara(*b);
    return true;
}

bool SistemKeanggotaan::ubahPoinKontribusi(const string& kodeBenua,
                                           const string& kodeNegara,
                                           int poinBaru) {
    if (poinBaru < 0) {
        return false;
    }
    AdrBenua b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    AdrNegara n = findNegara(*b, kodeNegara);
    if (n == nullptr) {
        return false;
    }
    n->info.poinKontribusi = poinBaru;
    return true;
}

bool SistemKeanggotaan::tambahOrganisasi(const string& kodeBenua,
                                         const Organisasi& info) {
    AdrBenua b = findBenua(benuaList, kodeBenua);
    if (b == nullptr || info.kodeOrganisasi.empty() ||
        info.namaOrganisasi.empty() ||
        findOrganisasi(*b, info.kodeOrganisasi) != nullptr) {
        return false;
    }
    insertOrganisasi(*b, createOrganisasi(info));
    return true;
}

bool SistemKeanggotaan::hapusOrganisasi(const string& kodeBenua,
                                        const string& kodeOrganisasi) {
    AdrBenua b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    AdrOrganisasi o = deleteOrganisasi(*b, kodeOrganisasi);
    if (o == nullptr) {
        return false;
    }
    destroyOrganisasi(o);
    return true;
}

bool SistemKeanggotaan::cariOrganisasi(const string& kodeBenua,
                                       const string& kodeOrganisasi,
                                       Organisasi& hasil) const {
    const ElmBenua* b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    const ElmOrganisasi* o = findOrganisasi(*b, kodeOrganisasi);
    if (o == nullptr) {
        return false;
    }
    hasil = o->info;
    return true;
}

bool SistemKeanggotaan::tampilkanOrganisasi(const string& kodeBenua) const {
    const ElmBenua* b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    printOrganisasi(*b);
    return true;
}

bool SistemKeanggotaan::tambahAnggota(const string& kodeBenua,
                                      const string& kodeOrganisasi,
                                      const string& kodeNegara,
                                      int tahunBergabung) {
    if (tahunBergabung <= 0) {
        return false;
    }
    AdrBenua b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    AdrOrganisasi o = findOrganisasi(*b, kodeOrganisasi);
    if (o == nullptr) {
        return false;
    }
    AdrNegara n = cariNodeNegaraUntukRelasi(*b, kodeNegara);
    if (n == nullptr || findRelasi(*o, kodeNegara) != nullptr) {
        return false;
    }
    insertRelasi(*o, createRelasi(n, {tahunBergabung, false, ""}));
    return true;
}

bool SistemKeanggotaan::hapusAnggota(const string& kodeBenua,
                                     const string& kodeOrganisasi,
                                     const string& kodeNegara) {
    AdrBenua b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    AdrOrganisasi o = findOrganisasi(*b, kodeOrganisasi);
    if (o == nullptr) {
        return false;
    }
    AdrRelasi r = findRelasi(*o, kodeNegara);
    if (r == nullptr || r->info.diblacklist) {
        return false;
    }
    deleteRelasi(*o, kodeNegara);
    delete r;
    return true;
}

bool SistemKeanggotaan::cariAnggota(const string& kodeBenua,
                                    const string& kodeOrganisasi,
                                    const string& kodeNegara,
                                    Negara& hasilNegara,
                                    InfoRelasi& hasilRelasi) const {
    const ElmBenua* b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    const ElmOrganisasi* o = findOrganisasi(*b, kodeOrganisasi);
    if (o == nullptr) {
        return false;
    }
    const ElmRelasi* r = findRelasi(*o, kodeNegara);
    if (r == nullptr || r->negara == nullptr) {
        return false;
    }
    hasilNegara = r->negara->info;
    hasilRelasi = r->info;
    return true;
}

bool SistemKeanggotaan::tampilkanAnggota(const string& kodeBenua,
                                          const string& kodeOrganisasi) const {
    const ElmBenua* b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    const ElmOrganisasi* o = findOrganisasi(*b, kodeOrganisasi);
    if (o == nullptr) {
        return false;
    }
    printRelasi(*o);
    return true;
}

bool SistemKeanggotaan::blacklistNegara(const string& kodeBenua,
                                        const string& kodeOrganisasi,
                                        const string& kodeNegara,
                                        const string& keterangan) {
    AdrBenua b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    AdrOrganisasi o = findOrganisasi(*b, kodeOrganisasi);
    if (o == nullptr) {
        return false;
    }
    AdrNegara n = cariNodeNegaraUntukRelasi(*b, kodeNegara);
    if (n == nullptr) {
        return false;
    }

    AdrRelasi r = findRelasi(*o, kodeNegara);
    if (r != nullptr) {
        if (r->info.diblacklist) {
            return false;
        }
        r->info.diblacklist = true;
        r->info.tahunBergabung = 0;
        r->info.keterangan = keterangan;
        return true;
    }

    insertRelasi(*o, createRelasi(n, {0, true, keterangan}));
    return true;
}

bool SistemKeanggotaan::cabutBlacklist(const string& kodeBenua,
                                       const string& kodeOrganisasi,
                                       const string& kodeNegara) {
    AdrBenua b = findBenua(benuaList, kodeBenua);
    if (b == nullptr) {
        return false;
    }
    AdrOrganisasi o = findOrganisasi(*b, kodeOrganisasi);
    if (o == nullptr) {
        return false;
    }
    AdrRelasi r = findRelasi(*o, kodeNegara);
    if (r == nullptr || !r->info.diblacklist) {
        return false;
    }
    deleteRelasi(*o, kodeNegara);
    delete r;
    return true;
}

void SistemKeanggotaan::tampilkanSemua() const {
    printAll(benuaList);
}

vector<PeringkatNegara> SistemKeanggotaan::daftarNegaraTeraktif() const {
    return urutkanNegaraTeraktif(benuaList);
}

void SistemKeanggotaan::tampilkanNegaraTeraktif() const {
    printNegaraTeraktif(benuaList);
}
