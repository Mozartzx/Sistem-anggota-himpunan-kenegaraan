# Laporan Tugas Besar Struktur Data

**Sistem Anggota Himpunan Kenegaraan**

Program Studi S1 Rekayasa Perangkat Lunak

| Keterangan | Data |
| --- | --- |
| Kelompok | Gw EsEr |
| Ketua | Fanan Agfian Mozart |
| Anggota | Raihan Yassar Tsaqib |

## Tujuan

Menerapkan Multi Linked List dalam program C++ untuk mencatat benua, organisasi antarnegara, dan negara. Negara tetap dapat terdaftar tanpa menjadi anggota organisasi. Pengguna dapat menelusuri benua, organisasi yang dirujuknya, lalu negara yang tercatat pada relasi organisasi.

## Studi kasus dan aturan data

Tiap negara terdaftar sekali di `ListNegara`. Tiap organisasi terdaftar sekali di `ListOrganisasi`. Benua seperti Asia dan Eropa dapat menunjuk ke organisasi lintas benua yang sama, misalnya PBB. Organisasi dapat memiliki anggota dari benua mana pun yang terdaftar di sistem. Tahun bergabung, status blacklist, dan keterangan disimpan pada relasi untuk pasangan organisasi dan negara.

Setiap negara memiliki satu pointer `benuaAsal`. Poin kontribusi tetap disimpan satu kali pada negara sebagaimana di branch dasar Raihan. Ranking menggunakan Selection Sort pada salinan data negara dan benua, dengan kode negara sebagai pembanding jika poinnya sama.

## Diagram ADT Multi Linked List

![Diagram tiga list utama dengan Afrika, Uni Afrika, dan Afrika Selatan](assets/usulan-adt-tiga-list.jpg)

Gambar menampilkan contoh kecil untuk memperlihatkan sambungan pointer. Contoh ini berbeda jumlah node dari data demo bawaan.

| Tipe | Field | Fungsi |
| --- | --- | --- |
| `ListBenua`, `ListOrganisasi`, `ListNegara` | `first` | Tiga list utama sejajar milik `SistemKeanggotaan`. |
| `ElmBenua` | `info`, `next`, `rujukanOrg` | Menyimpan data benua dan list rujukan organisasi yang terkait. |
| `OrganizationRefList` | `first` | Kepala list rujukan milik satu benua. |
| `OrganizationRefNode` | `organisasi`, `next` | Menunjuk ke organisasi master dan menyambung ke rujukan berikutnya. |
| `ElmOrganisasi` | `info`, `next`, `relasi` | Menyimpan data organisasi dan list relasinya. |
| `ListRelasi` | `first` | Kepala list keanggotaan dan blacklist milik organisasi. |
| `ElmRelasi` | `negara`, `info`, `next` | Menunjuk ke negara master dan menyimpan data khusus relasi. |
| `ElmNegara` | `info`, `benuaAsal`, `next` | Menyimpan negara dan menunjuk satu benua asal. |

```mermaid
classDiagram
    direction LR
    class SistemKeanggotaan {
        -ListBenua benuaList
        -ListOrganisasi organisasiList
        -ListNegara negaraList
    }
    class ListBenua {
        first : AdrBenua
    }
    class ElmBenua {
        info : Benua
        next : AdrBenua
        rujukanOrg : OrganizationRefList
    }
    class OrganizationRefList {
        first : AdrRujukanOrg
    }
    class OrganizationRefNode {
        organisasi : AdrOrganisasi
        next : AdrRujukanOrg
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
        benuaAsal : AdrBenua
        next : AdrNegara
    }

    SistemKeanggotaan *-- ListBenua : benuaList
    SistemKeanggotaan *-- ListOrganisasi : organisasiList
    SistemKeanggotaan *-- ListNegara : negaraList
    ListBenua --> ElmBenua : first
    ElmBenua --> ElmBenua : next
    ElmBenua *-- OrganizationRefList : rujukanOrg
    OrganizationRefList --> OrganizationRefNode : first
    OrganizationRefNode --> OrganizationRefNode : next
    OrganizationRefNode --> ElmOrganisasi : organisasi
    ListOrganisasi --> ElmOrganisasi : first
    ElmOrganisasi --> ElmOrganisasi : next
    ElmOrganisasi *-- ListRelasi : relasi
    ListRelasi --> ElmRelasi : first
    ElmRelasi --> ElmRelasi : next
    ElmRelasi --> ElmNegara : negara
    ListNegara --> ElmNegara : first
    ElmNegara --> ElmNegara : next
    ElmNegara --> ElmBenua : benuaAsal
```

