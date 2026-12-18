#pragma once

#include <string>
#include <vector>

using std::string;
using std::vector;

struct Benua {
    string kodeBenua;
    string namaBenua;
};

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

struct ElmBenua;
using AdrBenua = ElmBenua *;
struct ElmNegara {
    Negara info;
    AdrBenua benuaAsal = nullptr;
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

struct OrganizationRefNode {
    AdrOrganisasi organisasi = nullptr;
    OrganizationRefNode *next = nullptr;
};
using AdrRujukanOrg = OrganizationRefNode *;

struct OrganizationRefList {
    AdrRujukanOrg first = nullptr;
};

struct ElmBenua {
    Benua info;
    ElmBenua *next = nullptr;
    OrganizationRefList rujukanOrg;
};

struct ListBenua {
    AdrBenua first = nullptr;
};

struct PeringkatNegara {
    Negara negara;
    Benua benua;
};

class SistemKeanggotaan {
public:
    SistemKeanggotaan() = default;
    ~SistemKeanggotaan();

    SistemKeanggotaan(const SistemKeanggotaan &) = delete;
    SistemKeanggotaan &operator=(const SistemKeanggotaan &) = delete;

    bool tambahBenua(const Benua &info);
    bool hapusBenua(const string &kodeBenua);
    bool cariBenua(const string &kodeBenua, Benua &hasil) const;
    void tampilkanBenua() const;
    void tampilkanSemua() const;

    bool tambahNegara(const string &kodeBenua, const Negara &info);
    bool hapusNegara(const string &kodeBenua, const string &kodeNegara);
    bool cariNegara(const string &kodeBenua, const string &kodeNegara, Negara &hasil) const;
    bool cariNegaraGlobal(const string &kodeNegara, Negara &hasil, Benua &asalBenua) const;
    bool tampilkanNegara(const string &kodeBenua) const;
    bool ubahPoinKontribusi(const string &kodeBenua, const string &kodeNegara, int poinBaru);
    vector<PeringkatNegara> daftarNegaraTeraktif() const;
    void tampilkanNegaraTeraktif() const;

    bool tambahOrganisasi(const string &kodeBenua, const Organisasi &info);
    bool hapusOrganisasi(const string &kodeOrganisasi);
    bool tambahRujukanOrganisasi(const string &kodeBenua, const string &kodeOrganisasi);
    bool hapusRujukanOrganisasi(const string &kodeBenua, const string &kodeOrganisasi);
    void tampilkanOrganisasiGlobal() const;
    bool cariOrganisasi(const string &kodeBenua, const string &kodeOrganisasi,
                        Organisasi &hasil) const;
    bool tampilkanOrganisasi(const string &kodeBenua) const;

    bool tambahAnggota(const string &kodeBenua, const string &kodeOrganisasi,
                       const string &kodeNegara, int tahunBergabung);
    bool hapusAnggota(const string &kodeBenua, const string &kodeOrganisasi,
                      const string &kodeNegara);
    bool cariAnggota(const string &kodeBenua, const string &kodeOrganisasi, const string &kodeNegara,
                     Negara &hasilNegara, InfoRelasi &hasilRelasi) const;
    bool tampilkanAnggota(const string &kodeBenua, const string &kodeOrganisasi) const;
    bool blacklistNegara(const string &kodeBenua, const string &kodeOrganisasi,
                         const string &kodeNegara, const string &keterangan);
    bool cabutBlacklist(const string &kodeBenua, const string &kodeOrganisasi,
                        const string &kodeNegara);

private:
    ListBenua benuaList;
    ListOrganisasi organisasiList;
    ListNegara negaraList;

    AdrBenua cariElmBenua(const string &kodeBenua) const;
    static void bebaskanBenua(AdrBenua benua);

    AdrNegara cariElmNegara(const ElmBenua &benua, const string &kodeNegara) const;
    AdrNegara cariElmNegaraGlobal(const string &kodeNegara) const;
    void cetakNegara(const ElmBenua &benua) const;

    AdrOrganisasi cariElmOrganisasiGlobal(const string &kodeOrganisasi) const;
    static void sambungkanRujukan(ElmBenua &benua, AdrOrganisasi organisasi);
    static bool lepasRujukan(ElmBenua &benua, const ElmOrganisasi *organisasi);
    static AdrOrganisasi cariElmOrganisasi(const ElmBenua &benua, const string &kodeOrganisasi);
    AdrOrganisasi cariElmOrganisasi(const string &kodeBenua, const string &kodeOrganisasi) const;
    static void bebaskanOrganisasi(AdrOrganisasi organisasi);

    static AdrRelasi cariElmRelasi(const ElmOrganisasi &organisasi, const string &kodeNegara);
    static void tambahRelasi(ElmOrganisasi &organisasi, AdrNegara negara, const InfoRelasi &info);
    static void hapusRelasi(ElmOrganisasi &organisasi, const ElmNegara *negara);
    void hapusRelasiKeNegara(const ElmNegara *negara);
    static void cetakAnggota(const ElmOrganisasi &organisasi);
};
