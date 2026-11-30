#include "MLL.h"

string bacaTeks(string label){
    string s;
    cout << label;

    return s;
}

int bacaAngka(string label){
    string s = bacaTeks(label);

}

void createList(listBooth &L){
    L.first = nullptr;
}

// PARENT (BOOTH)

adrBooth createParent(infoBooth info){
    adrBooth B = new elmBooth;
    B->info = info;
    B->next = nullptr;
    B->firstMenu = nullptr;
    B->firstPesanan = nullptr;
    return B;
}

adrBooth findParent(listBooth L, string idBooth){
    adrBooth B = L.first;
    while(B != nullptr && B->info.idBooth != idBooth){
        B = B->next;
    }
    return B;
}

void insertParent(listBooth &L, adrBooth B){
    if(findParent(L, B->info.idBooth) != nullptr){
        cout << "ID booth sudah dipakai." << endl;
        delete B;
    } else {
        if(L.first == nullptr){
            L.first = B;
        } else {
            adrBooth Q = L.first;
            while(Q->next != nullptr){
                Q = Q->next;
            }
            Q->next = B
        }
        cout << "Booth berhasil ditambahkan." << endl;
    }
}

void deleteParent(listBooth &L, string idBooth){
    if(L.first == nullptr){
        cout << "Data booth kosong." << endl;
    } else {
        adrBooth B = L.first;
        adrBooth prec = nullptr;
        while(B != nullptr && B->info.idBooth != idBooth){
            prec = B;
            B = B->next;
        }
        if(B == nullptr){
            cout << "Booth tidak ditemukan." << endl;
        } else {
            while(B->firstPesanan != nullptr){
                adrPesanan P = B->firstPesanan;
                B->firstPesanan = P->next;
                delete P;
            }
            while(B->firstMenu != nullptr){
                adrMenu M = B->firstMenu;
                B->firstMenu = M->next;
                delete M;
            }
            if(prec == nullptr){
                L.first = B->next;
            } else {
                prec->next = B->next;
            }
            delete B;
            cout << "Booth beserta menu dan pesanannya dihapus." << endl;
        }
    }
}

adrBooth pilihBoothNama(listBooth L, string nama){
    int jumlah = 0;
    adrBooth hasil = nullptr;
    adrBooth B = L.first;
    while(B != nullptr){
        if(B->info.namaBooth == nama){
            jumlah++;
            hasil = B;
        }
        B = B->next
    }
    if(jumlah == 0){
        cout << "Booth tidak ditemukan." << endl;
        return nullptr;
    }
    if(jumlah == 1){
        return hasil;
    }
    cout << "Ada beberapa booth bernama " << nama << "." << endl;
    B = L.first;
    while(B != nullptr){
        if(B->info.namaBooth == nama){
            cout << " " << B->info.idBooth << " | kategori " << B->info.kategori << " | " << B->info.area << endl;
        }
        B = B->next;
    }
    string id = bacaTeks("Pilih ID booth: ");
    hasil = findParent(L, id);
    if(hasil == nullptr || hasil->info.namaBooth != nama){
        cout << "ID tidak sesuai pilihan." << endl;
        return nullptr;
    }
    return hasil;
}

void printParent(listBooth L){
    if(L.first == nullptr){
        cout << "Data booth kosong." << endl;
    } else {
        adrBooth B = L.first;
        while(B != nullptr){
            cout << B->info.idBooth << " | " << B->info.namaBooth << " | " << B->info.kategori << " | " << B->info.area << " | kapasitas antrean " << B->info.kapasitasAntrean << endl;
            B = B->next
        }
    }
}

// CHILD 1 (MENU)

adrMenu createMenu(infoMenu info){

}

adrMenu findMenu(adrBooth B, string idMenu){

}

void insertMenu(listBooth &L, string idBooth, adrMenu M){

}

void deleteMenu(listBooth &L, string idBooth, string idMenu){

}

void printMenu(adrBooth B){

}

// CHILD 2 (PESANAN)

adrPesanan createPesanan(infoPesanan info, adrMenu M){

}

adrPesanan findPesanan(listBooth L, string idPesanan){

}

int hitungAntrean(adrBooth B){

}

void insertPesanan(ListBooth &L, adrBooth B, adrPesanan P){

}

void deletePesanan(listBooth &L, string idBooth, string idPesanan){

}

adrPesanan pilihPesananNama(listBooth L, string nama){

}

void printPesanan(adrBooth B){

}

//SELURUH STRUKTUR DAN FITUR TAMBAHAN

void printAll(listBooth L){

}

void ubahStatus(adrPesanan P, int pilihan){
    if(P == nullptr){
        cout << "Pesanan tidak ditemukan." << endl;
    } else if (pilihan == 1){
        P->info.status = "Menunggu";
        cout << "Status pesanan diperbarui." << endl;
    } else if (pilihan == 2){
        P->info.status = "Dimasak";
        cout << "Status pesanan diperbarui." << endl;
    } else if (pilihan == 3){
        P->info.status = "Selesai";
        cout << "Status pesanan diperbarui." << endl;
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}
