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

class SistemKeanggotaan {
public:
    SistemKeanggotaan() = default;
    ~SistemKeanggotaan();

    SistemKeanggotaan(const SistemKeanggotaan &) = delete;
    SistemKeanggotaan &operator=(const SistemKeanggotaan &) = delete;

    void tampilkanSemua() const;

    bool tambahNegara(const Negara &info);
    bool hapusNegara(const string &kodeNegara);
    bool cariNegara(const string &kodeNegara, Negara &hasil) const;
    void tampilkanNegara() const;
    bool ubahPoinKontribusi(const string &kodeNegara, int poinBaru);
    vector<Negara> daftarNegaraTeraktif() const;
    void tampilkanNegaraTeraktif() const;

    bool tambahOrganisasi(const Organisasi &info);
    bool hapusOrganisasi(const string &kodeOrganisasi);
    bool cariOrganisasi(const string &kodeOrganisasi, Organisasi &hasil) const;
    void tampilkanOrganisasi() const;

    bool tambahAnggota(const string &kodeOrganisasi, const string &kodeNegara, int tahunBergabung);
    bool hapusAnggota(const string &kodeOrganisasi, const string &kodeNegara);
    bool cariAnggota(const string &kodeOrganisasi, const string &kodeNegara, Negara &hasilNegara,
                     InfoRelasi &hasilRelasi) const;
    bool tampilkanAnggota(const string &kodeOrganisasi) const;
    bool blacklistNegara(const string &kodeOrganisasi, const string &kodeNegara,
                         const string &keterangan);
    bool cabutBlacklist(const string &kodeOrganisasi, const string &kodeNegara);

private:
    ListOrganisasi organisasiList;
    ListNegara negaraList;

    AdrNegara cariElmNegara(const string &kodeNegara) const;
    AdrOrganisasi cariElmOrganisasi(const string &kodeOrganisasi) const;
    static void bebaskanOrganisasi(AdrOrganisasi organisasi);

    static AdrRelasi cariElmRelasi(const ElmOrganisasi &organisasi, const string &kodeNegara);
    static void tambahRelasi(ElmOrganisasi &organisasi, AdrNegara negara, const InfoRelasi &info);
    static void hapusRelasi(ElmOrganisasi &organisasi, const ElmNegara *negara);
    void hapusRelasiKeNegara(const ElmNegara *negara);
    static void cetakAnggota(const ElmOrganisasi &organisasi);
};
