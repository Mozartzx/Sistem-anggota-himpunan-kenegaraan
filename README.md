# Sistem Anggota Himpunan Kenegaraan

Program konsol C++ untuk mengelola keanggotaan negara di organisasi antarnegara. Indonesia, misalnya, bisa tercatat di ASEAN dan PBB dengan tahun bergabung yang berbeda. Kedua relasi menunjuk ke satu data Indonesia di `ListNegara`.

Proyek ini dibuat untuk Tugas Besar Struktur Data S1 Rekayasa Perangkat Lunak.

| Keterangan | Data                 |
| ---------- | -------------------- |
| Kelompok   | Gw EsEr              |
| Ketua      | Fanan Agfian Mozart  |
| Anggota    | Raihan Yassar Tsaqib |

[Buka laporan tugas besar](LAPORAN.md) untuk melihat diagram ADT, penjelasan pointer, dan hasil pengujian.

## Struktur kode

| File | Isi |
| --- | --- |
| [sistem_keanggotaan.h](sistem_keanggotaan.h) | Struct data, node, list, dan deklarasi fungsi MLL |
| [main.cpp](main.cpp) | Program utama, menu, masukan pengguna, dan data demo |
| [negara.cpp](negara.cpp) | Operasi daftar negara, poin kontribusi, dan peringkat |
| [organisasi.cpp](organisasi.cpp) | Operasi daftar organisasi |
| [keanggotaan.cpp](keanggotaan.cpp) | Operasi relasi, blacklist, tampilan struktur, dan pembersihan node |
| [tests/uji_mll.cpp](tests/uji_mll.cpp) | Pengujian operasi MLL |

## Menjalankan lewat Code::Blocks

1. Buka [SistemAnggotaHimpunanKenegaraan.cbp](SistemAnggotaHimpunanKenegaraan.cbp) lewat **File → Open**.
2. Pilih **Debug**, lalu tekan **F9** untuk build dan menjalankan program dengan data demo.
3. Dari menu utama, pilih **4** untuk melihat organisasi, anggota, blacklist, dan seluruh negara.

Pilih target **Release** untuk mulai dari list kosong. Proyek memakai GNU GCC Compiler (MinGW) dan C++17.

## Menjalankan lewat CMake di Windows

Gunakan compiler C++17, CMake, dan MinGW Make. Jika menggunakan MinGW bawaan Code::Blocks di lokasi berikut, jalankan baris pertama untuk menambahkan compiler, CMake, dan runtime MinGW ke PATH sesi PowerShell. Sesuaikan lokasi bila instalasi berbeda.

```powershell
$env:Path = 'C:\Program Files\CodeBlocks\MinGW\bin;' + $env:Path
cmake -S . -B build -G 'MinGW Makefiles'
cmake --build build
.\build\kenegaraan.exe --demo
```

Jalankan `.\build\kenegaraan.exe` tanpa `--demo` untuk mulai dari list kosong.

## Menu

| Pilihan | Aksi |
| --- | --- |
| 1 | Kelola organisasi |
| 2 | Kelola negara dan poin kontribusi |
| 3 | Kelola keanggotaan dan blacklist |
| 4 | Lihat seluruh struktur |
| 5 | Lihat peringkat negara |
| 0 | Keluar |

Untuk mencari Indonesia di PBB, pilih **3 → 3**, lalu masukkan `PBB` dan `IDN`. Program menampilkan status aktif dan tahun bergabung 1950. Kode peka huruf besar dan kecil.

Saat muncul **Blank Enter untuk kembali**, tekan **Enter** dengan kolom pilihan kosong. Gunakan **0** di menu utama untuk keluar.

Data demo berisi **5 organisasi, 19 negara, 20 relasi aktif, dan 1 relasi blacklist**. Poin kontribusi dan blacklist di demo merupakan simulasi. Perubahan data selama program berjalan hanya tersimpan di memori.

## Menjalankan pengujian

Setelah membangun program, jalankan perintah berikut di sesi PowerShell yang sama.

```powershell
ctest --test-dir build --output-on-failure
.\build\uji_mll.exe
```
