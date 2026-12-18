# Sistem Anggota Himpunan Kenegaraan

Tugas besar Struktur Data S1 Rekayasa Perangkat Lunak. Program terminal C++ memakai tiga list utama yang sejajar. `ListBenua` menyimpan benua, `ListOrganisasi` menyimpan data master organisasi, dan `ListNegara` menyimpan data master negara. Benua merujuk ke organisasi lewat `OrganizationRefList`. Organisasi merujuk ke negara lewat `ListRelasi`. Setiap negara menunjuk ke satu benua asal lewat `benuaAsal`.

| Keterangan | Data                 |
| ---------- | -------------------- |
| Kelompok   | Gw EsEr              |
| Ketua      | Fanan Agfian Mozart  |
| Anggota    | Raihan Yassar Tsaqib |

[Laporan tugas besar](LAPORAN.md) berisi tujuan, studi kasus, diagram class dan ADT, rujukan kode, hasil pengujian, analisis, serta kesimpulan.

## Struktur kode

| File | Isi |
| --- | --- |
| [sistem_keanggotaan.h](sistem_keanggotaan.h) | Tipe data, node, list, dan deklarasi operasi MLL |
| [main.cpp](main.cpp) | Program utama, menu, masukan pengguna, dan data demo |
| [benua.cpp](benua.cpp) | Operasi daftar benua dan tampilan seluruh struktur |
| [negara.cpp](negara.cpp) | Operasi daftar negara, poin kontribusi, dan peringkat |
| [organisasi.cpp](organisasi.cpp) | Operasi daftar master organisasi dan rujukan benua |
| [keanggotaan.cpp](keanggotaan.cpp) | Relasi organisasi dengan negara, anggota aktif, dan blacklist |

## Menjalankan lewat Code::Blocks

1. Buka [SistemAnggotaHimpunanKenegaraan.cbp](SistemAnggotaHimpunanKenegaraan.cbp) lewat **File → Open**.
2. Pilih target **Debug**, lalu tekan **F9** (**Build and Run**).
3. Ketik **20** untuk melihat seluruh struktur demo, **21** untuk peringkat negara ter-aktif, dan **0** untuk keluar.

Target **Release** memulai program dengan daftar kosong. File proyek memakai **GNU GCC Compiler** (MinGW) dan C++17.

## Menjalankan lewat CMake di Windows

Gunakan compiler C++17, CMake, dan MinGW Make. Jika menggunakan MinGW bawaan Code::Blocks di lokasi berikut, jalankan baris pertama untuk menambahkan compiler, CMake, dan runtime MinGW ke PATH sesi PowerShell. Sesuaikan lokasi bila instalasi berbeda.

```powershell
$env:Path = 'C:\Program Files\CodeBlocks\MinGW\bin;' + $env:Path
cmake -S . -B build -G 'MinGW Makefiles'
cmake --build build
.\build\kenegaraan.exe --demo
```

Pilih **20** untuk melihat struktur per benua, **21** untuk peringkat negara berdasarkan poin kontribusi, atau **24** untuk melihat daftar master organisasi. Contoh pencarian anggota melalui menu **16** adalah `ASIA → PBB → IDN` atau `EROPA → PBB → IDN`. Kedua jalur mengakses organisasi dan relasi yang sama. Untuk Uni Afrika, coba `AFRIKA → UA → ZAF`. Semua kode peka huruf besar/kecil.

Jalankan `.\build\kenegaraan.exe` tanpa argumen untuk mulai kosong. Nilai poin dan contoh blacklist pada demo merupakan simulasi.

| Menu | Operasi |
| --- | --- |
| 1–4 | Tambah, hapus, cari, dan tampilkan **benua** |
| 5–9 | Tambah, hapus, cari, tampilkan **negara** di benua, serta ubah poin kontribusi |
| 10–13 | Daftarkan organisasi beserta rujukan awal, hapus organisasi dari sistem, cari atau tampilkan organisasi melalui benua |
| 14–19 | Tambah, hapus, cari, tampilkan anggota, serta **blacklist / cabut blacklist** negara pada organisasi |
| 20 | Tampilkan seluruh struktur (`Benua -> Organisasi -> Negara`) |
| 21 | Tampilkan daftar negara ter-aktif (diurutkan dari poin kontribusi tertinggi) |
| 22 | Hubungkan organisasi yang sudah terdaftar ke benua lain |
| 23 | Lepas rujukan organisasi dari benua |
| 24 | Tampilkan daftar master organisasi |
| 0 | Keluar |

## Menjalankan pengujian

Setelah membangun program, jalankan perintah berikut di sesi PowerShell yang sama.

```powershell
ctest --test-dir build --output-on-failure
.\build\uji_mll.exe
```
