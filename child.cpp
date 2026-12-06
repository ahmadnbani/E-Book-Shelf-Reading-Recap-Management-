#include "tubes.h"
#include <iostream>
using namespace std;

static int nomorEbook = 0;
statistik dataStat;
bool isEmptyEbook (adrRak p) {
    return (p->firstEbook == nullptr);
}
bool capacityValidation (adrRak p) {
    return (p->info.jumlahEbook < p->info.kapasitas);
}
adrEbook createChild (listRak L, string judul, string penulis, string genre, string deskripsi, int totalHal, int HalTerbaca, float rating) {
    if (isDuplicateEbook(L, judul, penulis)) {
        cout << "Ebook dengan judul dan penulis yang sama sudah ada di rak ini." << endl;
        return nullptr;
    } else {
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
void insertChild (adrRak p, adrEbook c, int pilihan, bool updateStatistik) {
    if (!capacityValidation(p)) {
        cout << "Kapasitas rak penuh!" << endl;
        return;
    }
    if (isEmptyEbook(p)) {
        p->firstEbook = c;
        return;
    }
    switch (pilihan) {
    case 1: // Insert first child
        c->next = p->firstEbook;
        p->firstEbook->prev = c;
        p->firstEbook = c;
        break;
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
        break;
    }
    case 3: { // Insert last child
        adrEbook last = p->firstEbook;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = c;
        c->prev = last;
        break;
    }
    default:
        cout << "Pilihan tidak valid!" << endl;
        return;
    }
    p->info.jumlahEbook++;
    if (updateStatistik) {
        dataStat.totalEbook++;
        if (c->info.status == "Selesai dibaca") {
            dataStat.totalEbookSelesai++;
        }
        dataStat.totalHalaman += c->info.HalTerbaca;
        insertDataGenreEbook(dataStat, c->info.genre);
        insertDataPenulisEbook(dataStat, c->info.penulis);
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
        break;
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
        break;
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
        break;
    case 4: // Delete all children
        deleteAllChild(p);
        return;
    default:
        cout << "Pilihan tidak valid!" << endl;
        return;
    }
    p->info.jumlahEbook--;
    dataStat.totalEbook--;
    if (c->info.status == "Selesai dibaca") {
        dataStat.totalEbookSelesai--;
    }
    dataStat.totalHalaman -= c->info.HalTerbaca;
    deleteDataGenreEbook(dataStat, c->info.genre);
    deleteDataPenulisEbook(dataStat, c->info.penulis);
}
void deleteAllChild (adrRak p) {
    adrEbook c = p->firstEbook;
    while (c != nullptr) {
        adrEbook temp = c;
        c = c->next;

        dataStat.totalEbook--;
        if (temp->info.status == "Selesai dibaca") {
            dataStat.totalEbookSelesai--;
        }
        dataStat.totalHalaman -= temp->info.HalTerbaca;
        deleteDataGenreEbook(dataStat, temp->info.genre);
        deleteDataPenulisEbook(dataStat, temp->info.penulis);
        delete temp;
    }
    p->firstEbook = nullptr; 
    p->info.jumlahEbook = 0;  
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
                cout << "Genre       : " << c->info.genre << endl;
                cout << "Rak         : " << p->info.idRak << " - " << p->info.namaRak << endl;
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
                    cout << "Rak         : " << p->info.idRak << " - " << p->info.namaRak << endl;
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
void syncProgressEbook (adrEbook c, int halLama, string statusLama) {
    dataStat.totalHalaman -= halLama;
    dataStat.totalHalaman += c->info.HalTerbaca;
    string statusBaru = getStatus(c->info.HalTerbaca, c->info.totalHal);
    
    if (statusLama != "Selesai dibaca" && statusBaru == "Selesai dibaca") {
        dataStat.totalEbookSelesai++;
    } else if (statusLama == "Selesai dibaca" && statusBaru != "Selesai dibaca") {
        dataStat.totalEbookSelesai--;
    }
    c->info.status = statusBaru;
}
void updateChild (listRak L, adrRak p, string idEbook) {
    adrEbook c = findChildById(p, idEbook);
    if (c == nullptr) {
        cout << "ID tidak ditemukan! Silahkan input ulang" << endl;
        return;
    }

    int pilihan;
    cout << "Pilih mode update (" << c->info.idEbook << " - " << c->info.judul << "):" << endl;
    cout << "1. Update Halaman Terbaca & Status" << endl;
    cout << "2. Update Semua Data" << endl;
    cout << "Pilihan: ";
    cin >> pilihan;

    switch (pilihan) {
    case 1: {
        int halLama = c->info.HalTerbaca;
        string statusLama = c->info.status;

        cout << "Masukkan halaman terbaca baru (0 - " << c->info.totalHal << "): ";
        cin >> c->info.HalTerbaca;

        syncProgressEbook(c, halLama, statusLama);
        cout << "Progres baca berhasil diperbarui. Status: " << c->info.status << endl;
        break;
    }
    case 2: {
        string judulBaru, penulisBaru, genreBaru;
        cout << "Masukkan judul ebook baru: ";
        cin >> judulBaru;
        cout << "Masukkan penulis ebook baru: ";
        cin >> penulisBaru;
        if ((judulBaru != c->info.judul || penulisBaru != c->info.penulis) && isDuplicateEbook(L, judulBaru, penulisBaru)) {
            cout << "Ebook dengan judul dan penulis yang sama sudah ada!" << endl;
            return;
        }
        if (penulisBaru != c->info.penulis) {
            deleteDataPenulisEbook(dataStat, c->info.penulis);
            insertDataPenulisEbook(dataStat, penulisBaru);
        }
        c->info.judul = judulBaru;
        c->info.penulis = penulisBaru;

        cout << "Masukkan genre ebook baru: ";
        cin >> genreBaru;
        if (genreBaru != c->info.genre) {
            deleteDataGenreEbook(dataStat, c->info.genre);
            insertDataGenreEbook(dataStat, genreBaru);
        }
        c->info.genre = genreBaru;

        cout << "Masukkan deskripsi ebook baru: ";
        cin >> c->info.deskripsi;

        int halLama = c->info.HalTerbaca;
        string statusLama = c->info.status;
        cout << "Masukkan total halaman ebook baru: ";
        cin >> c->info.totalHal;
        cout << "Masukkan halaman terbaca ebook baru: ";
        cin >> c->info.HalTerbaca;
        syncProgressEbook(c, halLama, statusLama);

        cout << "Masukkan rating ebook baru: ";
        cin >> c->info.rating;
        cout << "Semua data ebook berhasil diperbarui." << endl;
        break;
    }
    default:
        cout << "Pilihan tidak valid!" << endl;
        break;
    }
}
void moveChild (listRak &L, string idEbook, string idRakTujuan, string idRakAsal) {
    adrRak rakAsal = findParentById(L, idRakAsal);
    adrRak rakTujuan = findParentById(L, idRakTujuan);
    if (rakAsal == nullptr || rakTujuan == nullptr) {
        cout << "ID Rak tidak ditemukan! Silahkan input ulang" << endl;
        return;
    } else if (!capacityValidation(rakTujuan)) {
        cout << "Kapasitas rak tujuan penuh!" << endl;
        return;
    } else if (rakAsal == rakTujuan) {
        cout << "Rak asal dan rak tujuan sama! Silahkan input ulang" << endl;
        return;
    }

    adrEbook c = findChildById(rakAsal, idEbook);
    if (c == nullptr) {
        cout << "ID Ebook tidak ditemukan di rak asal! Silahkan input ulang" << endl;
        return;
    }
    if (c->prev != nullptr) {
        c->prev->next = c->next;
    } else {
        rakAsal->firstEbook = c->next;
    }
    if (c->next != nullptr) {
        c->next->prev = c->prev;
    }

    int pilihan;
    cout << "Pilih lokasi untuk menempatkan ebook di rak tujuan (1: Awal, 2: Tengah, 3: Akhir): ";
    cin >> pilihan;
    insertChild(rakTujuan, c, pilihan, false);
    rakAsal->info.jumlahEbook--;
    cout << "Ebook berhasil dipindahkan dari rak " << idRakAsal << " ke rak " << idRakTujuan << "." << endl;
}