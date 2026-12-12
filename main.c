/*
MOHON BACA INI TERLEBIH DAHULU
INI ADALAH CATATAN UNTUK BEBERAPA LINE CODE YANG BERGUNA:

UNTUK MENGHILANGKAN BUFFER BISA PAKAI:
    while((c = getchar()) != '\n' && c != EOF);//ini harus deklarasi int c jika blm ada!

Function clear(); untuk membersihkan terminal JANGAN DI UBAH!

INGAT PAKAI COMPILER C99 KEATAS KARENA DI BAWAH C99 ADA ERROR!
CARA COMPILE:
WSL/LINUX:    
    gcc -std=c99 -Wall -Wextra main.c -o main
WINDOWS :
    gcc -std=c99 -Wall -Wextra main.c -o main.exe
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

/* 1. VARIABEL */
typedef struct user{
    char username[30];
    char password[30];
    int role; // 0 = user, 1 = admin
} User;

User users[100] = {
    {"admin", "admin123", 1},
    {"andi", "andi123", 0},
    {"budi", "budi123", 0},
    {"davina", "davina123", 1},
    {"rey", "rey123", 0}
};
int userCount = 5;
int currentUser = -1;

typedef struct kereta{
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
}Kereta;

typedef struct booking{
    char bookingCode[10];
    char username [30];
    char passangerName[50];
    char trainId[10];
    int selectedRow;
    int selectedCol;
    int passangerType;
    int totalPrice;
}Booking;

Kereta listKereta[5] = {
    {
        .trainId       = "KA101",
        .trainName     = "Argo Bromo Anggrek",
        .origin        = "Gambir",
        .destination   = "Surabaya Pasarturi",
        .departureTime = "08:20",
        .departDate    = "2026-12-20",
        .trainclass    = "Eksekutif",
        .price         = 650000,
        .availableseat = 40
    },
    {
        .trainId       = "KA102",
        .trainName     = "Gajayana",
        .origin        = "Gambir",
        .destination   = "Malang",
        .departureTime = "18:40",
        .departDate    = "2026-12-20",
        .trainclass    = "Eksekutif",
        .price         = 720000,
        .availableseat = 40
    },
    {
        .trainId       = "KA103",
        .trainName     = "Matarmaja",
        .origin        = "Pasar Senen",
        .destination   = "Malang",
        .departureTime = "10:15",
        .departDate    = "2026-12-21",
        .trainclass    = "Ekonomi",
        .price         = 245000,
        .availableseat = 40
    },
    {
        .trainId       = "KA104",
        .trainName     = "Malioboro Ekspres",
        .origin        = "Malang",
        .destination   = "Yogyakarta",
        .departureTime = "08:00",
        .departDate    = "2026-12-22",
        .trainclass    = "Bisnis",
        .price         = 300000,
        .availableseat = 40
    },
    {
        .trainId       = "KA105",
        .trainName     = "Penataran",
        .origin        = "Surabaya Kota",
        .destination   = "Malang",
        .departureTime = "09:30",
        .departDate    = "2026-12-23",
        .trainclass    = "Ekonomi",
        .price         = 15000,
        .availableseat = 40
    }
};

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



/*0. CLEAR FUNCTION*/
// Source - https://stackoverflow.com/a/36253316
// Posted by nbro
// Retrieved 2026-12-04, License - CC BY-SA 3.0
void clear(void){
    #if defined(__linux__) || defined(__unix__) || defined(__APPLE__)
        system("clear");
    #endif

    #if defined(_WIN32) || defined(_WIN64)
        system("cls");
    #endif
}

int findBooking(const char *kode);
int checkSeat(int idx, int row, int cols);

void availableSeatTrain(int idx){
    Kereta k = listKereta[idx];
    printf("\nDenah kursi %s - %s\n", k.trainId, k.trainName);
    printf("      1 2   3 4\n");
    printf("    +-----------+\n");
    for(int i = 0; i < SEAT_ROWS; i++){
        printf(" %2d |", i + 1);              
        for(int y = 0; y < SEAT_COLS; y++){
            if(y == 2) printf("  ");
            printf(" %c", k.seats[i][y] ? 'x' : 'o');
        }
        printf(" |\n");
    }
    printf("    +-----------+\n");
    printf(" o = kosong, x = terisi, sisa %d kursi\n", k.availableseat);
} 

