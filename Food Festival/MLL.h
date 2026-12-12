#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>

using namespace std;

typedef struct elmBooth *adrBooth;
typedef struct elmMenu *adrMenu;
typedef struct elmPesanan *adrPesanan;

struct infoBooth{
    string idBooth;
    string namaBooth;
    string kategori;
    string area;
    int kapasitasAntrean;
};

struct infoMenu{
    string idMenu;
    string namaMenu;
    int harga;
    int stok;
};

struct infoPesanan{
    string idPesanan;
    string namaPemesan;
    int jumlah;
    string status;              //Menunggu, Dimasak, Selesai
};

struct elmMenu{
    infoMenu info;
    adrMenu next;
};

struct elmPesanan{
    infoPesanan info;
    adrPesanan next;
    adrMenu menu;               //menu yang dipesan
};

struct elmBooth{
    infoBooth info;
    adrBooth next;
    adrMenu firstMenu;          //list menu milik booth
    adrPesanan firstPesanan;    //list pesanan milik booth
};

struct listBooth{
    adrBooth first;
};

void createList(listBooth &L);
void garis(int n);
void headerBooth();
void barisBooth(adrBooth B, int no);
void headerPesanan();
void barisPesanan(adrPesanan P, int no);

// parent
adrBooth createParent(infoBooth info);
void insertParent(listBooth &L, adrBooth B);
void deleteParent(listBooth &L, string idBooth);
adrBooth findParent(listBooth L, string idBooth);
adrBooth pilihBoothNama(listBooth L, string nama);
void printParent(listBooth L);

// child 1 (menu)
adrMenu createMenu(infoMenu info);
void insertMenu(listBooth &L, string idBooth, adrMenu M);
void deleteMenu(listBooth &L, string idBooth, string idMenu);
adrMenu findMenu(adrBooth B, string idMenu);
void printMenu(adrBooth B);

// child 2 (pesanan)
adrPesanan createPesanan(infoPesanan info, adrMenu M);
void insertPesanan(listBooth &L, adrBooth B, adrPesanan P);
void deletePesanan(listBooth &L, string idBooth, string idPesanan);
adrPesanan findPesanan(listBooth L, string idPesanan);
adrPesanan pilihPesananNama(listBooth L, string nama);
void printPesanan(adrBooth B);

// seluruh struktur dan fitur tambahan
void printAll(listBooth L);
void ubahStatus(adrPesanan P, int pilihan);
int hitungAntrean(adrBooth B);

// menu program
string buatIdPesanan(listBooth L);
void inputTest(listBooth &L);
int menuPelanggan();
int menuPenjual();
void kembaliMenu(int &opsi, listBooth &L);
void pilihanPelanggan(int opsi, listBooth &L);
void pilihanPenjual(int opsi, listBooth &L);

#endif
