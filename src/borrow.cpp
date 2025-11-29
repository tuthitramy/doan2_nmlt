#include "../include/library.h"
#include <time.h>

// ======== DATA MƯỢN/TRẢ SÁCH ========
struct Loan phieuMuonCollection[MAX_LOANS];
int soLuongPhieuMuon = 0;

// ======== FUNCTIONS QUẢN LÍ MƯỢN SÁCH ========

// Hàm nhập mã độc giả và kiểm tra thẻ còn hạn
int NhapMaDocGiaVaKiemTraThe() {
    int maDocGia;
    printf("\n===== NHAP MA DOC GIA =====\n");
    printf("Nhap ma doc gia can muon sach: ");
    scanf_s("%d", &maDocGia);
    
    // Kiểm tra độc giả có tồn tại không
    int index = TimIndexDocGiaTheoID(maDocGia);
    if (index == -1) {
        printf("Ma doc gia %d khong ton tai!\n", maDocGia);
        return -1;
    }

    // Hiển thị thông tin độc giả
    printf("\n===== THONG TIN DOC GIA =====\n");
    printf("Ma doc gia: %d\n", docGiaCollection[index].id);
    printf("Ho ten: %s\n", docGiaCollection[index].tenDocGia);
    printf("Ngay sinh: %s\n", docGiaCollection[index].ngayThangNamSinh);
    printf("Gioi tinh: %s\n", docGiaCollection[index].gioiTinh);
    printf("CMND: %lld\n", docGiaCollection[index].cmnd);
    printf("Email: %s\n", docGiaCollection[index].email);
    printf("Dia chi: %s\n", docGiaCollection[index].diaChi);
    printf("Ngay lap the: %s\n", docGiaCollection[index].ngayLapThe);
    printf("Ngay het han: %s\n", docGiaCollection[index].ngayHetHan);
    
    // Kiểm tra thẻ còn hạn không
    char ngayHienTai[20];
    LayNgayHienTai(ngayHienTai);
    
    if (TheConHan(docGiaCollection[index].ngayHetHan, ngayHienTai)) {
        printf("\n THE CON HAN! Doc gia co the muon sach.\n");
        printf("Ngay hien tai: %s\n", ngayHienTai);
        printf("The con han den: %s\n", docGiaCollection[index].ngayHetHan);
        return maDocGia;
    } else {
        printf("\n THE DA HET HAN! Doc gia khong the muon sach.\n");
        printf("Ngay hien tai: %s\n", ngayHienTai);
        printf("The da het han tu: %s\n", docGiaCollection[index].ngayHetHan);
        printf("Vui long gia han the truoc khi muon sach!\n");
        return -1;
    }
}

// Hàm chọn danh sách ISBN sách muốn mượn
void ChonDanhSachSachMuon(int danhSachISBN[], int* soLuongSachMuon) {
    printf("\n===== CHON SACH MUON =====\n");
    
    if (soLuongSach == 0) {
        printf("Khong co sach nao trong thu vien!\n");
        *soLuongSachMuon = 0;
        return;
    }
    
    // Hiển thị danh sách sách có sẵn
    printf("Danh sach sach co san:\n");
    printf("%-6s | %-30s | %-20s | %-10s\n", "ISBN", "Ten sach", "Tac gia", "So luong");
    printf("----------------------------------------------------------------\n");
    for (int i = 0; i < soLuongSach; i++) {
        printf("%-6d | %-30s | %-20s | %-10d\n", 
               sachCollection[i].isbn,
               sachCollection[i].tenSach,
               sachCollection[i].tacGia,
               sachCollection[i].soLuongQuyen);
    }
    
    int soSachMuon;
    printf("\nNhap so luong sach muon muon (toi da %d quyen): ", MAX_BOOKS_PER_BORROW);
    scanf_s("%d", &soSachMuon);
    
    if (soSachMuon <= 0 || soSachMuon > MAX_BOOKS_PER_BORROW) {
        printf("So luong sach khong hop le!\n");
        *soLuongSachMuon = 0;
        return;
    }
    
    printf("\nNhap ISBN cua cac sach muon muon:\n");
    for (int i = 0; i < soSachMuon; i++) {
        int isbn;
        printf("Sach thu %d (ISBN): ", i + 1);
        scanf_s("%d", &isbn);
        
        // Tìm sách theo ISBN
        int indexSach = -1;
        for (int j = 0; j < soLuongSach; j++) {
            if (sachCollection[j].isbn == isbn) {
                indexSach = j;
                break;
            }
        }
        
        if (indexSach == -1) {
            printf("Khong tim thay sach co ISBN: %d! Vui long nhap lai.\n", isbn);
            i--; // Nhập lại
            continue;
        }
        
        // Kiểm tra sách còn hàng không
        if (sachCollection[indexSach].soLuongQuyen <= 0) {
            printf("Sach '%s' (ISBN: %d) da het hang! Vui long chon sach khac.\n", sachCollection[indexSach].tenSach, isbn);
            i--; // Nhập lại
            continue;
        }
        
        danhSachISBN[i] = isbn;
        printf("Da chon: %s (ISBN: %d)\n", sachCollection[indexSach].tenSach, isbn);
    }
    
    *soLuongSachMuon = soSachMuon;
}

