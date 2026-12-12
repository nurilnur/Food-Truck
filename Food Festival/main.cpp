#include <iostream>
#include "MLL.h"

using namespace std;

int main(){
    listBooth L;
    createList(L);
    int peran = -1;

    while(peran != 0){
        cout << "=================== FOOD TRUCK FESTIVAL ===================" << endl;
        cout << "Masuk sebagai" << endl;
        cout << "1. Pelanggan" << endl;
        cout << "2. Penjual" << endl;
        cout << "0. Keluar" << endl;
        cout << "===========================================================" << endl;
        cout << "Pilih: ";
        cin >> peran;
        cout << endl;

        if(peran == 1){
            int opsi = menuPelanggan();
            pilihanPelanggan(opsi, L);
        } else if(peran == 2){
            int opsi = menuPenjual();
            pilihanPenjual(opsi, L);
        } else if(peran != 0){
            cout << "Pilihan tidak valid." << endl;
        }
    }
    cout << "Anda telah keluar dari program." << endl;
    return 0;
}
