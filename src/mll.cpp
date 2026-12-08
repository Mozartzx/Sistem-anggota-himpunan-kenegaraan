#include "mll.hpp"

#include <iostream>
#include <utility>

namespace {

template <typename Node>
void appendNode(Node*& first, Node* node) {
    if (first == nullptr) {
        first = node;
        return;
    }
    Node* terakhir = first;
    while (terakhir->next != nullptr) {
        terakhir = terakhir->next;
    }
    terakhir->next = node;
}

template <typename Node, typename Pred>
Node* findNode(Node* first, Pred pred) {
    Node* saatIni = first;
    while (saatIni != nullptr && !pred(*saatIni)) {
        saatIni = saatIni->next;
    }
    return saatIni;
}

template <typename Node, typename Pred>
Node* removeNode(Node*& first, Pred pred) {
    Node* sebelum = nullptr;
    Node* saatIni = first;
    while (saatIni != nullptr && !pred(*saatIni)) {
        sebelum = saatIni;
        saatIni = saatIni->next;
    }
    if (saatIni == nullptr) {
        return nullptr;
    }
    if (sebelum == nullptr) {
        first = saatIni->next;
    } else {
        sebelum->next = saatIni->next;
    }
    saatIni->next = nullptr;
    return saatIni;
}

}

AdrBenua createBenua(const InfoBenua& info) {
    return new ElmBenua{info, nullptr, {}, {}};
}

void insertBenua(ListBenua& list, AdrBenua benua) {
    appendNode(list.first, benua);
}

AdrBenua deleteBenua(ListBenua& list, const string& kodeBenua) {
    return removeNode(list.first, [&](const ElmBenua& b) {
        return b.info.kodeBenua == kodeBenua;
    });
}

AdrBenua findBenua(const ListBenua& list, const string& kodeBenua) {
    return findNode(list.first, [&](const ElmBenua& b) {
        return b.info.kodeBenua == kodeBenua;
    });
}

void printBenua(const ListBenua& list) {
    if (list.first == nullptr) {
        cout << "Belum ada benua.\n";
        return;
    }
    for (const ElmBenua* b = list.first; b != nullptr; b = b->next) {
        cout << '[' << b->info.kodeBenua << "] " << b->info.namaBenua << '\n';
    }
}

void destroyBenua(AdrBenua benua) noexcept {
    if (benua == nullptr) {
        return;
    }
    while (benua->organisasi.first != nullptr) {
        AdrOrganisasi org = benua->organisasi.first;
        benua->organisasi.first = org->next;
        org->next = nullptr;
        destroyOrganisasi(org);
    }
    while (benua->negara.first != nullptr) {
        AdrNegara negara = benua->negara.first;
        benua->negara.first = negara->next;
        negara->next = nullptr;
        delete negara;
    }
    delete benua;
}

AdrNegara createNegara(const InfoNegara& info) {
    return new ElmNegara{info, nullptr};
}

void insertNegara(ElmBenua& benua, AdrNegara negara) {
    appendNode(benua.negara.first, negara);
}

AdrNegara deleteNegara(ElmBenua& benua, const string& kodeNegara) {
    return removeNode(benua.negara.first, [&](const ElmNegara& n) {
        return n.info.kodeNegara == kodeNegara;
    });
}

AdrNegara findNegara(const ElmBenua& benua, const string& kodeNegara) {
    return findNode(benua.negara.first, [&](const ElmNegara& n) {
        return n.info.kodeNegara == kodeNegara;
    });
}

AdrNegara findNegaraGlobal(const ListBenua& list, const string& kodeNegara,
                           AdrBenua* asalBenua) {
    for (AdrBenua b = list.first; b != nullptr; b = b->next) {
        AdrNegara n = findNegara(*b, kodeNegara);
        if (n != nullptr) {
            if (asalBenua != nullptr) {
                *asalBenua = b;
            }
            return n;
        }
    }
    if (asalBenua != nullptr) {
        *asalBenua = nullptr;
    }
    return nullptr;
}

void printNegara(const ElmBenua& benua) {
    if (benua.negara.first == nullptr) {
        cout << "    Belum ada negara di benua ini.\n";
        return;
    }
    for (const ElmNegara* n = benua.negara.first; n != nullptr; n = n->next) {
        cout << "    - [" << n->info.kodeNegara << "] " << n->info.namaNegara
             << " | Poin kontribusi: " << n->info.poinKontribusi << '\n';
    }
}

AdrOrganisasi createOrganisasi(const InfoOrganisasi& info) {
    return new ElmOrganisasi{info, nullptr, {}};
}

void insertOrganisasi(ElmBenua& benua, AdrOrganisasi org) {
    appendNode(benua.organisasi.first, org);
}

AdrOrganisasi deleteOrganisasi(ElmBenua& benua, const string& kodeOrganisasi) {
    return removeNode(benua.organisasi.first, [&](const ElmOrganisasi& o) {
        return o.info.kodeOrganisasi == kodeOrganisasi;
    });
}

AdrOrganisasi findOrganisasi(const ElmBenua& benua, const string& kodeOrganisasi) {
    return findNode(benua.organisasi.first, [&](const ElmOrganisasi& o) {
        return o.info.kodeOrganisasi == kodeOrganisasi;
    });
}

void printOrganisasi(const ElmBenua& benua) {
    if (benua.organisasi.first == nullptr) {
        cout << "  Belum ada organisasi di benua ini.\n";
        return;
    }
    for (const ElmOrganisasi* o = benua.organisasi.first; o != nullptr; o = o->next) {
        cout << "  [" << o->info.kodeOrganisasi << "] " << o->info.namaOrganisasi << '\n';
    }
}

