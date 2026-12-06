#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <conio.h>

typedef char string[100];
typedef struct tChild *addressChild;
typedef struct tParent *addressParent;

typedef struct {
    string nomorProperti;
    string jenis; // (tanah / rumah)
    string alamat;
    int harga;
} DataChild;

typedef struct {
    string NIP;
    string nama;
    string nomorTelpon;
    int totalPenjualan;
} DataParent;

typedef struct tChild {
    DataChild dataChild;
    addressChild nextChild;
} NodeChild;

typedef struct tParent {
    DataParent dataParent;
    addressParent nextParent;
    addressChild firstChild;
} NodeParent;

typedef struct {
    addressParent first;
} ListParent;

/* Riwayat penjualan: menyimpan properti yang sudah dijual */
typedef struct {
    string nomorProperti;
    string jenis;
    string alamat;
    int harga;
    string nipSales;
    string namaSales;
} DataTransaksi;

typedef struct tTransaksi *addressTransaksi;

typedef struct tTransaksi {
    DataTransaksi dataTransaksi;
    addressTransaksi nextTransaksi;
} NodeTransaksi;

typedef struct {
    addressTransaksi first;
} ListTransaksi;

//////////////////////Fungsi Tampilan////////////////////////////
void err(char *s);
void suc(char *s);
int inputHarga(char *prompt, int *harga);
void showMenu();
void menuSales();
void menuProperti();
void menuLaporan();

//////////////////////Fungsi List////////////////////////////////
void inisialisasi(ListParent *L);
void inisialisasiTransaksi(ListTransaksi *T);
bool isEmpty(ListParent L);

//////////////////////Fungsi Parent//////////////////////////////
bool haveChild(addressParent sales);
addressParent alokasiParent(DataParent dataBaru);
addressParent findParent(ListParent L, string nipSales);
int countParent(ListParent L);
void insertFirstParent(ListParent *L, DataParent dataBaru);
void insertLastParent(ListParent *L, DataParent dataBaru);
void insertAfterParent(ListParent *L, string nipSebelum, DataParent dataBaru);
void updateParent(ListParent *L, string nipSales, DataParent dataBaru);
void deleteFirstParent(ListParent *L);
void deleteLastParent(ListParent *L);
void deleteAtParent(ListParent *L, string nipSales);
void printParent(addressParent sales);
void printAllParent(ListParent L);

//////////////////////Fungsi Child///////////////////////////////
addressChild alokasiChild(DataChild dataChild);
addressChild findChild(addressChild C, string nomorProperti);
bool cekPropertiTerdaftar(ListParent L, string nomorProperti);
void insertFirstChild(ListParent *L, string nipSales, DataChild dataBaru);
void insertLastChild(ListParent *L, string nipSales, DataChild dataBaru);
void insertAtChild(ListParent *L, string nipSales, DataChild dataBaru, int input);
void updateChild(ListParent *L, string nipSales, string nomorProperti, DataChild dataBaru);
void deleteFirstChild(ListParent *L, string nipsSales);
void deleteLastChild(ListParent *L, string nipSales);
void deleteAtChild(ListParent *L, string nipSales, string nomorProperti);
void tampilProperti(addressChild C);
void printSalesDanProperti(ListParent L);

////////////////////// Laporan Owner & Transaksi ///////////////////////////////
bool insertTransaksi(ListTransaksi *T, DataTransaksi dataBaru); // Menambah riwayat penjualan
bool adaTransaksiSales(ListTransaksi T, string nipSales);       // Mengecek riwayat penjualan milik sales
void jualProperti(ListParent *L, string nipSales, string nomorProperti, ListTransaksi *T);
void pindahProperti(ListParent *L, string nipAsal, string nipTujuan);
void laporanNamaSales(ListParent L);
void laporanBelumTerjual(ListParent L, ListTransaksi T, string nipSales, string jenis);
void laporanJumlahJenis(ListParent L);
void laporanTotalPenjualan(ListTransaksi T);

// arrow key
int menuPanah(char *judul, char *item[], int jumlah);