# Sistem Anggota Himpunan Kenegaraan

Tugas besar Struktur Data S1 Rekayasa Perangkat Lunak. Program terminal C++ memakai dua list utama. `ListOrganisasi` menyimpan organisasi dan `ListNegara` menyimpan negara. Setiap organisasi memiliki `ListRelasi` dengan pointer menuju negara yang sama, sehingga tiap negara cukup disimpan sekali.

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
| [negara.cpp](negara.cpp) | Operasi daftar negara, poin kontribusi, dan peringkat |
| [organisasi.cpp](organisasi.cpp) | Operasi daftar organisasi |
| [keanggotaan.cpp](keanggotaan.cpp) | Relasi organisasi dengan negara, anggota aktif, dan blacklist |

## Menjalankan lewat Code::Blocks

1. Buka [SistemAnggotaHimpunanKenegaraan.cbp](SistemAnggotaHimpunanKenegaraan.cbp) lewat **File → Open**.
2. Pilih target **Debug**, lalu tekan **F9** (**Build and Run**).
3. Ketik **16** untuk melihat seluruh struktur demo, **17** untuk peringkat negara ter-aktif, dan **0** untuk keluar.

Target **Release** memulai program dengan daftar kosong. File proyek memakai **GNU GCC Compiler** (MinGW) dan C++17.

## Menjalankan lewat CMake di Windows

Gunakan compiler C++17, CMake, dan MinGW Make. Jika menggunakan MinGW bawaan Code::Blocks di lokasi berikut, jalankan baris pertama untuk menambahkan compiler, CMake, dan runtime MinGW ke PATH sesi PowerShell. Sesuaikan lokasi bila instalasi berbeda.

```powershell
$env:Path = 'C:\Program Files\CodeBlocks\MinGW\bin;' + $env:Path
cmake -S . -B build -G 'MinGW Makefiles'
cmake --build build
.\build\kenegaraan.exe --demo
```

Pilih **16** untuk melihat seluruh struktur atau **17** untuk melihat peringkat. Di menu **12**, masukkan `PBB` lalu `IDN` untuk mencari keanggotaan Indonesia. Untuk Uni Afrika, masukkan `UA` lalu `ZAF`. Semua kode peka huruf besar/kecil.

Jalankan `.\build\kenegaraan.exe` tanpa argumen untuk mulai kosong. Nilai poin dan contoh blacklist pada demo merupakan simulasi.

| Menu | Operasi |
| --- | --- |
| 1–4 | Tambah, hapus, cari, dan tampilkan organisasi |
| 5–9 | Tambah, hapus, cari, dan tampilkan negara serta ubah poin kontribusi |
| 10–15 | Tambah, hapus, cari, dan tampilkan anggota serta kelola blacklist per organisasi |
| 16 | Tampilkan organisasi, keanggotaan, blacklist, dan daftar seluruh negara |
| 17 | Tampilkan peringkat negara berdasarkan poin kontribusi |
| 0 | Keluar |

## Menjalankan pengujian

Setelah membangun program, jalankan perintah berikut di sesi PowerShell yang sama.

```powershell
ctest --test-dir build --output-on-failure
.\build\uji_mll.exe
```
