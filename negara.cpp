#include "sistem_keanggotaan.h"

#include <cstddef>
#include <iostream>
#include <utility>

using std::cout;
using std::size_t;
using std::string;
using std::vector;

AdrNegara SistemKeanggotaan::cariElmNegara(const ElmBenua& benua, const string& kodeNegara) {
    for (AdrNegara negara = benua.negara.first; negara != nullptr; negara = negara->next) {
        if (negara->info.kodeNegara == kodeNegara) {
            return negara;
        }
    }
    return nullptr;
}

AdrNegara SistemKeanggotaan::cariElmNegaraGlobal(const string& kodeNegara,
                                               AdrBenua* asalBenua) const {
    for (AdrBenua benua = benuaList.first; benua != nullptr; benua = benua->next) {
        AdrNegara negara = cariElmNegara(*benua, kodeNegara);
        if (negara != nullptr) {
            if (asalBenua != nullptr) {
                *asalBenua = benua;
            }
            return negara;
        }
    }
    return nullptr;
}

bool SistemKeanggotaan::tambahNegara(const string& kodeBenua, const Negara& info) {
    AdrBenua benua = cariElmBenua(kodeBenua);
    if (benua == nullptr || info.kodeNegara.empty() || info.namaNegara.empty() ||
        info.poinKontribusi < 0 || cariElmNegaraGlobal(info.kodeNegara) != nullptr) {
        return false;
    }

    AdrNegara negaraBaru = new ElmNegara{info, nullptr};
    if (benua->negara.first == nullptr) {
        benua->negara.first = negaraBaru;
    } else {
        AdrNegara terakhir = benua->negara.first;
        while (terakhir->next != nullptr) {
            terakhir = terakhir->next;
        }
        terakhir->next = negaraBaru;
    }
    return true;
}

bool SistemKeanggotaan::hapusNegara(const string& kodeBenua, const string& kodeNegara) {
    AdrBenua benua = cariElmBenua(kodeBenua);
    if (benua == nullptr) {
        return false;
    }

    AdrNegara sebelum = nullptr;
    AdrNegara negara = benua->negara.first;
    while (negara != nullptr && negara->info.kodeNegara != kodeNegara) {
        sebelum = negara;
        negara = negara->next;
    }
    if (negara == nullptr) {
        return false;
    }

    if (sebelum == nullptr) {
        benua->negara.first = negara->next;
    } else {
        sebelum->next = negara->next;
    }
    hapusRelasiKeNegara(negara);
    delete negara;
    return true;
}

bool SistemKeanggotaan::cariNegara(const string& kodeBenua, const string& kodeNegara,
                                  Negara& hasil) const {
    const ElmBenua* benua = cariElmBenua(kodeBenua);
    if (benua == nullptr) {
        return false;
    }
    const ElmNegara* negara = cariElmNegara(*benua, kodeNegara);
    if (negara == nullptr) {
        return false;
    }
    hasil = negara->info;
    return true;
}

bool SistemKeanggotaan::cariNegaraGlobal(const string& kodeNegara, Negara& hasil,
                                        Benua& asalBenua) const {
    AdrBenua benua = nullptr;
    const ElmNegara* negara = cariElmNegaraGlobal(kodeNegara, &benua);
    if (negara == nullptr) {
        return false;
    }
    hasil = negara->info;
    asalBenua = benua->info;
    return true;
}

bool SistemKeanggotaan::ubahPoinKontribusi(const string& kodeBenua, const string& kodeNegara,
                                          int poinBaru) {
    AdrBenua benua = cariElmBenua(kodeBenua);
    if (benua == nullptr || poinBaru < 0) {
        return false;
    }
    AdrNegara negara = cariElmNegara(*benua, kodeNegara);
    if (negara == nullptr) {
        return false;
    }
    negara->info.poinKontribusi = poinBaru;
    return true;
}

bool SistemKeanggotaan::tampilkanNegara(const string& kodeBenua) const {
    const ElmBenua* benua = cariElmBenua(kodeBenua);
    if (benua == nullptr) {
        return false;
    }
    cetakNegara(*benua);
    return true;
}

void SistemKeanggotaan::cetakNegara(const ElmBenua& benua) {
    if (benua.negara.first == nullptr) {
        cout << "    Belum ada negara di benua ini.\n";
        return;
    }
    for (const ElmNegara* negara = benua.negara.first;
         negara != nullptr; negara = negara->next) {
        cout << "    - [" << negara->info.kodeNegara << "] " << negara->info.namaNegara
             << " | Poin kontribusi: " << negara->info.poinKontribusi << '\n';
    }
}

vector<PeringkatNegara> SistemKeanggotaan::daftarNegaraTeraktif() const {
    vector<PeringkatNegara> daftar;
    for (const ElmBenua* benua = benuaList.first; benua != nullptr; benua = benua->next) {
        for (const ElmNegara* negara = benua->negara.first;
             negara != nullptr; negara = negara->next) {
            daftar.push_back({negara->info, benua->info});
        }
    }

    // Selection sort: pilih poin tertinggi, lalu kode terkecil jika poin sama.
    for (size_t i = 0; i + 1 < daftar.size(); ++i) {
        size_t indeksTerbaik = i;
        for (size_t j = i + 1; j < daftar.size(); ++j) {
            const Negara& calon = daftar[j].negara;
            const Negara& terbaik = daftar[indeksTerbaik].negara;
            if (calon.poinKontribusi > terbaik.poinKontribusi ||
                (calon.poinKontribusi == terbaik.poinKontribusi &&
                 calon.kodeNegara < terbaik.kodeNegara)) {
                indeksTerbaik = j;
            }
        }
        if (indeksTerbaik != i) {
            std::swap(daftar[i], daftar[indeksTerbaik]);
        }
    }
    return daftar;
}

void SistemKeanggotaan::tampilkanNegaraTeraktif() const {
    const vector<PeringkatNegara> daftar = daftarNegaraTeraktif();
    if (daftar.empty()) {
        cout << "Belum ada negara terdaftar.\n";
        return;
    }

    cout << "Peringkat Negara Ter-aktif:\n";
    for (size_t i = 0; i < daftar.size(); ++i) {
        const PeringkatNegara& item = daftar[i];
        cout << (i + 1) << ". [" << item.negara.kodeNegara << "] "
             << item.negara.namaNegara << " (" << item.benua.namaBenua << ")"
             << " | Poin kontribusi: " << item.negara.poinKontribusi << '\n';
    }
}
