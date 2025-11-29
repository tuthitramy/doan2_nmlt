#include "../include/library.h"

// ==================== MENU CHÍNH ====================
void MenuChinh() {
    int chon;
    do {
        printf("\n===============================");
        printf("\n   CHUONG TRINH QUAN LY THU VIEN");
        printf("\n===============================");
        printf("\n1. Quan ly doc gia");
        printf("\n2. Quan ly sach");
        printf("\n3. Quan ly muon tra sach");
        printf("\n4. Thong ke");
        printf("\n5. Luu du lieu ra file");
        printf("\n0. Thoat");
        printf("\n-------------------------------");
        printf("\nChon chuc nang: ");
        scanf_s("%d", &chon);

        switch (chon) {
        case 1:
            MenuDocGia();
            break;
        case 2:
            MenuSach();
            break;
        case 3:
            MenuPhieuMuonTraSach();   
            break;
        case 4:
            MenuThongKe();
            break;
        case 5:
            EnsureDataDirectory();
            if (SaveBooksToFile() && SaveReadersToFile() && SaveLoansToFile()) {
                printf("Da luu tat ca du lieu thanh cong!\n");
            } else {
                printf("Luu du lieu that bai! Vui long kiem tra quyen ghi tap tin.\n");
            }
            break;
        case 0:
            printf("Thoat chuong trinh.\n");
            break;
        default:
            printf("Lua chon khong hop le!\n");
        }
    } while (chon != 0);
}

// ==================== MENU QUẢN LÍ ĐỘC GIẢ ====================
void MenuDocGia() {
    int chon;
    do {
        printf("\n----- QUAN LY DOC GIA -----");
        printf("\n1. Xem danh sach doc gia");
        printf("\n2. Them doc gia");
        printf("\n3. Chinh sua thong tin doc gia");
        printf("\n4. Xoa doc gia");
        printf("\n5. Tim kiem theo CMND");
        printf("\n6. Tim kiem theo ho ten");
        printf("\n7. Luu danh sach doc gia ra file");
        printf("\n0. Quay lai menu chinh");
        printf("\n----------------------------");
        printf("\nChon: ");
        scanf_s("%d", &chon);

        switch (chon) {
        case 1:
            HienThiDanhSachDocGia();
            break;
        case 2:
            ThemDocGiaMoi();
            break;
        case 3:
            ChinhSuaDocGiaTheoID();
            break;
        case 4:
            XoaDocGia();
            break;
        case 5:
            TimKiemDocGiaTheoCMND();
            break;
        case 6:
            TimKiemDocGiaTheoTen();
            break;
        case 7:
            EnsureDataDirectory();
            if (SaveReadersToFile()) {
                printf("Da luu danh sach doc gia thanh cong!\n");
            } else {
                printf("Khong the luu danh sach doc gia!\n");
            }
            break;
        case 0:
            printf("Quay lai menu chinh.\n");
            break;
        default:
            printf("Khong hop le!\n");
        }
    } while (chon != 0);
}

// ==================== MENU QUẢN LÝ THÔNG TIN SÁCH ====================
void MenuSach() {
    int chon;
    do {
        printf("\n----- QUAN LY SACH -----");
        printf("\n1. Xem danh sach sach");
        printf("\n2. Them sach moi");
        printf("\n3. Chinh sua thong tin sach");
        printf("\n4. Xoa thong tin sach");
        printf("\n5. Tim kiem theo ISBN");
        printf("\n6. Tim kiem theo ten sach");
        printf("\n7. Luu danh sach sach ra file");
        printf("\n0. Quay lai menu chinh");
        printf("\n-------------------------");
        printf("\nChon: ");
        scanf_s("%d", &chon);

        switch (chon) {
        case 1:
            HienThiDanhSachSach();
            break;
        case 2:
            ThemSachMoi();
            break;
        case 3:
            ChinhSuaThongTinSachTheoISBN();
            break;
        case 4:
        XoaThongTinSachTheoISBN();
            break;
        case 5:
            TimKiemSachTheoISBN();
            break;
        case 6:
            TimKiemSachTheoTen();
            break;
        case 7:
            EnsureDataDirectory();
            if (SaveBooksToFile()) {
                printf("Da luu danh sach sach thanh cong!\n");
            } else {
                printf("Khong the luu danh sach sach!\n");
            }
            break;
        case 0:
            printf("Quay lai menu chinh.\n");
            break;
        default:
            printf("Khong hop le!\n");
        }
    } while (chon != 0);
}

// ==================== MENU MƯỢN/TRẢ SÁCH ====================
void MenuPhieuMuonTraSach() {
    int chon;
    do {
        printf("\n----- PHIEU MUON / TRA -----");
        printf("\n1. Lap phieu muon sach");
        printf("\n2. Lap phieu tra sach");
        printf("\n3. Luu danh sach phieu muon/tra");
        printf("\n0. Quay lai menu chinh");
        printf("\n-----------------------------");
        printf("\nChon: ");
        scanf_s("%d", &chon);

        switch (chon) {
        case 1:
            LapPhieuMuonSach();
            break;
        case 2:
            TaoPhieuTraSach();
            break;
        case 3:
            EnsureDataDirectory();
            if (SaveLoansToFile()) {
                printf("Da luu danh sach phieu muon/tra thanh cong!\n");
            } else {
                printf("Khong the luu danh sach phieu muon/tra!\n");
            }
            break;
        case 0:
            printf("Quay lai menu chinh.\n");
            break;
        default:
            printf("Khong hop le!\n");
        }
    } while (chon != 0);
}

// ==================== MENU THỐNG KÊ THÔNG TIN ====================
void MenuThongKe() {
    int chon;
    do {
        printf("\n----- THONG KE -----");
        printf("\n1. Thong ke so luong sach trong thu vien");
        printf("\n2. Thong ke so luong sach theo the loai");
        printf("\n3. Tong so luong doc gia");
        printf("\n4. So doc gia theo gioi tinh");
        printf("\n5. So sach dang duoc muon");
        printf("\n6. Danh sach doc gia tre han");
        printf("\n7. Luu bao cao thong ke ra file");
        printf("\n0. Quay lai menu chinh");
        printf("\n---------------------");
        printf("\nChon: ");
        scanf_s("%d", &chon);

        switch (chon) {
        case 1:
            ThongKeSoLuongSachTrongThuVien();
            break;
        case 2:
            ThongKeSoLuongSachTheoTheLoai();
            break;
        case 3:
            ThongKeTongSoDocGia();
            break;
        case 4:
            ThongKeSoDocGiaTheoGioiTinh();
            break;
        case 5:
            ThongKeSoSachDangDuocMuon();
            break;
        case 6:
            ThongKeDocGiaTreHan();
            break;
        case 7:
            EnsureDataDirectory();
            if (SaveBooksToFile() && SaveReadersToFile() && SaveLoansToFile()) {
                printf("Da luu du lieu thong ke thanh cong!\n");
            } else {
                printf("Khong the luu bao cao thong ke!\n");
            }
            break;
        case 0:
            printf("Quay lai menu chinh.\n");
            break;
        default:
            printf("Khong hop le!\n");
        }
    } while (chon != 0);
}
