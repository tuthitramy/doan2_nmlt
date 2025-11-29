#include "../include/library.h"

// ======== GLOBAL DATA ========
struct Book sachCollection[MAX_BOOKS];
int soLuongSach = 0;

// ======== INPUT FUNCTIONS ========
void NhapTenSach(char* tenSach) {
    printf("Nhap ten sach: ");
    scanf_s(" %[^\n]", tenSach, MAX_STRING_LENGTH);
}

void NhapTacGia(char* tacGia) {
    printf("Nhap Ten Tac gia: ");
    scanf_s(" %[^\n]", tacGia, MAX_STRING_LENGTH);
}

void NhapNhaXuatBan(char* nhaXuatBan) {
    printf("Nhap Ten Nha xuat ban: ");
    scanf_s(" %[^\n]", nhaXuatBan, MAX_STRING_LENGTH);
}

void NhapNamXuatBan(int* namXuatBan) {
    printf("Nhap nam xuat ban: ");
    scanf_s("%d", namXuatBan);
}

void NhapTheLoai(char* theLoai) {
    printf("Nhap The loai: ");
    scanf_s(" %[^\n]", theLoai, MAX_STRING_LENGTH);
}

void NhapGiaSach(int* giaSach) {
    printf("Nhap Gia sach (VND): ");
    scanf_s("%d", giaSach);
}

void NhapSoLuong(int* soLuong) {
    printf("Nhap So luong sach hien co: ");
    scanf_s("%d", soLuong);
}

// ======== HELPER ========
static void InTieuDeSach() {
    printf("%-6s | %-30s | %-20s | %-20s | %-12s | %-20s | %-15s | %-10s\n",
        "ISBN", "Ten sach", "Tac gia", "Nha xuat ban", "Nam xuat ban", "The loai", "Gia (VND)", "So luong");
    printf("%s\n",
        "-------------------------------------------------------------------------------------------------------"
        "------------------------------------------------");
}

static int TimIndexSachTheoISBN(int isbn) {
    for (int i = 0; i < soLuongSach; i++) {
        if (sachCollection[i].isbn == isbn) {
            return i;
        }
    }
    return -1;
}

// ======== FUNCTIONS QUẢN LÍ THÔNG TIN SÁCH========
void HienThiDanhSachSach() {
    if (soLuongSach == 0) {
        printf("\nKhong co sach nao trong thu vien.\n");
        return;
    }

    printf("\n===== DANH SACH SACH TRONG THU VIEN =====\n");
    InTieuDeSach();

    for (int i = 0; i < soLuongSach; i++) {
        printf("%-6d | %-30s | %-20s | %-20s | %-12d | %-20s | %-15d | %-10d\n",
            sachCollection[i].isbn,
            sachCollection[i].tenSach,
            sachCollection[i].tacGia,
            sachCollection[i].nhaXuatBan,
            sachCollection[i].namXuatBan,
            sachCollection[i].theLoai,
            sachCollection[i].giaSach,
            sachCollection[i].soLuongQuyen);
    }
}

void ThemSachMoi() {
    if (soLuongSach >= MAX_BOOKS) {
        printf("Thu vien da day, khong the them sach moi!\n");
        return;
    }

    int index = soLuongSach;
    sachCollection[index].isbn = index + 1;

    printf("\n=== NHAP THONG TIN SACH MOI ===\n");
    NhapTenSach(sachCollection[index].tenSach);
    NhapTacGia(sachCollection[index].tacGia);
    NhapNhaXuatBan(sachCollection[index].nhaXuatBan);
    NhapNamXuatBan(&sachCollection[index].namXuatBan);
    NhapTheLoai(sachCollection[index].theLoai);
    NhapGiaSach(&sachCollection[index].giaSach);
    NhapSoLuong(&sachCollection[index].soLuongQuyen);

    soLuongSach++;

    SaveBooksToFile();
    printf("Da them sach moi thanh cong!\n");
}

