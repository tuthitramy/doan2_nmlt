#include "../include/library.h"

// ======== MOCK DATA FUNCTIONS ========

static void ThemPhieuMuonMock(int maDocGia, const int* dsISBN, int soSach, const char* ngayMuonStr, const int* trangThaiSach, int trangThaiPhieu) {
    if (soLuongPhieuMuon >= MAX_LOANS) {
        return;
    }
    phieuMuonCollection[soLuongPhieuMuon].maDocGia = maDocGia;
    phieuMuonCollection[soLuongPhieuMuon].soLuongSachMuon = soSach;
    for (int i = 0; i < soSach; i++) {
        phieuMuonCollection[soLuongPhieuMuon].danhSachISBN[i] = dsISBN[i];
        phieuMuonCollection[soLuongPhieuMuon].trangThaiTraSach[i] = trangThaiSach[i];
    }
    strcpy_s(phieuMuonCollection[soLuongPhieuMuon].ngayMuon, 20, ngayMuonStr);
    TinhNgayTraDuKien(phieuMuonCollection[soLuongPhieuMuon].ngayMuon, phieuMuonCollection[soLuongPhieuMuon].ngayTraDuKien);
    phieuMuonCollection[soLuongPhieuMuon].trangThaiPhieuMuon = trangThaiPhieu;
    soLuongPhieuMuon++;
}

// Khởi tạo mock data cho độc giả
void KhoiTaoMockDataDocGia() {
    printf("\n===== KHOI TAO MOCK DATA DOC GIA =====\n");
    
    // Mock data cho 5 độc giả - dùng mảng 2 chiều thay vì con trỏ
    char mockTenDocGia[5][MAX_STRING_LENGTH] = {
        "Nguyen Ngoc Anh Thu",
        "Tran Minh Khang", 
        "Le Phuong Linh",
        "Tu Thi Tra My",
        "Bui Nhat Huy"
    };
    
    char mockNgaySinh[5][20] = {
        "1995/03/15",
        "1998/07/22", 
        "1992/11/08",
        "1996/05/14",
        "1994/09/30"
    };
    
    char mockGioiTinh[5][10] = {
        "Nu",
        "Nam",
        "Nu", 
        "Nu",
        "Nam"
    };
    
    long long mockCMND[5] = {
        123456789012,
        234567890123,
        345678901234,
        456789012345,
        567890123456
    };
    
    char mockEmail[5][MAX_STRING_LENGTH] = {
        "anh.thunguyen@gmail.com",
        "khang.tran@yahoo.com",
        "linh.le@hotmail.com", 
        "my.tuthitra@gmail.com",
        "huynhatb@outlook.com"
    };
    
    char mockDiaChi[5][MAX_STRING_LENGTH] = {
        "123 Le Loi, Q1, TP.HCM",
        "456 Nguyen Hue, Q1, TP.HCM",
        "789 Dong Khoi, Q1, TP.HCM",
        "321 Pasteur, Q3, TP.HCM", 
        "654 Vo Van Tan, Q3, TP.HCM"
    };
    
    char mockNgayLapThe[5][20] = {
        "2025/01/15",
        "2023/03/20",
        "2019/08/10",
        "2024/05/12",
        "2020/12/01"
    };
    
    // Thêm 5 độc giả mock
    for (int i = 0; i < 5; i++) {
        int index = soLuongDocGia;
        docGiaCollection[index].id = index + 1;
        strcpy_s(docGiaCollection[index].tenDocGia, MAX_STRING_LENGTH, mockTenDocGia[i]);
        strcpy_s(docGiaCollection[index].ngayThangNamSinh, 20, mockNgaySinh[i]);
        strcpy_s(docGiaCollection[index].gioiTinh, 10, mockGioiTinh[i]);
        docGiaCollection[index].cmnd = mockCMND[i];
        strcpy_s(docGiaCollection[index].email, MAX_STRING_LENGTH, mockEmail[i]);
        strcpy_s(docGiaCollection[index].diaChi, MAX_STRING_LENGTH, mockDiaChi[i]);
        strcpy_s(docGiaCollection[index].ngayLapThe, 20, mockNgayLapThe[i]);
        tinhNgayHetHan(docGiaCollection[index].ngayLapThe, docGiaCollection[index].ngayHetHan);
        soLuongDocGia++;
    }
    
    printf("Da khoi tao %d doc gia mock thanh cong!\n", 5);
}

