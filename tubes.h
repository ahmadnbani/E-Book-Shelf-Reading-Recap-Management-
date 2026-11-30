#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED
#include <iostream>
using namespace std;

typedef struct elmRak *adrRak;
typedef struct elmEbook *adrEbook;
struct dataEbook {
    string idEbook;
    string judul;
    string penulis;
    string genre;
    string deskripsi;
    int totalHal;
    int HalTerbaca;
    float rating;
    string status;
};
struct dataRak {
    string idRak;
    string namaRak;
    string deskripsi;
    int jumlahEbook;
    int kapasitas;
};
struct elmRak {
    dataRak info;
    adrRak next;
    adrRak prev;
    adrEbook firstEbook;
};
struct elmEbook {
    dataEbook info;
    adrEbook next;
    adrEbook prev;
};
struct listRak {
    adrRak first;
    adrRak last;
};
void createListRak (listRak &L);
bool isEmptyRak (listRak L);
adrRak createParent(string namaRak, string deskripsi, int kapasitas);
string generateIdRak (string awalan, int &nomorRak);
adrRak findParentById (listRak L, string idRak);
void insertParent (listRak &L, adrRak p, int pilihan);
void insertFirst (listRak &L, adrRak p);
void insertLast (listRak &L, adrRak p);
void insertAfter (listRak &L, adrRak prec, adrRak p);
void deleteParent (listRak &L, adrRak &p, string idRak);
void printBarisKartu (string isi);
void printParent (listRak L);
void updateParent (listRak &L, string idRak);

bool isEmptyEbook (adrRak p);
adrEbook createChild (string judul, string penulis, string genre, string deskripsi, int totalHal, int HalTerbaca, float rating);
string generateIdEbook (string awalan, int &nomorEbook);
adrEbook findChildById (adrRak p, string idEbook);
string getStatus (int HalTerbaca, int totalHal);
void insertChild (adrRak p, adrEbook c, int pilihan);
void deleteChildOption (adrRak p, adrEbook &c, int pilihan);
void deleteAllChild (adrRak p);
void printAllChild (adrRak p);
void searchEbook (listRak L, int pilihan);


#endif // TUBES_H_INCLUDED