/*1. SHOW FUNCTION*/
//untuk lihat list kereta
void showTrains(){
    clear();
    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");
    printf("| %-8s | %-18s | %-13s | %-18s | %-9s | %-16s | %-8s | %-4s |\n",
           "Train ID", "Nama Kereta", "Asal", "Tujuan", "Kelas", "Berangkat", "Harga", "Sisa");
    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");

    for(int i = 0; i < trainCount; i++){
        Kereta k = listKereta[i];
        printf("| %-8s | %-18.18s | %-13.13s | %-18.18s | %-9s | %-10s %-5s | Rp%6d | %4d |\n",
               k.trainId, k.trainName, k.origin, k.destination,
               k.trainclass, k.departDate, k.departureTime, k.price, k.availableseat);
    }

    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");
}
//booking kereta
void bookTicket (){
    ulangInput:
        //menampilkan list kereta
        showTrains();
        //booking system
        printf("\n\n==========================\n");
        printf("| %12s %26s\n", "Booking", "|");
        printf("==========================\n");
        printf("Masukan ID Kereta yang akan di booking: ");
        char getId[10];
        scanf("%9s", getId);
        int c;
        while((c = getchar()) != '\n' && c != EOF); //delete buffer
        int idx= -1;
        //linear search
        for(int i =0; i < trainCount;i++){
            int x = 0;
            x = strcmp(getId, listKereta[i].trainId);
            if(x != 0){
                continue;
            }
            idx = i;
        }

        if(idx == -1){
            printf("ID Kereta tidak ditemukan !\n");
            printf("Tekan enter untuk mencoba lagi...");
            getchar();
            goto ulangInput;
        }
        Kereta *k = &listKereta[idx];
        printf("Kereta yang dipilih : %s - %s\n", k->trainId, k->trainName);

        char konfirmasi;
        printf("Konfirmasi pilihan (y/n)? ");
        scanf("%c", &konfirmasi);
        while((c = getchar()) != '\n' && c != EOF);
        if(konfirmasi != 'y'){
            goto ulangInput;
        }
    //input data booking 
    data:
        printf("Masukan nama lengkap: ");
        char namaLengkap[50];
        if(scanf("%49[^\n]", namaLengkap) != 1){ 
            while((c = getchar()) != '\n' && c != EOF);
            printf("Nama tidak boleh kosong!\n");
            goto data;
        }
        while((c = getchar()) != '\n' && c != EOF);
        availableSeatTrain(idx);
    pilihTempatDuduk:
        printf("Masukan Baris tempat duduk yang dipilih: ");
        int row = -1;
        scanf("%d", &row);
        while((c = getchar()) != '\n' && c != EOF);
        printf("Masukan Kolom tempat duduk yang dipilih: ");
        int col = -1;
        scanf("%d", &col);
        while((c = getchar()) != '\n' && c != EOF);
        int ver =0;
        col--;
        row--;
        if((ver = checkSeat(idx,row,col)) != 0){
            if(ver == -1){
                printf("Invalid seat\n");
            }
            else{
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
        while((c = getchar()) != '\n' && c != EOF);
        int total = 0;
        
        if(tipe==1){
        	printf("Tarif Normal\n");
        	total = k->price;
		}else if(tipe==2){
			printf("Gratis\n");
			total = 0;
		}else if(tipe==3){
			printf("Diskon 10%%\n");
			total = k->price*0.9;
		}else{
            printf("Error\n");
            goto tipePenumpang;
        }

        //memasukan data booking ke var Booking
        if(bookingCount >= 100){
            printf("Kapasitas booking penuh!\n");
            return;
        }

        int nomorMax = 0;                               
        for(int i = 0; i < bookingCount; i++){
            int nomor = atoi(Bookings[i].bookingCode + 3);  
            if(nomor > nomorMax) nomorMax = nomor;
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

        printf("\nBooking berhasil! Kode booking: %s\n", b->bookingCode);
        printf("Total bayar: Rp%d\n", total);

        printf("\nTekan Enter untuk kembali ke menu...\n");
        getchar();
        
}

int checkSeat(int idx, int row, int cols){
    Kereta k = listKereta[idx];
    if(row >= SEAT_ROWS || row < 0 || cols >= SEAT_COLS || cols < 0){
        return -1;
    }
    if(k.seats[row][cols] == true){
        return 1;
    }
    return 0;
}

int findBooking(const char *kode){
    for(int i =0; i<bookingCount; i++){
        if(strcmp(kode, Bookings[i].bookingCode)==0){
            return i;
        }
    }
    return -1;  
}
int findTrain(const char *id){
    for(int i = 0; i < trainCount; i++){
        if(strcmp(id, listKereta[i].trainId) == 0){
            return i;
        }
    }
    return -1;
}
void viewBooking(){
    int c;
    clear();
    printf("    Cek Pemesanan    \n");
    if(bookingCount == 0){
        printf("Belum ada pemesanan\n");
        getchar();
        return;
    }
    printf("%-8s | %-20s | %-6s | %s\n", "Kode", "Nama", "Kereta", "Kursi");
    printf("---------+----------------------+--------+------\n");

    for(int i = 0; i < bookingCount; i++){
        if(users[currentUser].role == 0 && strcmp(Bookings[i].username, users[currentUser].username) != 0){
            continue;
        }
        Booking b = Bookings[i];
        printf("%-8s | %-20.20s | %-6s | %d-%d\n",
                b.bookingCode, b.passangerName, b.trainId,
                b.selectedRow + 1, b.selectedCol + 1);
    }
}

//change Name buat update data nama booking
void changeName(int idx){
 	int c;   
	konfirmasiNama1:
        printf("Masukan Nama yang baru: ");
        char newName[50];
        //bikin agar tidak langsung di enter 
        if(scanf("%49[^\n]", newName) != 1){
            while((c = getchar()) != '\n' && c != EOF);
            printf("Nama tidak boleh kosong!\n");
            goto konfirmasiNama1;
        }
        while((c = getchar()) != '\n' && c != EOF);
        printf("%s Apakah nama yang diinput sudah benar? (y/n) ", newName);
        char konfirmasi;
        scanf("%c", &konfirmasi);
        while((c = getchar()) != '\n' && c != EOF);
        if(konfirmasi == 'n' || konfirmasi == 'N'){
            goto konfirmasiNama1;
        }
    strcpy(Bookings[idx].passangerName, newName);
    //save data setelah di ubah 
    saveData();
    return;
}

//ngubah seat 
void changeSeat(int idx){
    int c;
    int t = findTrain(Bookings[idx].trainId);
    Kereta *k = &listKereta[t];
    availableSeatTrain(t);
    pilihTempatDuduk:
        printf("Masukan Baris tempat duduk yang baru: ");
        int row = -1;
        scanf("%d", &row);
        while((c = getchar()) != '\n' && c != EOF);
        printf("Masukan Kolom tempat duduk yang baru: ");
        int col = -1;
        scanf("%d", &col);
        while((c = getchar()) != '\n' && c != EOF);
        int ver =0;
        col--;
        row--;
        if((ver = checkSeat(t,row,col)) != 0){
            if(ver == -1){
                printf("Invalid seat\n");
            }
            else{
                printf("Seat sudah terbooking, silahkan pilih yang lain\n");
            }
            goto pilihTempatDuduk;
        }else{
            k->seats[Bookings[idx].selectedRow][Bookings[idx].selectedCol] = false;
            k->seats[row][col] = true;
            Bookings[idx].selectedRow = row;
            Bookings[idx].selectedCol = col;
            saveData();
        }
}

/* ===================== UPDATE BOOKING ===================== */
void updateBooking(){
    clear();
    int c;
    int jumlah = 0;
    for(int i = 0; i < bookingCount; i++){
        if(users[currentUser].role == 1 || strcmp(Bookings[i].username, users[currentUser].username) == 0){
            jumlah++;
        }
    }
    if(jumlah == 0){
        printf("Tidak ada booking\n");
        printf("Tekan enter untuk kembali...");
        getchar();
        return;
    }
    char kd[10];
    printf("Masukan Kode Booking: ");
    scanf("%9s", kd);
    int idx = findBooking(kd);
    while((c = getchar()) != '\n' && c != EOF);
    if(idx == -1 || (users[currentUser].role == 0 && strcmp(Bookings[idx].username, users[currentUser].username) != 0)){
        printf("Kode Booking tidak ditemukan!\n");
        printf("Tekan enter untuk kembali...");
        getchar();
        return;
    }
    do{
        printf("1. Ganti nama penumpang\n");
        printf("2. Pindah Kursi\n");
        printf("0. Exit\n");
        printf("Masukan Pilihan: ");
        int pil = -1;
        scanf("%d", &pil);
        while((c = getchar()) != '\n' && c != EOF);
        if(pil == 1){
            changeName(idx);
        }else if(pil == 2){
            changeSeat(idx);
        }
        if(pil == 0){
            break;
        }
    }while(true);

}

/* ============ FILE PROCESSING & SORTING ============ */
void loadData(){
    /* TODO: baca bookings.txt ke Bookings[], set seats & availableseat */
}
void saveData(){
    /* TODO : tulis ulang Bookings[] ke bookings.txt */
}
void sortTrains(){
    /* TODO: Bubble Sort salinan listKereta, lalu tampilkan */
}

/* ============ BATAL & CARI KERETA ============ */
void cancelBooking(){
    /* TODO: cari booking, hitung refund, kosongkan kursi, hapus dari array, saveData() */
    clear();
    int c;
    printf("==========================\n");
    printf("|     Cancel Booking     |\n");
    printf("==========================\n");
    
    if(bookingCount == 0){
        printf("Belum ada data pemesanan untuk dibatalkan.\n");
        printf("Tekan Enter untuk kembali...");
        getchar();
        return;
    }
    
    viewBooking();
    char kd[10];
    printf("\nMasukan Kode Booking yang ingin dibatalkan: ");
    scanf("%9s", kd);
    while((c = getchar()) != '\n' && c != EOF);

    int bIdx = findBooking(kd);
    if(bIdx == -1 || (users[currentUser].role == 0 && strcmp(Bookings[bIdx].username, users[currentUser].username) != 0)){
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
    while((c = getchar()) != '\n' && c != EOF);

    if(konfirmasi != 'y' && konfirmasi != 'Y'){
        printf("Pembatalan dibatalkan.\n");
        printf("Tekan Enter untuk kembali...");
        getchar();
        return;
    }

    int refund = target.totalPrice;

    int tIdx = findTrain(target.trainId);
    if(tIdx != -1){
        listKereta[tIdx].seats[target.selectedRow][target.selectedCol] = false;
        listKereta[tIdx].availableseat++;
    }

    for(int i = bIdx; i < bookingCount - 1; i++){
        Bookings[i] = Bookings[i + 1];
    }
    bookingCount--;

    saveData();

    printf("\nBooking %s berhasil dibatalkan!\n", target.bookingCode);
    printf("Dana refund yang dikembalikan: Rp%d\n", refund);
    printf("\nTekan Enter untuk kembali ke menu...");
    getchar();
    
    
    
}
void searchTrain(){
    /* TODO: cari kereta berdasarkan tujuan (linear search) */
    
    clear();
    int c;
    printf("==========================\n");
    printf("|      Cari Kereta       |\n");
    printf("==========================\n");

    char tujuan[50];
    printf("Masukan kota tujuan: ");
    if(scanf("%49[^\n]", tujuan) != 1){
        while((c = getchar()) != '\n' && c != EOF);
        printf("Input kosong!\n");
        printf("Tekan Enter untuk kembali...");
        getchar();
        return;
    }
    while((c = getchar()) != '\n' && c != EOF);

    int found = 0;
    printf("\nHasil pencarian untuk tujuan \"%s\":\n", tujuan);
    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");
    printf("| %-8s | %-18s | %-13s | %-18s | %-9s | %-16s | %-8s | %-4s |\n",
           "Train ID", "Nama Kereta", "Asal", "Tujuan", "Kelas", "Berangkat", "Harga", "Sisa");
    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");

    for(int i = 0; i < trainCount; i++){
        Kereta k = listKereta[i];
        if(strstr(k.destination, tujuan) != NULL){
            printf("| %-8s | %-18.18s | %-13.13s | %-18.18s | %-9s | %-10s %-5s | Rp%6d | %4d |\n",
                   k.trainId, k.trainName, k.origin, k.destination,
                   k.trainclass, k.departDate, k.departureTime, k.price, k.availableseat);
            found++;
        }
    }

    printf("+----------+--------------------+---------------+--------------------+-----------+------------------+----------+------+\n");

    if(found == 0){
        printf("Tidak ada kereta dengan tujuan \"%s\".\n", tujuan);
    } else {
        printf("Kereta menuju %d ditemukan.\n", found);
    }

    printf("\nTekan Enter untuk kembali ke menu...");
    getchar();
}
//login
void toLowerStr(char *str){
    for(int i = 0; str[i] != '\0'; i++){
        if(str[i] >= 'A' && str[i] <= 'Z'){
            str[i] = str[i] + 32;
        }
    }
}

void sortUsers(){
    for(int i = 0; i < userCount - 1; i++){
        int swapped = 0;
        for(int j = 0; j < userCount - 1 - i; j++){
            if(strcmp(users[j].username, users[j + 1].username) > 0){
                User temp = users[j];
                users[j] = users[j + 1];
                users[j + 1] = temp;
                swapped = 1;
            }
        }
        if(!swapped) break;
    }
}



int findUser(const char *key){
    int low = 0;
    int high = userCount - 1;
    while(low <= high){
        int mid = (low + high) / 2;
        int hasil = strcmp(key, users[mid].username);
        if(hasil == 0){
            return mid;
        } else if(hasil < 0){
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return -1;
}


void registerUser(){
    clear();
    int c;
    printf("==========================\n");
    printf("|      DAFTAR AKUN       |\n");
    printf("==========================\n");

    if(userCount >= 100){
        printf("Kapasitas pengguna penuh!\n");
        getchar();
        return;
    }

    char uname[50];
    printf("Masukkan username (3-20 karakter, tanpa spasi): ");
    if(scanf("%49[^\n]", uname) != 1){
        while((c = getchar()) != '\n' && c != EOF);
        printf("Username tidak boleh kosong!\n");
        getchar();
        return;
    }
    while((c = getchar()) != '\n' && c != EOF);

    toLowerStr(uname);

    int len = strlen(uname);
    if(len < 3 || len > 20){
        printf("Panjang username harus 3 sampai 20 karakter!\n");
        printf("Tekan Enter untuk kembali...");
        getchar();
        return;
    }
    for(int i = 0; i < len; i++){
        if(uname[i] == ' ' || uname[i] == '\t'){
            printf("Username tidak boleh mengandung spasi!\n");
            printf("Tekan Enter untuk kembali...");
            getchar();
            return;
        }
    }

    if(findUser(uname) != -1){
        printf("Username '%s' sudah digunakan! Pilih username lain.\n", uname);
        printf("Tekan Enter untuk kembali...");
        getchar();
        return;
    }

    char pass1[30], pass2[30];
    printf("Masukkan password: ");
    scanf("%29s", pass1);
    while((c = getchar()) != '\n' && c != EOF);

    printf("Konfirmasi password: ");
    scanf("%29s", pass2);
    while((c = getchar()) != '\n' && c != EOF);

    if(strcmp(pass1, pass2) != 0){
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

    printf("\nAkun '%s' berhasil didaftarkan! Silakan login.\n", uname);
    printf("Tekan Enter untuk melanjutkan...");
    getchar();
}


void login(){
    clear();
    int c;
    printf("==========================\n");
    printf("|         LOGIN          |\n");
    printf("==========================\n");

    char uname[30], pass[30];
    printf("Username: ");
    scanf("%29s", uname);
    while((c = getchar()) != '\n' && c != EOF);

    printf("Password: ");
    scanf("%29s", pass);
    while((c = getchar()) != '\n' && c != EOF);

    toLowerStr(uname); // Ubah username ke huruf kecil sebelum dicari

    int idx = findUser(uname);
    // Pesan error yang sama jika username tidak ditemukan ATAU password salah
    if(idx == -1 || strcmp(users[idx].password, pass) != 0){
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


void createAdmin(){
    clear();
    int c;
    printf("==========================\n");
    printf("|    BUAT AKUN ADMIN     |\n");
    printf("==========================\n");

    if(userCount >= 100){
        printf("Kapasitas pengguna penuh!\n");
        getchar();
        return;
    }

    char uname[50], pass[30];
    printf("Username admin baru (tanpa spasi): ");
    if(scanf("%49[^\n]", uname) != 1){
        while((c = getchar()) != '\n' && c != EOF);
        printf("Username tidak boleh kosong!\n");
        getchar();
        return;
    }
    while((c = getchar()) != '\n' && c != EOF);

    toLowerStr(uname);

    int len = strlen(uname);
    if(len < 3 || len > 20){
        printf("Panjang username harus 3 sampai 20 karakter!\n");
        getchar();
        return;
    }
    for(int i = 0; i < len; i++){
        if(uname[i] == ' ' || uname[i] == '\t'){
            printf("Username tidak boleh mengandung spasi!\n");
            getchar();
            return;
        }
    }

    if(findUser(uname) != -1){
        printf("Username '%s' sudah terdaftar!\n", uname);
        getchar();
        return;
    }

    printf("Password admin baru: ");
    scanf("%29s", pass);
    while((c = getchar()) != '\n' && c != EOF);

    strcpy(users[userCount].username, uname);
    strcpy(users[userCount].password, pass);
    users[userCount].role = 1;
    userCount++;
    sortUsers();

    printf("\nAkun admin '%s' berhasil dibuat!\n", uname);
    printf("Tekan Enter untuk kembali...");
    getchar();
}

void menuUser(){
    int pil, c;
    do{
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
        while((c = getchar()) != '\n' && c != EOF);

        switch(pil){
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
    }while(currentUser != -1);
}


void menuAdmin(){
    int pil, c;
    do{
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
        while((c = getchar()) != '\n' && c != EOF);

        switch(pil){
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
            case 3: {
                char kodeCari[10];
                printf("Masukkan Kode Booking: ");
                scanf("%9s", kodeCari);
                while((c = getchar()) != '\n' && c != EOF);
                int idx = findBooking(kodeCari);
                if(idx == -1){
                    printf("Booking '%s' tidak ditemukan!\n", kodeCari);
                } else {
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
                for(int i = 0; i < userCount; i++){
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
    }while(currentUser != -1);
}



int main(){
    int pil, c;
    do{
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
        while((c = getchar()) != '\n' && c != EOF);

        if(pil == 1){
            login();
            if(currentUser != -1){
                if(users[currentUser].role == 1){
                    menuAdmin();
                } else {
                    menuUser();
                }
            }
        } else if(pil == 2){
            registerUser();
        } else if(pil == 0){
            printf("Program selesai. Terima kasih!\n");
        } else {
            printf("Pilihan tidak valid!\n");
            getchar();
        }
    }while(pil != 0);

    return 0;
}

//main
//int main(void){
//    int pil;
//    int c;
//    do{
//        clear();
//        printf("1. list train\n");
//        printf("2. booking ticket\n");
//        printf("3. Cancel ticket\n");
//        printf("4. Search ticket\n");
//        printf("0. exit\n");
//        printf("Pilih: ");
//        pil = -1;
//        scanf("%d", &pil);
//        while((c = getchar()) != '\n' && c != EOF);
//        if(c == EOF) break;
//
//        switch(pil){
//            case 1:
//                showTrains();
//                printf("\nTekan Enter untuk kembali ke menu...");
//                getchar();
//                break;
//            case 2:
//                bookTicket();
//                break;
//            case 3:
//                cancelBooking();
//                break;
//             case 4:
//                searchTrain();
//                break;
//            case 0:
//                printf("Terima kasih!\n");
//                break;
//            default:
//                printf("Invalid\n");
//                printf("Tekan Enter untuk kembali ke menu...");
//                getchar();
//                break;
//        }
//    }while(pil != 0);
//
//    return 0;
//}
