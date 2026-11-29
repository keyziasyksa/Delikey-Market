#include <iostream>
#include "Delikey Mart.h"

using namespace std;

string inputText(string pesan) {
    string input;

    cout << pesan;
    getline(cin, input);

    return input;
}

int inputInt(string pesan) {
    int angka;

    while (true) {
        cout << pesan;
        cin >> angka;

        if (!cin.fail()) {
            cin.ignore(10000, '\n');
            return angka;
        }

        cout << "[!] Input harus berupa angka bulat." << endl;

        cin.clear();
        cin.ignore(10000, '\n');
    }
}

double inputDouble(string pesan) {
    double angka;

    while (true) {
        cout << pesan;
        cin >> angka;

        if (!cin.fail() && angka >= 0) {
            cin.ignore(10000, '\n');
            return angka;
        }

        cout << "[!] Input harus berupa angka dan tidak boleh negatif." << endl;

        cin.clear();
        cin.ignore(10000, '\n');
    }
}

void tampilkanGaris(char simbol = '-', int panjang = 38) {
    for (int i = 0; i < panjang; i++) {
        cout << simbol;
    }

    cout << endl;
}

void tampilkanMenu() {
    cout << endl;
    tampilkanGaris('=', 38);
    cout << "     DELIKEY MART MENU      " << endl;
    tampilkanGaris('=', 38);

    cout << "  -- Manajemen Toko --" << endl;
    cout << "  1. Tambah Toko" << endl;
    cout << "  2. Hapus Toko" << endl;
    cout << "  3. Cari Toko" << endl;
    cout << "  4. Tampilkan Semua Toko" << endl;

    cout << endl;
    cout << "  -- Manajemen Produk --" << endl;
    cout << "  5. Tambah Produk" << endl;
    cout << "  6. Hapus Produk" << endl;
    cout << "  7. Cari Produk" << endl;
    cout << "  8. Tampilkan Produk Berdasarkan Toko" << endl;

    cout << endl;
    cout << "  -- Laporan & Lainnya --" << endl;
    cout << "  9. Tampilkan Seluruh Data" << endl;
    cout << "  0. Keluar" << endl;

    tampilkanGaris('=', 38);
}