## Implementasi C++

| Bagian | Kode |
| --- | --- |
| Deklarasi ADT dan fungsi | [sistem_keanggotaan.h](sistem_keanggotaan.h) |
| Benua dan tampilan seluruh struktur | [benua.cpp](benua.cpp) |
| Master negara, pencarian, dan peringkat | [negara.cpp](negara.cpp) |
| Master organisasi dan rujukan benua | [organisasi.cpp](organisasi.cpp) |
| Keanggotaan dan blacklist | [keanggotaan.cpp](keanggotaan.cpp) |
| Menu dan data demo | [main.cpp](main.cpp) |
| Pengujian | [uji_mll.cpp](tests/uji_mll.cpp) |

Menu **10** membuat satu organisasi master dan rujukan awal dari benua. Menu **22** menambahkan rujukan benua untuk organisasi yang telah ada. Menu **23** melepas rujukan benua saja. Organisasi tetap tercatat dan bisa dirujuk kembali, sekalipun semua rujukannya pernah dilepas.

Menu **11** menghapus organisasi master sekaligus semua rujukan benua dan relasi keanggotaannya. Negara yang dirujuk organisasi itu tetap terdaftar. Saat negara dihapus, semua organisasi dibersihkan dari relasi yang menunjuk negara tersebut sebelum memorinya dibebaskan. Saat benua dihapus, negara yang menunjuk benua itu dan relasinya ikut dibersihkan. Organisasi master tetap ada.

Blacklist berlaku per pasangan organisasi–negara. Benua yang berbeda bisa mengakses blacklist yang sama bila keduanya merujuk organisasi yang sama. Menu **16** menelusuri benua, rujukan organisasi pada benua tersebut, lalu list relasi organisasi.

## Hasil pengujian

| Skenario | Hasil yang diverifikasi |
| --- | --- |
| Tambah negara atau organisasi dengan kode yang sudah dipakai di benua lain | Data duplikat ditolak. |
| Daftarkan PBB sekali dan rujuk dari beberapa benua | Data master hanya muncul sekali. Relasi PBB dapat diakses melalui tiap rujukan. |
| Ubah relasi anggota menjadi blacklist melalui satu benua | Status yang sama terlihat ketika PBB diakses melalui benua lain. |
| Lepas rujukan benua lalu hubungkan kembali | Organisasi dan anggotanya tetap tersedia. |
| Hapus organisasi master | Semua rujukannya hilang. Data negara tetap ada. |
| Hapus benua asal negara yang dirujuk organisasi | Relasi ke negara itu dibersihkan. Organisasi dan anggota dari benua lain tetap tersedia. |
| Buat peringkat | Selection Sort menampilkan poin negara tertinggi lebih dulu. |

Pengujian otomatis lewat CTest lulus. Build Debug dari file proyek Code::Blocks juga berhasil. Pada demo, pencarian `IDN` lewat `ASIA → PBB` dan `EROPA → PBB` menghasilkan status aktif, tahun 1950, dan poin 90 pada kedua jalur. Pilihan 22 dan 23 berhasil menambah dan melepas kembali rujukan Eropa. Pilihan 16 dengan `AFRIKA → UA → ZAF` menampilkan relasi demo Afrika Selatan.

## Analisis

Pencarian anggota melalui benua memakai **O(B + R + A)** dalam kasus terburuk. `B` adalah jumlah benua, `R` jumlah rujukan organisasi pada benua terpilih, dan `A` jumlah relasi pada organisasi terpilih. Setelah rujukan ditemukan, program langsung membaca node organisasi yang ditunjuk. Program tidak perlu memindai seluruh list organisasi lagi.

Pencarian kode negara dari list master dan penampilan negara per benua memeriksa hingga **O(N)** node negara. Untuk tampilan per benua, pemilahan menggunakan pointer `benuaAsal`. Selection Sort peringkat memerlukan **O(N²)** waktu dan daftar sementara **O(N)**.

## Kesimpulan

Tiga list utama memisahkan data master dari hubungan antarentitas. Rujukan benua memungkinkan satu organisasi diakses dari beberapa benua. Relasi organisasi memungkinkan satu negara ikut beberapa organisasi tanpa membuat node negara tambahan.

## Referensi

- Brief tugas besar dan revisi asisten praktikum.
- Slide teori *Singly Linked List* dan *Multi Linked List*.
- [Contoh Multi Linked List Bentuk III-B](https://github.com/ASD-ADF/ASD_MultiList/blob/master/asset/03B.png).
- [African Union — Daftar negara anggota](https://au.int/en/AU_Member_States).
