#include "sistem_keanggotaan.h"

#include <cstddef>
#include <iostream>
#include <utility>

using namespace std;

AdrNegara SistemKeanggotaan::cariElmNegara(const string &kodeNegara) const {
    for (AdrNegara negara = negaraList.first; negara != nullptr; negara = negara->next) {
        if (negara->info.kodeNegara == kodeNegara) {
            return negara;
        }
    }
    return nullptr;
}

bool SistemKeanggotaan::tambahNegara(const Negara &info) {
    if (info.kodeNegara.empty() || info.namaNegara.empty() || info.poinKontribusi < 0 ||
        cariElmNegara(info.kodeNegara) != nullptr) {
        return false;
    }

    AdrNegara negaraBaru = new ElmNegara{info, nullptr};
    if (negaraList.first == nullptr) {
        negaraList.first = negaraBaru;
    } else {
        AdrNegara terakhir = negaraList.first;
        while (terakhir->next != nullptr) {
            terakhir = terakhir->next;
        }
        terakhir->next = negaraBaru;
    }
    return true;
}

bool SistemKeanggotaan::hapusNegara(const string &kodeNegara) {
    AdrNegara sebelum = nullptr;
    AdrNegara negara = negaraList.first;
    while (negara != nullptr && negara->info.kodeNegara != kodeNegara) {
        sebelum = negara;
        negara = negara->next;
    }
    if (negara == nullptr) {
        return false;
    }

    if (sebelum == nullptr) {
        negaraList.first = negara->next;
    } else {
        sebelum->next = negara->next;
    }
    hapusRelasiKeNegara(negara);
    delete negara;
    return true;
}

bool SistemKeanggotaan::cariNegara(const string &kodeNegara, Negara &hasil) const {
    const ElmNegara *negara = cariElmNegara(kodeNegara);
    if (negara == nullptr) {
        return false;
    }
    hasil = negara->info;
    return true;
}

bool SistemKeanggotaan::ubahPoinKontribusi(const string &kodeNegara, int poinBaru) {
    if (poinBaru < 0) {
        return false;
    }
    AdrNegara negara = cariElmNegara(kodeNegara);
    if (negara == nullptr) {
        return false;
    }
    negara->info.poinKontribusi = poinBaru;
    return true;
}

void SistemKeanggotaan::tampilkanNegara() const {
    if (negaraList.first == nullptr) {
        cout << "Belum ada negara terdaftar.\n";
    }
    for (const ElmNegara *negara = negaraList.first; negara != nullptr; negara = negara->next) {
        cout << '[' << negara->info.kodeNegara << "] " << negara->info.namaNegara
             << " | Poin kontribusi: " << negara->info.poinKontribusi << '\n';
    }
}

vector<Negara> SistemKeanggotaan::daftarNegaraTeraktif() const {
    vector<Negara> daftar;
    for (const ElmNegara *negara = negaraList.first; negara != nullptr; negara = negara->next) {
        daftar.push_back(negara->info);
    }

    for (size_t i = 0; i + 1 < daftar.size(); ++i) {
        size_t indeksTerbaik = i;
        for (size_t j = i + 1; j < daftar.size(); ++j) {
            const Negara &calon = daftar[j];
            const Negara &terbaik = daftar[indeksTerbaik];
            if (calon.poinKontribusi > terbaik.poinKontribusi ||
                (calon.poinKontribusi == terbaik.poinKontribusi &&
                 calon.kodeNegara < terbaik.kodeNegara)) {
                indeksTerbaik = j;
            }
        }
        if (indeksTerbaik != i) {
            swap(daftar[i], daftar[indeksTerbaik]);
        }
    }
    return daftar;
}

void SistemKeanggotaan::tampilkanNegaraTeraktif() const {
    const vector<Negara> daftar = daftarNegaraTeraktif();
    if (daftar.empty()) {
        cout << "Belum ada negara terdaftar.\n";
        return;
    }

    cout << "Peringkat Negara Ter-aktif:\n";
    for (size_t i = 0; i < daftar.size(); ++i) {
        const Negara &negara = daftar[i];
        cout << (i + 1) << ". [" << negara.kodeNegara << "] " << negara.namaNegara
             << " | Poin kontribusi: " << negara.poinKontribusi << '\n';
    }
}
