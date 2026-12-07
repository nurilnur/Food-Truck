#include <iostream>
#include "MLL.h"

using namespace std;

string buatIdPesanan(listBooth L){
    int n = 1;
    string id = "P01";
    while(findPesanan(L, id)!= nullptr){
        n++;
        id = "P";
        id = id + char('0' + n/10);
        id = id + char('0' + n%10);
    }
    return id;
}

void muatDataUji(listBooth &L){
    insertParent(L, createParent({"B01", "Kebab Alvaro", "Kebab", "Area A", 3}));
    insertParent(L, createParent({"B02", "Beli Kopi", "Kopi", "Area B", 3}));
    insertParent(L, createParent({"B03", "Takoyaki Oji", "Jajanan", "Area A", 1}));

    insertMenu(L, "B01", createMenu({"M01", "Kebab Sapi", 20000, 10}));
    insertMenu(L, "B01", createMenu({"M02", "Kebab Ayam", 18000, 8}));
    insertMenu(L, "B02", createMenu({"M03", "Americano", 15000, 20}));
    insertMenu(L, "B02", createMenu({"M04", "Kopi Latte", 18000, 15}));
    insertMenu(L, "B03", createMenu({"M05", "Takoyaki Isi 6", 20000, 5}));

    adrBooth B1 = findParent(L, "B01");
    adrBooth B2 = findParent(L, "B02");
    adrBooth B3 = findParent(L, "B03");
    insertPesanan(L, B1, createPesanan({"P01", "Dinda", 2, "Menunggu"}, findMenu(B1, "M01")));
    insertPesanan(L, B1, createPesanan({"P02", "Atha", 1, "Menunggu"}, findMenu(B1, "M02")));
    insertPesanan(L, B2, createPesanan({"P03", "Davin", 1, "Menunggu"}, findMenu(B2, "M03")));
    insertPesanan(L, B2, createPesanan({"P04", "Desy", 2, "Menunggu"}, findMenu(B2, "M04")));
    insertPesanan(L, B3, createPesanan({"P05", "Ica", 1, "Menunggu"}, findMenu(B3, "M05")));

    ubahStatus(findPesanan(L, "P02"), 2);
    ubahStatus(findPesanan(L, "P03"), 3);
    ubahStatus(findPesanan(L, "P05"), 2);
}

void menuPelanggan(listBooth &L){
    int pilih = -1;
    while(pilih != 0){
        cout << "\n--- MENU PELANGGAN ---" << endl;
        cout << "1. Lihat daftar booth" << endl;
        cout << "2. Lihat menu booth" << endl;
        cout << "3. Pesan menu" << endl;
        cout << "4. Cek pesanan saya" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaAngka("Pilih menu: ");

        if(pilih == 1){
            printParent(L);
        } else if(pilih == 2){
            adrBooth B = pilihBoothNama(L, bacaTeks("Nama booth: "));
            if(B != nullptr){
                printMenu(B);
            }
        } else if(pilih == 3){
            adrBooth B = pilihBoothNama(L, bacaTeks("Nama booth: "));
            if(B != nullptr){
                printMenu(B);
                if(B->firstMenu != nullptr){
                    adrMenu M = findMenu(B, bacaTeks("ID menu yang dipesan: "));
                    if(M == nullptr){
                        cout << "Menu tidak ditemukan." << endl;
                    } else {
                        infoPesanan p;
                        p.namaPemesan = bacaTeks("Nama pemesan: ");
                        p.jumlah = bacaAngka("Jumlah porsi: ");
                        p.status = "Menunggu";
                        p.idPesanan = buatIdPesanan(L);
                        if(p.jumlah <= 0){
                            cout << "Jumlah harus lebih dari 0." << endl;
                        } else {
                            insertPesanan(L, B, createPesanan(p, M));
                        }
                    }
                }
            }
        } else if(pilih == 4){
            adrPesanan P = pilihPesananNama(L, bacaTeks("Nama pemesan: "));
            if(P != nullptr){
                cout << P->info.idPesanan << " | " << P->info.namaPemesan << " | " << P->menu->info.namaMenu << " x" << P->info.jumlah << " | " << P->info.status << endl;
            }
        } else if(pilih != 0){
            cout << "Menu tidak valid." << endl;
        }
    }
}

