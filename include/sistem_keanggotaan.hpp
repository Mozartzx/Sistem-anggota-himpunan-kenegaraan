#pragma once

#include "mll.hpp"

class SistemKeanggotaan {
public:
    SistemKeanggotaan() = default;
    ~SistemKeanggotaan();

    SistemKeanggotaan(const SistemKeanggotaan&) = delete;
    SistemKeanggotaan& operator=(const SistemKeanggotaan&) = delete;

    bool tambahBenua(const Benua& info);
    bool hapusBenua(const string& kodeBenua);
    bool cariBenua(const string& kodeBenua, Benua& hasil) const;
    void tampilkanBenua() const;

    bool tambahNegara(const string& kodeBenua, const Negara& info);
    bool hapusNegara(const string& kodeBenua, const string& kodeNegara);
    bool cariNegara(const string& kodeBenua, const string& kodeNegara,
                    Negara& hasil) const;
    bool cariNegaraGlobal(const string& kodeNegara, Negara& hasil,
                          Benua& asalBenua) const;
    bool tampilkanNegara(const string& kodeBenua) const;
    bool ubahPoinKontribusi(const string& kodeBenua, const string& kodeNegara,
                            int poinBaru);

    bool tambahOrganisasi(const string& kodeBenua, const Organisasi& info);
    bool hapusOrganisasi(const string& kodeBenua, const string& kodeOrganisasi);
    bool cariOrganisasi(const string& kodeBenua, const string& kodeOrganisasi,
                        Organisasi& hasil) const;
    bool tampilkanOrganisasi(const string& kodeBenua) const;

    bool tambahAnggota(const string& kodeBenua, const string& kodeOrganisasi,
                       const string& kodeNegara, int tahunBergabung);
    bool hapusAnggota(const string& kodeBenua, const string& kodeOrganisasi,
                      const string& kodeNegara);
    bool cariAnggota(const string& kodeBenua, const string& kodeOrganisasi,
                     const string& kodeNegara, Negara& hasilNegara,
                     InfoRelasi& hasilRelasi) const;
    bool tampilkanAnggota(const string& kodeBenua,
                          const string& kodeOrganisasi) const;
    bool blacklistNegara(const string& kodeBenua, const string& kodeOrganisasi,
                         const string& kodeNegara, const string& keterangan);
    bool cabutBlacklist(const string& kodeBenua, const string& kodeOrganisasi,
                        const string& kodeNegara);

    void tampilkanSemua() const;
    vector<PeringkatNegara> daftarNegaraTeraktif() const;
    void tampilkanNegaraTeraktif() const;

private:
    AdrNegara cariNodeNegaraUntukRelasi(const ElmBenua& benuaUtama,
                                        const string& kodeNegara) const;

    ListBenua benuaList;
};