// Hàm nhập ngày mượn sách
void NhapNgayMuonSach(char ngayMuon[]) {
    printf("\n===== NHAP NGAY MUON SACH =====\n");
    
    int ngay, thang, nam;
    int valid = 0;
    
    while (!valid) {
        printf("Nhap ngay muon: ");
        scanf_s("%d", &ngay);
        printf("Nhap thang muon: ");
        scanf_s("%d", &thang);
        printf("Nhap nam muon: ");
        scanf_s("%d", &nam);
        
        // Kiểm tra tính hợp lệ của ngày
        int max_ngay = SoNgayTrongThang(thang, nam);
        
        if (thang < 1 || thang > 12) {
            printf("Thang khong hop le! Vui long nhap lai.\n");
            continue;
        }
        if (ngay < 1 || ngay > max_ngay) {
            printf("Ngay khong hop le! Thang %d chi co %d ngay. Vui long nhap lai.\n", thang, max_ngay);
            continue;
        }
        if (nam < 2000) {
            printf("Nam khong hop le! Vui long nhap lai.\n");
            continue;
        }
        
        valid = 1;
    }
    
    // Format ngày theo định dạng YYYY/MM/DD
    sprintf_s(ngayMuon, 20, "%04d/%02d/%02d", nam, thang, ngay);
    printf("Ngay muon: %s\n", ngayMuon);
}

// Hàm tính ngày trả dự kiến (ngày mượn + 7)
void TinhNgayTraDuKien(char ngayMuon[], char ngayTraDuKien[]) {
    int nam, thang, ngay;
    
    // Tách ngày mượn
    if (sscanf_s(ngayMuon, "%d/%d/%d", &nam, &thang, &ngay) == 3) {
        // Cộng thêm 7 ngày
        ngay += 7;
        
        // Xử lý trường hợp ngày vượt quá số ngày trong tháng
        while (ngay > SoNgayTrongThang(thang, nam)) {
            ngay -= SoNgayTrongThang(thang, nam);
            thang++;
            
            // Xử lý trường hợp tháng vượt quá 12
            if (thang > 12) {
                thang = 1;
                nam++;
            }
        }
        
        // Format ngày trả dự kiến
        sprintf_s(ngayTraDuKien, 20, "%04d/%02d/%02d", nam, thang, ngay);
    } else {
        strcpy_s(ngayTraDuKien, 20, "0000/00/00");
        printf("Loi khi tinh ngay tra du kien!\n");
    }
}

// Hàm kiểm tra độc giả có trễ hạn không
int KiemTraTreHan(char ngayTraDuKien[], char ngayTraThucTe[]) {
    // So sánh ngày trả thực tế với ngày trả dự kiến
    int ketQua = SoSanhNgay(ngayTraThucTe, ngayTraDuKien);
    
    if (ketQua > 0) {
        // Ngày trả thực tế > ngày trả dự kiến = TRỄ HẠN
        return 1; // Trễ hạn
    } else {
        // Ngày trả thực tế <= ngày trả dự kiến = KHÔNG TRỄ HẠN
        return 0; // Không trễ hạn
    }
}

