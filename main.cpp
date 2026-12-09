#include <iostream>
#include "tubes.h"

using namespace std;

int main() {
    listRak L;
    createListRak(L);
    readingChallenge rc;
    Badge badge[NMAX_BADGE];
    initBadge(badge);
    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n=========================================" << endl;
        cout << "         E-BOOK SHELF MANAGEMENT" << endl;
        cout << "=========================================" << endl;
        cout << "                MAIN MENU" << endl;
        cout << endl;
        cout << "1. Shelf Management" << endl;
        cout << "2. Ebook Management" << endl;
        cout << "3. Reading Features" << endl;
        cout << "4. Reading Recommendation" << endl;
        cout << "0. Exit" << endl;
        cout << "=========================================" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                menuShelfManagement(L);
                break;
            case 2:
                menuEbookManagement(L);
                break;
            case 3:
                menuReadingFeatures(L, rc, badge);
                break;
            case 4:
                readingRecommendation(L);
                break;
            case 0:
                cout << "Terima kasih telah menggunakan aplikasi ini!" << endl;
                break;
            default:
                cout << "\nPilihan tidak valid!" << endl;
                break;
        }
    }

    return 0;
}