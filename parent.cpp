#include "tubes.h"
#include <iostream>
#include <iomanip>
using namespace std;

static int nomorRak = 0;
void createListRak (listRak &L) {
    L.first = nullptr;
    L.last = nullptr;
}
bool isEmptyRak (listRak L) {
    return (L.first == nullptr);
}
adrRak createParent (string namaRak, string deskripsi, int kapasitas) {
    adrRak p = new elmRak;
    p->info.idRak = generateIdRak("RAK", nomorRak);
    p->info.namaRak = namaRak;
    p->info.deskripsi = deskripsi;
    p->info.jumlahEbook = 0;
    p->info.kapasitas = kapasitas;

    p->next = nullptr;
    p->prev = nullptr;
    p->firstEbook = nullptr;
    return p;
}
string generateIdRak (string code, int &nomorRak) {
    nomorRak++;
    string angka = to_string(nomorRak);
    while (angka.length() < 3) {
        angka = "0" + angka;
    }
    return code + "-" + angka;
}
adrRak findParentById (listRak L, string idRak) {
    adrRak p = L.first;
    while (p != nullptr) {
        if (p->info.idRak == idRak) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}
void insertParent (listRak &L, adrRak p, int pilihan) {
    switch (pilihan) {
    case 1:
        insertFirst(L, p);
        break;
    case 2: {
        string idPrev;
        cout << "Masukkan ID Rak sebelumnya: ";
        cin >> idPrev;
        adrRak prec = findParentById(L, idPrev);
        while (prec == nullptr){
            cout << "ID tidak ditemukan! Silahkan input ulang" << endl;
            cout << "Masukkan ID Rak sebelumnya: ";
            cin >> idPrev;
            prec = findParentById(L, idPrev);
        }
        insertAfter(L, prec, p);
        break;
    }
    case 3:
        insertLast(L, p);
        break;
    default:
        cout << "Pilihan tidak valid!" << endl;
        return;
    }
    cout << "Rak berhasil ditambahkan!" << endl;
    dataStat.totalRak++;
}
void insertFirst (listRak &L, adrRak p) {
    if (isEmptyRak(L)) {
        L.first = p;
        L.last = p;
    } else {
        p->next = L.first;
        L.first->prev = p;
        L.first = p;
    }
}
void insertLast (listRak &L, adrRak p) {
    if (isEmptyRak(L)) {
        L.first = p;
        L.last = p;
    } else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
}
void insertAfter (listRak &L, adrRak prec, adrRak p) {
    if (prec == L.last) {
        insertLast(L, p);
    } else {
        p->next = prec->next;
        p->prev = prec;
        prec->next->prev = p;
        prec->next = p;
    }
}
void deleteParent (listRak &L, adrRak &p, string idRak) {
    p = findParentById(L, idRak);
    while (p == nullptr) {
        cout << "ID tidak ditemukan! Silahkan input ulang (ketik '-1' jika ingin kembali ke menu utama)" << endl;
        cout << "Masukkan ID Rak: ";
        cin >> idRak;
        if (idRak == "-1") {
            return;
        }
        p = findParentById(L, idRak);
    }
    if (p->firstEbook != nullptr) {
        cout << "Rak tidak kosong! Hapus ebook terlebih dahulu." << endl;
        return;
    }

    if (p == L.first) { // Delete first parent
        L.first = p->next;
        p->next = nullptr;
        if (L.first != nullptr) {
            L.first->prev = nullptr;
        } else {
            L.last = nullptr;
        }
    } else if (p == L.last) { // Delete last parent
        L.last = p->prev;
        p->prev = nullptr;
        if (L.last != nullptr) {
            L.last->next = nullptr;
        } else {
            L.first = nullptr;
        }
    } else { // Delete middle parent
        p->prev->next = p->next;
        p->next->prev = p->prev;
        p->next = nullptr;
        p->prev = nullptr;
    }
    dataStat.totalRak--;
    cout << "Rak berhasil dihapus!" << endl;
}
void printBarisKartu (string isi) {
    if (isi.length() > 37) {
        isi = isi.substr(0, 34) + "...";
    }
    cout << "| " << left << setw(37) << isi << " |" << endl;
    cout << right;
}
void printParent (listRak L) {
    string garisTebal = string(41, '=');
    string garisTipis = string(41, '-');
    string garisKartu = "+" + string(39, '-') + "+";

    cout << endl;
    cout << garisTebal << endl;
    cout << "         E-BOOK SHELF MANAGEMENT" << endl;
    cout << garisTebal << endl;

    if (L.first == NULL) {
        cout << " Belum ada rak." << endl;
        cout << garisTebal << endl;
        return;
    }

    int totalRak = 0;
    int totalEbook = 0;
    int rakKosong = 0;

    adrRak P = L.first;
    while (P != NULL) {                       
        string deskripsi = P->info.deskripsi;
        if (deskripsi == "") {               
            deskripsi = "-";
        }

        cout << garisKartu << endl;
        printBarisKartu(P->info.idRak + " - " + P->info.namaRak);
        printBarisKartu(deskripsi);
        printBarisKartu("Ebook: " + to_string(P->info.jumlahEbook) + "/" + to_string(P->info.kapasitas));
        cout << garisKartu << endl;

        totalRak++;
        totalEbook += P->info.jumlahEbook;
        if (P->info.jumlahEbook == 0) {
            rakKosong++;
        }

        P = P->next;                         
    }

    cout << garisTipis << endl;
    cout << " Rekap: " << totalRak << " rak | " << totalEbook << " ebook | "
         << rakKosong << " kosong" << endl;
    cout << garisTebal << endl;
}
void updateParent (listRak &L, string idRak) {
    adrRak p = findParentById(L, idRak);
    while (p == nullptr) {
        cout << "ID tidak ditemukan! Silahkan input ulang (ketik '-1' jika ingin kembali ke menu utama)" << endl;
        cout << "Masukkan ID Rak: ";
        cin >> idRak;
        if (idRak == "-1") {
            return;
        }
        p = findParentById(L, idRak);
    }
    string namaBaru;
    int kapasitasBaru;
    cin.ignore(); // Clear the input buffer before using getline
    cout << "Masukkan nama rak baru: ";
    getline(cin, namaBaru);
    cout << "Masukkan kapasitas rak baru: ";
    cin >> kapasitasBaru;
    while (kapasitasBaru < p->info.jumlahEbook) {
        cout << "Kapasitas baru tidak boleh kurang dari jumlah ebook saat ini!" << endl;
        cout << "Masukkan kapasitas rak baru: ";
        cin >> kapasitasBaru;
    }
    p->info.kapasitas = kapasitasBaru;
    cin.ignore(); // Clear the input buffer
    cout << "Masukkan deskripsi rak baru: ";
    getline(cin, p->info.deskripsi);
    p->info.namaRak = namaBaru;
    cout << "Rak berhasil diperbarui." << endl;
}
void menuShelfManagement (listRak &L) {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n=========================================" << endl;
        cout << "          SHELF MANAGEMENT MENU" << endl;
        cout << "=========================================" << endl;
        cout << "1. Add Shelf" << endl;
        cout << "2. View All Shelves" << endl;
        cout << "3. Edit Shelf" << endl;
        cout << "4. Delete Shelf" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "=========================================" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: {
                string namaRak, deskripsi;
                int kapasitas, pilihanInsertRak;
                cin.ignore(); // Clear the input buffer before using getline
                cout << "Masukkan nama rak: ";
                getline(cin, namaRak);
                cout << "Masukkan deskripsi rak: ";
                getline(cin, deskripsi);
                cout << "Masukkan kapasitas rak: ";
                cin >> kapasitas;
                while (kapasitas <= 0) {
                    cout << "Kapasitas rak harus lebih dari 0! Silakan input kembali: ";
                    cin >> kapasitas;
                }
                adrRak p = createParent(namaRak, deskripsi, kapasitas);
                cout << "Pilih lokasi untuk menambahkan rak baru (1: Awal, 2: Tengah, 3: Akhir): ";
                cin >> pilihanInsertRak;
                while (pilihanInsertRak < 1 || pilihanInsertRak > 3) {
                    cout << "Pilihan tidak valid! Silakan input kembali (1: Awal, 2: Tengah, 3: Akhir): ";
                    cin >> pilihanInsertRak;
                }
                insertParent(L, p, pilihanInsertRak);
                break;
            }
            case 2:
                printParent(L);
                break;
            case 3: {
                string idRak;
                cout << "Masukkan ID Rak yang ingin diperbarui: ";
                cin >> idRak;
                updateParent(L, idRak);
                break;
            }
            case 4: {
                string idRak;
                cout << "Masukkan ID Rak yang ingin dihapus: ";
                cin >> idRak;
                adrRak p = nullptr;
                deleteParent(L, p, idRak);
                break;
            }
            case 0:
                break;
            default:
                cout << "\nPilihan tidak valid! silakan input kembali." << endl;
                break;
        }
    }
}