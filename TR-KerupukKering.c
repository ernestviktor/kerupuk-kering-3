// Header Library File
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <conio.h> /* TAMBAHAN: untuk _getch() agar password tampil bintang (*) */

#define NORMAL 0x1F
#define ATAS 0x40
#define BAWAH 0xF0

/* Konfigurasi kredensial dan batas percobaan login OLEH ABEL*/
#define LOGIN_USER "admin"
#define LOGIN_PASS "123"
#define MAKS_COBA 3

HANDLE hOut, hIn;

/* UBAH: deklarasi awal agar gotoxy dan ukuranLayar bisa dipakai di semua menu */
void gotoxy(int x, int y);
void ukuranLayar(int *lebar, int *tinggi);

/* ---------- FUNGSI BANTU ---------- */
void bersihkanBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void jeda(void) {
    printf("\nTekan Enter untuk kembali...");
    getchar();
}

/* ---------- 1. RUMAH POLA (DARI TEMAN) ---------- */
void cetakKarakter(char c, int jumlah) {
    int i;
    for (i = 0; i < jumlah; i++) putchar(c);
}

void rumahPola(void) {
    int tinggi, i;
    char bahan, ulang;

    do {
        int w, h, startX, startY;
        ulang = 'y';
        system("cls");
        /* UBAH: posisikan judul dan input Rumah Pola di tengah layar */
        ukuranLayar(&w, &h);
        startX = (w - 32) / 2;
        startY = 2;
        gotoxy(startX, startY);     printf("========== RUMAH POLA ==========");
        gotoxy(startX, startY + 1); printf("Masukkan tinggi rumah (1-15): ");
        if (scanf("%d", &tinggi) != 1) {
            bersihkanBuffer();
            gotoxy(startX, startY + 3); printf("Input harus angka!");
            jeda();
            continue;
        }
        bersihkanBuffer();

        if (tinggi < 1 || tinggi > 15) {
            gotoxy(startX, startY + 3); printf("Tinggi harus 1 sampai 15.");
            jeda();
            continue;
        }

        /* UBAH: posisikan input karakter bahan, pola rumah, dan Buat lagi di tengah */
        gotoxy(startX, startY + 2); printf("Masukkan karakter bahan: ");
        scanf(" %c", &bahan);
        bersihkanBuffer();

        printf("\033[92m\n");
        for (i = 0; i < tinggi; i++) {
            cetakKarakter(' ', startX + 2 + tinggi * 2);
            cetakKarakter(bahan, tinggi);
            putchar('\n');
        }
        for (i = 1; i <= tinggi; i++) {
            cetakKarakter(' ', startX + 2 + tinggi - i);
            cetakKarakter(bahan, i * 2 - 1 + tinggi * 3);
            putchar('\n');
        }
        for (i = 0; i < tinggi; i++) {
            cetakKarakter(' ', startX + 2);
            cetakKarakter(bahan, tinggi * 5);
            putchar('\n');
        }
        printf("\033[0m\n");

        cetakKarakter(' ', startX);
        printf("Buat lagi? (y/t): ");
        scanf(" %c", &ulang);
        bersihkanBuffer();
    } while (ulang == 'y' || ulang == 'Y');
}


/* ---------- 2. BATU GUNTING KERTAS ---------- OLEH ERNEST*/
void batuGuntingKertas(void) {
    int pemain, komputer;
    char ulang;

    do {
        int w, h, startX, startY;
        ulang = 'y';
        system("cls");
        /* UBAH: hitung posisi tengah layar untuk menu Batu Gunting Kertas */
        ukuranLayar(&w, &h);
        startX = (w - 41) / 2;
        startY = (h - 12) / 2;

        gotoxy(startX, startY);     printf("========== BATU GUNTING KERTAS ==========");
        gotoxy(startX, startY + 1); printf("1. Batu");
        gotoxy(startX, startY + 2); printf("2. Kertas");
        gotoxy(startX, startY + 3); printf("3. Gunting");
        gotoxy(startX, startY + 4); printf("0. Kembali");
        gotoxy(startX, startY + 5); printf("Pilihan kamu: ");

        if (scanf("%d", &pemain) != 1) {
            bersihkanBuffer();
            gotoxy(startX, startY + 7); printf("Input harus angka!");
            Sleep(1000);
            continue;
        }
        bersihkanBuffer();

        if (pemain == 0) return;
        if (pemain < 1 || pemain > 3) {
            gotoxy(startX, startY + 7); printf("Pilihan tidak valid!");
            Sleep(1000);
            continue;
        }

        /* UBAH: posisikan hasil dan pertanyaan Main lagi di tengah layar */
        komputer = rand() % 3 + 1;
        gotoxy(startX, startY + 7);  printf("Kamu    : %s", pemain == 1 ? "Batu" : pemain == 2 ? "Kertas" : "Gunting");
        gotoxy(startX, startY + 8);  printf("Komputer: %s", komputer == 1 ? "Batu" : komputer == 2 ? "Kertas" : "Gunting");

        if (pemain == komputer) {
            gotoxy(startX, startY + 10); printf("Hasil: SERI!");
        } else if ((pemain == 1 && komputer == 3) ||
                (pemain == 2 && komputer == 1) ||
                (pemain == 3 && komputer == 2)) {
            gotoxy(startX, startY + 10); printf("Hasil: KAMU MENANG!");
        } else {
            gotoxy(startX, startY + 10); printf("Hasil: KAMU KALAH!");
        }

        gotoxy(startX, startY + 12); printf("Main lagi? (y/t): ");
        scanf(" %c", &ulang);
        bersihkanBuffer();
    } while (ulang == 'y' || ulang == 'Y');
}

