#include "tubes.h"
#include <iostream>
using namespace std;

bool isDuplicateEbook (listRak L, string judul, string penulis) {
    adrRak p = L.first;
    while (p != nullptr) {
        adrEbook c = p->firstEbook;
        while (c != nullptr) {
            if (c->info.judul == judul && c->info.penulis == penulis) {
                return true;
            }
            c = c->next;
        }
        p = p->next;
    }
    return false;
}
void insertDataGenreEbook (statistik &stat, string genre) {
    if (stat.totalGenre == 0) {
        stat.dataGenre[0].namaGenre = genre;
        stat.dataGenre[0].jumlahEbook = 1;
        stat.totalGenre++;
    } else {
        bool found = false;
        for (int i = 0; i < stat.totalGenre; i++) {
            if (stat.dataGenre[i].namaGenre == genre) {
                stat.dataGenre[i].jumlahEbook++;
                found = true;
                break;
            }
        }
        if (!found) {
            stat.dataGenre[stat.totalGenre].namaGenre = genre;
            stat.dataGenre[stat.totalGenre].jumlahEbook = 1;
            stat.totalGenre++;
        }
    }
}
void insertDataPenulisEbook (statistik &stat, string penulis) {
    if (stat.totalPenulis == 0) {
        stat.dataPenulis[0].namaPenulis = penulis;
        stat.dataPenulis[0].jumlahEbook = 1;
        stat.totalPenulis++;
    } else {
        bool found = false;
        for (int i = 0; i < stat.totalPenulis; i++) {
            if (stat.dataPenulis[i].namaPenulis == penulis) {
                stat.dataPenulis[i].jumlahEbook++;
                found = true;
                break;
            }
        }
        if (!found) {
            stat.dataPenulis[stat.totalPenulis].namaPenulis = penulis;
            stat.dataPenulis[stat.totalPenulis].jumlahEbook = 1;
            stat.totalPenulis++;
        }
    }
}