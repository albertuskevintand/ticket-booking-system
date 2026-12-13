/*
    Train Ticket Booking System
    Final Project Algorithm & Programming LAB (COMP6360004)
    BINUS University Malang

    Anggota:
    - Albertus Kevin Tandiono
    - Rey ...
    - Davina ...

    Cara compile (C99 ke atas):
    WSL/Linux : gcc -std=c99 -Wall -Wextra main.c -o main
    Windows   : gcc -std=c99 -Wall -Wextra main.c -o main.exe

    File data: users.txt dan bookings.txt (dibuat otomatis jika belum ada)
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

/* 1. VARIABEL */
typedef struct user
{
    char username[30];
    char password[30];
    int role; // 0 = user, 1 = admin
} User;

User users[100] = {
    {"admin", "admin123", 1},
    {"andi", "andi123", 0},
    {"budi", "budi123", 0},
    {"davina", "davina123", 1},
    {"rey", "rey123", 0}};
int userCount = 5;
int currentUser = -1;

typedef struct kereta
{
    char trainId[10];
    char trainName[50];
    char origin[50];
    char destination[50];
    char departureTime[20];
    char departDate[20];
    char trainclass[15];
    int price;
    bool seats[10][4];
    int availableseat;
} Kereta;

typedef struct booking
{
    char bookingCode[10];
    char username[30];
    char passangerName[50];
    char trainId[10];
    int selectedRow;
    int selectedCol;
    int passangerType;
    int totalPrice;
} Booking;

Kereta listKereta[5] = {
    {.trainId = "KA101",
     .trainName = "Argo Bromo Anggrek",
     .origin = "Gambir",
     .destination = "Surabaya Pasarturi",
     .departureTime = "08:20",
     .departDate = "2026-12-20",
     .trainclass = "Eksekutif",
     .price = 650000,
     .availableseat = 40},
    {.trainId = "KA102",
     .trainName = "Gajayana",
     .origin = "Gambir",
     .destination = "Malang",
     .departureTime = "18:40",
     .departDate = "2026-12-20",
     .trainclass = "Eksekutif",
     .price = 720000,
     .availableseat = 40},
    {.trainId = "KA103",
     .trainName = "Matarmaja",
     .origin = "Pasar Senen",
     .destination = "Malang",
     .departureTime = "10:15",
     .departDate = "2026-12-21",
     .trainclass = "Ekonomi",
     .price = 245000,
     .availableseat = 40},
    {.trainId = "KA104",
     .trainName = "Malioboro Ekspres",
     .origin = "Malang",
     .destination = "Yogyakarta",
     .departureTime = "08:00",
     .departDate = "2026-12-22",
     .trainclass = "Bisnis",
     .price = 300000,
     .availableseat = 40},
    {.trainId = "KA105",
     .trainName = "Penataran",
     .origin = "Surabaya Kota",
     .destination = "Malang",
     .departureTime = "09:30",
     .departDate = "2026-12-23",
     .trainclass = "Ekonomi",
     .price = 15000,
     .availableseat = 40}};

#define SEAT_ROWS 10
#define SEAT_COLS 4
const int adminFee = 10000;
int trainCount = 5;
Booking Bookings[100];
int bookingCount = 0;
// Deklarasi prototype fungsi agar bebas dipanggil dari urutan mana pun
void toLowerStr(char *str);
void sortUsers();
int findUser(const char *key);
void registerUser();
void login();
void createAdmin();
void menuUser();
void menuAdmin();
void saveData();
int findTrain(const char *id);

/*0. CLEAR FUNCTION*/
// Source - https://stackoverflow.com/a/36253316
// Posted by nbro
// Retrieved 2026-12-04, License - CC BY-SA 3.0
void clear(void)
{
#if defined(__linux__) || defined(__unix__) || defined(__APPLE__)
    system("clear");
#endif

#if defined(_WIN32) || defined(_WIN64)
    system("cls");
#endif
}

int findBooking(const char *kode);
int checkSeat(int idx, int row, int cols);

void availableSeatTrain(int idx)
{
    Kereta k = listKereta[idx];
    printf("\nDenah kursi %s - %s\n", k.trainId, k.trainName);
    printf("      1 2   3 4\n");
    printf("    +-----------+\n");
    for (int i = 0; i < SEAT_ROWS; i++)
    {
        printf(" %2d |", i + 1);
        for (int y = 0; y < SEAT_COLS; y++)
        {
            if (y == 2)
                printf("  ");
            printf(" %c", k.seats[i][y] ? 'x' : 'o');
        }
        printf(" |\n");
    }
    printf("    +-----------+\n");
    printf(" o = kosong, x = terisi, sisa %d kursi\n", k.availableseat);
}

