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

struct elmBooth{
    infoBooth info;
    adrBooth next;
    adrMenu firstMenu;          //list menu milik booth
    adrPesanan firstPesanan;    //list pesanan milik booth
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

struct listBooth{
    adrBooth first;
};

//input bantu
string bacaTeks(string label);
int bacaAngka(string label);
void createList(listBooth &L);

//parent
adrBooth createParent(infoBooth info);
void insertParent(listBooth &L, adrBooth B);
void deleteParent(listBooth &L, string idBooth);
adrBooth findParent(listBooth L, string idBooth);
adrBooth pilihBoothNama(listBooth L, string nama);
void printParent(listBooth L);

//child menu
adrMenu createMenu(infoMenu info);
void insertMenu(listBooth &L, string idBooth, adrMenu M);
void deleteMenu(listBooth &L, string idBooth, string idMenu);
adrMenu findMenu(adrBooth B, string idMenu);
void printMenu(adrBooth B);

//child pesanan
adrPesanan createPesanan(infoPesanan info, adrMenu M);
void insertPesanan(ListBooth &L, adrBooth B, adrPesanan P);
void deletePesanan(listBooth &L, string idBooth, string idPesanan);
adrPesanan findPesanan(listBooth L, string idPesanan);
adrPesanan pilihPesananNama(listBooth L, string nama);
void printPesanan(adrBooth B);

//seluruh struktur dan fitur tambahan
void printAll(listBooth L);
void ubahStatus(adrPesanan P, int pilihan);
int hitungAntrean(adrBooth B);

#endif                          // MLL_H_INCLUDED
