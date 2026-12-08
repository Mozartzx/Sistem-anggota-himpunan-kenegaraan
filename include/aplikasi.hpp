#pragma once

#include "sistem_keanggotaan.hpp"

#include <iosfwd>

class Aplikasi {
public:
    void jalankan(istream& in, bool demo);

private:
    void tampilkanMenu() const;
    bool prosesPilihan(int pilihan, istream& in);
    void isiDataContoh();

    bool menuBenua(int pilihan, istream& in);
    bool menuNegara(int pilihan, istream& in);
    bool menuOrganisasi(int pilihan, istream& in);
    bool menuRelasi(int pilihan, istream& in);

    SistemKeanggotaan sistem;
};
