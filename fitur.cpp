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
void setReadingChallenge (readingChallenge &rc) {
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
void readingChallengeDashboard (listRak L, readingChallenge &rc) {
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
    cout << "Target               : " << rc.targetBuku << " ebook dalam " << rc.totalHari << " hari" << endl;
    cout << "Hari berjalan        : Hari ke-" << hariBerjalan << " (sisa " << sisaHari << " hari)" << endl;
    cout << "Progres              : " << bukuSelesai << "/" << rc.targetBuku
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
    cout << "Status Target        : ";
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
        cout << "Saran Quick Win      : " << quickWin->info.judul
             << " (Rak: " << rakQuickWin->info.namaRak
             << ", sisa " << minSisaHal << " hal)" << endl;
    } else {
        cout << "Saran Quick Win      : Semua ebook sudah selesai dibaca!" << endl;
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
void checkBadge (listRak L, Badge badge[NMAX_BADGE], readingChallenge rc) {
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
void printBadge (listRak L, Badge badge[NMAX_BADGE], readingChallenge rc) {
    checkBadge(L, badge, rc);
    cout << "\n========================================" << endl;
    cout << "             BADGE COLLECTION         " << endl;
    cout << "========================================" << endl;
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
void readingRecommendation (listRak &L) {
    dataEbook daftar[8] = {
        {"", "The Fault in Our Stars", "John Green", "Romance",
         "Kisah dua remaja yang saling jatuh cinta di tengah perjuangan menghadapi penyakit.",
         313, 0, 4.8f, "Belum dibaca"},

        {"", "Pride and Prejudice", "Jane Austen", "Romance",
         "Kisah cinta yang dipenuhi kesalahpahaman, perbedaan status sosial, dan prasangka.",
         432, 0, 4.7f, "Belum dibaca"},

        {"", "Thinking, Fast and Slow", "Daniel Kahneman", "Psychology",
         "Membahas bagaimana manusia berpikir, mengambil keputusan, dan menghadapi bias kognitif.",
         499, 0, 4.6f, "Belum dibaca"},

        {"", "Influence: The Psychology of Persuasion", "Robert B. Cialdini", "Psychology",
         "Menjelaskan prinsip psikologi yang memengaruhi seseorang dalam mengambil keputusan.",
         336, 0, 4.7f, "Belum dibaca"},

        {"", "The Silent Patient", "Alex Michaelides", "Mystery",
         "Kisah seorang pelukis yang berhenti berbicara setelah diduga membunuh suaminya.",
         336, 0, 4.5f, "Belum dibaca"},

        {"", "And Then There Were None", "Agatha Christie", "Mystery",
         "Sepuluh orang diundang ke pulau terpencil dan mulai mengalami kejadian misterius.",
         272, 0, 4.8f, "Belum dibaca"},

        {"", "Clean Code", "Robert C. Martin", "Technology",
         "Membahas prinsip penulisan kode yang bersih, terstruktur, dan mudah dipelihara.",
         464, 0, 4.7f, "Belum dibaca"},

        {"", "Code: The Hidden Language of Computer Hardware and Software", "Charles Petzold", "Technology",
         "Menjelaskan bagaimana komputer bekerja, mulai dari konsep sederhana hingga sistem digital.",
         400, 0, 4.8f, "Belum dibaca"}
    };

    int pilihan = -1;
    string genrePilihan;

    while (pilihan != 0) {
        cout << "\n========================================" << endl;
        cout << "         READING RECOMMENDATION" << endl;
        cout << "========================================" << endl;
        cout << "Choose Your Favorite Genre:" << endl;
        cout << "1. Romance" << endl;
        cout << "2. Psychology" << endl;
        cout << "3. Mystery" << endl;
        cout << "4. Technology" << endl;
        cout << "0. Back" << endl;

        cout << "\nChoose Genre: ";
        cin >> pilihan;

        if (pilihan == 0) {
            break;
        }

        switch (pilihan) {
            case 1: genrePilihan = "Romance"; break;
            case 2: genrePilihan = "Psychology"; break;
            case 3: genrePilihan = "Mystery"; break;
            case 4: genrePilihan = "Technology"; break;
            default:
                cout << "\nPilihan tidak valid!" << endl;
                continue;
        }

        cout << "\n========================================" << endl;
        cout << "          RECOMMENDED EBOOKS" << endl;
        cout << "========================================" << endl;
        cout << "Genre: " << genrePilihan << endl;

        int idxBuku[8];
        int jumlahTampil = 0;

        for (int i = 0; i < 8; i++) {
            if (daftar[i].genre == genrePilihan) {
                idxBuku[jumlahTampil] = i;
                jumlahTampil++;

                cout << "\n" << jumlahTampil << ". " << daftar[i].judul << endl;
                cout << "   Author      : " << daftar[i].penulis << endl;
                cout << "   Pages       : " << daftar[i].totalHal << " hal" << endl;
                cout << "   Rating      : " << daftar[i].rating << endl;
                cout << "   Description : " << daftar[i].deskripsi << endl;
            }
        }
        cout << "\n========================================" << endl;

        int pilihBuku;
        cout << "Tambahkan buku ke rak? (1-" << jumlahTampil << ", atau 0 untuk kembali): ";
        cin >> pilihBuku;

        if (pilihBuku == 0) {
            continue;
        } else if (pilihBuku < 1 || pilihBuku > jumlahTampil) {
            cout << "Pilihan buku tidak valid!" << endl;
            continue;
        }

        if (isEmptyRak(L)) {
            cout << "Belum ada rak! Silakan buat rak terlebih dahulu." << endl;
            continue;
        }

        printParent(L);
        string idRak;
        cout << "Masukkan ID Rak tujuan: ";
        cin >> idRak;

        adrRak rakTujuan = findParentById(L, idRak);
        while (rakTujuan == nullptr) {
            cout << "ID Rak tidak ditemukan! Silahkan input ulang." << endl;
            cout << "Masukkan ID Rak tujuan: ";
            cin >> idRak;
            rakTujuan = findParentById(L, idRak);
        }
        if (!capacityValidation(rakTujuan)) {
            cout << "Kapasitas rak penuh!" << endl;
            continue;
        }

        dataEbook terpilih = daftar[idxBuku[pilihBuku - 1]];
        adrEbook c = createChild(L, terpilih.judul, terpilih.penulis, terpilih.genre,
                                 terpilih.deskripsi, terpilih.totalHal,
                                 terpilih.HalTerbaca, terpilih.rating);

        if (c != nullptr) {
            insertChild(rakTujuan, c, 3);
            cout << "Ebook \"" << terpilih.judul << "\" berhasil ditambahkan ke rak "
                 << rakTujuan->info.namaRak << "!" << endl;
        }
    }
}
void showReadingRecap () {
    cout << "\n========================================" << endl;
    cout << "             READING RECAP" << endl;
    cout << "========================================" << endl;
    cout << endl;
    cout << "          COLLECTION OVERVIEW" << endl;
    cout << endl;
    cout << "Total Shelves      : " << dataStat.totalRak << endl;
    cout << "Total Ebooks       : " << dataStat.totalEbook << endl;
    cout << "Total Ebooks Read  : " << dataStat.totalEbookSelesai << endl;
    cout << "Total Pages Read   : " << dataStat.totalHalaman << endl;
    cout << "Total Genres       : " << dataStat.totalGenre << endl;
    cout << "Total Authors      : " << dataStat.totalPenulis << endl;
    cout << endl;
    cout << "----------------------------------------" << endl;
    cout << endl;
    cout << "         MOST COLLECTED GENRES" << endl;
    cout << endl;
    if (dataStat.totalGenre == 0) {
        cout << "No genres collected yet." << endl;
    } else {
        for (int i = 0; i < dataStat.totalGenre; i++) {
            cout << i + 1 << ". " << left << setw(20) << dataStat.dataGenre[i].namaGenre
                 << " : " << dataStat.dataGenre[i].jumlahEbook << " ebooks" << endl;
        }
    }
    cout << endl;
    cout << "----------------------------------------" << endl;
    cout << endl;
    cout << "         MOST COLLECTED AUTHORS" << endl;
    cout << endl;
    if (dataStat.totalPenulis == 0) {
        cout << "No authors collected yet." << endl;
    } else {
        for (int i = 0; i < dataStat.totalPenulis; i++) {
            cout << i + 1 << ". "
            << left << setw(20) << dataStat.dataPenulis[i].namaPenulis
            << " : " << dataStat.dataPenulis[i].jumlahEbook << " ebooks" << endl;
        }
    }
    cout << endl;
    cout << "----------------------------------------" << endl;
}
void menuReadingFeatures (listRak &L, readingChallenge &rc, Badge badge[NMAX_BADGE]) {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n========================================" << endl;
        cout << "         READING FEATURES MENU" << endl;
        cout << "========================================" << endl;
        cout << "1. Reading Challenge Dashboard" << endl;
        cout << "2. Reading Recap" << endl;
        cout << "3. Badge Collection" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "========================================" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                readingChallengeDashboard(L, rc);
                break;
            case 2:
                showReadingRecap();
                break;
            case 3:
                printBadge(L, badge, rc);
                break;
            case 0:
                cout << "Kembali ke menu utama..." << endl;
                break;
            default:
                cout << "\nPilihan tidak valid!" << endl;
                break;
        }
    }
}