void ChinhSuaThongTinSachTheoISBN() {
    if (soLuongSach == 0) {
        printf("Khong co sach nao trong thu vien.\n");
        return;
    }

    int idSachCanSua;
    printf("\n===== CHINH SUA THONG TIN SACH =====\n");
    printf("Nhap ISBN Sach can chinh sua: ");
    scanf_s("%d", &idSachCanSua);

    int index = TimIndexSachTheoISBN(idSachCanSua);
    if (index == -1) {
        printf("Khong tim thay sach co ISBN: %d\n", idSachCanSua);
        return;
    }

    printf("\nThong tin hien tai cua sach ISBN %d:\n", idSachCanSua);
    printf("Ten Sach: %s\n", sachCollection[index].tenSach);
    printf("Tac gia: %s\n", sachCollection[index].tacGia);
    printf("Nha Xuat Ban: %s\n", sachCollection[index].nhaXuatBan);
    printf("Nam Xuat Ban: %d\n", sachCollection[index].namXuatBan);
    printf("The Loai: %s\n", sachCollection[index].theLoai);
    printf("Gia sach: %d\n", sachCollection[index].giaSach);
    printf("So Luong: %d\n", sachCollection[index].soLuongQuyen);

    int chon;
    do {
        printf("\n----- CHON THONG TIN CAN SUA -----");
        printf("\n1. Ten Sach");
        printf("\n2. Tac gia");
        printf("\n3. Nha Xuat Ban");
        printf("\n4. Nam Xuat Ban");
        printf("\n5. The Loai");
        printf("\n6. Gia sach");
        printf("\n7. So Luong");
        printf("\n0. Hoan thanh chinh sua");
        printf("\n----------------------------------");
        printf("\nChon: ");
        scanf_s("%d", &chon);

        switch (chon) {
        case 1:
            printf("Nhap ten sach moi: ");
            NhapTenSach(sachCollection[index].tenSach);
            break;
        case 2:
            printf("Nhap tac gia moi: ");
            NhapTacGia(sachCollection[index].tacGia);
            break;
        case 3:
            printf("Nhap NXB moi: ");
            NhapNhaXuatBan(sachCollection[index].nhaXuatBan);
            break;
        case 4:
            printf("Nhap Nam Xuat Ban moi: ");
            NhapNamXuatBan(&sachCollection[index].namXuatBan);
            break;
        case 5:
            printf("Nhap the loai sach moi: ");
            NhapTheLoai(sachCollection[index].theLoai);
            break;
        case 6:
            printf("Nhap gia sach moi: ");
            NhapGiaSach(&sachCollection[index].giaSach);
            break;
        case 7:
            printf("Nhap so luong sach moi: ");
            NhapSoLuong(&sachCollection[index].soLuongQuyen);
            break;
        case 0:
            printf("Chinh sua hoan thanh!\n");
            break;
        default:
            printf("Lua chon khong hop le!\n");
        }
    } while (chon != 0);
    SaveBooksToFile();
}

void TimKiemSachTheoISBN() {
    if (soLuongSach == 0) {
        printf("Khong co sach nao trong thu vien.\n");
        return;
    }

    int ISBNCanTim;
    printf("\n===== TIM KIEM SACH THEO ISBN =====\n");
    printf("Nhap ISBN can tim: ");
    scanf_s("%d", &ISBNCanTim);

    int index = TimIndexSachTheoISBN(ISBNCanTim);
    if (index == -1) {
        printf("Khong tim thay sach co ISBN: %d\n", ISBNCanTim);
        return;
    }

    printf("\nKet qua tim kiem:\n");
    InTieuDeSach();

    printf("%-6d | %-30s | %-20s | %-20s | %-12d | %-20s | %-15d | %-10d\n",
        sachCollection[index].isbn,
        sachCollection[index].tenSach,
        sachCollection[index].tacGia,
        sachCollection[index].nhaXuatBan,
        sachCollection[index].namXuatBan,
        sachCollection[index].theLoai,
        sachCollection[index].giaSach,
        sachCollection[index].soLuongQuyen);
}

void TimKiemSachTheoTen() {
    if (soLuongSach == 0) {
        printf("Khong co sach nao trong thu vien.\n");
        return;
    }

    char tenSachCanTim[MAX_STRING_LENGTH];
    printf("\n===== TIM KIEM SACH THEO TEN =====\n");
    printf("Nhap ten sach can tim: ");
    scanf_s(" %[^\n]", tenSachCanTim, MAX_STRING_LENGTH);

    int timThay = 0;
    for (int i = 0; i < soLuongSach; i++) {
        if (strcmp(tenSachCanTim, sachCollection[i].tenSach) == 0) {
            if (timThay == 0) {
                printf("\nKet qua tim kiem:\n");
                InTieuDeSach();
            }
            printf("%-6d | %-30s | %-20s | %-20s | %-12d | %-20s | %-15d | %-10d\n",
                sachCollection[i].isbn,
                sachCollection[i].tenSach,
                sachCollection[i].tacGia,
                sachCollection[i].nhaXuatBan,
                sachCollection[i].namXuatBan,
                sachCollection[i].theLoai,
                sachCollection[i].giaSach,
                sachCollection[i].soLuongQuyen);
            timThay = 1;
        }
    }

    if (timThay == 0) {
        printf("Khong tim thay sach co ten chua: %s\n", tenSachCanTim);
    }
}