void menuPenjual(listBooth &L){
    int pilih = -1;
    while(pilih != 0){
        cout << "\n--- MENU PENJUAL ---" << endl;
        cout << "[Kelola booth]" << endl;
        cout << "1. Tambah booth" << endl;
        cout << "2. Cari booth" << endl;
        cout << "3. Hapus booth" << endl;
        cout << "4. Tampilkan semua booth" << endl;
        cout << "[Kelola menu]" << endl;
        cout << "5. Tambah menu" << endl;
        cout << "6. Hapus menu" << endl;
        cout << "7. Tampilkan menu satu booth" << endl;
        cout << "[Kelola pesanan]" << endl;
        cout << "8. Ubah status pesanan" << endl;
        cout << "9. Hapus pesanan" << endl;
        cout << "10. Tampilkan pesanan satu booth" << endl;
        cout << "[Lainnya]" << endl;
        cout << "11. Tampilkan seluruh data" << endl;
        cout << "12. Muat data uji" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaAngka("Pilih menu: ");

        if(pilih == 1){
            infoBooth b;
            b.idBooth = bacaTeks("ID booth: ");
            b.namaBooth = bacaTeks("Nama booth: ");
            b.kategori = bacaTeks("Kategori: ");
            b.area = bacaTeks("Area: ");
            b.kapasitasAntrean = bacaAngka("Kapasitas antrean: ");
            insertParent(L, createParent(b));
        } else if(pilih == 2){
            adrBooth B = findParent(L, bacaTeks("ID booth: "));
            if(B == nullptr){
                cout << "Booth tidak ditemukan." << endl;
            } else {
                cout << B->info.idBooth << " | " << B->info.namaBooth << " | " << B->info.kategori << " | " << B->info.area << endl;
            }
        } else if(pilih == 3){
            deleteParent(L, bacaTeks("ID booth: "));
        } else if(pilih == 4){
            printParent(L);
        } else if(pilih == 5){
            string idBooth = bacaTeks("ID booth tujuan: ");
            infoMenu m;
            m.idMenu = bacaTeks("ID menu: ");
            m.namaMenu = bacaTeks("Nama menu: ");
            m.harga = bacaAngka("Harga: ");
            m.stok = bacaAngka("Stok: ");
            insertMenu(L, idBooth, createMenu(m));
        } else if(pilih == 6){
            string idBooth = bacaTeks("ID booth: ");
            string idMenu = bacaTeks("ID menu: ");
            deleteMenu(L, idBooth, idMenu);
        } else if(pilih == 7){
            adrBooth B = findParent(L, bacaTeks("ID booth: "));
            if(B == nullptr){
                cout << "Booth tidak ditemukan." << endl;
            } else {
                printMenu(B);
            }
        } else if(pilih == 8) {
            adrPesanan P = pilihPesananNama(L, bacaTeks("Nama pemesan: "));
            if(P != nullptr){
                cout << "Status sekarang " << P->info.status << endl;
                cout << "1. Menunggu" << endl;
                cout << "2. Dimasak" << endl;
                cout << "3. Selesai" << endl;
                ubahStatus(P, bacaAngka("Pilih status baru: "));
            }
        } else if(pilih == 9){
            string idBooth = bacaTeks("ID booth: ");
            string idPesanan = bacaTeks("ID pesanan: ");
            deletePesanan(L, idBooth, idPesanan);
        } else if(pilih == 10){
            adrBooth B = findParent(L, bacaTeks("ID booth: "));
            if(B == nullptr){
                cout << "Booth tidak ditemukan." << endl;
            } else {
                printPesanan(B);
            }
        } else if(pilih == 11){
            printAll(L);
        } else if(pilih == 12){
            muatDataUji(L);
        } else if(pilih != 0){
            cout << "Menu tidak valid." << endl;
        }
    }
}

int main(){
    listBooth L;
    createList(L);
    int peran = -1;

    while(peran != 0){
        cout << "\n=== FOOD TRUCK FESTIVAL ===" << endl;
        cout << "Masuk sebagai" << endl;
        cout << "1. Pelanggan" << endl;
        cout << "2. Penjual" << endl;
        cout << "0. Keluar" << endl;
        peran = bacaAngka("Pilih: ");

        if(peran == 1){
            menuPelanggan(L);
        } else if(peran == 2){
            menuPenjual(L);
        } else if(peran != 0){
            cout << "Pilihan tidak valid." << endl;
        }
    }
    cout << "Program selesai." <<endl;
    return 0;
}
