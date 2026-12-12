#include "MLL.h"

void createList(listBooth &L){
    L.first = nullptr;
}

void garis(int n){
    for(int i = 0; i < n; i++){
        cout << "=";
    }
    cout << endl;
}

void headerBooth(){
    garis(60);
    cout << "No | ID | Nama Booth | Kategori | Area | Kapasitas | Antrean" << endl;
    garis(60);
}

void barisBooth(adrBooth B, int no){
    cout << no << " | " << B->info.idBooth << " | " << B->info.namaBooth << " | "
         << B->info.kategori << " | " << B->info.area << " | "
         << B->info.kapasitasAntrean << " | " << hitungAntrean(B) << endl;
}

void headerPesanan(){
    garis(60);
    cout << "No | ID | Pemesan | Menu | Jumlah | Status" << endl;
    garis(60);
}

void barisPesanan(adrPesanan P, int no){
    cout << no << " | " << P->info.idPesanan << " | " << P->info.namaPemesan << " | "
         << P->menu->info.namaMenu << " | " << P->info.jumlah << " | "
         << P->info.status << endl;
}

// ===================== PARENT (BOOTH) =====================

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
            cout << endl;
            cout << "========= booth tidak ditemukan ========" << endl;
            cout << "== Silahkan masukkan ID yang valid ==" << endl;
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
            cout << "Booth beserta menu dan pesanannya telah dihapus." << endl;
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
        cout << endl;
        cout << "========= booth tidak ditemukan ========" << endl;
        cout << "== Silahkan masukkan nama yang valid ==" << endl;
        return nullptr;
    }
    if(jumlah == 1){
        return hasil;
    }
    cout << "Ada beberapa booth bernama " << nama << "." << endl;
    B = L.first;
    while(B != nullptr){
        if(B->info.namaBooth == nama){
            cout << " " << B->info.idBooth << " | kategori " << B->info.kategori
                 << " | " << B->info.area << endl;
        }
        B = B->next;
    }
    string id;
    cout << "Pilih ID booth: ";
    cin >> id;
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
        headerBooth();
        adrBooth B = L.first;
        int no = 1;
        while(B != nullptr){
            barisBooth(B, no);
            B = B->next;
            no++;
        }
        garis(60);
    }
    cout << endl;
}

// ===================== CHILD 1 (MENU) =====================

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
        cout << endl;
        cout << "========= booth tidak ditemukan ========" << endl;
        cout << "== Silahkan masukkan ID yang valid ==" << endl;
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
        cout << endl;
        cout << "========= booth tidak ditemukan ========" << endl;
        cout << "== Silahkan masukkan ID yang valid ==" << endl;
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
            cout << endl;
            cout << "========= menu tidak ditemukan ========" << endl;
            cout << "== Silahkan masukkan ID yang valid ==" << endl;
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
        garis(60);
        cout << "No | ID | Nama Menu | Harga | Stok" << endl;
        garis(60);
        adrMenu M = B->firstMenu;
        int no = 1;
        while(M != nullptr){
            cout << no << " | " << M->info.idMenu << " | " << M->info.namaMenu << " | "
                 << M->info.harga << " | " << M->info.stok << endl;
            M = M->next;
            no++;
        }
        garis(60);
    }
    cout << endl;
}

// ===================== CHILD 2 (PESANAN) =====================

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
    } else if (M->info.stok < P->info.jumlah){
        cout << "Stok menu tidak cukup, pesanan ditolak." << endl;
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
        cout << endl;
        cout << "========= booth tidak ditemukan ========" << endl;
        cout << "== Silahkan masukkan ID yang valid ==" << endl;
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
            cout << endl;
            cout << "========= pesanan tidak ditemukan ========" << endl;
            cout << "== Silahkan masukkan ID yang valid ==" << endl;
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
        cout << endl;
        cout << "========= pesanan tidak ditemukan ========" << endl;
        cout << "== Silahkan masukkan nama yang valid ==" << endl;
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
            if(P->info.namaPemesan == nama){
                cout << " " << P->info.idPesanan << " | " << B->info.namaBooth
                     << " | " << P->menu->info.namaMenu << " x" << P->info.jumlah
                     << " | " << P->info.status << endl;
            }
            P = P->next;
        }
        B = B->next;
    }
    string id;
    cout << "Pilih ID pesanan: ";
    cin >> id;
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
        headerPesanan();
        adrPesanan P = B->firstPesanan;
        int no = 1;
        while(P != nullptr){
            barisPesanan(P, no);
            P = P->next;
            no++;
        }
        garis(60);
    }
    cout << endl;
}