/* ---------- 3. DATA MAHASISWA ---------- OLEH ERNEST*/
#define MAKS 100 /* Batas maksimal data mahasiswa yang bisa disimpan */

/* Struct untuk menyimpan 1 data mahasiswa: nama, waktu update, dan nilai */
struct Mahasiswa {
    char nama[50], waktu[30];
    float nilai;
};

/* Fungsi utama menu Data Nilai Mahasiswa (CRUD: Create, Read, Update, Delete) */
void dataMahasiswa(void) {
    struct Mahasiswa data[MAKS]; /* Array untuk menampung hingga 100 data mahasiswa */
    int jumlah = 0;              /* Menyimpan jumlah data yang sedang tersimpan */
    int pilih, i, j, n, ketemu;  /* Variabel bantu untuk menu, perulangan, dan pencarian */
    char cari[50];               /* Menyimpan nama yang dicari saat Update atau Hapus */
    time_t t;                    /* Variabel waktu sistem untuk mencatat waktu update */

    do {
        int w, h, startX, startY;
        pilih = -1;
        system("color 1F"); /* Mengubah warna latar biru (1) dan teks putih (F) */
        system("cls");      /* Membersihkan layar konsol */
        /* UBAH: hitung posisi tengah layar untuk menu Data Nilai Mahasiswa */
        ukuranLayar(&w, &h);
        startX = (w - 35) / 2;
        startY = (h - 9) / 2;

        gotoxy(startX, startY);     printf("=== MENU DATA NILAI MAHASISWA ===");
        gotoxy(startX, startY + 1); printf("1. Tambah Data");
        gotoxy(startX, startY + 2); printf("2. Lihat Data");
        gotoxy(startX, startY + 3); printf("3. Update Nilai");
        gotoxy(startX, startY + 4); printf("4. Hapus Data");
        gotoxy(startX, startY + 5); printf("5. Keluar");
        gotoxy(startX, startY + 6); printf("Pilih menu: ");

        /* Validasi input menu: pastikan user memasukkan angka */
        if (scanf("%d", &pilih) != 1) {
            bersihkanBuffer(); /* Membuang sisa karakter salah di buffer input */
            printf("  Input harus angka!\n");
            Sleep(1000);
            continue;
        }
        bersihkanBuffer(); /* Membersihkan karakter newline (\n) setelah scanf */

        switch (pilih) {
            case 1: /* TAMBAH DATA - Warna Oren */
                system("color 6F"); /* Mengubah warna latar oren (6) dan teks putih (F) */
                system("cls");
                /* UBAH: posisikan judul Tambah Data di tengah layar */
                ukuranLayar(&w, &h);
                gotoxy((w - 35) / 2, 2); printf("=== TAMBAH DATA NILAI MAHASISWA ===");
                gotoxy(0, 4);
                while (1) {
                    printf("  Masukkan jumlah mahasiswa yang ingin ditambah (0 untuk keluar): ");
                    /* Validasi jumlah: harus angka dan tidak boleh negatif */
                    if (scanf("%d", &n) != 1 || n < 0) {
                        bersihkanBuffer();
                        printf("  Input tidak valid! Masukkan angka positif.\n");
                        continue;
                    }
                    bersihkanBuffer();
                    /* Cek agar total data tidak melebihi kapasitas array (MAKS) */
                    if (jumlah + n > MAKS) {
                        printf("  Kapasitas penuh! Maksimal %d data.\n", MAKS);
                        continue;
                    }
                    break;
                }
                if (n == 0) break; /* Jika user ketik 0, kembali ke menu data mahasiswa */

                for (i = 0; i < n; i++) {
                    printf("\n  Masukkan nama mahasiswa ke-%d: ", i + 1);
                    fgets(data[jumlah].nama, sizeof(data[jumlah].nama), stdin); /* Baca nama termasuk spasi */
                    data[jumlah].nama[strcspn(data[jumlah].nama, "\n")] = '\0'; /* Hapus enter di akhir string */

                    while (1) {
                        printf("  Masukkan nilai mahasiswa: ");
                        /* Validasi nilai: harus angka antara 0 sampai 100 */
                        if (scanf("%f", &data[jumlah].nilai) != 1 || data[jumlah].nilai < 0 || data[jumlah].nilai > 100) {
                            bersihkanBuffer();
                            printf("  Input nilai tidak valid! Masukkan angka 0 - 100.\n");
                            continue;
                        }
                        bersihkanBuffer();
                        break;
                    }

                    /* Ambil waktu saat ini dan ubah ke teks menggunakan ctime() */
                    t = time(NULL);
                    strcpy(data[jumlah].waktu, ctime(&t));
                    data[jumlah].waktu[strcspn(data[jumlah].waktu, "\n")] = '\0'; /* Hapus enter bawaan ctime */
                    jumlah++; /* Tambah jumlah data tersimpan */
                }
                printf("\n  Data berhasil ditambahkan!\n");
                printf("  Tekan ENTER untuk kembali ke menu...");
                getchar(); /* Menahan layar sampai user menekan Enter */
                break;

            case 2: /* LIHAT DATA - Warna Putih Background Font Hitam */
                system("color 0F"); /* Mengubah warna latar Hitam (0) dan teks Putih (F) */
                system("cls");
                /* UBAH: hitung posisi tengah layar untuk tabel Daftar Nilai Mahasiswa */
                ukuranLayar(&w, &h);
                startX = (w - 68) / 2;
                startY = (h - (jumlah + 8)) / 2;
                if (startY < 1) startY = 1;

                gotoxy(startX + 18, startY); printf("=== DAFTAR NILAI MAHASISWA ===");
                if (jumlah == 0) {
                    gotoxy(startX + 20, startY + 2); printf("Belum ada data mahasiswa.");
                } else {
                    /* Cetak header tabel */
                    gotoxy(startX, startY + 2); printf("+----+------------------------+---------+--------------------------+");
                    gotoxy(startX, startY + 3); printf("| No | Nama Mahasiswa         | Nilai   | Waktu Update             |");
                    gotoxy(startX, startY + 4); printf("+----+------------------------+---------+--------------------------+");
                    /* Perulangan untuk mencetak setiap baris data mahasiswa */
                    for (i = 0; i < jumlah; i++) {
                        gotoxy(startX, startY + 5 + i);
                        printf("| %-2d | %-22s | %7.2f | %-24s |",
                               i + 1, data[i].nama, data[i].nilai, data[i].waktu);
                    }
                    gotoxy(startX, startY + 5 + jumlah);
                    printf("+----+------------------------+---------+--------------------------+");
                }
                gotoxy(startX + 15, startY + 7 + jumlah);
                printf("Tekan ENTER untuk kembali ke menu...");
                getchar();
                break;

            case 3: /* UPDATE NILAI - Warna Ungu */
                system("color 5F");
                system("cls");
                /* UBAH: posisikan judul Update Nilai di tengah layar */
                ukuranLayar(&w, &h);
                gotoxy((w - 31) / 2, 2); printf("=== UPDATE NILAI MAHASISWA ===");
                gotoxy(0, 4);
                printf("  Masukkan nama mahasiswa yang ingin diupdate (0 untuk keluar): ");
                fgets(cari, sizeof(cari), stdin);
                cari[strcspn(cari, "\n")] = '\0';
                if (strcmp(cari, "0") == 0) break; /* Keluar jika user mengetik 0 */

                ketemu = 0; /* Penanda apakah data ditemukan (0 = belum, 1 = ketemu) */
                for (i = 0; i < jumlah; i++) {
                    /* Bandingkan nama di array dengan nama yang dicari */
                    if (strcmp(data[i].nama, cari) == 0) {
                        ketemu = 1;
                        printf("\n  Data ditemukan! Nilai lama: %.2f\n", data[i].nilai);
                        while (1) {
                            printf("  Masukkan nilai baru: ");
                            if (scanf("%f", &data[i].nilai) != 1 || data[i].nilai < 0 || data[i].nilai > 100) {
                                bersihkanBuffer();
                                printf("  Input nilai tidak valid! Masukkan angka 0 - 100.\n");
                                continue;
                            }
                            bersihkanBuffer();
                            break;
                        }
                        /* Perbarui waktu update dengan waktu terbaru */
                        t = time(NULL);
                        strcpy(data[i].waktu, ctime(&t));
                        data[i].waktu[strcspn(data[i].waktu, "\n")] = '\0';
                        printf("\n  Nilai berhasil diupdate!\n");
                        break;
                    }
                }
                if (!ketemu) {
                    printf("\n  Data tidak ditemukan!\n");
                }
                printf("  Tekan ENTER untuk kembali ke menu...");
                getchar();
                break;

            case 4: /* HAPUS DATA - Warna Merah */
                system("color 4F"); /* Mengubah warna latar merah (4) dan teks putih (F) */
                system("cls");
                /* UBAH: posisikan judul Hapus Data di tengah layar */
                ukuranLayar(&w, &h);
                gotoxy((w - 30) / 2, 2); printf("=== HAPUS DATA MAHASISWA ===");
                gotoxy(0, 4);
                printf("  Masukkan nama mahasiswa yang ingin dihapus (0 untuk keluar): ");
                fgets(cari, sizeof(cari), stdin);
                cari[strcspn(cari, "\n")] = '\0';
                if (strcmp(cari, "0") == 0) break; /* Keluar jika user mengetik 0 */

                ketemu = 0;
                for (i = 0; i < jumlah; i++) {
                    if (strcmp(data[i].nama, cari) == 0) {
                        ketemu = 1;
                        /* Geser semua data di sebelah kanan ke kiri untuk menimpa data yang dihapus */
                        for (j = i; j < jumlah - 1; j++) {
                            data[j] = data[j + 1];
                        }
                        jumlah--; /* Kurangi jumlah data karena 1 data sudah dihapus */
                        printf("\n  Data berhasil dihapus!\n");
                        break;
                    }
                }
                if (!ketemu) {
                    printf("\n  Data tidak ditemukan!\n");
                }
                printf("  Tekan ENTER untuk kembali ke menu...");
                getchar();
                break;

            case 5: /* KELUAR - Menghentikan perulangan do-while dan kembali ke menu utama */
                break;

            default:
                printf("  Pilihan tidak tersedia.\n");
                Sleep(1000);
        }
    } while (pilih != 5); /* Ulangi terus selama user belum memilih 5 (Keluar) */
}