/*1. SHOW FUNCTION*/
// untuk lihat list kereta
void showTrains()
{
    clear();
    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");
    printf("| %-8s | %-18s | %-13s | %-18s | %-9s | %-16s | %-8s | %-4s |\n",
           "Train ID", "Nama Kereta", "Asal", "Tujuan", "Kelas", "Berangkat", "Harga", "Sisa");
    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");

    for (int i = 0; i < trainCount; i++)
    {
        Kereta k = listKereta[i];
        printf("| %-8s | %-18.18s | %-13.13s | %-18.18s | %-9s | %-10s %-5s | Rp%6d | %4d |\n",
               k.trainId, k.trainName, k.origin, k.destination,
               k.trainclass, k.departDate, k.departureTime, k.price, k.availableseat);
    }

    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");
}
// booking kereta
void bookTicket()
{
ulangInput:
    // menampilkan list kereta
    showTrains();
    // booking system
    printf("\n\n==========================\n");
    printf("| %12s %26s\n", "Booking", "|");
    printf("==========================\n");
    printf("Masukan ID Kereta yang akan di booking (ketik 0 untuk keluar): ");
    char getId[10];
    scanf("%9s", getId);
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // delete buffer
    if(strcmp(getId,"0")==0){
        return;
    }
    int idx = findTrain(getId);

    if (idx == -1)
    {
        printf("ID Kereta tidak ditemukan !\n");
        printf("Tekan enter untuk mencoba lagi...");
        getchar();
        goto ulangInput;
    }
    Kereta *k = &listKereta[idx];
    if(k->availableseat==0){
        printf("Kereta %s sudah penuh, silahkan pilih kereta lain.\n", k->trainName);
        printf("Tekan Enter untuk kembali...");
        getchar();
        goto ulangInput;

    }
    printf("Kereta yang dipilih : %s - %s\n", k->trainId, k->trainName);

    char konfirmasi;
    printf("Konfirmasi pilihan (y/n)? ");
    scanf("%c", &konfirmasi);
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    if (konfirmasi != 'y')
    {
        goto ulangInput;
    }
// input data booking
data:
    printf("Masukan nama lengkap: ");
    char namaLengkap[50];
    if (scanf("%49[^\n]", namaLengkap) != 1)
    {
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        printf("Nama tidak boleh kosong!\n");
        goto data;
    }
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    availableSeatTrain(idx);
pilihTempatDuduk:
    printf("Masukan Baris tempat duduk yang dipilih: ");
    int row = -1;
    scanf("%d", &row);
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    printf("Masukan Kolom tempat duduk yang dipilih: ");
    int col = -1;
    scanf("%d", &col);
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    int ver = 0;
    col--;
    row--;
    if ((ver = checkSeat(idx, row, col)) != 0)
    {
        if (ver == -1)
        {
            printf("Invalid seat\n");
        }
        else
        {
            printf("Seat sudah terbooking, silahkan pilih yang lain\n");
        }
        goto pilihTempatDuduk;
    }
tipePenumpang:
    printf("Pilih yang sesuai: \n");
    printf("1. Dewasa\n");
    printf("2. Balita\n");
    printf("3. Lansia\n");
    printf("Masukan tipe penumpang: ");
    int tipe = -1;
    scanf("%d", &tipe);
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    int total = 0;

    if (tipe == 1)
    {
        printf("Tarif Normal\n");
        total = k->price;
    }
    else if (tipe == 2)
    {
        printf("Gratis\n");
        total = 0;
    }
    else if (tipe == 3)
    {
        printf("Diskon 10%%\n");
        total = k->price * 0.9;
    }
    else
    {
        printf("Error\n");
        goto tipePenumpang;
    }

    // memasukan data booking ke var Booking
    if (bookingCount >= 100)
    {
        printf("Kapasitas booking penuh!\n");
        return;
    }

    int nomorMax = 0;
    for (int i = 0; i < bookingCount; i++)
    {
        int nomor = atoi(Bookings[i].bookingCode + 3);
        if (nomor > nomorMax)
            nomorMax = nomor;
    }

    Booking *b = &Bookings[bookingCount];
    snprintf(b->bookingCode, sizeof b->bookingCode, "BKG%03d", (nomorMax + 1) % 1000);
    strcpy(b->passangerName, namaLengkap);
    strcpy(b->trainId, k->trainId);
    b->selectedRow = row;
    b->selectedCol = col;
    b->passangerType = tipe;
    b->totalPrice = total;
    strcpy(b->username, users[currentUser].username);
    bookingCount++;

    k->seats[row][col] = true;
    k->availableseat--;
    saveData();

    printf("\nBooking berhasil! Kode booking: %s\n", b->bookingCode);
    printf("Total bayar: Rp%d\n", total);

    printf("\nTekan Enter untuk kembali ke menu...\n");
    getchar();
}