// Hàm chuyển đổi ngày thành số ngày từ năm 1900
long ChuyenDoiNgayThanhSo(char ngay[]) {
    int nam, thang, ngay_thang;
    
    if (sscanf_s(ngay, "%d/%d/%d", &nam, &thang, &ngay_thang) != 3) {
        return -1; // Lỗi
    }
    
    long tongNgay = 0;
    
    // Tính số ngày từ năm 1900 đến năm hiện tại
    for (int i = 1900; i < nam; i++) {
        if (LaNamNhuan(i)) {
            tongNgay += 366;
        } else {
            tongNgay += 365;
        }
    }
    
    // Tính số ngày từ tháng 1 đến tháng hiện tại
    for (int i = 1; i < thang; i++) {
        tongNgay += SoNgayTrongThang(i, nam);
    }
    
    // Cộng thêm số ngày trong tháng
    tongNgay += ngay_thang;
    
    return tongNgay;
}

// Hàm tính số ngày trễ hạn chính xác
int TinhSoNgayTreHan(char ngayTraDuKien[], char ngayTraThucTe[]) {
    // Chuyển đổi ngày thành số ngày
    long soNgayTraDuKien = ChuyenDoiNgayThanhSo(ngayTraDuKien);
    long soNgayTraThucTe = ChuyenDoiNgayThanhSo(ngayTraThucTe);
    
    // Kiểm tra lỗi
    if (soNgayTraDuKien == -1 || soNgayTraThucTe == -1) {
        printf("Loi khi chuyen doi ngay!\n");
        return -1;
    }
    
    // Tính số ngày trễ hạn
    int soNgayTre = soNgayTraThucTe - soNgayTraDuKien;
    
    // Nếu không trễ hạn thì trả về 0
    if (soNgayTre < 0) {
        soNgayTre = 0;
    }
    
    return soNgayTre;
}

// Hàm tính phí trễ hạn (5000 VND/ngày)
int TinhPhiTreHan(int soNgayTre) {
    const int PHI_TRE_HAN_MOI_NGAY = 5000; // 5000 VND/ngày
    return soNgayTre * PHI_TRE_HAN_MOI_NGAY;
}

// Hàm tìm giá sách theo ISBN
int TimGiaSachTheoISBN(int isbn) {
    for (int i = 0; i < soLuongSach; i++) {
        if (sachCollection[i].isbn == isbn) {
            return sachCollection[i].giaSach;
        }
    }
    return -1; // Không tìm thấy sách
}

// Hàm tính phí mất sách (200% giá sách)
int TinhPhiMatSach(int isbn) {
    int giaSach = TimGiaSachTheoISBN(isbn);
    if (giaSach == -1) {
        printf("Khong tim thay sach co ISBN: %d\n", isbn);
        return -1;
    }
    
    double TY_LE_PHAT_MAT_SACH = 2.0; // 200% = 2.0
    int phiMatSach = (int)(giaSach * TY_LE_PHAT_MAT_SACH);
    
    return phiMatSach;
}


