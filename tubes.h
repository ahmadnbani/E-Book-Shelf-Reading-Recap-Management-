#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED
#include <iostream>
using namespace std;

const int NMAX = 100;
const int NMAX_BADGE = 6;
extern statistik dataStat;
typedef struct elmRak *adrRak;
typedef struct elmEbook *adrEbook;
typedef struct dataStatistik statistik;
struct recapPenulis {
    string namaPenulis;
    int jumlahEbook;
};
struct recapGenre {
    string namaGenre;
    int jumlahEbook;
};
struct readingChallange {
    int targetBuku = 0;
    int totalHari = 0;
    bool status = false;
};
struct Badge {
    string namaBadge;
    string misiBadge;
    bool unlocked;
};
struct dataStatistik {
    int totalRak;
    int totalEbook;
    int totalEbookSelesai;
    int totalHalaman;
    int totalGenre;
    int totalPenulis;
    recapPenulis dataPenulis[NMAX];
    recapGenre dataGenre[NMAX];
};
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
bool capacityValidation (adrRak p);
adrEbook createChild (listRak L, string judul, string penulis, string genre, string deskripsi, int totalHal, int HalTerbaca, float rating);
string generateIdEbook (string awalan, int &nomorEbook);
adrEbook findChildById (adrRak p, string idEbook);
string getStatus (int HalTerbaca, int totalHal);
void insertChild (adrRak p, adrEbook c, int pilihan, bool updateStatistik = true);
void deleteChildOption (adrRak p, adrEbook &c, int pilihan);
void deleteAllChild (adrRak p);
void printAllChild (adrRak p);
void searchEbook (listRak L, int pilihan);
void syncProgressEbook (adrEbook c, int halLama, string statusLama);
void updateChild (listRak L, adrRak p, string idEbook);
void moveChild (listRak &L, string idEbook, string idRakTujuan, string idRakAsal);

bool isDuplicateEbook (listRak L, string judul, string penulis);
void insertDataGenreEbook (statistik &stat, string genre);
void insertDataPenulisEbook (statistik &stat, string penulis);
void deleteDataGenreEbook (statistik &stat, string genre);
void deleteDataPenulisEbook (statistik &stat, string penulis);
void setReadingChallenge (readingChallange &rc);
void readingChallangeDashboard (listRak L, readingChallange &rc);
void initBadge (Badge badge[NMAX_BADGE]);
void checkBadge (listRak L, Badge badge[NMAX_BADGE], readingChallange rc);
void printBadge (listRak L, Badge badge[NMAX_BADGE], readingChallange);
void readingRecomendation (listRak &L);

#endif // TUBES_H_INCLUDED