int main() {
    ListToko L;
    createList(L);

    int pilihan;

    do {
        tampilkanMenu();

        pilihan = inputInt("Pilih menu: ");
        cout << endl;

        if (pilihan == 1) {
            tampilkanGaris('-', 38);
            cout << "TAMBAH TOKO BARU" << endl;
            tampilkanGaris('-', 38);

            infoToko x;

            x.idToko = inputText("Masukkan ID Toko       : ");

            if (findToko(L, x.idToko) != nullptr) {
                cout << "[!] ID toko sudah digunakan." << endl;
            } else {
                x.namaToko = inputText("Masukkan Nama Toko     : ");
                x.pemilik = inputText("Masukkan Nama Pemilik  : ");
                x.kategori = inputText("Masukkan Kategori Toko : ");

                adrToko P = createToko(x);
                insertToko(L, P);

                cout << "[v] Toko berhasil ditambahkan." << endl;
            }

        } else if (pilihan == 2) {
            tampilkanGaris('-', 38);
            cout << "HAPUS TOKO" << endl;
            tampilkanGaris('-', 38);

            string id = inputText("Masukkan ID Toko yang ingin dihapus: ");

            deleteToko(L, id);

        } else if (pilihan == 3) {
            tampilkanGaris('-', 38);
            cout << "CARI TOKO" << endl;
            tampilkanGaris('-', 38);

            string id = inputText("Masukkan ID Toko yang dicari: ");

            adrToko P = findToko(L, id);

            if (P == nullptr) {
                cout << "[!] Toko tidak ditemukan." << endl;
            } else {
                tampilkanGaris('-', 38);

                cout << "ID Toko     : " << P->info.idToko << endl;
                cout << "Nama Toko   : " << P->info.namaToko << endl;
                cout << "Pemilik     : " << P->info.pemilik << endl;
                cout << "Kategori    : " << P->info.kategori << endl;

                tampilkanGaris('-', 38);
            }

        } else if (pilihan == 4) {
            tampilkanGaris('-', 38);
            cout << "DAFTAR SEMUA TOKO" << endl;
            tampilkanGaris('-', 38);

            printToko(L);

        } else if (pilihan == 5) {
            tampilkanGaris('-', 38);
            cout << "TAMBAH PRODUK BARU" << endl;
            tampilkanGaris('-', 38);

            string idToko = inputText("Masukkan ID Toko: ");

            adrToko T = findToko(L, idToko);

            if (T == nullptr) {
                cout << "[!] Toko tidak ditemukan." << endl;
            } else {
                infoProduk x;

                x.idProduk = inputText("Masukkan ID Produk      : ");

                if (findProduk(T, x.idProduk) != nullptr) {
                    cout << "[!] ID produk sudah digunakan pada toko ini." << endl;
                } else {
                    x.namaProduk = inputText("Masukkan Nama Produk    : ");
                    x.harga = inputDouble("Masukkan Harga Produk   : ");
                    x.stok = inputInt("Masukkan Stok Produk    : ");

                    while (x.stok < 0) {
                        cout << "[!] Stok tidak boleh negatif." << endl;
                        x.stok = inputInt("Masukkan Stok Produk    : ");
                    }

                    x.kategori = inputText("Masukkan Kategori Produk: ");

                    adrProduk P = createProduk(x);

                    insertProduk(T, P);
                }
            }

        } else if (pilihan == 6) {
            tampilkanGaris('-', 38);
            cout << "HAPUS PRODUK" << endl;
            tampilkanGaris('-', 38);

            string idToko = inputText("Masukkan ID Toko: ");

            adrToko T = findToko(L, idToko);

            if (T == nullptr) {
                cout << "[!] Toko tidak ditemukan." << endl;
            } else {
                string idProduk = inputText("Masukkan ID Produk yang ingin dihapus: ");

                deleteProduk(T, idProduk);
            }

        } else if (pilihan == 7) {
            tampilkanGaris('-', 38);
            cout << "CARI PRODUK" << endl;
            tampilkanGaris('-', 38);

            string idToko = inputText("Masukkan ID Toko: ");

            adrToko T = findToko(L, idToko);

            if (T == nullptr) {
                cout << "[!] Toko tidak ditemukan." << endl;
            } else {
                string idProduk = inputText("Masukkan ID Produk yang dicari: ");

                adrProduk P = findProduk(T, idProduk);

                if (P == nullptr) {
                    cout << "[!] Produk tidak ditemukan." << endl;
                } else {
                    tampilkanGaris('-', 38);

                    cout << "ID Produk   : " << P->info.idProduk << endl;
                    cout << "Nama Produk : " << P->info.namaProduk << endl;
                    cout << "Harga       : Rp" << P->info.harga << endl;
                    cout << "Stok        : " << P->info.stok << endl;
                    cout << "Kategori    : " << P->info.kategori << endl;

                    tampilkanGaris('-', 38);
                }
            }

        } else if (pilihan == 8) {
            tampilkanGaris('-', 38);
            cout << "PRODUK BERDASARKAN TOKO" << endl;
            tampilkanGaris('-', 38);

            string id = inputText("Masukkan ID Toko: ");

            adrToko T = findToko(L, id);

            if (T == nullptr) {
                cout << "[!] Toko tidak ditemukan." << endl;
            } else {
                printProduk(T);
            }

        } else if (pilihan == 9) {
            tampilkanGaris('-', 38);
            cout << "SELURUH DATA TOKO & PRODUK" << endl;
            tampilkanGaris('-', 38);

            printAll(L);

        } else if (pilihan == 0) {
            tampilkanGaris('=', 38);
            cout << "Terima kasih telah menggunakan Delikey Mart." << endl;
            tampilkanGaris('=', 38);

        } else {
            cout << "[!] Pilihan tidak tersedia." << endl;
        }

    } while (pilihan != 0);

    deleteAll(L);

    return 0;
}