// Hàm lập phiếu mượn sách
void LapPhieuMuonSach() {
    printf("\n===== LAP PHIEU MUON SACH =====\n");
    
    if (soLuongPhieuMuon >= MAX_LOANS) {
        printf("Da dat gioi han so luong phieu muon!\n");
        return;
    }
    
    int index = soLuongPhieuMuon;
    
    // Bước 1: Nhập mã độc giả và kiểm tra thẻ còn hạn
    int maDocGia = NhapMaDocGiaVaKiemTraThe();
    if (maDocGia == -1) {
        return;
    }
    phieuMuonCollection[index].maDocGia = maDocGia;
    
    // Bước 2: Chọn danh sách ISBN sách muốn mượn
    ChonDanhSachSachMuon(phieuMuonCollection[index].danhSachISBN, &phieuMuonCollection[index].soLuongSachMuon);
    if (phieuMuonCollection[index].soLuongSachMuon == 0) {
        printf("Khong co sach nao duoc chon!\n");
        return;
    }
    
    // Bước 3: Nhập ngày mượn sách
    NhapNgayMuonSach(phieuMuonCollection[index].ngayMuon);
    
    // Bước 4: Tính ngày trả dự kiến (ngày mượn + 7)
    TinhNgayTraDuKien(phieuMuonCollection[index].ngayMuon, phieuMuonCollection[index].ngayTraDuKien);
    
    // Khởi tạo trạng thái trả sách (tất cả sách chưa trả)
    for (int i = 0; i < phieuMuonCollection[index].soLuongSachMuon; i++) {
        phieuMuonCollection[index].trangThaiTraSach[i] = 0; // 0 = chưa trả
    }
    
    phieuMuonCollection[index].trangThaiPhieuMuon = 0; // 0 = chưa hoàn thành
    
    soLuongPhieuMuon++;
    SaveLoansToFile();
    
    // Hiển thị thông tin phiếu mượn
    printf("\n===== PHIEU MUON SACH DA DUOC LAP =====\n");
    printf("Ma doc gia: %d\n", phieuMuonCollection[index].maDocGia);
    printf("Ten doc gia: %s\n", docGiaCollection[TimIndexDocGiaTheoID(maDocGia)].tenDocGia);
    printf("So luong sach muon: %d\n", phieuMuonCollection[index].soLuongSachMuon);
    printf("Danh sach sach muon:\n");
    for (int i = 0; i < phieuMuonCollection[index].soLuongSachMuon; i++) {
        for (int j = 0; j < soLuongSach; j++) {
            if (sachCollection[j].isbn == phieuMuonCollection[index].danhSachISBN[i]) {
                printf("  - %s (ISBN: %d)\n", sachCollection[j].tenSach, phieuMuonCollection[index].danhSachISBN[i]);
                break;
            }
        }
    }
    printf("Ngay muon: %s\n", phieuMuonCollection[index].ngayMuon);
    printf("Ngay tra du kien: %s\n", phieuMuonCollection[index].ngayTraDuKien);
    printf("==========================================\n");
}

