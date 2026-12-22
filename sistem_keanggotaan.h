#pragma once

#include <string>
#include <vector>

using std::string;
using std::vector;

struct Negara {
    string kodeNegara;
    string namaNegara;
    int poinKontribusi = 0;
};

struct Organisasi {
    string kodeOrganisasi;
    string namaOrganisasi;
};

struct InfoRelasi {
    int tahunBergabung = 0;
    bool diblacklist = false;
    string keterangan;
};


struct ElmNegara {
    Negara info;
    ElmNegara *next = nullptr;
};
using AdrNegara = ElmNegara *;

struct ListNegara {
    AdrNegara first = nullptr;
};


struct ElmRelasi {
    AdrNegara negara = nullptr;
    InfoRelasi info;
    ElmRelasi *next = nullptr;
};
using AdrRelasi = ElmRelasi *;

struct ListRelasi {
    AdrRelasi first = nullptr;
};


struct ElmOrganisasi {
    Organisasi info;
    ElmOrganisasi *next = nullptr;
    ListRelasi relasi;
};
using AdrOrganisasi = ElmOrganisasi *;

struct ListOrganisasi {
    AdrOrganisasi first = nullptr;
};


struct SistemKeanggotaan {
    ListOrganisasi organisasiList;
    ListNegara negaraList;
};


void bersihkanSistem(SistemKeanggotaan &sistem);
void tampilkanSemua(SistemKeanggotaan &sistem);


bool tambahNegara(SistemKeanggotaan &sistem, Negara info);
bool hapusNegara(SistemKeanggotaan &sistem, string kodeNegara);
bool cariNegara(SistemKeanggotaan &sistem, string kodeNegara, Negara &hasil);
void tampilkanNegara(SistemKeanggotaan &sistem);
bool ubahPoinKontribusi(SistemKeanggotaan &sistem, string kodeNegara, int poinBaru);
vector<Negara> daftarNegaraTeraktif(SistemKeanggotaan &sistem);
void tampilkanNegaraTeraktif(SistemKeanggotaan &sistem);


bool tambahOrganisasi(SistemKeanggotaan &sistem, Organisasi info);
bool hapusOrganisasi(SistemKeanggotaan &sistem, string kodeOrganisasi);
bool cariOrganisasi(SistemKeanggotaan &sistem, string kodeOrganisasi, Organisasi &hasil);
void tampilkanOrganisasi(SistemKeanggotaan &sistem);


bool tambahAnggota(SistemKeanggotaan &sistem, string kodeOrganisasi, string kodeNegara, int tahunBergabung);
bool hapusAnggota(SistemKeanggotaan &sistem, string kodeOrganisasi, string kodeNegara);
bool cariAnggota(SistemKeanggotaan &sistem, string kodeOrganisasi, string kodeNegara, Negara &hasilNegara, InfoRelasi &hasilRelasi);
bool tampilkanAnggota(SistemKeanggotaan &sistem, string kodeOrganisasi);
bool blacklistNegara(SistemKeanggotaan &sistem, string kodeOrganisasi, string kodeNegara, string keterangan);
bool cabutBlacklist(SistemKeanggotaan &sistem, string kodeOrganisasi, string kodeNegara);


AdrNegara cariElmNegara(SistemKeanggotaan &sistem, string kodeNegara);
AdrOrganisasi cariElmOrganisasi(SistemKeanggotaan &sistem, string kodeOrganisasi);
void bebaskanOrganisasi(AdrOrganisasi organisasi);
void hapusRelasiKeNegara(SistemKeanggotaan &sistem, ElmNegara *negara);