/* ---------- 4. BENDERA (DARI TEMAN) ----------  OLEH REZA*/

#define WARNA_NORMAL 0x05   /* latar hitam (0), font ungu tua (5) */
#define WARNA_ATAS   0x40   /* latar merah (4), font hitam (0) */
#define WARNA_BAWAH  0xF0   /* latar putih terang (F), font hitam (0) */
#define DELAY        10     /* jeda animasi per kotak (ms) */

HANDLE hOut, hIn;

/* UBAH: deklarasi awal agar gotoxy dan ukuranLayar bisa dipakai di semua menu */
void gotoxy(int x, int y);
void ukuranLayar(int *lebar, int *tinggi);

/* Fungsi: bacaTombol
 * Tujuan: Membaca satu penekanan tombol keyboard secara langsung tanpa
 *         menunggu tombol Enter, setelah membersihkan input lama di buffer.
 */
char bacaTombol() {
    INPUT_RECORD ir;
    DWORD n;

    FlushConsoleInputBuffer(hIn);          /* buang tombol lama */
    while (1) {
        ReadConsoleInputA(hIn, &ir, 1, &n);
        if (ir.EventType == KEY_EVENT && ir.Event.KeyEvent.bKeyDown) {
            if (ir.Event.KeyEvent.wVirtualKeyCode == VK_RETURN) return '\r';
            if (ir.Event.KeyEvent.uChar.AsciiChar != 0)
                return ir.Event.KeyEvent.uChar.AsciiChar;
        }
    }
}