// ============ SELURUH STRUKTUR DAN FITUR TAMBAHAN ============

void printAll(listBooth L){
    if(L.first == nullptr){
        cout << "Data kosong" << endl;
    } else {
        adrBooth B = L.first;
        int no = 1;
        while(B != nullptr){
            headerBooth();
            barisBooth(B, no);
            garis(60);
            cout << "Menu" << endl;
            printMenu(B);
            cout << "Pesanan" << endl;
            printPesanan(B);
            cout << endl;
            B = B->next;
            no++;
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

// ===================== MENU PROGRAM =====================zZ
string buatIdPesanan(listBooth L){
    int n = 1;
    string id = "P01";
    while(findPesanan(L, id) != nullptr){
        n++;
        id = "P";
        id = id + char('0' + n / 10);
        id = id + char('0' + n % 10);
    }
}

void inputTest(listBooth &L){
    infoBooth b;
    infoMenu m;
    infoPesanan p;

    b.idBooth = "B01"; b.namaBooth = "Kebab_Alvaro"; b.kategori = "Kebab"; b.area = "Area_A"; b.kapasitasAntrean = 3;
    insertParent(L, createParent(b));
    b.idBooth = "B02"; b.namaBooth = "Beli_Kopi"; b.kategori = "Kopi"; b.area = "Area_B"; b.kapasitasAntrean = 3;
    insertParent(L, createParent(b));
    b.idBooth = "B03"; b.namaBooth = "Takoyaki_Oji"; b.kategori = "Jajanan"; b.area = "Area_A"; b.kapasitasAntrean = 1;
    insertParent(L, createParent(b));

    m.idMenu = "M01"; m.namaMenu = "Kebab_Sapi"; m.harga = 20000; m.stok = 10;
    insertMenu(L, "B01", createMenu(m));
    m.idMenu = "M02"; m.namaMenu = "Kebab_Ayam"; m.harga = 18000; m.stok = 8;
    insertMenu(L, "B01", createMenu(m));
    m.idMenu = "M03"; m.namaMenu = "Americano"; m.harga = 15000; m.stok = 20;
    insertMenu(L, "B02", createMenu(m));
    m.idMenu = "M04"; m.namaMenu = "Kopi_Latte"; m.harga = 18000; m.stok = 15;
    insertMenu(L, "B02", createMenu(m));
    m.idMenu = "M05"; m.namaMenu = "Takoyaki_Isi_6"; m.harga = 20000; m.stok = 5;
    insertMenu(L, "B03", createMenu(m));

    adrBooth B1 = findParent(L, "B01");
    adrBooth B2 = findParent(L, "B02");
    adrBooth B3 = findParent(L, "B03");
    p.status = "Menunggu";
    p.idPesanan = "P01"; p.namaPemesan = "Dinda"; p.jumlah = 2;
    insertPesanan(L, B1, createPesanan(p, findMenu(B1, "M01")));
    p.idPesanan = "P02"; p.namaPemesan = "Atha"; p.jumlah = 1;
    insertPesanan(L, B1, createPesanan(p, findMenu(B1, "M02")));
    p.idPesanan = "P03"; p.namaPemesan = "Davin"; p.jumlah = 1;
    insertPesanan(L, B2, createPesanan(p, findMenu(B2, "M03")));
    p.idPesanan = "P04"; p.namaPemesan = "Desy"; p.jumlah = 2;
    insertPesanan(L, B2, createPesanan(p, findMenu(B2, "M04")));
    p.idPesanan = "P05"; p.namaPemesan = "Ica"; p.jumlah = 1;
    insertPesanan(L, B3, createPesanan(p, findMenu(B3, "M05")));

    ubahStatus(findPesanan(L, "P02"), 2);
    ubahStatus(findPesanan(L, "P03"), 3);
    ubahStatus(findPesanan(L, "P05"), 2);
}

int menuPelanggan(){
    int opsi;
    cout << "================ M E N U  P E L A N G G A N ================" << endl;
    cout << "1. Lihat daftar booth" << endl;
    cout << "2. Lihat menu booth" << endl;
    cout << "3. Pesan menu" << endl;
    cout << "4. Cek pesanan saya" << endl;
    cout << "0. Kembali" << endl;
    cout << "============================================================" << endl;
    cout << "Pilih opsi: ";
    cin >> opsi;
    return opsi;
}

int menuPenjual(){
    int opsi;
    cout << "================== M E N U  P E N J U A L ==================" << endl;
    cout << "1.  Tambah booth" << endl;
    cout << "2.  Cari booth" << endl;
    cout << "3.  Hapus booth" << endl;
    cout << "4.  Tampilkan semua booth" << endl;
    cout << "5.  Tambah menu" << endl;
    cout << "6.  Hapus menu" << endl;
    cout << "7.  Tampilkan menu satu booth" << endl;
    cout << "8.  Ubah status pesanan" << endl;
    cout << "9.  Hapus pesanan" << endl;
    cout << "10. Tampilkan pesanan satu booth" << endl;
    cout << "11. Tampilkan seluruh data" << endl;
    cout << "12. Input Test" << endl;
    cout << "0.  Kembali" << endl;
    cout << "============================================================" << endl;
    cout << "Pilih opsi: ";
    cin >> opsi;
    return opsi;
}

void kembaliMenu(int &opsi, int peran){
    string pilihan;
    cout << "Kembali ke Menu? YES/NO : ";
    cin >> pilihan;
    cout << endl;
    if(pilihan == "YES"){
        if(peran == 1){
            opsi = menuPelanggan();
        } else {
            opsi = menuPenjual();
        }
    } else {
        opsi = 0;
    }
}

void pilihanPelanggan(int opsi, listBooth &L){
    while(opsi != 0){
        if(opsi == 1){
            printParent(L);
            kembaliMenu(opsi, 1);
        } else if(opsi == 2) {
            string nama;
            cout << "Masukkan nama booth: ";
            cin >> nama;
            adrBooth B = pilihBoothNama(L, nama);
            if(B != nullptr){
                printMenu(B);
            }
            kembaliMenu(opsi, 1);
        } else if(opsi == 2){
            string nama;
            cout << "Masukkan nama booth: ";
            cin >> nama;
            adrBooth B = pilihBoothNama(L, nama);
            if(B != nullptr){
                printMenu(B);
            }
            kembaliMenu(opsi, 1);
        } else if(opsi == 3){
            string nama;
            cout << "Masukkan nama booth: ";
            cin >> nama;
            adrBooth B = pilihBoothNama(L, nama);
            if(B != nullptr){
                printMenu(B);
                if(B->firstMenu != nullptr){
                    string idMenu;
                    cout << "Masukkan ID menu yang dipesan: ";
                    cin >> idMenu;
                    adrMenu M = findMenu(B, idMenu);
                    if(M == nullptr){
                        cout << endl;
                        cout << "========= menu tidak ditemukan ========" << endl;
                        cout << "== Silahkan masukkan ID menu yang valid ==" << endl;
                    } else {
                        infoPesanan p;
                        cout << "Masukkan nama pemesan: ";
                        cin >> p.namaPemesan;
                        cout << "Masukkan jumlah porsi: ";
                        cin >> p.jumlah;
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
            kembaliMenu(opsi, 1);
        } else if(opsi == 4){
            string nama;
            cout << "Masukkan nama pemesan: ";
            cin >> nama;
            adrPesanan P = pilihPesananNama(L, nama);
            if(P != nullptr){
                headerPesanan();
                barisPesanan(P, 1);
                garis(60);
                cout << endl;
            }
            kembaliMenu(opsi, 1);
        } else {
            cout << "Opsi tidak valid." << endl;
            opsi = menuPelanggan();
        }
    }
}

void pilihanPenjual(int opsi, listBooth &L){
    while(opsi != 0){
        if(opsi == 1){
            infoBooth b;
            cout << "Masukkan ID booth: ";
            cin >> b.idBooth;
            cout << "Masukkan nama booth: ";
            cin >> b.namaBooth;
            cout << "Masukkan kategori: ";
            cin >> b.kategori;
            cout << "Masukkan area: ";
            cin >> b.area;
            cout << "Masukkan kapasitas antrean: ";
            cin >> b.kapasitasAntrean;
            insertParent(L, createParent(b));
            kembaliMenu(opsi, 2);
        } else if(opsi == 2){
            string id;
            cout << "Masukkan ID booth: ";
            cin >> id;
            adrBooth B = findParent(L, id);
            if(B != NULL){
                cout << "Data yang dicari tersedia" << endl;
                cout << "==========================" << endl;
                cout << "ID        : " << B->info.idBooth << endl;
                cout << "Nama      : " << B->info.namaBooth << endl;
                cout << "Kategori  : " << B->info.kategori << endl;
                cout << "Area      : " << B->info.area << endl;
                cout << "Kapasitas : " << B->info.kapasitasAntrean << endl;
                cout << "==========================" << endl;
            } else {
                cout << endl;
                cout << "========= booth tidak ditemukan ========" << endl;
                cout << "== Silahkan masukkan ID yang valid ==" << endl;
                cout << endl;
            }
            kembaliMenu(opsi, 2);
        } else if(opsi == 3){
            string id;
            cout << "Masukkan ID booth: ";
            cin >> id;
            deleteParent(L, id);
            kembaliMenu(opsi, 2);
        } else if(opsi == 4){
            printParent(L);
            kembaliMenu(opsi, 2);
        } else if(opsi == 5){
            string idBooth;
            infoMenu m;
            cout << "Masukkan ID booth tujuan: ";
            cin >> idBooth;
            cout << "Masukkan ID menu: ";
            cin >> m.idMenu;
            cout << "Masukkan nama menu: ";
            cin >> m.namaMenu;
            cout << "Masukkan harga: ";
            cin >> m.harga;
            cout << "Masukkan stok: ";
            cin >> m.stok;
            insertMenu(L, idBooth, createMenu(m));
            kembaliMenu(opsi, 2);
        } else if(opsi == 6){
            string idBooth, idMenu;
            cout << "Masukkan ID booth: ";
            cin >> idBooth;
            cout << "Masukkan ID menu: ";
            cin >> idMenu;
            deleteMenu(L, idBooth, idMenu);
            kembaliMenu(opsi, 2);
        } else if(opsi == 7){
            string id;
            cout << "Masukkan ID booth: ";
            cin >> id;
            adrBooth B = findParent(L, id);
            if(B != nullptr){
                printMenu(B);
            } else {
                cout << endl;
                cout << "========= booth tidak ditemukan ========" << endl;
                cout << "== Silahkan masukkan ID yang valid ==" << endl;
                cout << endl;
            }
            kembaliMenu(opsi, 2);
        } else if(opsi == 8){
            string nama;
            cout << "Masukkan nama pemesan: ";
            cin >> nama;
            adrPesanan P = pilihPesananNama(L, nama);
            if(P != nullptr){
                int pilihan;
                cout << "Status sekarang " << P->info.status << endl;
                cout << "---------------------------------------------------" << endl;
                cout << "1. Menunggu" << endl;
                cout << "2. Dimasak" << endl;
                cout << "3. Selesai" << endl;
                cout << "---------------------------------------------------" << endl;
                cout << "Masukkan pilihan status baru: ";
                cin >> pilihan;
                ubahStatus(P, pilihan);
            }
            kembaliMenu(opsi, 2);
        } else if(opsi == 9){
            string idBooth, idPesanan;
            cout << "Masukkan ID booth: ";
            cin >> idBooth;
            cout << "Masukkan ID pesanan: ";
            cin >> idPesanan;
            deletePesanan(L, idBooth, idPesanan);
            kembaliMenu(opsi, 2);
        } else if(opsi == 10){
            string id;
            cout << "Masukkan ID booth: ";
            cin >> id;
            adrBooth B = findParent(L, id);
            if(B != nullptr){
                printPesanan(B);
            } else {
                cout << endl;
                cout << "========= booth tidak ditemukan ========" << endl;
                cout << "== Silahkan masukkan ID yang valid ==" << endl;
                cout << endl;
            }
            kembaliMenu(opsi, 2);
        } else if(opsi == 11){
            printAll(L);
            kembaliMenu(opsi, 2);
        } else if(opsi == 12){
            cout << "Input test BERHASIL dijalankan." << endl;
            inputTest(L);
            printAll(L);
            kembaliMenu(opsi, 2);
        } else {
            cout << "Opsi tidak valid." << endl;
            opsi = menuPenjual();
        }
    }
}
