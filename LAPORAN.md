# Laporan Tugas Besar Struktur Data

**Sistem Anggota Himpunan Kenegaraan**

Program Studi S1 Rekayasa Perangkat Lunak

| Keterangan | Data |
| --- | --- |
| Kelompok | Gw EsEr |
| Ketua | Fanan Agfian Mozart |
| Anggota | Raihan Yassar Tsaqib |

## Tujuan

Proyek ini menerapkan Multi Linked List (MLL) di C++ untuk mengelola organisasi, negara, dan keanggotaannya. Operasi utama yang diuji meliputi tambah, hapus, cari, dan tampil pada list organisasi serta list relasi.

## Studi kasus dan aturan data

Organisasi adalah **parent**. Setiap organisasi punya list relasi berisi **child**, yaitu catatan keanggotaan atau blacklist. Tiap catatan menunjuk ke satu negara di `ListNegara`. Karena relasinya disimpan terpisah, Indonesia bisa menjadi anggota ASEAN dan PBB dengan tahun bergabung yang berbeda. Negara yang belum ikut organisasi tetap dapat dicatat.

Kode negara dan kode organisasi harus unik di list masing-masing. Tahun bergabung, status blacklist, dan keterangan tersimpan pada relasi. Poin kontribusi tersimpan pada negara sehingga nilainya sama saat dibaca dari organisasi mana pun.

## Diagram ADT Multi Linked List

![Diagram dua list utama dengan organisasi, relasi keanggotaan, dan negara](assets/usulan-adt-dua-list.png)

Diagram memperlihatkan dua relasi yang menunjuk ke node Indonesia. Panah `next` menyambungkan node dalam satu list. Panah `negara` menghubungkan relasi dengan data negara. Monako ada dalam list negara dan tidak memiliki relasi pada contoh ini.

| Tipe | Field | Fungsi |
| --- | --- | --- |
| `SistemKeanggotaan` | `organisasiList`, `negaraList` | Menyimpan dua list utama. |
| `ListOrganisasi`, `ListNegara` | `first` | Menyimpan alamat node pertama dari masing-masing list utama. |
| `ElmOrganisasi` | `info`, `next`, `relasi` | Menyimpan data organisasi, pointer ke organisasi berikutnya, dan list relasinya. |
| `ListRelasi` | `first` | Menyimpan alamat relasi pertama milik organisasi. |
| `ElmRelasi` | `negara`, `info`, `next` | Menunjuk ke node negara, menyimpan informasi keanggotaan atau blacklist, dan menunjuk ke relasi berikutnya. |
| `ElmNegara` | `info`, `next` | Menyimpan data negara dan pointer ke negara berikutnya. |

```mermaid
flowchart LR
    S["struct SistemKeanggotaan"] -->|organisasiList| O["ListOrganisasi"]
    S -->|negaraList| N["ListNegara"]
    O -->|first| EO["ElmOrganisasi"]
    EO -->|relasi| R["ListRelasi"]
    R -->|first| ER["ElmRelasi"]
    N -->|first| EN["ElmNegara"]
    ER -->|negara| EN
    EO -->|next| EO
    ER -->|next| ER
    EN -->|next| EN
```

## Implementasi C++

| Bagian | Kode |
| --- | --- |
| Deklarasi ADT dan fungsi | [sistem_keanggotaan.h](sistem_keanggotaan.h) |
| Negara, poin kontribusi, dan peringkat | [negara.cpp](negara.cpp) |
| Daftar organisasi | [organisasi.cpp](organisasi.cpp) |
| Keanggotaan, blacklist, dan pembersihan node | [keanggotaan.cpp](keanggotaan.cpp) |
| Menu dan data demo | [main.cpp](main.cpp) |
| Pengujian | [uji_mll.cpp](tests/uji_mll.cpp) |

Program menyimpan kedua list dalam `struct SistemKeanggotaan`. Fungsi seperti `tambahAnggota(sistem, "PBB", "IDN", 1950)` menerima sistem lewat referensi agar perubahan masuk ke list yang sedang dipakai. Setelah loop menu selesai, `main()` memanggil `bersihkanSistem()` untuk membebaskan node.