/* Fungsi: hapusBaris
 * Tujuan: Menghapus teks dan atribut warna dari 'barisAwal' hingga posisi
 *         kursor saat ini menggunakan spasi, lalu mengembalikan kursor ke
 *         'barisAwal'. Digunakan untuk mereset baris input/pesan error.
 */
void hapusBaris(SHORT barisAwal) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    COORD awal = {0, barisAwal};
    DWORD tertulis, jumlah;

    GetConsoleScreenBufferInfo(hOut, &info);
    jumlah = (info.dwCursorPosition.Y - barisAwal + 1) * info.dwSize.X;
    FillConsoleOutputCharacterA(hOut, ' ', jumlah, awal, &tertulis);
    FillConsoleOutputAttribute(hOut, WARNA_NORMAL, jumlah, awal, &tertulis);
    SetConsoleCursorPosition(hOut, awal);
}

/* Fungsi: readInt
 * Tujuan: Membaca satu baris input teks, membersihkan sisa karakter jika
 *         melebihi buffer, lalu memvalidasi apakah seluruhnya adalah
 *         bilangan bulat. Mengembalikan 1 jika valid dan 0 jika tidak valid.
 */
int readInt(int *hasil) {
    char buffer[100];
    char *akhir;
    long nilai;

    if (fgets(buffer, sizeof(buffer), stdin) == NULL) return 0;
    if (strchr(buffer, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }

    nilai = strtol(buffer, &akhir, 10);
    if (akhir == buffer) return 0;          /* tidak ada angka (mis. hanya Enter) */
    while (*akhir == ' ' || *akhir == '\t' || *akhir == '\r' || *akhir == '\n')
        akhir++;
    if (*akhir != '\0') return 0;           /* ada huruf setelah angka */

    *hasil = (int) nilai;
    return 1;
}

/* Fungsi: gambarBagian
 * Tujuan: Menggambar satu bagian horizontal bendera setinggi 'tinggi' dan
 *         selebar 'tinggi * 5' dengan warna tertentu, sambil memberi jeda
 *         waktu agar terlihat beranimasi.
 */
void gambarBagian(int tinggi, WORD warna) {
    int i, j;
    for (i = 0; i < tinggi; i++) {
        for (j = 0; j < tinggi * 5; j++) {
            SetConsoleTextAttribute(hOut, warna);
            putchar(' ');
            SetConsoleTextAttribute(hOut, WARNA_NORMAL);
            fflush(stdout);
            Sleep(DELAY);
        }
        putchar('\n');
    }
}

/* Fungsi: bersihkanLayar
 * Tujuan: Mengisi seluruh area buffer konsol dengan spasi berwarna
 *         WARNA_NORMAL dan memindahkan kursor kembali ke pojok kiri atas (0, 0).
 */
void bersihkanLayar() {
    CONSOLE_SCREEN_BUFFER_INFO info;
    COORD awal = {0, 0};
    DWORD tertulis, jumlah;

    GetConsoleScreenBufferInfo(hOut, &info);
    jumlah = info.dwSize.X * info.dwSize.Y;
    SetConsoleTextAttribute(hOut, WARNA_NORMAL);
    FillConsoleOutputCharacterA(hOut, ' ', jumlah, awal, &tertulis);
    FillConsoleOutputAttribute(hOut, WARNA_NORMAL, jumlah, awal, &tertulis);
    SetConsoleCursorPosition(hOut, awal);
}

/* Fungsi: bendera
 * Tujuan: Mengatur alur utama program dalam perulangan: menampilkan judul,
 *         meminta input tinggi bendera yang valid, menggambar bagian atas dan
 *         bawah bendera, lalu memproses pilihan ulang (U) atau keluar (X).
 */
void bendera() {
    int tinggi;
    char pilihan;
    CONSOLE_SCREEN_BUFFER_INFO info;
    SHORT barisInput;

    while (1) {
        bersihkanLayar();
        /* UBAH: posisikan judul Bendera di tengah layar */
        {
            int w, h;
            ukuranLayar(&w, &h);
            gotoxy((w - 32) / 2, 1); puts("================================");
            gotoxy((w - 32) / 2, 2); puts("=           Bendera            =");
            gotoxy((w - 32) / 2, 3); puts("================================");
        }

        /* ---- Input tinggi, ulangi sampai valid ---- */
        GetConsoleScreenBufferInfo(hOut, &info);
        barisInput = info.dwCursorPosition.Y;   /* ingat posisi baris input */

        while (1) {
            printf("Masukkan tinggi bendera: ");
            fflush(stdout);

            if (readInt(&tinggi) && tinggi > 0) break;

            printf("Input tidak valid. Masukkan angka positif untuk tinggi bendera.");
            fflush(stdout);
            while (bacaTombol() != '\r');       /* tunggu Enter */
            hapusBaris(barisInput);             /* tulisan hilang, kursor kembali */
        }

        /* ---- Gambar bendera dengan animasi ---- */
        gambarBagian(tinggi, WARNA_ATAS);
        gambarBagian(tinggi, WARNA_BAWAH);

        /* ---- Pilihan U / X tanpa Enter ---- */
        puts("U: Ulang ");
        puts("X: Exit ");
        printf("Pilihan: ");
        fflush(stdout);

        do {
            pilihan = bacaTombol();
        } while (pilihan != 'U' && pilihan != 'u' &&
            pilihan != 'X' && pilihan != 'x');

        if (pilihan == 'X' || pilihan == 'x') {
            bersihkanLayar();
            return;
        }
        /* U / u -> langsung kembali ke input tinggi */
    }
}


/* ---------- 5. AUTHOR (DARI TEMAN) ---------- OLEH GRASIA*/
void author(void) {
    int w, h, startX, startY, i, step;
    /* TAMBAHAN: daftar baris Author dan posisi barisnya (offset Y) */
    const char *baris[] = {
        "================== THE AUTHOR ==================",
        "NAMA       : Ernest Viktor Syampe Limbong",
        "NIM        : 672026071",
        "NAMA       : Reza Dwi Saputra",
        "NIM        : 672026080",
        "NAMA       : Agaphe Abel",
        "NIM        : 672026084",
        "NAMA       : Grasia Destiana Permata Hati",
        "NIM        : 672027095",
        "Kelompok   : Kerupuk Kering",
        "NO         : 03",
        "================== THE AUTHOR =================="
    };
    int offsetY[] = {0, 2, 3, 5, 6, 8, 9, 11, 12, 14, 15, 17};
    int jumlahBaris = 12;

    system("cls");
    system("color 0F");

    ukuranLayar(&w, &h);
    startX = (w - 48) / 2;
    startY = (h - 20) / 2;
    if (startY < 1) startY = 1;

    /* TAMBAHAN: animasi teks terbang dari kiri & kanan (selang-seling) lalu melambat seperti roket */
    for (i = 0; i < jumlahBaris; i++) {
        int arah = (i % 2 == 0) ? -1 : 1; /* Genap dari kiri, ganjil dari kanan */
        for (step = 12; step >= 0; step--) {
            int posX = startX + (arah * step);
            if (posX < 0) posX = 0;
            gotoxy(posX, startY + offsetY[i]);
            printf("%s", baris[i]);
            /* Delay makin lambat saat mendekati posisi akhir (efek roket) */
            Sleep(8 + (12 - step) * 2);
            if (step > 0) {
                gotoxy(posX, startY + offsetY[i]);
                printf("                                                ");
            }
        }
    }

    /* TAMBAHAN: animasi highlight cepat lalu lambat menyapu dari atas ke bawah */
    for (i = 0; i < jumlahBaris; i++) {
        SetConsoleTextAttribute(hOut, 0x0B); /* Warna highlight biru muda */
        gotoxy(startX, startY + offsetY[i]);
        printf("%s", baris[i]);
        Sleep(20 + i * 6); /* Awal cepat, makin ke bawah makin lambat */

        SetConsoleTextAttribute(hOut, 0x0F); /* Kembalikan ke warna putih */
        gotoxy(startX, startY + offsetY[i]);
        printf("%s", baris[i]);
    }

    gotoxy(startX, startY + 19);
    printf("Tekan Enter untuk kembali...");
    getchar();
}

/* ---------- BAGIAN LOGIN (TAMBAHAN) ---------- */
/* TAMBAHAN: memindahkan posisi kursor konsol ke koordinat (x, y) */
void gotoxy(int x, int y) {
    COORD pos = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(hOut, pos);
}

/* TAMBAHAN: mengambil lebar dan tinggi jendela konsol saat ini */
void ukuranLayar(int *lebar, int *tinggi) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(hOut, &info);
    *lebar = info.srWindow.Right - info.srWindow.Left + 1;
    *tinggi = info.srWindow.Bottom - info.srWindow.Top + 1;
}

