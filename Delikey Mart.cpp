#include <iostream>
#include "Delikey Mart.h"

void createList(ListToko &L){
    L.first = nullptr;
}

adrToko createToko(infoToko x){
    adrToko P = new ElmToko;
    P -> info = x;
    P -> next = nullptr;
    P -> firstProduk = nullptr;
    return P;
}

void insertToko(ListToko &L, adrToko P){
    if (L.first == nullptr){
        L.first = P;
    }else{
        adrToko Q = L.first;

        while (Q -> next != nullptr){
            Q = Q -> next;
        }

        Q -> next = P;
    }
}

adrToko findToko(ListToko L, string id){
    adrToko P = L.first;

    while (P != nullptr){
        if (P -> info.idToko == id){
            return P;
        }

        P = P -> next;
    }

    return nullptr;
}

void deleteToko(ListToko &L, string id){
    adrToko P = L.first;
    adrToko prec = nullptr;

    while (P != nullptr && P -> info.idToko != id){
        prec = P;
        P = P -> next;
    }

    if (P == nullptr){
        cout << "Toko tidak ditemukan." << endl;
        return;
    }

    adrProduk Q = P -> firstProduk;

    while (Q != nullptr){
        adrProduk temp = Q;
        Q = Q -> next;
        delete temp;
    }

    if(prec == nullptr){
        L.first = P -> next;
    }else{
        prec->next = P -> next;
    }

    delete P;
    cout << "Toko berhasil dihapus." << endl;
}

void printToko(ListToko L){
    adrToko P = L.first;

    if (P == nullptr){
        cout << "Belum ada data toko." << endl;
        return;
    }

    while (P != nullptr) {
        cout << "ID Toko     : " << P -> info.idToko << endl;
        cout << "Nama Toko   : " << P -> info.namaToko << endl;
        cout << "Pemilik     : " << P -> info.pemilik << endl;
        cout << "Kategori    : " << P -> info.kategori << endl;
        cout << "----------------------------------" << endl;

        P = P -> next;
    }
}

adrProduk createProduk(infoProduk x){
    adrProduk P = new ElmProduk;
    P -> info = x;
    P -> next = nullptr;
    return P;
}

adrProduk findProduk(adrToko T, string id){
    if (T == nullptr){
        return nullptr;
    }

    adrProduk P = T -> firstProduk;

    while (P != nullptr){
        if (P -> info.idProduk == id){
            return P;
        }

        P = P -> next;
    }

    return nullptr;
}

void insertProduk(adrToko T, adrProduk P){
    if (T == nullptr){
        cout << "Toko tidak ditemukan." << endl;
        delete P;
        return;
    }

    if (findProduk(T, P -> info.idProduk) != nullptr) {
        cout << "ID produk sudah digunakan pada toko ini." << endl;
        delete P;
        return;
    }

    if (T -> firstProduk == nullptr){
        T -> firstProduk = P;
    }else{
        adrProduk Q = T -> firstProduk;

        while (Q -> next != nullptr){
            Q = Q -> next;
        }

        Q -> next = P;
    }

    cout << "Produk berhasil ditambahkan." << endl;
}

void deleteProduk(adrToko T, string id){
    if (T == nullptr){
        cout << "Toko tidak ditemukan." << endl;
        return;
    }

    adrProduk P = T -> firstProduk;
    adrProduk prec = nullptr;

    while (P != nullptr && P -> info.idProduk != id){
        prec = P;
        P = P -> next;
    }

    if (P == nullptr){
        cout << "Produk tidak ditemukan." << endl;
        return;
    }

    if (prec == nullptr){
        T -> firstProduk = P -> next;
    }else{
        prec -> next = P -> next;
    }

    delete P;
    cout << "Produk berhasil dihapus." << endl;
}

void printProduk(adrToko T){
    if (T == nullptr){
        cout << "Toko tidak ditemukan." << endl;
        return;
    }

    adrProduk P = T -> firstProduk;

    if (P == nullptr){
        cout << "Belum ada produk pada toko ini." << endl;
        return;
    }

    while (P != nullptr) {
        cout << "ID Produk   : " << P -> info.idProduk << endl;
        cout << "Nama Produk : " << P -> info.namaProduk << endl;
        cout << "Harga       : Rp" << P -> info.harga << endl;
        cout << "Stok        : " << P -> info.stok << endl;
        cout << "Kategori    : " << P -> info.kategori << endl;
        cout << "------------------------------------" << endl;

        P = P -> next;
    }
}

void printAll(ListToko L){
    adrToko T = L.first;

    if (T == nullptr){
        cout << "Belum ada data toko." << endl;
        return;
    }

    while (T != nullptr) {
        cout << "\n============ DATA TOKO =============" << endl;
        cout << "ID Toko     : " << T -> info.idToko << endl;
        cout << "Nama Toko   : " << T -> info.namaToko << endl;
        cout << "Pemilik     : " << T -> info.pemilik << endl;
        cout << "Kategori    : " << T -> info.kategori << endl;

        cout << "\n------------ DATA PRODUK ------------" << endl;
        printProduk(T);

        T = T -> next;
    }
}

void deleteAll(ListToko &L){
    adrToko P = L.first;

    while (P != nullptr){
        adrToko tempToko = P;
        adrProduk Q = P -> firstProduk;

        while (Q != nullptr){
            adrProduk tempProduk = Q;
            Q = Q -> next;
            delete tempProduk;
        }

        P = P -> next;
        delete tempToko;
    }

    L.first = nullptr;
};
