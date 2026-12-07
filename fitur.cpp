#include "tubes.h"
#include <iomanip>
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
void deleteDataGenreEbook (statistik &stat, string genre) {
    for (int i = 0; i < stat.totalGenre; i++) {
        if (stat.dataGenre[i].namaGenre == genre) {
            stat.dataGenre[i].jumlahEbook--;
            if (stat.dataGenre[i].jumlahEbook == 0) {
                for (int j = i; j < stat.totalGenre - 1; j++) {
                    stat.dataGenre[j] = stat.dataGenre[j + 1];
                }
                stat.totalGenre--;
            }
            break;
        }
    }
}
void deleteDataPenulisEbook (statistik &stat, string penulis) {
    for (int i = 0; i < stat.totalPenulis; i++) {
        if (stat.dataPenulis[i].namaPenulis == penulis) {
            stat.dataPenulis[i].jumlahEbook--;
            if (stat.dataPenulis[i].jumlahEbook == 0) {
                for (int j = i; j < stat.totalPenulis - 1; j++) {
                    stat.dataPenulis[j] = stat.dataPenulis[j + 1];
                }
                stat.totalPenulis--;
            }
            break;
        }
    }
}
void setReadingChallenge (readingChallange &rc) {
    cout << "Masukkan target jumlah ebook : ";
    cin >> rc.targetBuku;
    while (rc.targetBuku <= 0) {
        cout << "Target buku harus lebih dari 0! Silakan input ulang: ";
        cin >> rc.targetBuku;
    }

    cout << "Masukkan durasi target (hari): ";
    cin >> rc.totalHari;
    while (rc.totalHari <= 0) {
        cout << "Durasi hari harus lebih dari 0! Silakan input ulang: ";
        cin >> rc.totalHari;
    }

    cout << "Target Reading Challenge berhasil disimpan!" << endl;
}
void readingChallangeDashboard (listRak L, readingChallange &rc) {
    if (rc.targetBuku == 0 || rc.totalHari == 0) {
        cout << "Reading Challenge belum diatur. Silakan atur target terlebih dahulu." << endl;
        setReadingChallenge(rc);
    } else {
        int pilihan;
        cout << "\n1. Lihat Dashboard Reading Challenge" << endl;
        cout << "2. Ubah Target & Durasi" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;
        if (pilihan == 2) {
            setReadingChallenge(rc);
        } else if (pilihan != 1) {
            cout << "Pilihan tidak valid!" << endl;
            return;
        }
    }

    int hariBerjalan;
    cout << "Masukkan hari berjalan saat ini (1 - " << rc.totalHari << "): ";
    cin >> hariBerjalan;
    while (hariBerjalan <= 0 || hariBerjalan > rc.totalHari) {
        cout << "Hari berjalan harus di antara 1 sampai " << rc.totalHari << "! Silakan input ulang: ";
        cin >> hariBerjalan;
    }

    // Telusuri Multi Linked List secara real-time
    int bukuSelesai = 0;
    adrEbook quickWin = nullptr;
    adrRak rakQuickWin = nullptr;
    int minSisaHal = 0;

    adrRak p = L.first;
    while (p != nullptr) {
        adrEbook c = p->firstEbook;
        while (c != nullptr) {
            if (c->info.status == "Selesai dibaca") {
                bukuSelesai++;
            } else {
                int sisaHal = c->info.totalHal - c->info.HalTerbaca;
                if (sisaHal > 0 && (quickWin == nullptr || sisaHal < minSisaHal)) {
                    minSisaHal = sisaHal;
                    quickWin = c;
                    rakQuickWin = p;
                }
            }
            c = c->next;
        }
        p = p->next;
    }

    // Hitung metrik Reading Challenge
    float persentase = ((float)bukuSelesai / rc.targetBuku) * 100.0f;
    int sisaBuku = rc.targetBuku - bukuSelesai;
    int sisaHari = rc.totalHari - hariBerjalan;

    cout << fixed << setprecision(1); // Format angka desimal dengan 1 digit di belakang koma
    cout << "\n======================================" << endl;
    cout << "      READING CHALLENGE DASHBOARD     " << endl;
    cout << "======================================" << endl;
    cout << "Target           : " << rc.targetBuku << " ebook dalam " << rc.totalHari << " hari" << endl;
    cout << "Hari berjalan    : Hari ke-" << hariBerjalan << " (sisa " << sisaHari << " hari)" << endl;
    cout << "Progres          : " << bukuSelesai << "/" << rc.targetBuku
         << " buku (" << persentase << "%)" << endl;

    if (bukuSelesai > 0) {
        float paceSekarang = (float)hariBerjalan / bukuSelesai;
        cout << "Kecepatan saat ini   : " << paceSekarang << " hari/buku" << endl;
    } else {
        cout << "Kecepatan saat ini   : - (belum ada buku selesai)" << endl;
    }

    if (sisaBuku <= 0) {
        cout << "Kecepatan dibutuhkan : Target sudah tercapai!" << endl;
    } else if (sisaHari <= 0) {
        cout << "Kecepatan dibutuhkan : Waktu challenge sudah habis" << endl;
    } else {
        float paceButuh = (float)sisaHari / sisaBuku;
        cout << "Kecepatan dibutuhkan : " << paceButuh << " hari/buku" << endl;
    }
    
    // Status target & selisih buku (toleransi +-0.5 buku)
    cout << "Status Target    : ";
    if (bukuSelesai >= rc.targetBuku) {
        cout << "Target Tercapai!" << endl;
        rc.status = true;
    } else {
        float targetSeharusnya = rc.targetBuku * ((float)hariBerjalan / rc.totalHari);
        float selisih = bukuSelesai - targetSeharusnya;

        if (selisih > 0.5f) {
            cout << "Lebih cepat dari target (unggul " << selisih << " buku)" << endl;
        } else if (selisih >= -0.5f) {
            cout << "On track" << endl;
        } else {
            cout << "Tertinggal (perlu kejar " << (-selisih) << " buku)" << endl;
        }
    }

    cout << "--------------------------------------" << endl;
    if (quickWin != nullptr) {
        cout << "Saran Quick Win  : " << quickWin->info.judul
             << " (Rak: " << rakQuickWin->info.namaRak
             << ", sisa " << minSisaHal << " hal)" << endl;
    } else {
        cout << "Saran Quick Win  : Semua ebook sudah selesai dibaca!" << endl;
    }
    cout << "======================================" << endl;
}
void initBadge (Badge badge[NMAX_BADGE]) {
    badge[0] = {"Shelf Adventurer", "Create 3 shelves", false};
    badge[1] = {"The Book Hoarder", "Collect 15 ebooks", false};
    badge[2] = {"Genre Wanderer", "Collect 5 different genres", false};
    badge[3] = {"The Grand Finisher", "Complete 10 ebooks", false};
    badge[4] = {"Shelf Architect", "Fill a shelf to 80% capacity", false};
    badge[5] = {"Challenge Conqueror", "Complete a Reading Challenge", false};
}
void checkBadge (listRak L, Badge badge[NMAX_BADGE], readingChallange rc) {
    // Badge 1: Shelf Adventurer
    if (!badge[0].unlocked && dataStat.totalRak >= 3) {
        badge[0].unlocked = true;
    }
    // Badge 2: The Book Hoarder
    if (!badge[1].unlocked && dataStat.totalEbook >= 15) {
        badge[1].unlocked = true;
    }
    // Badge 3: Genre Wanderer
    if (!badge[2].unlocked && dataStat.totalGenre >= 5) {
        badge[2].unlocked = true;
    }
    // Badge 4: The Grand Finisher
    if (!badge[3].unlocked && dataStat.totalEbookSelesai >= 10) {
        badge[3].unlocked = true;
    }
    // Badge 5: Shelf Architect
    adrRak p = L.first;
    while (p != nullptr) {
        float fillPercentage = (float)p->info.jumlahEbook / p->info.kapasitas * 100.0f;
        if (!badge[4].unlocked && fillPercentage >= 80.0f) {
            badge[4].unlocked = true;
            break;
        }
        p = p->next;
    }
    // Badge 6: Challenge Conqueror
    if (!badge[5].unlocked && rc.status) {
        badge[5].unlocked = true;
    }
}
void printBadge (listRak L, Badge badge[NMAX_BADGE], readingChallange rc) {
    checkBadge(L, badge, rc);
    cout << "\n======================================" << endl;
    cout << "             BADGE COLLECTION         " << endl;
    cout << "======================================" << endl;
    for (int i = 0; i < NMAX_BADGE; i++) {
        if (badge[i].unlocked == true) {
            cout << "[UNLOCKED] " << badge[i].namaBadge << endl;
            cout << "           Misi: " << badge[i].misiBadge << endl;
        }
    }

    for (int i = 0; i < NMAX_BADGE; i++) {
        if (badge[i].unlocked == false) {
            cout << "[LOCKED]   " << badge[i].namaBadge << endl;
            cout << "           Misi: " << badge[i].misiBadge << endl;
        }
    }

    cout << "\n========================================" << endl;
} 