/* TAMBAHAN: tampilan loading biru-putih sebelum masuk menu input login */
void tampilLoading(void) {
    int i, p, w, h, startX, startY;
    system("color 1F"); /* Warna biru (1) dengan teks putih (F) */
    system("cls");

    ukuranLayar(&w, &h);
    startX = (w - 60) / 2;
    startY = (h - 7) / 2;

    gotoxy(startX + 2, startY);
    printf("SELAMAT DATANG DI TUGAS RANCANG KELOMPOK KERUPUK KERING");

    /* Bingkai kotak loading */
    gotoxy(startX, startY + 4);
    printf("%c", 201);
    for (i = 0; i < 58; i++) printf("%c", 205);
    printf("%c", 187);

    gotoxy(startX, startY + 5);
    printf("%c", 186);
    gotoxy(startX + 59, startY + 5);
    printf("%c", 186);

    gotoxy(startX, startY + 6);
    printf("%c", 200);
    for (i = 0; i < 58; i++) printf("%c", 205);
    printf("%c", 188);

    /* UBAH: animasi loading dengan warna-warni neon, spinner, dan status dinamis */
    {
        const char spin[] = {'|', '/', '-', '\\'};
        WORD warnaBar[] = {0x1B, 0x1E, 0x1A, 0x1F}; /* Cyan, Kuning, Hijau, Putih */
        for (i = 0; i < 58; i++) {
            p = (i + 1) * 100 / 58;
            gotoxy(startX + 18, startY + 2);
            printf("[%c] Loading : %3d %%  %s",
                    spin[i % 4], p,
                    p < 35 ? "Memuat sistem... " :
                    p < 70 ? "Menyiapkan modul..." :
                    p < 100 ? "Hampir selesai...  " : "Siap!              ");

            SetConsoleTextAttribute(hOut, warnaBar[(i / 6) % 4]);
            gotoxy(startX + 1 + i, startY + 5);
            printf("%c", (i < 57) ? 219 : 219);
            if (i + 1 < 58) {
                SetConsoleTextAttribute(hOut, 0x1E);
                printf(">");
            }
            SetConsoleTextAttribute(hOut, 0x1F);
            Sleep(25);
        }
    }
    Sleep(300);
}