void destroyOrganisasi(AdrOrganisasi org) noexcept {
    if (org == nullptr) {
        return;
    }
    while (org->relasi.first != nullptr) {
        AdrRelasi r = org->relasi.first;
        org->relasi.first = r->next;
        r->next = nullptr;
        delete r;
    }
    delete org;
}

AdrRelasi createRelasi(AdrNegara negara, const InfoRelasi& info) {
    return new ElmRelasi{negara, info, nullptr};
}

void insertRelasi(ElmOrganisasi& org, AdrRelasi relasi) {
    appendNode(org.relasi.first, relasi);
}

AdrRelasi deleteRelasi(ElmOrganisasi& org, const string& kodeNegara) {
    return removeNode(org.relasi.first, [&](const ElmRelasi& r) {
        return r.negara != nullptr && r.negara->info.kodeNegara == kodeNegara;
    });
}

AdrRelasi findRelasi(const ElmOrganisasi& org, const string& kodeNegara) {
    return findNode(org.relasi.first, [&](const ElmRelasi& r) {
        return r.negara != nullptr && r.negara->info.kodeNegara == kodeNegara;
    });
}

void hapusRelasiKeNegara(ListBenua& list, AdrNegara target) noexcept {
    if (target == nullptr) {
        return;
    }
    for (AdrBenua b = list.first; b != nullptr; b = b->next) {
        for (AdrOrganisasi o = b->organisasi.first; o != nullptr; o = o->next) {
            AdrRelasi r = removeNode(o->relasi.first, [&](const ElmRelasi& item) {
                return item.negara == target;
            });
            delete r;
        }
    }
}

void printRelasi(const ElmOrganisasi& org) {
    if (org.relasi.first == nullptr) {
        cout << "    Belum ada anggota maupun daftar blacklist.\n";
        return;
    }

    bool adaAnggota = false;
    bool adaBlacklist = false;
    for (const ElmRelasi* r = org.relasi.first; r != nullptr; r = r->next) {
        if (r->negara == nullptr) {
            continue;
        }
        if (r->info.diblacklist) {
            adaBlacklist = true;
        } else {
            adaAnggota = true;
        }
    }

    cout << "    Anggota aktif:\n";
    if (!adaAnggota) {
        cout << "      (kosong)\n";
    } else {
        for (const ElmRelasi* r = org.relasi.first; r != nullptr; r = r->next) {
            if (r->negara == nullptr || r->info.diblacklist) {
                continue;
            }
            const Negara& n = r->negara->info;
            cout << "      - [" << n.kodeNegara << "] " << n.namaNegara
                 << " | Tahun bergabung: " << r->info.tahunBergabung
                 << " | Poin: " << n.poinKontribusi << '\n';
        }
    }

    if (adaBlacklist) {
        cout << "    Blacklist:\n";
        for (const ElmRelasi* r = org.relasi.first; r != nullptr; r = r->next) {
            if (r->negara == nullptr || !r->info.diblacklist) {
                continue;
            }
            const Negara& n = r->negara->info;
            cout << "      - [" << n.kodeNegara << "] " << n.namaNegara
                 << " | Poin: " << n.poinKontribusi;
            if (!r->info.keterangan.empty()) {
                cout << " | Keterangan: " << r->info.keterangan;
            }
            cout << '\n';
        }
    }
}

void printAll(const ListBenua& list) {
    if (list.first == nullptr) {
        printBenua(list);
        return;
    }

    for (const ElmBenua* b = list.first; b != nullptr; b = b->next) {
        cout << '[' << b->info.kodeBenua << "] " << b->info.namaBenua << '\n';
        cout << "  Daftar negara (anggota benua):\n";
        printNegara(*b);
        cout << "  Daftar organisasi:\n";
        if (b->organisasi.first == nullptr) {
            cout << "    Belum ada organisasi.\n";
            continue;
        }
        for (const ElmOrganisasi* o = b->organisasi.first; o != nullptr; o = o->next) {
            cout << "    [" << o->info.kodeOrganisasi << "] "
                 << o->info.namaOrganisasi << '\n';
            printRelasi(*o);
        }
    }
}

vector<PeringkatNegara> urutkanNegaraTeraktif(const ListBenua& list) {
    vector<PeringkatNegara> daftar;
    for (const ElmBenua* b = list.first; b != nullptr; b = b->next) {
        for (const ElmNegara* n = b->negara.first; n != nullptr; n = n->next) {
            daftar.push_back({n->info, b->info});
        }
    }

    for (size_t i = 0; i + 1 < daftar.size(); ++i) {
        size_t indeksTerbaik = i;
        for (size_t j = i + 1; j < daftar.size(); ++j) {
            const int poinJ = daftar[j].negara.poinKontribusi;
            const int poinTerbaik = daftar[indeksTerbaik].negara.poinKontribusi;
            if (poinJ > poinTerbaik ||
                (poinJ == poinTerbaik &&
                 daftar[j].negara.kodeNegara < daftar[indeksTerbaik].negara.kodeNegara)) {
                indeksTerbaik = j;
            }
        }
        if (indeksTerbaik != i) {
            swap(daftar[i], daftar[indeksTerbaik]);
        }
    }
    return daftar;
}

void printNegaraTeraktif(const ListBenua& list) {
    const vector<PeringkatNegara> daftar = urutkanNegaraTeraktif(list);
    if (daftar.empty()) {
        cout << "Belum ada negara terdaftar.\n";
        return;
    }

    cout << "Peringkat Negara Ter-aktif:\n";
    for (size_t i = 0; i < daftar.size(); ++i) {
        const auto& item = daftar[i];
        cout << (i + 1) << ". [" << item.negara.kodeNegara << "] "
             << item.negara.namaNegara << " (" << item.benua.namaBenua << ")"
             << " | Poin kontribusi: " << item.negara.poinKontribusi << '\n';
    }
}
