# kerupuk-kering-3
Tugas Rancang - Asistensi Dasar - Dasar Pemrograman - C Th 2026/2027

# 🖥️ Program Aplikasi C Berbasis Console

Program aplikasi berbasis bahasa **C** yang berjalan pada Windows Command Prompt atau terminal. Program ini dibuat sebagai proyek pembelajaran pemrograman dasar dengan menggabungkan beberapa konsep, seperti percabangan, perulangan, array, struct, fungsi, validasi input, serta manipulasi tampilan console.

Program dilengkapi dengan sistem login, menu utama interaktif, animasi teks, dan lima fitur utama.

## 📌 Daftar Fitur

### 1. Rumah Pola
Menampilkan pola karakter secara terstruktur menggunakan perulangan dan fungsi. Fitur ini memperkenalkan konsep nested loop (perulangan bersarang).

### 2. Batu, Kertas, Gunting
Permainan sederhana antara pengguna dan komputer.
- Pengguna memilih Batu, Kertas, atau Gunting.
- Komputer menentukan pilihan secara acak.
- Program menentukan pemenang berdasarkan aturan permainan.
- Pengguna dapat mengulang permainan atau kembali ke menu utama.

### 3. Data Mahasiswa
Program pengelolaan data mahasiswa menggunakan `struct` dan array.
- Menambahkan data mahasiswa.
- Menampilkan seluruh data mahasiswa.
- Mengubah data mahasiswa.
- Menghapus data mahasiswa.
- Menampilkan waktu pembaruan data.

**Catatan:** Data hanya disimpan sementara di memori selama program berjalan. Data tidak tersimpan secara permanen ke database atau file.

### 4. Bendera
Menampilkan gambar bendera menggunakan karakter console dengan ukuran yang dapat ditentukan pengguna. Fitur ini menggunakan manipulasi warna dan posisi kursor pada Windows Console.

### 5. Author
Menampilkan informasi anggota atau pembuat program menggunakan animasi teks dan efek tampilan console.

## 🔐 Sistem Login

Program menggunakan sistem autentikasi sederhana sebelum pengguna dapat mengakses menu utama.

| Informasi | Nilai |
|---|---|
| Username | `admin` |
| Password | `123` |
| Maksimal percobaan | 3 kali |

Password ditampilkan dalam bentuk karakter bintang (`*`) ketika diketik.

> **Peringatan:** Kredensial tersebut hanya untuk demonstrasi dan pembelajaran. Jangan menggunakan kredensial bawaan ini untuk sistem yang digunakan secara nyata.

## 🛠️ Teknologi dan Library

Program dibuat menggunakan bahasa C dengan beberapa library berikut:

| Library | Kegunaan |
|---|---|
| `stdio.h` | Input dan output |
| `stdlib.h` | Fungsi umum dan angka acak |
| `string.h` | Manipulasi string |
| `time.h` | Pengelolaan waktu |
| `windows.h` | Manipulasi Windows Console dan jeda |
| `conio.h` | Membaca input keyboard tanpa menampilkan karakter asli |

## 💻 Persyaratan Sistem

- Sistem operasi Windows.
- Compiler C, seperti GCC melalui MinGW atau MinGW-w64.
- Visual Studio Code (opsional).
- Terminal atau Command Prompt.

**Catatan:** Program menggunakan library khusus Windows, sehingga tidak dirancang untuk langsung dikompilasi pada Linux atau macOS tanpa penyesuaian kode.

## 🚀 Cara Menjalankan Program

### 1. Clone Repository

Buka terminal, kemudian jalankan:

```bash
git clone https://github.com/ernestviktor/kerupuk-kering-3.git
```

### 2. Masuk ke Folder Proyek

```bash
cd kerupuk-kering-3
```

### 3. Compile Program

Jika file utama bernama `TR-KerupukKering.c`, jalankan:

```bash
gcc main.c -o TR-KerupukKering.exe
```

### 4. Jalankan Program

```bash
TR-KerupukKering.exe
```

Atau melalui terminal Windows:

```bash
.\TR-KerupukKering.exe
```

## 📚 Konsep Pemrograman yang Digunakan

Proyek ini menerapkan beberapa materi dasar bahasa C:

- **Header File:** Menggunakan library untuk menyediakan fungsi tambahan.
- **Variabel dan Konstanta:** Menyimpan data dan nilai tetap.
- **Tipe Data:** Menggunakan `int`, `float`, `char`, dan tipe data lainnya.
- **Percabangan:** Menggunakan `if`, `else`, dan `switch`.
- **Perulangan:** Menggunakan `for`, `while`, dan `do-while`.
- **Array:** Menyimpan kumpulan data dalam satu variabel.
- **Struct:** Mengelompokkan beberapa informasi dalam satu struktur.
- **Function:** Membagi program menjadi beberapa fungsi agar lebih terorganisasi.
- **String Manipulation:** Mengolah teks menggunakan fungsi dari `string.h`.
- **Input Validation:** Memastikan masukan pengguna sesuai dengan ketentuan.
- **Random Number:** Menghasilkan pilihan komputer secara acak.
- **Console Manipulation:** Mengatur warna, posisi kursor, dan animasi pada terminal Windows.

## 📂 Struktur Proyek

```text
kerupuk-kering-3/
│
├── TR-KerupukKering.c
└── README.md
```

Keterangan:
- `TR-KerupukKering.c` : Berisi seluruh kode sumber program.
- `README.md` : Dokumentasi proyek dan panduan penggunaan.

## 👥 Kontributor

Proyek ini dikembangkan sebagai bagian dari pembelajaran pemrograman bahasa C.

| Nama | Peran |
|---|---|
| Ernest Viktor Syampe Limbong | Batu Kertas Gunting - Data Mahasiswa |
| Reza Dwi Saputra | Bendera |
| Agaphe Abel | Rumah Pola - Exit |
| Gresia Destiana Permata Hati | Author |

## 🎯 Tujuan Proyek

Proyek ini bertujuan untuk menerapkan konsep dasar pemrograman bahasa C ke dalam sebuah aplikasi console interaktif. Melalui proyek ini, diharapkan pengguna dapat memahami bagaimana berbagai konsep pemrograman digabungkan menjadi satu program yang terstruktur dan fungsional.

---

**Developed with C Programming Language**


