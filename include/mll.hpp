#pragma once

#include <string>
#include <vector>

using namespace std;

struct Benua {
    string kodeBenua;
    string namaBenua;
};

struct Organisasi {
    string kodeOrganisasi;
    string namaOrganisasi;
};

struct Negara {
    string kodeNegara;
    string namaNegara;
    int poinKontribusi = 0;
};

struct InfoRelasi {
    int tahunBergabung = 0;
    bool diblacklist = false;
    string keterangan;
};

using InfoBenua = Benua;
using InfoOrganisasi = Organisasi;
using InfoNegara = Negara;

struct ElmBenua;
struct ElmOrganisasi;
struct ElmNegara;
struct ElmRelasi;

using AdrBenua = ElmBenua*;
using AdrOrganisasi = ElmOrganisasi*;
using AdrNegara = ElmNegara*;
using AdrRelasi = ElmRelasi*;

struct ListNegara {
    AdrNegara first = nullptr;
};

struct ListRelasi {
    AdrRelasi first = nullptr;
};

struct ListOrganisasi {
    AdrOrganisasi first = nullptr;
};

struct ListBenua {
    AdrBenua first = nullptr;
};

struct ElmNegara {
    InfoNegara info;
    AdrNegara next = nullptr;
};

struct ElmRelasi {
    AdrNegara negara = nullptr;
    InfoRelasi info;
    AdrRelasi next = nullptr;
};

struct ElmOrganisasi {
    InfoOrganisasi info;
    AdrOrganisasi next = nullptr;
    ListRelasi relasi;
};

struct ElmBenua {
    InfoBenua info;
    AdrBenua next = nullptr;
    ListOrganisasi organisasi;
    ListNegara negara;
};

struct PeringkatNegara {
    InfoNegara negara;
    InfoBenua benua;
};

AdrBenua createBenua(const InfoBenua& info);
void insertBenua(ListBenua& list, AdrBenua benua);
AdrBenua deleteBenua(ListBenua& list, const string& kodeBenua);
AdrBenua findBenua(const ListBenua& list, const string& kodeBenua);
void printBenua(const ListBenua& list);
void destroyBenua(AdrBenua benua) noexcept;

AdrNegara createNegara(const InfoNegara& info);
void insertNegara(ElmBenua& benua, AdrNegara negara);
AdrNegara deleteNegara(ElmBenua& benua, const string& kodeNegara);
AdrNegara findNegara(const ElmBenua& benua, const string& kodeNegara);
AdrNegara findNegaraGlobal(const ListBenua& list, const string& kodeNegara,
                           AdrBenua* asalBenua = nullptr);
void printNegara(const ElmBenua& benua);

AdrOrganisasi createOrganisasi(const InfoOrganisasi& info);
void insertOrganisasi(ElmBenua& benua, AdrOrganisasi org);
AdrOrganisasi deleteOrganisasi(ElmBenua& benua, const string& kodeOrganisasi);
AdrOrganisasi findOrganisasi(const ElmBenua& benua, const string& kodeOrganisasi);
void printOrganisasi(const ElmBenua& benua);
void destroyOrganisasi(AdrOrganisasi org) noexcept;

AdrRelasi createRelasi(AdrNegara negara, const InfoRelasi& info);
void insertRelasi(ElmOrganisasi& org, AdrRelasi relasi);
AdrRelasi deleteRelasi(ElmOrganisasi& org, const string& kodeNegara);
AdrRelasi findRelasi(const ElmOrganisasi& org, const string& kodeNegara);
void hapusRelasiKeNegara(ListBenua& list, AdrNegara target) noexcept;
void printRelasi(const ElmOrganisasi& org);

void printAll(const ListBenua& list);
vector<PeringkatNegara> urutkanNegaraTeraktif(const ListBenua& list);
void printNegaraTeraktif(const ListBenua& list);
