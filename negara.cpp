#include "sistem_keanggotaan.h"

#include <cstddef>
#include <iostream>
#include <utility>

using namespace std;

AdrNegara cariElmNegara(SistemKeanggotaan &sistem, string kodeNegara) {
    for (AdrNegara negara = sistem.negaraList.first; negara != nullptr; negara = negara->next) {
        if (negara->info.kodeNegara == kodeNegara) {
            return negara;
        }
    }
    return nullptr;
}

bool tambahNegara(SistemKeanggotaan &sistem, Negara info) {
    if (info.kodeNegara.empty() || info.namaNegara.empty() || info.poinKontribusi < 0 ||
        cariElmNegara(sistem, info.kodeNegara) != nullptr) {
        return false;
    }

    AdrNegara negaraBaru = new ElmNegara{info, nullptr};
    if (sistem.negaraList.first == nullptr) {
        sistem.negaraList.first = negaraBaru;
    } else {
        AdrNegara terakhir = sistem.negaraList.first;
        while (terakhir->next != nullptr) {
            terakhir = terakhir->next;
        }
        terakhir->next = negaraBaru;
    }
    return true;
}

bool hapusNegara(SistemKeanggotaan &sistem, string kodeNegara) {
    AdrNegara sebelum = nullptr;
    AdrNegara negara = sistem.negaraList.first;
    while (negara != nullptr && negara->info.kodeNegara != kodeNegara) {
        sebelum = negara;
        negara = negara->next;
    }
    if (negara == nullptr) {
        return false;
    }

    if (sebelum == nullptr) {
        sistem.negaraList.first = negara->next;
    } else {
        sebelum->next = negara->next;
    }
    hapusRelasiKeNegara(sistem, negara);
    delete negara;
    return true;
}

bool cariNegara(SistemKeanggotaan &sistem, string kodeNegara, Negara &hasil) {
    ElmNegara *negara = cariElmNegara(sistem, kodeNegara);
    if (negara == nullptr) {
        return false;
    }
    hasil = negara->info;
    return true;
}

bool ubahPoinKontribusi(SistemKeanggotaan &sistem, string kodeNegara, int poinBaru) {
    if (poinBaru < 0) {
        return false;
    }
    AdrNegara negara = cariElmNegara(sistem, kodeNegara);
    if (negara == nullptr) {
        return false;
    }
    negara->info.poinKontribusi = poinBaru;
    return true;
}

void tampilkanNegara(SistemKeanggotaan &sistem) {
    if (sistem.negaraList.first == nullptr) {
        cout << "Belum ada negara terdaftar.\n";
    }
    for (ElmNegara *negara = sistem.negaraList.first; negara != nullptr; negara = negara->next) {
        cout << '[' << negara->info.kodeNegara << "] " << negara->info.namaNegara
             << " | Poin kontribusi: " << negara->info.poinKontribusi << '\n';
    }
}

vector<Negara> daftarNegaraTeraktif(SistemKeanggotaan &sistem) {
    vector<Negara> daftar;
    for (ElmNegara *negara = sistem.negaraList.first; negara != nullptr; negara = negara->next) {
        daftar.push_back(negara->info);
    }

    for (size_t i = 0; i + 1 < daftar.size(); ++i) {
        size_t indeksTerbaik = i;
        for (size_t j = i + 1; j < daftar.size(); ++j) {
            Negara &calon = daftar[j];
            Negara &terbaik = daftar[indeksTerbaik];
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

void tampilkanNegaraTeraktif(SistemKeanggotaan &sistem) {
    vector<Negara> daftar = daftarNegaraTeraktif(sistem);
    if (daftar.empty()) {
        cout << "Belum ada negara terdaftar.\n";
        return;
    }

    cout << "Peringkat Negara Ter-aktif:\n";
    for (size_t i = 0; i < daftar.size(); ++i) {
        Negara &negara = daftar[i];
        cout << (i + 1) << ". [" << negara.kodeNegara << "] " << negara.namaNegara
             << " | Poin kontribusi: " << negara.poinKontribusi << '\n';
    }
}
