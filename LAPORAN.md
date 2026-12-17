# Laporan Tugas Besar Struktur Data

**Sistem Anggota Himpunan Kenegaraan**

Program Studi S1 Rekayasa Perangkat Lunak

| Keterangan | Data |
| --- | --- |
| Kelompok | Gw EsEr |
| Ketua | Fanan Agfian Mozart |
| Anggota | Raihan Yassar Tsaqib |

## Tujuan

Menerapkan Multi Linked List (MLL) dalam C++17 untuk memodelkan hierarki **Benua → Organisasi → Negara** tanpa duplikasi data negara. Negara disimpan satu kali pada benuanya sehingga negara yang belum bergabung ke organisasi mana pun tetap berdiri sebagai anggota benua. Sistem juga mendukung daftar **blacklist** organisasi, **poin kontribusi** negara, serta **sorting** peringkat negara ter-aktif.

## Studi kasus

Setiap benua memiliki daftar negara dan daftar organisasi yang berada di bawahnya. Sebuah organisasi dapat memiliki anggota aktif maupun negara yang masuk daftar blacklist dari benuanya maupun lintas benua. Data negara (`kodeNegara`, `namaNegara`, `poinKontribusi`) hanya ditulis satu kali sebagai node `ElmNegara`, sementara relasi organisasi cukup menyimpan pointer ke node negara tersebut beserta atribut keanggotaannya.

| Elemen | Data yang disimpan | Aturan |
| --- | --- | --- |
| Benua (parent utama) | Kode benua, nama benua | Kode benua unik. Memiliki list organisasi dan list negara. |
| Negara (entitas unik per benua) | Kode negara, nama negara, poin kontribusi | Kode negara unik secara global (ditulis satu kali). Tetap berdiri sebagai anggota benua meski belum bergabung ke organisasi. Poin kontribusi ≥ 0. |
| Organisasi (child benua) | Kode organisasi, nama organisasi | Kode organisasi unik pada benuanya. Pencarian mengikuti urutan `Benua -> Organisasi -> Negara`. |
| Relasi organisasi–negara | Pointer `AdrNegara`, tahun bergabung, status blacklist, keterangan | Menghubungkan organisasi ke node negara tanpa menduplikasi data negara. Negara berstatus blacklist ditolak menjadi anggota aktif sampai blacklist dicabut. |

Kode dibandingkan persis setelah spasi di tepi masukan dibuang. Mode demo (`--demo`) memuat 5 benua (`ASIA`, `AMERIKA`, `EROPA`, `OSEANIA`, `GLOBAL`), 4 organisasi (`ASEAN`, `UE`, `PBB`, `OPEC`), 18 negara unik (termasuk negara mandiri tanpa organisasi seperti `TLS` dan `MCO`), serta contoh blacklist (`PRK` pada `PBB`).

## Diagram class proyek

`main.cpp` mengurus antarmuka menu terminal dengan loop boolean (`bool berjalan`) dan percabangan `switch-case`. `SistemKeanggotaan` memiliki semua node MLL dan membebaskannya ketika program berakhir.

```mermaid
classDiagram
    direction TB

    class SistemKeanggotaan {
        +tambahBenua(info) bool
        +hapusBenua(kodeBenua) bool
        +cariBenua(kodeBenua, hasil) bool
        +tambahNegara(kodeBenua, info) bool
        +hapusNegara(kodeBenua, kodeNegara) bool
        +ubahPoinKontribusi(kodeBenua, kodeNegara, poinBaru) bool
        +tambahOrganisasi(kodeBenua, info) bool
        +hapusOrganisasi(kodeBenua, kodeOrganisasi) bool
        +tambahAnggota(kodeBenua, kodeOrg, kodeNegara, tahun) bool
        +blacklistNegara(kodeBenua, kodeOrg, kodeNegara, ket) bool
        +cabutBlacklist(kodeBenua, kodeOrg, kodeNegara) bool
        +daftarNegaraTeraktif() vector~PeringkatNegara~
    }

    class Benua {
        +string kodeBenua
        +string namaBenua
    }

    class Organisasi {
        +string kodeOrganisasi
        +string namaOrganisasi
    }

    class Negara {
        +string kodeNegara
        +string namaNegara
        +int poinKontribusi
    }

    class InfoRelasi {
        +int tahunBergabung
        +bool diblacklist
        +string keterangan
    }

    SistemKeanggotaan --> "0..*" Benua : mengelola
    Benua "1" *-- "0..*" Organisasi : menaungi
    Benua "1" *-- "0..*" Negara : beranggotakan
    Organisasi "1" -- "0..*" InfoRelasi : relasi
    InfoRelasi --> "1" Negara : menunjuk
```

