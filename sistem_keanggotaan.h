#pragma once

#include <string>
#include <vector>

struct Benua {
    std::string kodeBenua;
    std::string namaBenua;
};

struct Negara {
    std::string kodeNegara;
    std::string namaNegara;
    int poinKontribusi = 0;
};

struct Organisasi {
    std::string kodeOrganisasi;
    std::string namaOrganisasi;
};

struct InfoRelasi {
    int tahunBergabung = 0;
    bool diblacklist = false;
    std::string keterangan;
};

struct ElmBenua;
using AdrBenua = ElmBenua*;
struct ElmNegara {
    Negara info;
    AdrBenua benuaAsal = nullptr;
    ElmNegara* next = nullptr;
};
using AdrNegara = ElmNegara*;

struct ListNegara {
    AdrNegara first = nullptr;
};

struct ElmRelasi {
    AdrNegara negara = nullptr;
    InfoRelasi info;
    ElmRelasi* next = nullptr;
};
using AdrRelasi = ElmRelasi*;

struct ListRelasi {
    AdrRelasi first = nullptr;
};

struct ElmOrganisasi {
    Organisasi info;
    ElmOrganisasi* next = nullptr;
    ListRelasi relasi;
};
using AdrOrganisasi = ElmOrganisasi*;

struct ListOrganisasi {
    AdrOrganisasi first = nullptr;
};

struct OrganizationRefNode {
    AdrOrganisasi organisasi = nullptr;
    OrganizationRefNode* next = nullptr;
};
using AdrRujukanOrg = OrganizationRefNode*;

struct OrganizationRefList {
    AdrRujukanOrg first = nullptr;
};

struct ElmBenua {
    Benua info;
    ElmBenua* next = nullptr;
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

    // Satu objek memiliki seluruh node dan membebaskannya saat selesai.
    SistemKeanggotaan(const SistemKeanggotaan&) = delete;
    SistemKeanggotaan& operator=(const SistemKeanggotaan&) = delete;

    // benua.cpp
    bool tambahBenua(const Benua& info);
    bool hapusBenua(const std::string& kodeBenua);
    bool cariBenua(const std::string& kodeBenua, Benua& hasil) const;
    void tampilkanBenua() const;
    void tampilkanSemua() const;

    // negara.cpp
    bool tambahNegara(const std::string& kodeBenua, const Negara& info);
    bool hapusNegara(const std::string& kodeBenua, const std::string& kodeNegara);
    bool cariNegara(const std::string& kodeBenua, const std::string& kodeNegara,
                    Negara& hasil) const;
    bool cariNegaraGlobal(const std::string& kodeNegara, Negara& hasil,
                          Benua& asalBenua) const;
    bool tampilkanNegara(const std::string& kodeBenua) const;
    bool ubahPoinKontribusi(const std::string& kodeBenua, const std::string& kodeNegara,
                            int poinBaru);
    std::vector<PeringkatNegara> daftarNegaraTeraktif() const;
    void tampilkanNegaraTeraktif() const;

    // organisasi.cpp
    bool tambahOrganisasi(const std::string& kodeBenua, const Organisasi& info);
    bool hapusOrganisasi(const std::string& kodeOrganisasi);
    bool tambahRujukanOrganisasi(const std::string& kodeBenua, const std::string& kodeOrganisasi);
    bool hapusRujukanOrganisasi(const std::string& kodeBenua, const std::string& kodeOrganisasi);
    void tampilkanOrganisasiGlobal() const;
    bool cariOrganisasi(const std::string& kodeBenua, const std::string& kodeOrganisasi,
                        Organisasi& hasil) const;
    bool tampilkanOrganisasi(const std::string& kodeBenua) const;

    // keanggotaan.cpp
    bool tambahAnggota(const std::string& kodeBenua, const std::string& kodeOrganisasi,
                       const std::string& kodeNegara, int tahunBergabung);
    bool hapusAnggota(const std::string& kodeBenua, const std::string& kodeOrganisasi,
                      const std::string& kodeNegara);
    bool cariAnggota(const std::string& kodeBenua, const std::string& kodeOrganisasi,
                     const std::string& kodeNegara, Negara& hasilNegara,
                     InfoRelasi& hasilRelasi) const;
    bool tampilkanAnggota(const std::string& kodeBenua,
                          const std::string& kodeOrganisasi) const;
    bool blacklistNegara(const std::string& kodeBenua, const std::string& kodeOrganisasi,
                         const std::string& kodeNegara, const std::string& keterangan);
    bool cabutBlacklist(const std::string& kodeBenua, const std::string& kodeOrganisasi,
                        const std::string& kodeNegara);

private:
    ListBenua benuaList;
    ListOrganisasi organisasiList;
    ListNegara negaraList;

    AdrBenua cariElmBenua(const std::string& kodeBenua) const;
    static void bebaskanBenua(AdrBenua benua);

    AdrNegara cariElmNegara(const ElmBenua& benua, const std::string& kodeNegara) const;
    AdrNegara cariElmNegaraGlobal(const std::string& kodeNegara) const;
    void cetakNegara(const ElmBenua& benua) const;

    AdrOrganisasi cariElmOrganisasiGlobal(const std::string& kodeOrganisasi) const;
    static void sambungkanRujukan(ElmBenua& benua, AdrOrganisasi organisasi);
    static bool lepasRujukan(ElmBenua& benua, const ElmOrganisasi* organisasi);
    static AdrOrganisasi cariElmOrganisasi(const ElmBenua& benua,
                                          const std::string& kodeOrganisasi);
    AdrOrganisasi cariElmOrganisasi(const std::string& kodeBenua,
                                   const std::string& kodeOrganisasi) const;
    static void bebaskanOrganisasi(AdrOrganisasi organisasi);

    static AdrRelasi cariElmRelasi(const ElmOrganisasi& organisasi,
                                  const std::string& kodeNegara);
    static void tambahRelasi(ElmOrganisasi& organisasi, AdrNegara negara,
                             const InfoRelasi& info);
    static void hapusRelasi(ElmOrganisasi& organisasi, const ElmNegara* negara);
    void hapusRelasiKeNegara(const ElmNegara* negara);
    static void cetakAnggota(const ElmOrganisasi& organisasi);
};
