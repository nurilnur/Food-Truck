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
            Q->next = B;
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
        B = B->next;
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
            B = B->next;
        }
    }
}

// CHILD 1 (MENU)

adrMenu createMenu(infoMenu info){
    adrMenu M = new elmMenu;
    M->info = info;
    M->next = nullptr;
    return M;
}

adrMenu findMenu(adrBooth B, string idMenu){
    adrMenu M = B->firstMenu;
    while (M != nullptr && M->info.idMenu != idMenu){
        M = M->next;
    }
    return M;
}

void insertMenu(listBooth &L, string idBooth, adrMenu M){
    adrBooth B = findParent(L, idBooth);
    if (B == nullptr){
        cout << "Booth tidak ditemukan." << endl;
        delete M;
    } else if (findMenu(B, M->info.idMenu)!= nullptr){
        cout << "ID menu sudah dipakai di booth ini." << endl;
        delete M;
    } else {
        if(B->firstMenu == nullptr){
            B->firstMenu = M;
        } else {
            adrMenu Q = B->firstMenu;
            while(Q->next != nullptr){
                Q = Q->next;
            }
            Q->next = M;
        }
        cout << "Menu berhasil ditambahkan." << endl;
    }
}

void deleteMenu(listBooth &L, string idBooth, string idMenu){
    adrBooth B = findParent(L, idBooth);
    if(B == nullptr){
        cout << "Booth tidak ditemukan." << endl;
    } else if(B->firstMenu == nullptr) {
        cout << "Booth belum memiliki menu." << endl;
    } else {
        adrMenu M = B->firstMenu;
        adrMenu prec = nullptr;
        while(M != nullptr && M->info.idMenu != idMenu){
            prec = M;
            M = M->next;
        }
        if(M == nullptr){
            cout << "Menu tidak ditemukan." << endl;
        } else {
            bool dipakai = false;
            adrPesanan P = B->firstPesanan;
            while(P != nullptr){
                if(P->menu == M){
                    dipakai = true;
                }
                P = P->next;
            }
            if(dipakai){
                cout << "Menu tidak bisa dihapus karena masih dipakai pesanan." << endl;
            } else {
                if(prec == nullptr){
                    B->firstMenu = M->next;
                } else {
                    prec->next = M->next;
                }
                delete M;
                cout << "Menu berhasil dihapus." << endl;
            }
        }
    }
}

void printMenu(adrBooth B){
    if(B->firstMenu == nullptr){
        cout << "Booth " << B->info.namaBooth << " belum ada menu." << endl;
    } else {
        adrMenu M = B->firstMenu;
        while(M != nullptr){
            cout << M->info.idMenu << " | " << M->info.namaMenu << " | Rp" << M->info.harga << " | stok" << M->info.stok << endl;
            M = M->next;
        }
    }
}

// CHILD 2 (PESANAN)

adrPesanan createPesanan(infoPesanan info, adrMenu M){
    adrPesanan P = new elmPesanan;
    P->info = info;
    P->next = nullptr;
    P->menu = M;
    return P;
}

adrPesanan findPesanan(listBooth L, string idPesanan){
    adrBooth B = L.first;
    while(B != nullptr){
        adrPesanan P = B->firstPesanan;
        while(P != nullptr){
            if(P->info.idPesanan == idPesanan){
                return P;
            }
            P = P->next;
        }
        B = B->next;
    }
    return nullptr;
}