// Hàm khởi tạo mock data cho sách
void KhoiTaoMockDataSach() {
    printf("\n===== KHOI TAO MOCK DATA SACH =====\n");
    
    // Mock data cho 5 cuốn sách - dùng mảng 2 chiều thay vì con trỏ
    char mockTenSach[5][MAX_STRING_LENGTH] = {
        "De Men Phien Luu Ki",
        "Nhung Nguoi Khon Kho",
        "Toi Thay Hoa Vang Tren Co Xanh",
        "Truyen Kieu",
        "Tam Ly Hoc Toi Pham"
    };
    
    char mockTacGia[5][MAX_STRING_LENGTH] = {
        "To Hoai",
        "Victor Hugo",
        "Nguyen Nhat Anh", 
        "Nguyen Du",
        "Stanton E.Samenow"
    };
    
    char mockNhaXuatBan[5][MAX_STRING_LENGTH] = {
        "NXB Kim Dong",
        "NXB Van hoc",
        "NXB Tre",
        "NXB Giao Duc",
        "NXB Lao Dong"
    };
    
    int mockNamXuatBan[5] = {2020, 2019, 2019, 2022, 2020};
    
    char mockTheLoai[5][MAX_STRING_LENGTH] = {
        "Thieu Nhi",
        "Tieu thuyet", 
        "Van hoc",
        "Van hoc",
        "Tam ly hoc"
    };
    
    int mockGiaSach[5] = {150000, 200000, 180000, 120000, 250000};
    
    int mockSoLuong[5] = {10, 8, 12, 15, 6};
    
    // Thêm 5 cuốn sách mock
    for (int i = 0; i < 5; i++) {
        int index = soLuongSach;
        sachCollection[index].isbn = index + 1;
        strcpy_s(sachCollection[index].tenSach, MAX_STRING_LENGTH, mockTenSach[i]);
        strcpy_s(sachCollection[index].tacGia, MAX_STRING_LENGTH, mockTacGia[i]);
        strcpy_s(sachCollection[index].nhaXuatBan, MAX_STRING_LENGTH, mockNhaXuatBan[i]);
        sachCollection[index].namXuatBan = mockNamXuatBan[i];
        strcpy_s(sachCollection[index].theLoai, MAX_STRING_LENGTH, mockTheLoai[i]);
        sachCollection[index].giaSach = mockGiaSach[i];
        sachCollection[index].soLuongQuyen = mockSoLuong[i];
        soLuongSach++;
    }
    
    printf("Da khoi tao %d cuon sach mock thanh cong!\n", 5);
}

// Hàm khởi tạo mock data cho phiếu mượn và phiếu trả
void KhoiTaoMockDataPhieuMuon() {
    printf("\n===== KHOI TAO MOCK DATA PHIEU MUON =====\n");
    
    // Kiểm tra có đủ độc giả và sách không
    if (soLuongDocGia < 3 || soLuongSach < 3) {
        printf("Can it nhat 3 doc gia va 3 sach de tao mock data phieu muon!\n");
        return;
    }
    
    // Mock data: 5 phiếu mượn với các trường hợp khác nhau
    // Tất cả ngày mượn đều sau 2025/09/01
    // Có 1 phiếu mượn trước 2025/11/10
    
    int ds0[] = { 1 };
    int tt0[] = { 0 };
    ThemPhieuMuonMock(1, ds0, 1, "2025/10/15", tt0, 0);

    int ds1[] = { 2, 3 };
    int tt1[] = { 0, 0 };
    ThemPhieuMuonMock(2, ds1, 2, "2025/09/20", tt1, 0);

    int ds2[] = { 4 };
    int tt2[] = { 1 };
    ThemPhieuMuonMock(3, ds2, 1, "2025/09/05", tt2, 1);

    int ds3[] = { 5, 1 };
    int tt3[] = { 1, 0 };
    ThemPhieuMuonMock(4, ds3, 2, "2025/10/05", tt3, 0);

    char ngayHienTai[20];
    LayNgayHienTai(ngayHienTai);
    int ds4[] = { 2 };
    int tt4[] = { 0 };
    ThemPhieuMuonMock(5, ds4, 1, ngayHienTai, tt4, 0);

    printf("Da khoi tao %d phieu muon mock thanh cong!\n", 5);
    for (int i = 0; i < soLuongPhieuMuon; i++) {
        printf("- Phieu muon %d: Doc gia %d muon %d sach - Ngay muon: %s\n",
            i,
            phieuMuonCollection[i].maDocGia,
            phieuMuonCollection[i].soLuongSachMuon,
            phieuMuonCollection[i].ngayMuon);
    }
}
