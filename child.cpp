#include "tubes.h"
#include <iostream>
using namespace std;
static int nomorEbook = 0;
bool isEmptyEbook (adrRak p) {
    return (p->firstEbook == nullptr);
}
adrEbook createChild (string judul, string penulis, string genre, string deskripsi, int totalHal, int HalTerbaca, float rating) {
    adrEbook c = new elmEbook;
    c->info.idEbook = generateIdEbook("EBK", nomorEbook);
    c->info.judul = judul;
    c->info.penulis = penulis;
    c->info.genre = genre;
    c->info.deskripsi = deskripsi;
    c->info.totalHal = totalHal;
    c->info.HalTerbaca = HalTerbaca;
    c->info.rating = rating;
    c->info.status = getStatus(HalTerbaca, totalHal);

    c->next = nullptr;
    c->prev = nullptr;
    return c;
}
string generateIdEbook (string awalan, int &nomorEbook) {
    nomorEbook++;
    string angka = to_string(nomorEbook);
    while (angka.length() < 3) {
        angka = "0" + angka;
    }
    return awalan + "-" + angka;
}
adrEbook findChildById (adrRak p, string idEbook) {
    adrEbook c = p->firstEbook;
    while (c != nullptr) {
        if (c->info.idEbook == idEbook) {
            return c;
        }
        c = c->next;
    }
    return nullptr;
}
string getStatus (int HalTerbaca, int totalHal) {
    if (HalTerbaca == 0) {
        return "Belum dibaca";
    } else if (HalTerbaca < totalHal) {
        return "Sedang dibaca";
    } else {
        return "Selesai dibaca";
    }
}
void insertChild (adrRak p, adrEbook c, int pilihan) {
    if (isEmptyEbook(p)) {
        p->firstEbook = c;
        return;
    }
    switch (pilihan) {
    case 1: // Insert first child
        c->next = p->firstEbook;
        p->firstEbook->prev = c;
        p->firstEbook = c;
        return;
    case 2: { // Insert after specific child by ID
        string idPrev;
        cout << "Masukkan ID Ebook sebelumnya: ";
        cin >> idPrev;
        adrEbook prec = findChildById(p, idPrev);
        if (prec == nullptr) {
            cout << "ID tidak ditemukan! Silahkan input ulang" << endl;
            return;
        }
        c->next = prec->next;
        if (prec->next != nullptr) {
            prec->next->prev = c;
        }
        prec->next = c;
        c->prev = prec;
        return;
    }
    case 3: { // Insert last child
        adrEbook last = p->firstEbook;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = c;
        c->prev = last;
        return;
    }
    default:
        cout << "Pilihan tidak valid!" << endl;
    }
}
void deleteChildOption (adrRak p, adrEbook &c, int pilihan) {
    switch (pilihan) {
    case 1: // Delete first child
        c = p->firstEbook;
        if (c == nullptr) {
            cout << "Tidak ada ebook untuk dihapus." << endl;
            return;
        }
        p->firstEbook = c->next;
        if (p->firstEbook != nullptr) {
            p->firstEbook->prev = nullptr;
        }
        c->next = nullptr;
        c->prev = nullptr;
        return;
    case 2: { // Delete specific child by ID
        string idEbook;
        cout << "Masukkan ID Ebook yang ingin dihapus: ";
        cin >> idEbook;
        c = findChildById(p, idEbook);
        if (c == nullptr) {
            cout << "ID tidak ditemukan! Silahkan input ulang" << endl;
            return;
        }
        if (c->prev != nullptr) {
            c->prev->next = c->next;
        } else {
            p->firstEbook = c->next;
        }
        if (c->next != nullptr) {
            c->next->prev = c->prev;
        }
        c->next = nullptr;
        c->prev = nullptr;
        return;
    }
    case 3: // Delete last child
        c = p->firstEbook;
        if (c == nullptr) {
            cout << "Tidak ada ebook untuk dihapus." << endl;
            return;
        }
        while (c->next != nullptr) {
            c = c->next;
        }
        if (c->prev != nullptr) {
            c->prev->next = nullptr;
        } else {
            p->firstEbook = nullptr;
        }
        c->prev = nullptr;
        return;
    default:
        cout << "Pilihan tidak valid!" << endl;
        return;
    }
}
void deleteAllChild (adrRak p) {
    adrEbook c = p->firstEbook;
    while (c != nullptr) {
        adrEbook temp = c;
        c = c->next;
        delete temp;
    }
    p->firstEbook = nullptr;   
}
void printAllChild (adrRak p) {
    string garisTebal = string(38, '=');
    string garisKartu = "+" + string(36, '-') + "+";
    string garisTipis = string(38, '-');

    if (p == nullptr) {                    // rak tidak ditemukan
        cout << "Rak tidak ditemukan." << endl;
        return;
    }

    int totalEbook = 0;
    int totalSelesai = 0;
    int totalHalaman = 0;
    adrEbook c = p->firstEbook;
    while (c != nullptr) {
        totalEbook++;
        if (c->info.status == "Selesai dibaca") {
            totalSelesai++;
        }
        totalHalaman += c->info.HalTerbaca;
        c = c->next;
    }

    string judul = "LIST EBOOK";
    string nama = p->info.namaRak;

    cout << garisTebal << endl;
    cout << string((38 - (int)judul.length()) / 2, ' ') << judul << endl;   // sisa ruang dibagi dua = jarak dari kiri
    cout << string((38 - (int)nama.length()) / 2, ' ') << nama << endl;
    cout << garisTebal << endl;

    if (p->firstEbook == nullptr) {
        cout << " Rak ini belum berisi ebook." << endl;
        cout << garisTebal << endl;
        return;
    }

    c = p->firstEbook;
    while (c != nullptr) {
        string sinopsis = c->info.deskripsi;
        if (sinopsis == "") {
            sinopsis = "-";
        }

        cout << garisKartu << endl;
        printBarisKartu(c->info.idEbook + " - " + c->info.judul);
        printBarisKartu(c->info.penulis + " | " + c->info.genre);
        printBarisKartu("Progres: " + to_string(c->info.HalTerbaca) + "/" + to_string(c->info.totalHal));
        printBarisKartu("Rating : " + to_string(c->info.rating) + " | " + c->info.status);
        printBarisKartu(sinopsis);
        cout << garisKartu << endl;

        c = c->next; 
    }
}
void searchEbook (listRak L, int pilihan) {
    switch (pilihan) {
    case 1: { // Search by ID
        string idEbook;
        cout << "Masukkan ID Ebook: ";
        cin >> idEbook;
        adrRak p = L.first;
        while (p != nullptr) {
            adrEbook c = findChildById(p, idEbook);
            if (c != nullptr) {
                cout << "Pencarian   : " << idEbook << endl;
                cout << "--------------------------------------" << endl;
                cout << "Judul Ebook : " << c->info.judul << endl;
                cout << "Penulis     : " << c->info.penulis << endl;
                cout << "ID Rak      : " << p->info.idRak << endl;
                cout << "Nama Rak    : " << p->info.namaRak << endl;
                cout << "--------------------------------------" << endl;
                cout << "Ebook ditemukan." << endl;
                return;
            }
            p = p->next;
        }
        cout << "Ebook dengan ID tersebut tidak ditemukan." << endl;
        return;
    }
    case 2: { // Search by Title
        string judul;
        cout << "Masukkan Judul Ebook: ";
        cin >> judul;
        adrRak p = L.first;
        bool found = false;
        while (p != nullptr) {
            adrEbook c = p->firstEbook;
            while (c != nullptr) {
                if (c->info.judul == judul) {
                    cout << "Pencarian   : " << judul << endl;
                    cout << "--------------------------------------" << endl;
                    cout << "ID Ebook    : " << c->info.idEbook << endl;
                    cout << "Judul Ebook : " << c->info.judul << endl;
                    cout << "Penulis     : " << c->info.penulis << endl;
                    cout << "Genre       : " << c->info.genre << endl;
                    cout << "Rating      : " << c->info.rating << endl;
                    cout << "--------------------------------------" << endl;
                    cout << "Ebook ditemukan." << endl;
                    found = true;
                }
                c = c->next;
            }
            p = p->next;
        }
        if (!found) {
            cout << "Ebook dengan judul tersebut tidak ditemukan. Silahkan coba lagi." << endl;
        }
        return;
    }
    case 3: { // Search by Genre
        string genre;
        cout << "Masukkan Genre Ebook: ";
        cin >> genre;
        int ditemukan = 0;
        adrRak p = L.first;
        cout << "Pencarian   : " << genre << endl;
        while (p != nullptr) {
            adrEbook c = p->firstEbook;
            while (c != nullptr) {
                if (c->info.genre == genre) {
                    ditemukan++;
                    cout << "--------------------------------------" << endl;
                    cout << "ID Ebook    : " << c->info.idEbook << endl;
                    cout << "Judul Ebook : " << c->info.judul << endl;
                    cout << "Penulis     : " << c->info.penulis << endl;
                    cout << "Rak         : " << p->info.idRak << " - " << p->info.namaRak << endl;
                }
                c = c->next;
            }
            p = p->next;
        }
        cout << "--------------------------------------" << endl;
        cout << "Ebook ditemukan." << endl;
        if (ditemukan == 0) {
            cout << "Ebook dengan genre tersebut tidak ditemukan. Silahkan coba lagi." << endl;
        }
        return;
    }
    default:
        cout << "Pilihan tidak valid!" << endl;
        return;
    }
}