int hitungAntrean(adrBooth B){
    int jumlah = 0;
    adrPesanan P = B->firstPesanan;
    while(P != nullptr){
        if(P->info.status != "Selesai"){
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

void insertPesanan(listBooth &L, adrBooth B, adrPesanan P){
    adrMenu M = P->menu;
    if(findPesanan(L, P->info.idPesanan)!= nullptr){
        cout << "ID pesanan sudah dipakai." << endl;
        delete P;
    } else if (hitungAntrean(B) >= B->info.kapasitasAntrean){
        cout << "Antrean booth penuh, pesanan ditolak." << endl;
        delete P;
    } else {
        M->info.stok = M->info.stok - P->info.jumlah;
        if(B->firstPesanan == nullptr){
            B->firstPesanan = P;
        } else {
            adrPesanan Q = B->firstPesanan;
            while(Q->next != nullptr){
                Q = Q->next;
            }
            Q->next = P;
        }
        cout << "Pesanan berhasil ditambahkan." << endl;
    }
}

void deletePesanan(listBooth &L, string idBooth, string idPesanan){
    adrBooth B = findParent(L, idBooth);
    if(B == nullptr){
        cout << "Booth tidak ditemukan." << endl;
    } else if(B->firstPesanan == nullptr){
        cout << "Booth belum memiliki menu." << endl;
    } else {
        adrPesanan P = B->firstPesanan;
        adrPesanan prec = nullptr;
        while(P != nullptr && P->info.idPesanan != idPesanan){
            prec = P;
            P = P->next;
        }
        if(P == nullptr){
            cout << "Pesanan tidak ditemukan." << endl;
        } else {
            if(P->info.status != "Selesai"){
                P->menu->info.stok = P->menu->info.stok + P->info.jumlah;
            }
            if(prec == nullptr){
                B->firstPesanan = P->next;
            } else {
                prec->next = P->next;
            }
            delete P;
            cout << "Pesanan berhasil dihapus." << endl;
        }
    }
}

adrPesanan pilihPesananNama(listBooth L, string nama){
    int jumlah = 0;
    adrPesanan hasil = nullptr;
    adrBooth B = L.first;
    while(B != nullptr){
        adrPesanan P = B->firstPesanan;
        while(P != nullptr){
            if(P->info.namaPemesan == nama){
                jumlah++;
                hasil = P;
            }
            P = P->next;
        }
        B = B->next;
    }
    if(jumlah == 0){
        cout << "Pesanan atas nama " << nama << " tidak ditemukan." << endl;
        return nullptr;
    }
    if(jumlah == 1){
        return hasil;
    }
    cout << "Ada beberapa pesanan atas nama " << nama << "." << endl;
    B = L.first;
    while(B != nullptr){
        adrPesanan P = B->firstPesanan;
        while(P != nullptr){
            if(P->info.idPesanan == nama){
                cout << " " << P->info.idPesanan << " | " << B->info.namaBooth << " | " << P->menu->info.namaMenu << " x" << P->info.jumlah << " | " << P->info.status << endl;
            }
            P = P->next;
        }
        B = B->next;
    }
    string id = bacaTeks("Pilih ID pesanan: ");
    hasil = findPesanan(L, id);
    if(hasil == nullptr || hasil->info.namaPemesan != nama){
        cout << "ID tidak sesuai pilihan." << endl;
        return nullptr;
    }
    return hasil;
}

void printPesanan(adrBooth B){
    if(B->firstPesanan == nullptr){
        cout << "Booth " << B->info.namaBooth << " belum ada pesanan." << endl;
    } else {
        adrPesanan P = B->firstPesanan;
        while(P != nullptr){
            cout << P->info.idPesanan << " | " << P->info.namaPemesan << " | " << P->menu->info.namaMenu << " x" << P->info.jumlah << " | " << P->info.status << endl;
            P = P->next;
        }
    }
}

//SELURUH STRUKTUR DAN FITUR TAMBAHAN

void printAll(listBooth L){
    if(L.first == nullptr){
        cout << "Data kosong." << endl;
    } else {
        adrBooth B = L.first;
        while(B != nullptr){
            cout << B->info.idBooth << " | " << B->info.namaBooth << " | " << B->info.kategori << " | antrean" << hitungAntrean(B) << "/" << B->info.kapasitasAntrean << endl;
            cout << " Menu" << endl;
            if(B->firstMenu == nullptr){
                cout << " (belum ada menu)" << endl;
            } else {
                adrMenu M = B->firstMenu;
                while(M != nullptr){
                    cout << "    - " << M->info.idMenu << " | " << M->info.namaMenu << " | Rp" << M->info.harga << " | stok" << M->info.stok << endl;
                    M = M->next;
                }
            }
            cout << " Pesanan" << endl;
            if(B->firstPesanan == nullptr){
                cout << " (belum ada pesanan)" << endl;
            } else {
                adrPesanan P = B->firstPesanan;
                while(P != nullptr){
                    cout << "    - " << P->info.idPesanan << " | " << P->info.namaPemesan << " | " << P->menu->info.namaMenu << " x" << P->info.jumlah << " | " << P->info.status << endl;
                    P = P->next;
                }
            }
            B = B->next;
        }
    }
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