// Hàm tạo phiếu trả sách
void TaoPhieuTraSach() {
    printf("\n===== TAO PHIEU TRA SACH =====\n");
    
    // Bước 1: Nhập mã độc giả
    int maDocGia;
    printf("Nhap ma doc gia: ");
    scanf_s("%d", &maDocGia);
    
    int indexDocGia = TimIndexDocGiaTheoID(maDocGia);
    if (indexDocGia == -1) {
        printf("Khong tim thay doc gia co ma: %d\n", maDocGia);
        return;
    }
    
    // Hiển thị thông tin độc giả
    printf("\nThong tin doc gia:\n");
    printf("Ma: %d\n", docGiaCollection[indexDocGia].id);
    printf("Ten: %s\n", docGiaCollection[indexDocGia].tenDocGia);
    printf("Email: %s\n", docGiaCollection[indexDocGia].email);
    
    // Bước 2: Hiển thị danh sách sách đã mượn của độc giả
    printf("\n===== DANH SACH SACH DA MUON =====\n");
    int coPhieuMuon = 0;
    for (int i = 0; i < soLuongPhieuMuon; i++) {
        if (phieuMuonCollection[i].maDocGia == maDocGia) {
            coPhieuMuon = 1;
            printf("Phieu muon STT: %d\n", i + 1);
            printf("Ngay muon: %s\n", phieuMuonCollection[i].ngayMuon);
            printf("Ngay tra du kien: %s\n", phieuMuonCollection[i].ngayTraDuKien);
            printf("So luong sach muon: %d\n", phieuMuonCollection[i].soLuongSachMuon);
            
            for (int k = 0; k < phieuMuonCollection[i].soLuongSachMuon; k++) {
                printf("  Sach %d: ISBN %d", k + 1, phieuMuonCollection[i].danhSachISBN[k]);
                for (int j = 0; j < soLuongSach; j++) {
                    if (sachCollection[j].isbn == phieuMuonCollection[i].danhSachISBN[k]) {
                        printf(" - %s\n", sachCollection[j].tenSach);
                        break;
                    }
                }
            }
            printf("-----------------------------\n");
        }
    }
    
    if (coPhieuMuon == 0) {
        printf("Doc gia nay chua muon sach nao!\n");
        return;
    }
    
    // Bước 3: Menu trả sách
    int tiepTucTraSach = 1;
    while (tiepTucTraSach) {
        printf("\n===== MENU TRA SACH =====\n");
        printf("1. Tra mot quyen sach\n");
        printf("2. Thoat\n");
        printf("Chon: ");
        int luaChon;
        scanf_s("%d", &luaChon);
        
        if (luaChon == 2) {
            printf("Thoat khoi chuong trinh tra sach.\n");
            return;
        }
        
        if (luaChon != 1) {
            printf("Lua chon khong hop le!\n");
            continue;
        }
        
        // Nhập ISBN sách cần trả
        int isbn;
        printf("\nNhap ISBN sach can tra: ");
        scanf_s("%d", &isbn);
    
        // Kiểm tra độc giả có mượn sách này không 
        int indexPhieuMuon = -1;
        int indexSachTrongPhieu = -1;
        
        // Tìm phiếu mượn và vị trí sách trong phiếu
        for (int i = 0; i < soLuongPhieuMuon; i++) {
            if (phieuMuonCollection[i].maDocGia == maDocGia) {
                for (int k = 0; k < phieuMuonCollection[i].soLuongSachMuon; k++) {
                    if (phieuMuonCollection[i].danhSachISBN[k] == isbn &&
                        phieuMuonCollection[i].trangThaiTraSach[k] == 0) {
                        indexPhieuMuon = i;
                        indexSachTrongPhieu = k;
                        break;
                    }
                }
                if (indexPhieuMuon != -1) {
                    break;
                }
            }
        }
        
        // Trường hợp không tìm thấy sách cần trả
        if (indexPhieuMuon == -1 || indexSachTrongPhieu == -1) {
            printf("Doc gia nay chua muon sach co ISBN: %d hoac sach da duoc tra roi!\n", isbn);
            printf("Vui long kiem tra lai ISBN!\n");
            return;
        }
        
        // Kiểm tra sách có tồn tại trong thư viện không
        int indexSach = -1;
        for (int i = 0; i < soLuongSach; i++) {
            if (sachCollection[i].isbn == isbn) {
                indexSach = i;
                break;
            }
        }
        
        if (indexSach == -1) {
            printf("Khong tim thay sach co ISBN: %d trong thu vien!\n", isbn);
            return;
        }
        
        // Hiển thị thông tin sách đã chọn
        printf("\n===== THONG TIN SACH DA MUON =====\n");
        printf("ISBN: %d\n", sachCollection[indexSach].isbn);
        printf("Ten sach: %s\n", sachCollection[indexSach].tenSach);
        printf("Tac gia: %s\n", sachCollection[indexSach].tacGia);
        printf("Gia: %d VND\n", sachCollection[indexSach].giaSach);
        printf("Ngay muon: %s\n", phieuMuonCollection[indexPhieuMuon].ngayMuon);
        printf("Ngay tra du kien: %s\n", phieuMuonCollection[indexPhieuMuon].ngayTraDuKien);
        
        // Bước 3: Nhập ngày trả thực tế
        char ngayTraThucTe[20];
        int ngay, thang, nam;
        
        printf("\n===== NHAP NGAY TRA THUC TE =====\n");
        // Nhập năm
        do {
            printf("Nhap nam tra (YYYY): ");
            scanf_s("%d", &nam);
            if (nam < 1900 || nam > 2100) {
                printf("Nam khong hop le! Vui long nhap nam tu 1900 den 2100.\n");
            }
        } while (nam < 1900 || nam > 2100);
        // Nhập tháng
        do {
            printf("Nhap thang tra (1-12): ");
            scanf_s("%d", &thang);
            if (thang < 1 || thang > 12) {
                printf("Thang khong hop le! Vui long nhap thang tu 1 den 12.\n");
            }
        } while (thang < 1 || thang > 12);
        
        // Nhập ngày
        do {
            printf("Nhap ngay tra (1-%d): ", SoNgayTrongThang(thang, nam));
            scanf_s("%d", &ngay);
            if (ngay < 1 || ngay > SoNgayTrongThang(thang, nam)) {
                printf("Ngay khong hop le! Vui long nhap ngay tu 1 den %d.\n", SoNgayTrongThang(thang, nam));
            }
        } while (ngay < 1 || ngay > SoNgayTrongThang(thang, nam));

        
        // Tạo chuỗi ngày trả thực tế
        sprintf_s(ngayTraThucTe, 20, "%04d/%02d/%02d", nam, thang, ngay);
        printf("Ngay tra thuc te: %s\n", ngayTraThucTe);
        
        // Bước 4: Kiểm tra trạng thái trả sách
        printf("\n===== KIEM TRA TRANG THAI TRA SACH =====\n");
        
        // Kiểm tra có trễ hạn không
        int soNgayTre = TinhSoNgayTreHan(phieuMuonCollection[indexPhieuMuon].ngayTraDuKien, ngayTraThucTe);
        int trangThai;
        
        if (soNgayTre > 0) {
            printf("Sach tra TRE HAN %d ngay!\n", soNgayTre);
            printf("Ngay tra du kien: %s\n", phieuMuonCollection[indexPhieuMuon].ngayTraDuKien);
            printf("Ngay tra thuc te: %s\n", ngayTraThucTe);
            trangThai = 1; // Trễ hạn
        } else {
            printf("Sach tra DUNG HAN!\n");
            printf("Ngay tra du kien: %s\n", phieuMuonCollection[indexPhieuMuon].ngayTraDuKien);
            printf("Ngay tra thuc te: %s\n", ngayTraThucTe);
            trangThai = 0; // Bình thường
        }
        
        // Bước 5: Hỏi về tình trạng sách
        int tinhTrangSach;
        printf("\nTinh trang sach khi tra:\n");
        printf("0 - Sach con nguyen ven\n");
        printf("1 - Sach bi mat\n");
        printf("Nhap lua chon: ");
        scanf_s("%d", &tinhTrangSach);
        
        if (tinhTrangSach == 1) {
            trangThai = 2; // Mất sách (ưu tiên cao nhất)
            printf("Sach bi MAT - se ap dung muc phat mat sach!\n");
        }
        
        // Bước 6: Xác nhận thông tin phiếu mượn
        printf("\n===== XAC NHAN PHIEU MUON =====\n");
        printf("Da tim thay phieu muon cua doc gia %d cho sach ISBN %d\n", maDocGia, isbn);
        printf("Ngay muon: %s\n", phieuMuonCollection[indexPhieuMuon].ngayMuon);
        printf("Ngay tra du kien: %s\n", phieuMuonCollection[indexPhieuMuon].ngayTraDuKien);
        printf("Ngay tra thuc te: %s\n", ngayTraThucTe);
        
        // Bước 7: Cập nhật trạng thái phiếu mượn
        printf("\n===== CAP NHAT TRANG THAI PHIEU MUON =====\n");
        switch (trangThai) {
            case 0:
                printf("Trang thai: DA TRA BINH THUONG\n");
                printf("Cap nhat thanh cong!\n");
                break;
            case 1:
                printf("Trang thai: DA TRA TRE HAN\n");
                printf("Cap nhat thanh cong!\n");
                break;
            case 2:
                printf("Trang thai: MAT SACH\n");
                printf("Cap nhat thanh cong!\n");
                break;
            default:
                printf("Trang thai khong hop le!\n");
                return;
        }
        
        // Bước 8: Hiển thị tổng tiền phạt (nếu có)
        int tongTienPhat = 0;
        
        if (trangThai == 1 || trangThai == 2) {
            printf("\n===== TINH TOAN TIEN PHAT =====\n");
            
            if (trangThai == 1) { // Trễ hạn
                printf("Tra tre han:\n");
                int phiTre = TinhPhiTreHan(soNgayTre);
                printf("- So ngay tre han: %d ngay\n", soNgayTre);
                printf("- Phi tre han: %d VND\n", phiTre);
                tongTienPhat = phiTre;
            } else if (trangThai == 2) { // Mất sách
                printf("Mat sach:\n");
                int giaSachTmp = TimGiaSachTheoISBN(isbn);
                int phiMatSach = TinhPhiMatSach(isbn);
                printf("- Gia sach goc: %d VND\n", giaSachTmp);
                printf("- Phi phat mat sach (200%%): %d VND\n", phiMatSach);
                tongTienPhat = phiMatSach;
            }
        }
        
        // Hiển thị tổng kết
        printf("\n===== TONG KET PHIEU TRA SACH =====\n");
        printf("Ma doc gia: %d\n", maDocGia);
        printf("Ten doc gia: %s\n", docGiaCollection[indexDocGia].tenDocGia);
        printf("ISBN sach: %d\n", isbn);
        printf("Ten sach: %s\n", sachCollection[indexSach].tenSach);
        printf("Ngay tra thuc te: %s\n", ngayTraThucTe);
        printf("Trang thai: ");
        switch (trangThai) {
            case 0: printf("DA TRA BINH THUONG\n"); break;
            case 1: printf("DA TRA TRE HAN\n"); break;
            case 2: printf("MAT SACH\n"); break;
        }
        
        // Chỉ hiển thị tiền phạt khi có phạt (trangThai = 1 hoặc 2)
        if (trangThai == 1 || trangThai == 2) {
            printf("TONG TIEN PHAT: %d VND\n", tongTienPhat);
            printf("\n*** DOC GIA CAN THANH TOAN: %d VND ***\n", tongTienPhat);
        }
        
        printf("=====================================\n");
        
        // Cập nhật trạng thái trả sách
        printf("\n===== CAP NHAT TRANG THAI TRA SACH =====\n");
        
        // Đánh dấu sách đã được trả 
        phieuMuonCollection[indexPhieuMuon].trangThaiTraSach[indexSachTrongPhieu] = 1;
        printf("Da danh dau sach ISBN %d da duoc tra.\n", isbn);
        
        // Kiểm tra xem tất cả sách trong phiếu đã trả chưa
        int tatCaSachDaTra = 1;
        for (int k = 0; k < phieuMuonCollection[indexPhieuMuon].soLuongSachMuon; k++) {
            if (phieuMuonCollection[indexPhieuMuon].trangThaiTraSach[k] == 0) {
                tatCaSachDaTra = 0;
                break;
            }
        }
        
        if (tatCaSachDaTra == 1) {
            phieuMuonCollection[indexPhieuMuon].trangThaiPhieuMuon = 1; // Đánh dấu phiếu mượn đã hoàn thành
            printf("Tat ca sach trong phieu muon da duoc tra. Phieu muon se duoc danh dau hoan thanh.\n");
        } else {
            int soSachChuaTra = 0;
            for (int k = 0; k < phieuMuonCollection[indexPhieuMuon].soLuongSachMuon; k++) {
                if (phieuMuonCollection[indexPhieuMuon].trangThaiTraSach[k] == 0) {
                    soSachChuaTra++;
                }
            }
            printf("Con %d quyen sach chua tra trong phieu muon nay.\n", soSachChuaTra);
        }

        SaveLoansToFile();
        
        // Hỏi có muốn tiếp tục trả sách khác không
        printf("\nBan co muon tra sach khac khong?\n");
        printf("1 - Co, tiep tuc tra sach\n");
        printf("2 - Khong, thoat\n");
        printf("Chon: ");
        int tiepTuc;
        scanf_s("%d", &tiepTuc);
        
        if (tiepTuc == 2) {
            tiepTucTraSach = 0;
            printf("Cam on ban da su dung dich vu tra sach!\n");
        }
        // Nếu chọn 1, vòng lặp while sẽ tiếp tục
    }
}