/* Membandingkan dua string secara manual; mengembalikan 1 jika sama, 0 jika berbeda */
int teksSama(const char a[], const char b[]) {
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];
}

/* Membaca satu baris input dari stdin ke tujuan dengan batas ukuran buffer */
int bacaBaris(char tujuan[], int ukuran) {
    int i = 0;
    int ch;

    while (i < ukuran - 1) {
        ch = getchar();
        if (ch == EOF) {
            tujuan[i] = '\0';
            return i > 0;
        }
        if (ch == '\n') {
            break;
        }
        if (ch != '\r') {
            tujuan[i++] = (char)ch;
        }
    }

    // Jika input melebihi kapasitas buffer, buang sisa barisnya agar tidak bocor ke input berikut.
    if (i == ukuran - 1) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    tujuan[i] = '\0';
    return 1;
}

/* TAMBAHAN: membaca password dengan tampilan bintang (*) */
void bacaPassword(char tujuan[], int ukuran) {
    int i = 0;
    int ch;

    while (1) {
        ch = _getch();
        if (ch == '\r' || ch == '\n') {
            break;
        } else if (ch == '\b') {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (i < ukuran - 1) {
            tujuan[i++] = (char)ch;
            putchar('*');
        }
    }
    tujuan[i] = '\0';
}

/* Menjalankan proses login maksimal MAKS_COBA kali; mengembalikan 1 jika berhasil, 0 jika gagal */
int prosesLogin(void) {
    char user[32];
    char pass[32];
    int percobaan, i, w, h, startX, startY;

    tampilLoading(); /* TAMBAHAN: tampilkan loading sebelum login */

    for (percobaan = 1; percobaan <= MAKS_COBA; percobaan++) {
        system("color 1F");
        system("cls");

        ukuranLayar(&w, &h);
        startX = (w - 50) / 2;
        startY = (h - 13) / 2;

        /* TAMBAHAN: gambar kotak menu input login di tengah layar */
        gotoxy(startX, startY);
        printf("%c", 201);
        for (i = 0; i < 48; i++) printf("%c", 205);
        printf("%c", 187);

        for (i = 1; i <= 11; i++) {
            gotoxy(startX, startY + i); printf("%c", 186);
            gotoxy(startX + 49, startY + i); printf("%c", 186);
        }

        gotoxy(startX, startY + 12);
        printf("%c", 200);
        for (i = 0; i < 48; i++) printf("%c", 205);
        printf("%c", 188);

        gotoxy(startX + 14, startY + 2);
        printf("Percobaan %d dari %d", percobaan, MAKS_COBA);

        gotoxy(startX + 10, startY + 5);
        printf("USERNAME : ");
        if (!bacaBaris(user, sizeof(user))) {
            return 0;
        }

        gotoxy(startX + 10, startY + 6);
        printf("PASSWORD : ");
        bacaPassword(pass, sizeof(pass));

        if (teksSama(user, LOGIN_USER) && teksSama(pass, LOGIN_PASS)) {
            gotoxy(startX + 16, startY + 9);
            printf("Login Berhasil");
            Sleep(900);
            return 1;
        }

        gotoxy(startX + 9, startY + 9);
        printf("Username atau password salah!");
        Sleep(1000);
    }

    system("cls");
    printf("\n  Batas percobaan habis. Akses ditolak.\n\n");
    return 0;
}

/* TAMBAHAN: animasi menu exit dengan border persegi warna biru dan hitung mundur */
void animasiExit(void) {
    int i, w, h, startX, startY;
    int lebar = 32, tinggi = 6;

    system("color 1F"); /* Warna biru (1) dengan teks putih (F) */
    system("cls");

    ukuranLayar(&w, &h);
    startX = (w - lebar) / 2;
    startY = (h - 10) / 2;

    /* Animasi border atas (kiri ke kanan) */
    gotoxy(startX, startY); printf("%c", 201);
    for (i = 1; i < lebar - 1; i++) {
        gotoxy(startX + i, startY); printf("%c", 205);
        Sleep(15);
    }
    gotoxy(startX + lebar - 1, startY); printf("%c", 187);

    /* Animasi border kanan (atas ke bawah) */
    for (i = 1; i < tinggi; i++) {
        gotoxy(startX + lebar - 1, startY + i); printf("%c", 186);
        Sleep(25);
    }

    /* Animasi border bawah (kanan ke kiri) */
    gotoxy(startX + lebar - 1, startY + tinggi); printf("%c", 188);
    for (i = lebar - 2; i >= 1; i--) {
        gotoxy(startX + i, startY + tinggi); printf("%c", 205);
        Sleep(15);
    }
    gotoxy(startX, startY + tinggi); printf("%c", 200);

    /* Animasi border kiri (bawah ke atas) */
    for (i = tinggi - 1; i >= 1; i--) {
        gotoxy(startX, startY + i); printf("%c", 186);
        Sleep(25);
    }

    /* Teks di dalam kotak */
    gotoxy(startX + 7, startY + 2); printf("TERIMA KASIH KAKAK");
    gotoxy(startX + 10, startY + 4); printf("#TRDDPKK2026");

    /* Hitung mundur 5 detik di bawah kotak */
    for (i = 5; i >= 1; i--) {
        gotoxy(startX + 5, startY + tinggi + 4);
        printf("Closing in %d seconds", i);
        Sleep(1000);
    }
}

// FUNGSI MENU PEMANGGIL UTAMA SEMUA VARIABEL
/* TAMBAHAN: animasi border persegi berjalan lalu isi menu utama muncul */
void animasiMenuUtama(int startX, int startY) {
    int i;
    int lebar = 50, tinggi = 11;

    /* Border atas: kiri ke kanan */
    for (i = 0; i < lebar; i++) {
        gotoxy(startX + i, startY); putchar('=');
        Sleep(6);
    }
    /* Border kanan: atas ke bawah */
    for (i = 1; i < tinggi; i++) {
        gotoxy(startX + lebar - 1, startY + i); putchar('|');
        Sleep(15);
    }
    /* Border bawah: kanan ke kiri */
    for (i = lebar - 1; i >= 0; i--) {
        gotoxy(startX + i, startY + tinggi); putchar('=');
        Sleep(6);
    }
    /* Border kiri: bawah ke atas */
    for (i = tinggi - 1; i >= 1; i--) {
        gotoxy(startX, startY + i); putchar('|');
        Sleep(15);
    }

    /* Isi menu muncul bertahap */
    gotoxy(startX + 1, startY + 1);  printf("                 TUGAS RANCANG                  "); Sleep(25);
    gotoxy(startX + 1, startY + 2);  printf("            KELOMPOK KERUPUK KERING             "); Sleep(25);
    gotoxy(startX, startY + 3);      printf("=================================================="); Sleep(25);
    gotoxy(startX + 1, startY + 4);  printf("                  Pilih Menu :                  "); Sleep(25);
    gotoxy(startX + 1, startY + 5);  printf("  1. Rumah Pola            (Abel)               "); Sleep(25);
    gotoxy(startX + 1, startY + 6);  printf("  2. Batu Gunting Kertas  (Ernest)              "); Sleep(25);
    gotoxy(startX + 1, startY + 7);  printf("  3. Bendera               (Reza)               "); Sleep(25);
    gotoxy(startX + 1, startY + 8);  printf("  4. Author               (Grasia)              "); Sleep(25);
    gotoxy(startX + 1, startY + 9);  printf("  5. Data Mahasiswa       (Ernest)              "); Sleep(25);
    gotoxy(startX + 1, startY + 10); printf("  6. Exit                  (Abel)               "); Sleep(25);
    gotoxy(startX, startY + 13);     printf("Pilihan: ");
}

/* TAMBAHAN: loading screen dengan ornamen teknologi saat masuk ke menu */
void loadingTeknologi(const char *namaMenu) {
    int i, p, w, h, startX, startY;
    const char spinner[] = {'|', '/', '-', '\\'};

    system("cls");
    ukuranLayar(&w, &h);
    startX = (w - 46) / 2;
    startY = (h - 6) / 2;

    gotoxy(startX, startY);
    printf(":: [ SYSTEM ] MEMUAT %-22s ::", namaMenu);

    gotoxy(startX, startY + 2);
    printf("+--------------------------------------------+");
    gotoxy(startX, startY + 4);
    printf("+--------------------------------------------+");

    for (p = 0; p <= 100; p += 5) {
        int bar = (p * 24) / 100;
        gotoxy(startX, startY + 3);
        printf("| %c [", spinner[(p / 5) % 4]);
        for (i = 0; i < 24; i++) {
            if (i < bar) putchar('#');
            else if (i == bar && p < 100) putchar('>');
            else putchar('.');
        }
        printf("] %3d%% OK |", p);
        Sleep(80);
    }

    gotoxy(startX + 12, startY + 6);
    printf(">> ACCESS GRANTED <<");
    Sleep(800);
}

/* ---------- MENU UTAMA DAN EXIT ---------- */
int main(void) {
    int pilih;
    DWORD mode;

    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    hIn = GetStdHandle(STD_INPUT_HANDLE);
    if (!GetConsoleMode(hIn, &mode)) {
        printf("Jalankan program melalui Command Prompt / Terminal.\n");
        return 1;
    }

    srand((unsigned int)time(NULL));

    /* Wajib login terlebih dahulu sebelum masuk ke menu utama */
    if (!prosesLogin()) {
        SetConsoleTextAttribute(hOut, 0x07);
        return 1;
    }

    do {
        int w, h, startX, startY;
        pilih = -1;
        system("color 1F"); /* Warna biru (1) dengan teks putih (F) */
        system("cls");

        ukuranLayar(&w, &h);
        startX = (w - 50) / 2;
        startY = (h - 14) / 2;

        /* Tabel menu utama di tengah layar dengan animasi border */
        animasiMenuUtama(startX, startY);

        if (scanf("%d", &pilih) != 1) {
            bersihkanBuffer();
            printf("Input harus angka!\n");
            Sleep(1000);
            continue;
        }
        bersihkanBuffer();

        switch (pilih) {
            case 1: loadingTeknologi("RUMAH POLA"); system("color 4F"); rumahPola(); break;
            case 2: loadingTeknologi("BATU GUNTING KERTAS"); system("color 2F"); batuGuntingKertas(); break;
            case 3: loadingTeknologi("BENDERA"); bendera(); break;
            case 4: loadingTeknologi("AUTHOR"); author(); break;
            case 5: loadingTeknologi("DATA MAHASISWA"); system("color 5F"); dataMahasiswa(); break;
            case 6:
                animasiExit();
                break;
            default:
                printf("Pilihan tidak tersedia!\n");
                Sleep(1000);
        }
    } while (pilih != 6);

    SetConsoleTextAttribute(hOut, 0x07);
    return 0;
}