int checkSeat(int idx, int row, int cols)
{
    Kereta k = listKereta[idx];
    if (row >= SEAT_ROWS || row < 0 || cols >= SEAT_COLS || cols < 0)
    {
        return -1;
    }
    if (k.seats[row][cols] == true)
    {
        return 1;
    }
    return 0;
}

int findBooking(const char *kode)
{
    for (int i = 0; i < bookingCount; i++)
    {
        if (strcmp(kode, Bookings[i].bookingCode) == 0)
        {
            return i;
        }
    }
    return -1;
}

int findTrain(const char *id)
{
    int low = 0;
    int high = trainCount - 1;
    while (low <= high)
    {
        int mid = (low + high) / 2;
        int hasil = strcmp(id, listKereta[mid].trainId);
        if (hasil == 0)
        {
            return mid;
        }
        else if (hasil < 0)
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return -1;
}

int viewBooking()
{
    const char *namaTipe[] = {"-", "Dewasa", "Balita", "Lansia"};
    int jumlah = 0;

    clear();
    printf("==========================\n");
    printf("|     Cek Pemesanan      |\n");
    printf("==========================\n");

    for (int i = 0; i < bookingCount; i++)
    {
        Booking b = Bookings[i];

        // user biasa: lewati booking milik akun lain
        if (users[currentUser].role == 0 && strcmp(b.username, users[currentUser].username) != 0)
        {
            continue;
        }

        // judul tabel dicetak sekali, sebelum baris pertama
        if (jumlah == 0)
        {
            printf("+--------+------------+--------------------------------+--------+-------+--------+-------------+\n");
            printf("| %-6s | %-10s | %-30s | %-6s | %-5s | %-6s | %-11s |\n",
                   "Kode", "Akun", "Nama Penumpang", "Kereta", "Kursi", "Tipe", "Total");
            printf("+--------+------------+--------------------------------+--------+-------+--------+-------------+\n");
        }

        char kursi[24];
        snprintf(kursi, sizeof kursi, "%d-%d", b.selectedRow + 1, b.selectedCol + 1);
        int tipe = (b.passangerType >= 1 && b.passangerType <= 3) ? b.passangerType : 0;

        printf("| %-6s | %-10.10s | %-30.30s | %-6s | %-5s | %-6s | Rp%9d |\n",
               b.bookingCode, b.username, b.passangerName, b.trainId,
               kursi, namaTipe[tipe], b.totalPrice);
        jumlah++;
    }

    if (jumlah == 0)
    {
        printf("Belum ada pemesanan.\n");
    }
    else
    {
        printf("+--------+------------+--------------------------------+--------+-------+--------+-------------+\n");
        printf("Total: %d pemesanan\n", jumlah);
    }
    return jumlah;
}

// change Name buat update data nama booking
void changeName(int idx)
{
    int c;
konfirmasiNama1:
    printf("Masukan Nama yang baru: ");
    char newName[50];
    // bikin agar tidak langsung di enter
    if (scanf("%49[^\n]", newName) != 1)
    {
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        printf("Nama tidak boleh kosong!\n");
        goto konfirmasiNama1;
    }
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    printf("%s Apakah nama yang diinput sudah benar? (y/n) ", newName);
    char konfirmasi;
    scanf("%c", &konfirmasi);
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    if (konfirmasi == 'n' || konfirmasi == 'N')
    {
        goto konfirmasiNama1;
    }
    strcpy(Bookings[idx].passangerName, newName);
    // save data setelah di ubah
    saveData();
    return;
}

// ngubah seat
void changeSeat(int idx)
{
    int c;
    int t = findTrain(Bookings[idx].trainId);
    Kereta *k = &listKereta[t];
    availableSeatTrain(t);
pilihTempatDuduk:
    printf("Masukan Baris tempat duduk yang baru: ");
    int row = -1;
    scanf("%d", &row);
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    printf("Masukan Kolom tempat duduk yang baru: ");
    int col = -1;
    scanf("%d", &col);
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    int ver = 0;
    col--;
    row--;
    if ((ver = checkSeat(t, row, col)) != 0)
    {
        if (ver == -1)
        {
            printf("Invalid seat\n");
        }
        else
        {
            printf("Seat sudah terbooking, silahkan pilih yang lain\n");
        }
        goto pilihTempatDuduk;
    }
    else
    {
        k->seats[Bookings[idx].selectedRow][Bookings[idx].selectedCol] = false;
        k->seats[row][col] = true;
        Bookings[idx].selectedRow = row;
        Bookings[idx].selectedCol = col;
        saveData();
    }
}

/* ===================== UPDATE BOOKING ===================== */
void updateBooking()
{
    clear();
    int c;
    int jumlah = 0;
    for (int i = 0; i < bookingCount; i++)
    {
        if (users[currentUser].role == 1 || strcmp(Bookings[i].username, users[currentUser].username) == 0)
        {
            jumlah++;
        }
    }
    if (jumlah == 0)
    {
        printf("Tidak ada booking\n");
        printf("Tekan enter untuk kembali...");
        getchar();
        return;
    }
    char kd[10];
    printf("Masukan Kode Booking: ");
    scanf("%9s", kd);
    int idx = findBooking(kd);
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    if (idx == -1 || (users[currentUser].role == 0 && strcmp(Bookings[idx].username, users[currentUser].username) != 0))
    {
        printf("Kode Booking tidak ditemukan!\n");
        printf("Tekan enter untuk kembali...");
        getchar();
        return;
    }
    do
    {
        printf("1. Ganti nama penumpang\n");
        printf("2. Pindah Kursi\n");
        printf("0. Exit\n");
        printf("Masukan Pilihan: ");
        int pil = -1;
        scanf("%d", &pil);
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        if (pil == 1)
        {
            changeName(idx);
        }
        else if (pil == 2)
        {
            changeSeat(idx);
        }
        if (pil == 0)
        {
            break;
        }
    } while (true);
}

/* ============ FILE PROCESSING & SORTING ============ */
void loadData()
{
    // kosongkan semua kursi dulu
    for (int i = 0; i < trainCount; i++)
    {
        for (int r = 0; r < SEAT_ROWS; r++)
            for (int col = 0; col < SEAT_COLS; col++)
                listKereta[i].seats[r][col] = false;
        listKereta[i].availableseat = SEAT_ROWS * SEAT_COLS;
    }
    bookingCount = 0;

    FILE *fp = fopen("bookings.txt", "r");
    if (fp == NULL)
    {
        return; // file belum ada = belum ada booking
    }

    // format per baris: kode|nama|username|trainId|baris|kolom|tipe|total
    char line[256];
    while (bookingCount < 100 && fgets(line, sizeof line, fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';

        // pecah baris berdasarkan '|' (kolom kosong tetap dihitung)
        char *field[8];
        int n = 0;
        char *p = line;
        while (n < 8)
        {
            field[n++] = p;
            p = strchr(p, '|');
            if (p == NULL)
                break;
            *p++ = '\0';
        }
        if (n != 8 || p != NULL) // jumlah kolom harus tepat 8
            continue;

        Booking b;
        memset(&b, 0, sizeof b);
        snprintf(b.bookingCode, sizeof b.bookingCode, "%s", field[0]);
        snprintf(b.passangerName, sizeof b.passangerName, "%s", field[1]);
        snprintf(b.username, sizeof b.username, "%s", field[2]);
        snprintf(b.trainId, sizeof b.trainId, "%s", field[3]);
        b.selectedRow = atoi(field[4]);
        b.selectedCol = atoi(field[5]);
        b.passangerType = atoi(field[6]);
        b.totalPrice = atoi(field[7]);

        // lewati data rusak: kereta tidak ada, kursi tidak valid/dobel, kode dobel
        int t = findTrain(b.trainId);
        if (b.bookingCode[0] == '\0' || t == -1 ||
            checkSeat(t, b.selectedRow, b.selectedCol) != 0 ||
            findBooking(b.bookingCode) != -1)
            continue;

        listKereta[t].seats[b.selectedRow][b.selectedCol] = true;
        listKereta[t].availableseat--;
        Bookings[bookingCount++] = b;
    }
    fclose(fp);
}
void saveData()
{
    FILE *fp = fopen("bookings.txt", "w");
    if (fp == NULL)
    {
        printf("Gagal menyimpan data ke bookings.txt!\n");
        return;
    }

    for (int i = 0; i < bookingCount; i++)
    {
        Booking *b = &Bookings[i];

        // '|' dipakai sebagai pemisah, jadi tidak boleh ada di dalam nama
        char nama[50];
        strcpy(nama, b->passangerName);
        for (int j = 0; nama[j] != '\0'; j++)
            if (nama[j] == '|')
                nama[j] = '/';

        fprintf(fp, "%s|%s|%s|%s|%d|%d|%d|%d\n",
                b->bookingCode, nama, b->username, b->trainId,
                b->selectedRow, b->selectedCol, b->passangerType, b->totalPrice);
    }
    fclose(fp);
}
void sortTrains()
{
    clear();
    printf("==========================\n");
    printf("|     Urutkan Kereta     |\n");
    printf("==========================\n");
    printf("Berdasarkan harga termurah:\n");

    // salin dulu supaya urutan asli listKereta tidak berubah
    Kereta salinan[sizeof listKereta / sizeof listKereta[0]];
    for (int i = 0; i < trainCount; i++)
        salinan[i] = listKereta[i];

    // Bubble Sort
    for (int i = 0; i < trainCount - 1; i++)
    {
        int swapped = 0;
        for (int j = 0; j < trainCount - 1 - i; j++)
        {
            if (salinan[j].price > salinan[j + 1].price)
            {
                Kereta temp = salinan[j];
                salinan[j] = salinan[j + 1];
                salinan[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped)
            break; // sudah urut
    }

    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");
    printf("| %-8s | %-18s | %-13s | %-18s | %-9s | %-16s | %-8s | %-4s |\n",
           "Train ID", "Nama Kereta", "Asal", "Tujuan", "Kelas", "Berangkat", "Harga", "Sisa");
    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");
    for (int i = 0; i < trainCount; i++)
    {
        Kereta k = salinan[i];
        printf("| %-8s | %-18.18s | %-13.13s | %-18.18s | %-9s | %-10s %-5s | Rp%6d | %4d |\n",
               k.trainId, k.trainName, k.origin, k.destination,
               k.trainclass, k.departDate, k.departureTime, k.price, k.availableseat);
    }
    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");
    printf("\nTekan Enter untuk kembali...");
}
/* ============ FILE USERS ============ */
void saveUsers()
{
    FILE *fp = fopen("users.txt", "w");
    if (fp == NULL)
    {
        printf("Gagal menyimpan data ke users.txt!\n");
        return;
    }

    // format per baris: username|password|role
    for (int i = 0; i < userCount; i++)
    {
        fprintf(fp, "%s|%s|%d\n", users[i].username, users[i].password, users[i].role);
    }
    fclose(fp);
}

void loadUsers()
{
    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL)
    {
        return; // file belum ada: pakai lima akun bawaan
    }

    User temp[100];
    int count = 0;
    char line[128];
    while (count < 100 && fgets(line, sizeof line, fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';

        // username sampai '|' pertama, role setelah '|' terakhir, password di antaranya
        char *p1 = strchr(line, '|');
        char *p2 = strrchr(line, '|');
        if (p1 == NULL || p1 == p2)
            continue; // baris rusak: kurang dari 3 kolom
        *p1 = '\0';
        *p2 = '\0';
        char *uname = line;
        char *pass = p1 + 1;
        char *role = p2 + 1;
        toLowerStr(uname); // samakan dengan login yang memakai huruf kecil

        if (strlen(uname) == 0 || strlen(uname) >= sizeof temp[0].username ||
            strlen(pass) == 0 || strlen(pass) >= sizeof temp[0].password ||
            (strcmp(role, "0") != 0 && strcmp(role, "1") != 0))
            continue; // data tidak valid

        // lewati username dobel
        int dobel = 0;
        for (int i = 0; i < count; i++)
        {
            if (strcmp(temp[i].username, uname) == 0)
                dobel = 1;
        }
        if (dobel)
            continue;

        strcpy(temp[count].username, uname);
        strcpy(temp[count].password, pass);
        temp[count].role = role[0] - '0';
        count++;
    }
    fclose(fp);

    // kalau isi file kosong/rusak semua, tetap pakai akun bawaan
    if (count == 0)
        return;

    for (int i = 0; i < count; i++)
        users[i] = temp[i];
    userCount = count;
    sortUsers(); // wajib urut supaya binary search di findUser jalan
}
/* ============ BATAL & CARI KERETA ============ */
void cancelBooking()
{
    clear();
    int c;
    printf("==========================\n");
    printf("|     Cancel Booking     |\n");
    printf("==========================\n");

    if (bookingCount == 0)
    {
        printf("Belum ada data pemesanan untuk dibatalkan.\n");
        printf("Tekan Enter untuk kembali...");
        getchar();
        return;
    }

    viewBooking();
    char kd[10];
    printf("\nMasukan Kode Booking yang ingin dibatalkan: ");
    scanf("%9s", kd);
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    int bIdx = findBooking(kd);
    if (bIdx == -1 || (users[currentUser].role == 0 && strcmp(Bookings[bIdx].username, users[currentUser].username) != 0))
    {
        printf("Kode booking '%s' tidak ditemukan!\n", kd);
        printf("Tekan Enter untuk kembali...");
        getchar();
        return;
    }
    Booking target = Bookings[bIdx];

    printf("\nDetail Pesanan:\n");
    printf("Nama Penumpang : %s\n", target.passangerName);
    printf("ID Kereta      : %s\n", target.trainId);
    printf("Kursi          : Baris %d, Kolom %d\n", target.selectedRow + 1, target.selectedCol + 1);
    printf("Total Bayar    : Rp%d\n", target.totalPrice);

    char konfirmasi;
    printf("\nYakin ingin membatalkan pesanan ini? (y/n): ");
    scanf("%c", &konfirmasi);
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    if (konfirmasi != 'y' && konfirmasi != 'Y')
    {
        printf("Pembatalan dibatalkan.\n");
        printf("Tekan Enter untuk kembali...");
        getchar();
        return;
    }

    int refund = target.totalPrice*0.9;

    int tIdx = findTrain(target.trainId);
    if (tIdx != -1)
    {
        listKereta[tIdx].seats[target.selectedRow][target.selectedCol] = false;
        listKereta[tIdx].availableseat++;
    }

    for (int i = bIdx; i < bookingCount - 1; i++)
    {
        Bookings[i] = Bookings[i + 1];
    }
    bookingCount--;

    saveData();

    printf("\nBooking %s berhasil dibatalkan!\n", target.bookingCode);
    printf("Dana refund yang dikembalikan: Rp%d\n", refund);
    printf("\nTekan Enter untuk kembali ke menu...");
    getchar();
}
void searchTrain()
{
    clear();
    int c;
    printf("==========================\n");
    printf("|      Cari Kereta       |\n");
    printf("==========================\n");

    char tujuan[50];
    printf("Masukan kota tujuan: ");
    if (scanf("%49[^\n]", tujuan) != 1)
    {
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        printf("Input kosong!\n");
        printf("Tekan Enter untuk kembali...");
        getchar();
        return;
    }
    while ((c = getchar()) != '\n' && c != EOF);

    int found = 0;
    printf("\nHasil pencarian untuk tujuan \"%s\":\n", tujuan);
    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");
    printf("| %-8s | %-18s | %-13s | %-18s | %-9s | %-16s | %-8s | %-4s |\n",
           "Train ID", "Nama Kereta", "Asal", "Tujuan", "Kelas", "Berangkat", "Harga", "Sisa");
    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");

    char cari[50];
    strcpy(cari, tujuan);
    toLowerStr(cari);
    for (int i = 0; i < trainCount; i++)
    {
        Kereta k = listKereta[i];
        char tujuanKereta[50];
        strcpy(tujuanKereta, k.destination);
        toLowerStr(tujuanKereta);
        if (strstr(tujuanKereta, cari) != NULL){
            printf("| %-8s | %-18.18s | %-13.13s | %-18.18s | %-9s | %-10s %-5s | Rp%6d | %4d |\n",
                   k.trainId, k.trainName, k.origin, k.destination,
                   k.trainclass, k.departDate, k.departureTime, k.price, k.availableseat);
            found++;
        }
    }

    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");

    if (found == 0)
    {
        printf("Tidak ada kereta dengan tujuan \"%s\".\n", tujuan);
    }
    else
    {
        printf("%d Kereta ditemukan.\n", found);
    }

    printf("\nTekan Enter untuk kembali ke menu...");
    getchar();
}
// login
void toLowerStr(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
        {
            str[i] = str[i] + 32;
        }
    }
}

void sortUsers()
{
    for (int i = 0; i < userCount - 1; i++)
    {
        int swapped = 0;
        for (int j = 0; j < userCount - 1 - i; j++)
        {
            if (strcmp(users[j].username, users[j + 1].username) > 0)
            {
                User temp = users[j];
                users[j] = users[j + 1];
                users[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped)
            break;
    }
}

int findUser(const char *key)
{
    int low = 0;
    int high = userCount - 1;
    while (low <= high)
    {
        int mid = (low + high) / 2;
        int hasil = strcmp(key, users[mid].username);
        if (hasil == 0)
        {
            return mid;
        }
        else if (hasil < 0)
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return -1;
}

void registerUser()
{
    clear();
    int c;
    printf("==========================\n");
    printf("|      DAFTAR AKUN       |\n");
    printf("==========================\n");

    if (userCount >= 100)
    {
        printf("Kapasitas pengguna penuh!\n");
        getchar();
        return;
    }

    char uname[50];
    printf("Masukkan username (3-20 karakter, tanpa spasi): ");
    if (scanf("%49[^\n]", uname) != 1)
    {
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        printf("Username tidak boleh kosong!\n");
        getchar();
        return;
    }
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    toLowerStr(uname);

    int len = strlen(uname);
    if (len < 3 || len > 20)
    {
        printf("Panjang username harus 3 sampai 20 karakter!\n");
        printf("Tekan Enter untuk kembali...");
        getchar();
        return;
    }
    for (int i = 0; i < len; i++)
    {
        if (uname[i] == ' ' || uname[i] == '\t')
        {
            printf("Username tidak boleh mengandung spasi!\n");
            printf("Tekan Enter untuk kembali...");
            getchar();
            return;
        }
    }

    if (findUser(uname) != -1)
    {
        printf("Username '%s' sudah digunakan! Pilih username lain.\n", uname);
        printf("Tekan Enter untuk kembali...");
        getchar();
        return;
    }

    char pass1[30], pass2[30];
    printf("Masukkan password: ");
    scanf("%29s", pass1);
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    printf("Konfirmasi password: ");
    scanf("%29s", pass2);
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    if (strcmp(pass1, pass2) != 0)
    {
        printf("Konfirmasi password tidak cocok! Pendaftaran dibatalkan.\n");
        printf("Tekan Enter untuk kembali...");
        getchar();
        return;
    }

    strcpy(users[userCount].username, uname);
    strcpy(users[userCount].password, pass1);
    users[userCount].role = 0;
    userCount++;
    sortUsers();
    saveUsers();

    printf("\nAkun '%s' berhasil didaftarkan! Silakan login.\n", uname);
    printf("Tekan Enter untuk melanjutkan...");
    getchar();
}

void login()
{
    clear();
    int c;
    printf("==========================\n");
    printf("|         LOGIN          |\n");
    printf("==========================\n");

    char uname[30], pass[30];
    printf("Username: ");
    scanf("%29s", uname);
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    printf("Password: ");
    scanf("%29s", pass);
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    toLowerStr(uname); // Ubah username ke huruf kecil sebelum dicari

    int idx = findUser(uname);
    // Pesan error yang sama jika username tidak ditemukan ATAU password salah
    if (idx == -1 || strcmp(users[idx].password, pass) != 0)
    {
        printf("\nUsername atau password salah!\n");
        printf("Tekan Enter untuk kembali...");
        getchar();
        return;
    }

    currentUser = idx;
    printf("\nLogin berhasil! Selamat datang, %s.\n", users[currentUser].username);
    printf("Tekan Enter untuk masuk ke menu...");
    getchar();
}

void createAdmin()
{
    clear();
    int c;
    printf("==========================\n");
    printf("|    BUAT AKUN ADMIN     |\n");
    printf("==========================\n");

    if (userCount >= 100)
    {
        printf("Kapasitas pengguna penuh!\n");
        getchar();
        return;
    }

    char uname[50], pass[30];
    printf("Username admin baru (tanpa spasi): ");
    if (scanf("%49[^\n]", uname) != 1)
    {
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        printf("Username tidak boleh kosong!\n");
        getchar();
        return;
    }
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    toLowerStr(uname);

    int len = strlen(uname);
    if (len < 3 || len > 20)
    {
        printf("Panjang username harus 3 sampai 20 karakter!\n");
        getchar();
        return;
    }
    for (int i = 0; i < len; i++)
    {
        if (uname[i] == ' ' || uname[i] == '\t')
        {
            printf("Username tidak boleh mengandung spasi!\n");
            getchar();
            return;
        }
    }

    if (findUser(uname) != -1)
    {
        printf("Username '%s' sudah terdaftar!\n", uname);
        getchar();
        return;
    }

    printf("Password admin baru: ");
    scanf("%29s", pass);
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    strcpy(users[userCount].username, uname);
    strcpy(users[userCount].password, pass);
    char saya[30];
    strcpy(saya, users[currentUser].username);
    users[userCount].role = 1;
    userCount++;
    sortUsers();
    currentUser = findUser(saya);
    saveUsers();

    printf("\nAkun admin '%s' berhasil dibuat!\n", uname);
    printf("Tekan Enter untuk kembali...");
    getchar();
}

void menuUser()
{
    int pil, c;
    do
    {
        clear();
        printf("=== MENU USER (%s) ===\n", users[currentUser].username);
        printf("1. Lihat Kereta\n");
        printf("2. Cari Kereta\n");
        printf("3. Urutkan Kereta\n");
        printf("4. Booking Tiket\n");
        printf("5. Booking Saya\n");
        printf("6. Ubah Booking\n");
        printf("7. Batalkan Booking\n");
        printf("0. Logout\n");
        printf("Pilih: ");
        pil = -1;
        scanf("%d", &pil);
        while ((c = getchar()) != '\n' && c != EOF)
            ;

        switch (pil)
        {
        case 1:
            showTrains();
            printf("\nTekan Enter untuk kembali...");
            getchar();
            break;
        case 2:
            searchTrain();
            break;
        case 3:
            sortTrains();
            getchar();
            break;
        case 4:
            bookTicket();
            break;
        case 5:
            viewBooking();
            printf("\nTekan Enter untuk kembali...");
            getchar();
            break;
        case 6:
            updateBooking();
            break;
        case 7:
            cancelBooking();
            break;
        case 0:
            currentUser = -1;
            printf("Berhasil logout!\n");
            break;
        default:
            printf("Pilihan tidak valid!\n");
            getchar();
            break;
        }
    } while (currentUser != -1);
}

void menuAdmin()
{
    int pil, c;
    do
    {
        clear();
        printf("=== MENU ADMIN (%s) ===\n", users[currentUser].username);
        printf("1. Lihat Kereta\n");
        printf("2. Semua Booking\n");
        printf("3. Cari Booking (Kode)\n");
        printf("4. Daftar User\n");
        printf("5. Buat Akun Admin\n");
        printf("0. Logout\n");
        printf("Pilih: ");
        pil = -1;
        scanf("%d", &pil);
        while ((c = getchar()) != '\n' && c != EOF)
            ;

        switch (pil)
        {
        case 1:
            showTrains();
            printf("\nTekan Enter untuk kembali...");
            getchar();
            break;
        case 2:
            viewBooking();
            printf("\nTekan Enter untuk kembali...");
            getchar();
            break;
        case 3:
        {
            char kodeCari[10];
            printf("Masukkan Kode Booking: ");
            scanf("%9s", kodeCari);
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            int idx = findBooking(kodeCari);
            if (idx == -1)
            {
                printf("Booking '%s' tidak ditemukan!\n", kodeCari);
            }
            else
            {
                Booking b = Bookings[idx];
                printf("\nDitemukan: %s | Nama: %s | Kereta: %s | Kursi: %d-%d\n",
                       b.bookingCode, b.passangerName, b.trainId,
                       b.selectedRow + 1, b.selectedCol + 1);
            }
            printf("\nTekan Enter untuk kembali...");
            getchar();
            break;
        }
        case 4:
            printf("\n--- Daftar Pengguna ---\n");
            for (int i = 0; i < userCount; i++)
            {
                printf("%d. %-15s (%s)\n", i + 1, users[i].username,
                       users[i].role == 1 ? "Admin" : "User");
            }
            printf("\nTekan Enter untuk kembali...");
            getchar();
            break;
        case 5:
            createAdmin();
            break;
        case 0:
            currentUser = -1;
            printf("Berhasil logout!\n");
            break;
        default:
            printf("Pilihan tidak valid!\n");
            getchar();
            break;
        }
    } while (currentUser != -1);
}

int main()
{
    int pil, c;
    loadUsers();
    loadData();
    do
    {
        clear();
        printf("==========================\n");
        printf("|  SISTEM TIKET KERETA   |\n");
        printf("==========================\n");
        printf("1. Login\n");
        printf("2. Daftar\n");
        printf("0. Keluar\n");
        printf("Pilih: ");
        pil = -1;
        scanf("%d", &pil);
        while ((c = getchar()) != '\n' && c != EOF)
            ;

        if (pil == 1)
        {
            login();
            if (currentUser != -1)
            {
                if (users[currentUser].role == 1)
                {
                    menuAdmin();
                }
                else
                {
                    menuUser();
                }
            }
        }
        else if (pil == 2)
        {
            registerUser();
        }
        else if (pil == 0)
        {
            printf("Program selesai. Terima kasih!\n");
        }
        else
        {
            printf("Pilihan tidak valid!\n");
            getchar();
        }
    } while (pil != 0);

    return 0;
}