| Operasi brief | Implementasi |
| --- | --- |
| Buat dan tambah parent | `tambahOrganisasi()` mengalokasikan node organisasi, lalu menyambungkannya ke akhir list. |
| Hapus, cari, dan tampilkan parent | `hapusOrganisasi()`, `cariOrganisasi()`, dan `tampilkanOrganisasi()`. |
| Buat dan tambah child | `tambahAnggota()` memeriksa organisasi dan negara, lalu `tambahRelasi()` membuat node relasi yang menunjuk ke negara. |
| Hapus, cari, dan tampilkan child | `hapusAnggota()`, `cariAnggota()`, dan `tampilkanAnggota()`. |
| Tampilkan seluruh struktur | `tampilkanSemua()` menampilkan organisasi beserta relasinya dan daftar seluruh negara. |

Saat organisasi dihapus, program membebaskan relasi milik organisasi itu. Jika negara yang dihapus, program terlebih dahulu melepas semua relasi yang menunjuk ke negara tersebut. Saat melepas node pertama, program mengganti `first`. Untuk posisi lain, program mengubah `next` pada node sebelumnya.

Menu **3 → 5** memberi status blacklist pada satu pasangan organisasi dan negara. Menu **3 → 6** membuang relasi blacklist agar negara dapat didaftarkan kembali. Menu **5** mengurutkan salinan data negara di `vector` dengan *Selection Sort*. Poin tertinggi tampil dulu. Jika poin sama, urutannya mengikuti kode negara.

## Hasil pengujian

Mode demo memuat **5 parent** (ASEAN, Uni Eropa, PBB, OPEC, dan Uni Afrika), **19 negara**, serta **20 relasi aktif dan 1 relasi blacklist**. Jumlah ini memenuhi syarat brief, yaitu minimal 3 parent dan 5 child. Blacklist dan poin kontribusi pada data demo dipakai sebagai contoh simulasi.

| Skenario | Hasil yang diverifikasi |
| --- | --- |
| Cari Indonesia lewat menu **3 → 3** di ASEAN dan PBB | Status aktif di kedua organisasi. Tahun bergabung 1967 di ASEAN dan 1950 di PBB. |
| Cari Monako lewat menu **2 → 3** | Negara tetap ditemukan walaupun belum punya relasi organisasi. |
| Tambah organisasi atau negara dengan kode yang sama | Program menolak duplikat. |
| Blacklist Indonesia di PBB | Indonesia tetap aktif di ASEAN. |
| Hapus organisasi yang memiliki anggota | Organisasi dan relasinya terhapus. Negara anggota tetap ada di `ListNegara`. |
| Hapus negara dari list utama | Relasi aktif dan blacklist yang menunjuk ke negara itu ikut dibersihkan. |
| Buka peringkat demo lewat menu **5** | Jepang (95), Jerman (94), lalu Prancis (92) tampil di tiga posisi teratas. |

Target CTest `operasi_mll` lulus. Contoh pencarian, tampilan seluruh struktur, dan peringkat juga dijalankan melalui program Debug.

## Analisis

Pencarian anggota memeriksa hingga **O(O + R)** node. `O` adalah jumlah organisasi dan `R` jumlah relasi di organisasi yang ditemukan. Pencarian negara melalui list utama memeriksa hingga **O(N)** node negara. Selection Sort untuk tampilan peringkat memerlukan **O(N²)** waktu dan **O(N)** ruang tambahan.

## Kesimpulan

Uji Indonesia di ASEAN dan PBB menunjukkan bahwa satu node negara bisa dipakai oleh dua relasi dengan tahun bergabung yang berbeda. Uji penghapusan menunjukkan bahwa negara tetap tersimpan ketika organisasinya dihapus, dan relasi yang menunjuk ke negara ikut dibersihkan ketika negara dihapus.

## Referensi

- Brief tugas besar dan revisi asisten praktikum.
- Slide teori *Singly Linked List* dan *Multi Linked List*.
- [Contoh Multi Linked List Bentuk III-B](https://github.com/ASD-ADF/ASD_MultiList/blob/master/asset/03B.png).
- [African Union — Daftar negara anggota](https://au.int/en/AU_Member_States).
