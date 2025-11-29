#include "../include/library.h"

int main() {
    printf("=== CHUONG TRINH QUAN LY THU VIEN ===\n");
    printf("Chao mung ban den voi he thong quan ly thu vien!\n");

    EnsureDataDirectory();
    bool booksLoaded = LoadBooksFromFile();
    bool readersLoaded = LoadReadersFromFile();
    bool loansLoaded = LoadLoansFromFile();

    if (!booksLoaded || !readersLoaded) {
        printf("\nKhong tim thay tap tin du lieu hop le. Dang su dung du lieu mau mac dinh...\n");
        soLuongSach = 0;
        soLuongDocGia = 0;
        soLuongPhieuMuon = 0;
        KhoiTaoMockDataDocGia();
        KhoiTaoMockDataSach();
        KhoiTaoMockDataPhieuMuon();
        SaveReadersToFile();
        SaveBooksToFile();
        SaveLoansToFile();
    } else {
        if (!loansLoaded) {
            printf("\nKhong tai duoc du lieu phieu muon. Danh sach phieu muon se duoc khoi tao rong.\n");
            soLuongPhieuMuon = 0;
            SaveLoansToFile();
        }
    }

    MenuChinh();

    SaveBooksToFile();
    SaveReadersToFile();
    SaveLoansToFile();

    printf("\nCam on ban da su dung chuong trinh!\n");
    return 0;
}