void XoaThongTinSachTheoISBN() {
    if (soLuongSach == 0) {
        printf("Khong co quyen sach nao trong thu vien.\n");
        return;
    }

    int idSachCanXoa;
    printf("\n===== XOA THONG TIN SACH =====\n");
    printf("Nhap ID sach can xoa thong tin: ");
    scanf_s("%d", &idSachCanXoa);

    int index = TimIndexSachTheoISBN(idSachCanXoa);
    if (index == -1) {
        printf("Khong tim thay sach co ID: %d\n", idSachCanXoa);
        return;
    }

    printf("\n===== THONG TIN SACH CHUAN BI XOA =====\n");
    printf("ID: %d\n", sachCollection[index].isbn);
    printf("Ten Sach: %s\n", sachCollection[index].tenSach);
    printf("Tac gia: %s\n", sachCollection[index].tacGia);
    printf("Nha Xuat Ban: %s\n", sachCollection[index].nhaXuatBan);
    printf("Nam Xuat Ban: %d\n", sachCollection[index].namXuatBan);
    printf("The Loai: %s\n", sachCollection[index].theLoai);
    printf("Gia sach: %d\n", sachCollection[index].giaSach);
    printf("So Luong: %d\n", sachCollection[index].soLuongQuyen);

    printf("\n===== KIEM TRA TINH TRANG MUON SACH =====\n");
    int coSachDangMuon = 0;
    int tongSoSachDangMuon = 0;
    int soDocGiaDangMuon = 0;
    int danhSachDocGiaDaDem[100];
    int soDocGiaDaDem = 0;

    for (int i = 0; i < soLuongPhieuMuon; i++) {
        for (int k = 0; k < phieuMuonCollection[i].soLuongSachMuon; k++) {
            if (phieuMuonCollection[i].danhSachISBN[k] == idSachCanXoa &&
                phieuMuonCollection[i].trangThaiTraSach[k] == 0) {
                coSachDangMuon = 1;
                tongSoSachDangMuon++;

                int daDem = 0;
                for (int j = 0; j < soDocGiaDaDem; j++) {
                    if (danhSachDocGiaDaDem[j] == phieuMuonCollection[i].maDocGia) {
                        daDem = 1;
                        break;
                    }
                }
                if (!daDem) {
                    danhSachDocGiaDaDem[soDocGiaDaDem++] = phieuMuonCollection[i].maDocGia;
                    soDocGiaDangMuon++;
                }
            }
        }
    }

    if (coSachDangMuon) {
        printf("Sach nay dang duoc muon!\n");
        printf("Tong so quyen sach dang duoc muon (chua tra): %d quyen\n", tongSoSachDangMuon);
        printf("So doc gia dang muon: %d doc gia\n", soDocGiaDangMuon);
        printf("\n===== KHONG THE XOA SACH =====\n");
        printf("Vui long thong bao cho cac doc gia tra het sach truoc khi xoa thong tin sach nay!\n");
        printf("=====================================\n");
        return;
    }

    printf("Sach nay khong duoc muon hoac da tra het.\n");
    printf("Co the tiep tuc xoa thong tin sach.\n");

    int xacNhan;
    printf("\nBan co chac chan muon xoa thong tin sach nay? (1: Co, 0: Khong): ");
    scanf_s("%d", &xacNhan);

    if (xacNhan != 1) {
        printf("Huy bo viec xoa thong tin sach.\n");
        return;
    }

    for (int i = index; i < soLuongSach - 1; i++) {
        sachCollection[i] = sachCollection[i + 1];
    }
    soLuongSach--;

    for (int i = 0; i < soLuongSach; i++) {
        sachCollection[i].isbn = i + 1;
    }

    printf("Xoa thong sach thanh cong!\n");
    SaveBooksToFile();
}
