# Laporan Tugas Besar Struktur Data

**Sistem Anggota Himpunan Kenegaraan**

Program Studi S1 Rekayasa Perangkat Lunak

| Keterangan | Data |
| --- | --- |
| Kelompok | Gw EsEr |
| Ketua | Fanan Agfian Mozart |
| Anggota | Raihan Yassar Tsaqib |

## Tujuan

Menerapkan Multi Linked List dalam program C++ untuk mencatat organisasi antarnegara dan negara. Negara dapat terdaftar secara mandiri dan dapat mengikuti lebih dari satu organisasi.

## Studi kasus dan aturan data

Tiap negara disimpan sekali di `ListNegara` dan tiap organisasi disimpan sekali di `ListOrganisasi`. Organisasi memiliki list relasi yang menyimpan pointer ke negara, tahun bergabung, status blacklist, dan keterangan. Satu negara dapat dirujuk oleh beberapa organisasi dengan data relasi yang berbeda.

Poin kontribusi disimpan pada negara. Peringkat memakai Selection Sort pada salinan data negara di `vector`. Jika poin sama, kode negara diurutkan secara alfabetis.

## Diagram ADT Multi Linked List

![Diagram dua list utama dengan organisasi, relasi keanggotaan, dan negara](assets/usulan-adt-dua-list.png)

ASEAN dan PBB menunjuk node Indonesia yang sama melalui dua relasi berbeda. Monako tetap tercatat di `ListNegara` walaupun tidak punya relasi pada contoh ini. Jumlah node pada gambar merupakan ilustrasi dan dapat berbeda dari data demo.

| Tipe | Field | Fungsi |
| --- | --- | --- |
| `ListOrganisasi`, `ListNegara` | `first` | Menyimpan alamat node pertama dari masing-masing list utama. |
| `ElmOrganisasi` | `info`, `next`, `relasi` | Menyimpan data organisasi, pointer ke organisasi berikutnya, dan list relasinya. |
| `ListRelasi` | `first` | Menyimpan alamat relasi pertama milik organisasi. |
| `ElmRelasi` | `negara`, `info`, `next` | Menunjuk ke node negara, menyimpan informasi keanggotaan atau blacklist, dan menunjuk ke relasi berikutnya. |
| `ElmNegara` | `info`, `next` | Menyimpan data negara dan pointer ke negara berikutnya. |

```mermaid
classDiagram
    direction LR
    class SistemKeanggotaan {
        -ListOrganisasi organisasiList
        -ListNegara negaraList
    }
    class ListOrganisasi {
        first : AdrOrganisasi
    }
    class ElmOrganisasi {
        info : Organisasi
        next : AdrOrganisasi
        relasi : ListRelasi
    }
    class ListRelasi {
        first : AdrRelasi
    }
    class ElmRelasi {
        negara : AdrNegara
        info : InfoRelasi
        next : AdrRelasi
    }
    class ListNegara {
        first : AdrNegara
    }
    class ElmNegara {
        info : Negara
        next : AdrNegara
    }

    SistemKeanggotaan *-- ListOrganisasi : organisasiList
    SistemKeanggotaan *-- ListNegara : negaraList
    ListOrganisasi --> ElmOrganisasi : first
    ElmOrganisasi --> ElmOrganisasi : next
    ElmOrganisasi *-- ListRelasi : relasi
    ListRelasi --> ElmRelasi : first
    ElmRelasi --> ElmRelasi : next
    ElmRelasi --> ElmNegara : negara
    ListNegara --> ElmNegara : first
    ElmNegara --> ElmNegara : next
```

## Implementasi C++

| Bagian | Kode |
| --- | --- |
| Deklarasi ADT dan fungsi | [sistem_keanggotaan.h](sistem_keanggotaan.h) |
| Master negara, pencarian, dan peringkat | [negara.cpp](negara.cpp) |
| Daftar organisasi | [organisasi.cpp](organisasi.cpp) |
| Keanggotaan dan blacklist | [keanggotaan.cpp](keanggotaan.cpp) |
| Menu dan data demo | [main.cpp](main.cpp) |
| Pengujian | [uji_mll.cpp](tests/uji_mll.cpp) |

Menu **12** mencari organisasi berdasarkan kode, lalu menelusuri list relasi organisasi itu untuk menemukan kode negara. Blacklist berlaku per pasangan organisasi dan negara.

Saat organisasi dihapus, node relasi miliknya ikut dibebaskan dan negara tetap tersimpan. Saat negara dihapus, seluruh relasi yang menunjuk ke negara tersebut dibersihkan sebelum node negara dibebaskan.

## Hasil pengujian

| Skenario | Hasil yang diverifikasi |
| --- | --- |
| Tambah negara atau organisasi dengan kode yang sama | Data duplikat ditolak. |
| Cari Monako tanpa relasi organisasi | Monako tetap ditemukan di list negara. |
| Hubungkan Indonesia ke ASEAN dan PBB, lalu ubah poinnya | Kedua relasi menampilkan poin yang sama dengan tahun bergabung yang berbeda. |
| Blacklist Indonesia di PBB | Status aktifnya di ASEAN tetap berlaku. |
| Hapus organisasi yang memiliki anggota | Data negara tetap tercatat. |
| Hapus negara dari list | Relasi anggota dan blacklist yang menunjuk ke negara itu dibersihkan. |
| Buat peringkat | Selection Sort menampilkan poin tertinggi lebih dulu. |

Pengujian otomatis dijalankan dengan CTest melalui target `uji_mll`.

## Analisis

Pencarian anggota memeriksa hingga **O(O + R)** node. `O` adalah jumlah organisasi dan `R` jumlah relasi di organisasi yang ditemukan. Pencarian negara melalui list utama memeriksa hingga **O(N)** node negara. Selection Sort untuk tampilan peringkat memerlukan **O(N²)** waktu dan **O(N)** ruang tambahan.

## Kesimpulan

Dua list utama menyimpan organisasi dan negara secara mandiri. List relasi organisasi memungkinkan satu negara terhubung ke banyak organisasi tanpa menduplikasi data negara.

## Referensi

- Brief tugas besar dan revisi asisten praktikum.
- Slide teori *Singly Linked List* dan *Multi Linked List*.
- [Contoh Multi Linked List Bentuk III-B](https://github.com/ASD-ADF/ASD_MultiList/blob/master/asset/03B.png).
- [African Union — Daftar negara anggota](https://au.int/en/AU_Member_States).