## Diagram ADT Multi Linked List

Rancangan menggunakan MLL berbasis Singly Linked List dengan pemisahan node master `ElmNegara` dan node relasi `ElmRelasi`:

```mermaid
classDiagram
    direction TB

    class ListBenua {
        first : AdrBenua
    }
    class ElmBenua {
        info : Benua
        next : AdrBenua
        organisasi : ListOrganisasi
        negara : ListNegara
    }
    class ListOrganisasi {
        first : AdrOrganisasi
    }
    class ElmOrganisasi {
        info : Organisasi
        next : AdrOrganisasi
        relasi : ListRelasi
    }
    class ListNegara {
        first : AdrNegara
    }
    class ElmNegara {
        info : Negara
        next : AdrNegara
    }
    class ListRelasi {
        first : AdrRelasi
    }
    class ElmRelasi {
        negara : AdrNegara
        info : InfoRelasi
        next : AdrRelasi
    }

    ListBenua --> "0..1" ElmBenua : first
    ElmBenua --> "0..1" ElmBenua : next
    ElmBenua *-- "1" ListOrganisasi : organisasi
    ElmBenua *-- "1" ListNegara : negara
    ListOrganisasi --> "0..1" ElmOrganisasi : first
    ElmOrganisasi --> "0..1" ElmOrganisasi : next
    ElmOrganisasi *-- "1" ListRelasi : relasi
    ListNegara --> "0..1" ElmNegara : first
    ElmNegara --> "0..1" ElmNegara : next
    ListRelasi --> "0..1" ElmRelasi : first
    ElmRelasi --> "0..1" ElmRelasi : next
    ElmRelasi --> "1" ElmNegara : negara
```

## Implementasi C++

| Bagian | Kode lengkap |
| --- | --- |
| Tipe data, node, list, dan deklarasi operasi MLL | [sistem_keanggotaan.h](sistem_keanggotaan.h) |
| Operasi benua dan tampilan seluruh struktur | [benua.cpp](benua.cpp) |
| Operasi negara, poin kontribusi, dan selection sort | [negara.cpp](negara.cpp) |
| Operasi organisasi dan pembebasan daftar relasi | [organisasi.cpp](organisasi.cpp) |
| Keanggotaan, relasi pointer, dan blacklist | [keanggotaan.cpp](keanggotaan.cpp) |
| Program utama, loop boolean switch-case, validasi masukan, dan data demo | [main.cpp](main.cpp) |
| Pengujian unit MLL & kasus batas | [uji_mll.cpp](tests/uji_mll.cpp) |

## Analisis

1. **Efisiensi pencarian (`Benua -> Organisasi -> Negara`)**: Pencarian tidak memindai satu list organisasi datar secara global, melainkan mempersempit ruang pencarian ke `ElmBenua` terlebih dahulu (`O(B)`), lalu `ElmOrganisasi` di benua tersebut (`O(O)`), dan terakhir `ElmRelasi` (`O(R)`).
2. **Penghapusan redundansi negara**: Karena `ElmRelasi` hanya menyimpan pointer `AdrNegara` ke node `ElmNegara` di benua asalnya, nama negara dan poin kontribusi hanya disimpan sekali. Pembaruan poin kontribusi pada node negara otomatis terbaca di seluruh organisasi yang terhubung.
3. **Keamanan memori**: Saat sebuah `ElmNegara` atau `ElmBenua` dihapus, `hapusRelasiKeNegara` membersihkan semua `ElmRelasi` yang menunjuk ke negara tersebut di seluruh benua dan organisasi sebelum dealokasi, mencegah *dangling pointer*.
4. **Pengurutan negara ter-aktif**. `daftarNegaraTeraktif` mengumpulkan seluruh negara di semua benua lalu mengurutkannya menggunakan *Selection Sort* secara menurun berdasarkan `poinKontribusi` (kompleksitas `O(N^2)` dengan `N` total negara).

## Status Build

Pengujian operasi MLL dijalankan melalui CTest. Langkah build dan pengujian tersedia di [README.md](README.md).
