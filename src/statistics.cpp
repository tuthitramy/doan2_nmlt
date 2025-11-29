#include "../include/library.h"
#include <time.h>

// ======== FUNCTIONS THỐNG KÊ THÔNG TIN========

// Thống kê số lượng sách trong thư viện
void ThongKeSoLuongSachTrongThuVien() {
    printf("\n===== THONG KE SO LUONG SACH TRONG THU VIEN =====\n");
    
    if (soLuongSach == 0) {
        printf("Thu vien hien tai chua co sach nao.\n");
        return;
    }
    
    // Tính tổng số lượng sách (tổng của tất cả số lượng từng loại sách)
    int tongSoLuongSach = 0;
    for (int i = 0; i < soLuongSach; i++) {
        tongSoLuongSach += sachCollection[i].soLuongQuyen;
    }
    
    printf("Tong so quyen sach trong thu vien: %d quyen\n", tongSoLuongSach);
    printf("Tong so loai sach khac nhau: %d loai\n", soLuongSach);
    
    // Hiển thị thông tin tất cả các sách
    printf("\n----- THONG TIN TAT CA CAC SACH -----\n");
    printf("%-6s | %-30s | %-20s | %-20s | %-10s\n", 
           "ISBN", "Ten sach", "Tac gia", "The loai", "So luong");
    printf("----------------------------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < soLuongSach; i++) {
        printf("%-6d | %-30s | %-20s | %-20s | %-10d\n",
            sachCollection[i].isbn,
            sachCollection[i].tenSach,
            sachCollection[i].tacGia,
            sachCollection[i].theLoai,
            sachCollection[i].soLuongQuyen);
    }
    
    printf("\n==========================================================================\n");
}

// Thống kê số lượng sách theo thể loại
void ThongKeSoLuongSachTheoTheLoai() {
    printf("\n===== THONG KE SO LUONG SACH THEO THE LOAI =====\n");
    
    if (soLuongSach == 0) {
        printf("Thu vien hien tai chua co sach nao.\n");
        return;
    }
    
    // Bước 1: Tìm tất cả các thể loại khác nhau (không trùng lặp)
    // Mảng để lưu danh sách thể loại
    char danhSachTheLoai[100][MAX_STRING_LENGTH];
    int soLuongTheLoai = 0;
    
    // Duyệt qua tất cả sách để tìm thể loại
    for (int i = 0; i < soLuongSach; i++) {
        // Kiểm tra xem thể loại này đã có trong danh sách chưa
        int timThay = 0; // 0 = chưa tìm thấy, 1 = đã tìm thấy
        for (int j = 0; j < soLuongTheLoai; j++) {
            if (strcmp(sachCollection[i].theLoai, danhSachTheLoai[j]) == 0) {
                timThay = 1; // Đã có thể loại này rồi
                break;
            }
        }
        // Nếu chưa có thì thêm vào danh sách
        if (timThay == 0) {
            strcpy_s(danhSachTheLoai[soLuongTheLoai], MAX_STRING_LENGTH, sachCollection[i].theLoai);
            soLuongTheLoai++;
        }
    }
    
    printf("So luong the loai sach: %d the loai\n\n", soLuongTheLoai);
    
    // Bước 2: Với mỗi thể loại, đếm và hiển thị sách
    for (int i = 0; i < soLuongTheLoai; i++) {
        // Đếm tổng số quyển sách trong thể loại này
        int soLuongSachTrongTheLoai = 0;
        for (int j = 0; j < soLuongSach; j++) {
            if (strcmp(sachCollection[j].theLoai, danhSachTheLoai[i]) == 0) {
                soLuongSachTrongTheLoai += sachCollection[j].soLuongQuyen;
            }
        }
        
        // Hiển thị thông tin thể loại
        printf("----- THE LOAI: %s -----\n", danhSachTheLoai[i]);
        printf("So luong sach cua the loai nay: %d quyen\n", soLuongSachTrongTheLoai);
        printf("\nDanh sach sach:\n");
        printf("%-6s | %-30s | %-10s\n", "ISBN", "Ten sach", "So luong");
        printf("--------------------------------------------------------\n");
        
        // Hiển thị từng sách trong thể loại này
        for (int j = 0; j < soLuongSach; j++) {
            if (strcmp(sachCollection[j].theLoai, danhSachTheLoai[i]) == 0) {
                printf("%-6d | %-30s | %-10d\n",
                    sachCollection[j].isbn,
                    sachCollection[j].tenSach,
                    sachCollection[j].soLuongQuyen);
            }
        }
        
        printf("\n");
    }
    
    printf("==========================================================================\n");
}

// Thống kê danh sách độc giả bị trễ hạn
void ThongKeDocGiaTreHan() {
    printf("\n===== THONG KE DOC GIA TRA SACH TRE HAN =====\n");
    
    if (soLuongPhieuMuon == 0) {
        printf("Khong co phieu muon nao trong he thong.\n");
        return;
    }
    
    // Lấy ngày hiện tại từ hệ thống
    char ngayHienTai[20];
    LayNgayHienTai(ngayHienTai);
    
    printf("Ngay hien tai: %s\n", ngayHienTai);
    printf("Danh sach doc gia tra sach tre han:\n");
    printf("--------------------------------------------------------------------------------------------------------\n");
    printf("%-4s | %-4s | %-22s | %-12s | %-12s | %-15s | %-15s\n", 
        "STT", "ID", "Ho ten", "Ngay muon", "Ngay tra DK", "So ngay tre", "So sach tre");
    printf("--------------------------------------------------------------------------------------------------------\n");
    
    // Biến để đếm tổng
    int soPhieuTreHan = 0;
    int tongSoNgayTre = 0;
    int tongSoSachTre = 0;
    
    // Duyệt qua tất cả phiếu mượn
    for (int i = 0; i < soLuongPhieuMuon; i++) {
        // Kiểm tra xem ngày hiện tại có quá ngày trả dự kiến không
        // SoSanhNgay trả về > 0 nghĩa là ngayHienTai > ngayTraDuKien (đã quá hạn)
        if (SoSanhNgay(ngayHienTai, phieuMuonCollection[i].ngayTraDuKien) > 0) {
            // Đếm số sách chưa trả trong phiếu mượn này
            int soSachChuaTra = 0;
            for (int k = 0; k < phieuMuonCollection[i].soLuongSachMuon; k++) {
                if (phieuMuonCollection[i].trangThaiTraSach[k] == 0) { // 0 = chưa trả
                    soSachChuaTra++;
                }
            }

            // Chỉ hiển thị nếu còn sách chưa trả
            if (soSachChuaTra > 0) {
                // Tính số ngày trễ hạn
                int soNgayTre = TinhSoNgayTreHan(phieuMuonCollection[i].ngayTraDuKien, ngayHienTai);

                // Tìm tên độc giả theo mã độc giả
                char tenDocGiaHienTai[MAX_STRING_LENGTH] = "Khong tim thay";
                int readerIndex = TimIndexDocGiaTheoID(phieuMuonCollection[i].maDocGia);
                if (readerIndex != -1) {
                    strcpy_s(tenDocGiaHienTai, MAX_STRING_LENGTH, docGiaCollection[readerIndex].tenDocGia);
                }

                // Hiển thị thông tin phiếu mượn trễ hạn
                printf("%-4d | %-4d | %-22s | %-12s | %-12s | %-15d | %-15d\n",
                    soPhieuTreHan + 1,
                    phieuMuonCollection[i].maDocGia,
                    tenDocGiaHienTai,
                    phieuMuonCollection[i].ngayMuon,
                    phieuMuonCollection[i].ngayTraDuKien,
                    soNgayTre,
                    soSachChuaTra);

                // Cộng dồn vào tổng
                soPhieuTreHan++;
                tongSoNgayTre += soNgayTre;
                tongSoSachTre += soSachChuaTra;
            }
        }
    }
    
    printf("--------------------------------------------------------------------------------------------------------\n");
    printf("Tong so phieu muon tre han: %d phieu\n", soPhieuTreHan);
    printf("Tong so sach chua tra: %d quyen\n", tongSoSachTre);
    
    if (soPhieuTreHan == 0) {
        printf("Khong co doc gia nao tra sach tre han!\n");
    }
    
    printf("\n==========================================================================\n");
}
//Thống kê số lượng độc giả
void ThongKeTongSoDocGia() {
    printf("\n===== THONG KE TONG SO DOC GIA =====\n");

    if (soLuongDocGia == 0) {
        printf("Hien tai khong co doc gia nao\n");
        return;
    }
    else {
        printf("Tong so doc gia dang ki trong thu vien: %d Member\n", soLuongDocGia);
        printf("\n----- THONG TIN CHI TIET TUNG DOC GIA -----\n");
        // Hiển thị chi tiết độc giả
        printf("%-4s | %-22s | %-10s | %-15s | %-15s\n",
            "ID", "Ho ten", "Gioi tinh", "Ngay lap the", "Ngay het han");
        printf("--------------------------------------------------------------------------------------------\n");

        for (int i = 0; i < soLuongDocGia; i++) {
            printf("%-4d | %-22s | %-10s | %-15s | %-15s\n",
                docGiaCollection[i].id,
                docGiaCollection[i].tenDocGia,
                docGiaCollection[i].gioiTinh,
                docGiaCollection[i].ngayLapThe,
                docGiaCollection[i].ngayHetHan);
        }
    }
}
//Thống kê số độc giả theo giới tính.
void ThongKeSoDocGiaTheoGioiTinh() {
    printf("\n===== THONG KE TONG SO DOC GIA THEO GIOI TINH =====\n");

    if (soLuongDocGia == 0) {
        printf("Hien tai khong co doc gia nao\n");
        return;
    }
    
    // Tính tổng số lượng độc giả theo giới tính
    int tongSoLuongDocGiaNam = 0;
    int tongSoLuongDocGiaNu = 0;
    int tongSoLuongDocGiaGioiTinhKhac = 0;
    
    for (int i = 0; i < soLuongDocGia; i++) {
        if (strcmp(docGiaCollection[i].gioiTinh, "Nam") == 0) {
            tongSoLuongDocGiaNam++;
        }
        else if (strcmp(docGiaCollection[i].gioiTinh, "Nu") == 0) {
            tongSoLuongDocGiaNu++;
        }
        else {
            tongSoLuongDocGiaGioiTinhKhac++;
        }
    }
    
    // Hiển thị tổng số lượng theo giới tính
    printf("Tong so luong doc gia Nam trong thu vien: %d Member\n", tongSoLuongDocGiaNam);
    printf("Tong so luong doc gia Nu trong thu vien: %d Member\n", tongSoLuongDocGiaNu);
    printf("Tong so luong doc gia Gioi Tinh Khac trong thu vien: %d Member\n", tongSoLuongDocGiaGioiTinhKhac);
    
    // Hiển thị chi tiết độc giả NAM
    if (tongSoLuongDocGiaNam > 0) {
        printf("\n----- DANH SACH DOC GIA NAM -----\n");
        printf("%-4s | %-22s | %-15s | %-15s\n",
            "ID", "Ho ten", "Ngay lap the", "Ngay het han");
        printf("--------------------------------------------------------------------------------------------\n");
        
        for (int i = 0; i < soLuongDocGia; i++) {
            if (strcmp(docGiaCollection[i].gioiTinh, "Nam") == 0) {
                printf("%-4d | %-22s | %-15s | %-15s\n",
                    docGiaCollection[i].id,
                    docGiaCollection[i].tenDocGia,
                    docGiaCollection[i].ngayLapThe,
                    docGiaCollection[i].ngayHetHan);
            }
        }
    }
    
    // Hiển thị chi tiết độc giả NỮ
    if (tongSoLuongDocGiaNu > 0) {
        printf("\n----- DANH SACH DOC GIA NU -----\n");
        printf("%-4s | %-22s | %-15s | %-15s\n",
            "ID", "Ho ten", "Ngay lap the", "Ngay het han");
        printf("--------------------------------------------------------------------------------------------\n");
        
        for (int i = 0; i < soLuongDocGia; i++) {
            if (strcmp(docGiaCollection[i].gioiTinh, "Nu") == 0) {
                printf("%-4d | %-22s | %-15s | %-15s\n",
                    docGiaCollection[i].id,
                    docGiaCollection[i].tenDocGia,
                    docGiaCollection[i].ngayLapThe,
                    docGiaCollection[i].ngayHetHan);
            }
        }
    }
    
    // Hiển thị chi tiết độc giả GIỚI TÍNH KHÁC
    if (tongSoLuongDocGiaGioiTinhKhac > 0) {
        printf("\n----- DANH SACH DOC GIA GIOI TINH KHAC -----\n");
        printf("%-4s | %-22s | %-15s | %-15s\n",
            "ID", "Ho ten", "Ngay lap the", "Ngay het han");
        printf("--------------------------------------------------------------------------------------------\n");
        
        for (int i = 0; i < soLuongDocGia; i++) {
            if (strcmp(docGiaCollection[i].gioiTinh, "Nam") != 0 && strcmp(docGiaCollection[i].gioiTinh, "Nu") != 0) {
                printf("%-4d | %-22s | %-15s | %-15s\n",
                    docGiaCollection[i].id,
                    docGiaCollection[i].tenDocGia,
                    docGiaCollection[i].ngayLapThe,
                    docGiaCollection[i].ngayHetHan);
            }
        }
    }
    
    printf("\n===============================================\n");
}
//Thống kê số sách đang được mượn.
void ThongKeSoSachDangDuocMuon() {
    printf("\n===== THONG KE SO SACH DANG DUOC MUON =====\n");
    
    if (soLuongPhieuMuon == 0) {
        printf("Hien tai khong co sach nao dang duoc muon.\n");
        return;
    }
    
    // Bước 1: Đếm tổng số sách đang được mượn (chỉ đếm sách chưa trả)
    int tongSoSachDangMuon = 0;
    for (int i = 0; i < soLuongPhieuMuon; i++) {
        for (int k = 0; k < phieuMuonCollection[i].soLuongSachMuon; k++) {
            if (phieuMuonCollection[i].trangThaiTraSach[k] == 0) { // 0 = chưa trả
                tongSoSachDangMuon++;
            }
        }
    }
    
    printf("Tong so phieu muon: %d phieu\n", soLuongPhieuMuon);
    printf("Tong so quyen sach dang duoc muon (chua tra): %d quyen\n", tongSoSachDangMuon);
    
    // Bước 2: Hiển thị chi tiết từng sách đang mượn
    printf("\n----- CHI TIET SACH DANG MUON -----\n");
    printf("%-4s | %-4s | %-22s | %-6s | %-30s | %-20s | %-12s | %-12s\n",
        "STT", "ID", "Ten doc gia", "ISBN", "Ten sach", "Tac gia", "Ngay muon", "Ngay tra DK");
    printf("--------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    
    int sttSach = 1; // Số thứ tự để đếm
    // Duyệt qua tất cả phiếu mượn
    for (int i = 0; i < soLuongPhieuMuon; i++) {
        // Tìm tên độc giả theo mã độc giả
        char tenDocGiaHienTai[MAX_STRING_LENGTH] = "Khong tim thay";
        int readerIndex = TimIndexDocGiaTheoID(phieuMuonCollection[i].maDocGia);
        if (readerIndex != -1) {
            strcpy_s(tenDocGiaHienTai, MAX_STRING_LENGTH, docGiaCollection[readerIndex].tenDocGia);
        }

        // Duyệt qua từng sách trong phiếu mượn
        for (int k = 0; k < phieuMuonCollection[i].soLuongSachMuon; k++) {
            // Chỉ hiển thị sách chưa trả
            if (phieuMuonCollection[i].trangThaiTraSach[k] == 0) {
                // Tìm tên sách và tác giả theo ISBN
                char tenSachHienTai[MAX_STRING_LENGTH] = "Khong tim thay";
                char tacGiaHienTai[MAX_STRING_LENGTH] = "Khong tim thay";
                for (int j = 0; j < soLuongSach; j++) {
                    if (sachCollection[j].isbn == phieuMuonCollection[i].danhSachISBN[k]) {
                        strcpy_s(tenSachHienTai, MAX_STRING_LENGTH, sachCollection[j].tenSach);
                        strcpy_s(tacGiaHienTai, MAX_STRING_LENGTH, sachCollection[j].tacGia);
                        break; // Đã tìm thấy, không cần tìm nữa
                    }
                }

                // Hiển thị thông tin sách đang mượn
                printf("%-4d | %-4d | %-22s | %-6d | %-30s | %-20s | %-12s | %-12s\n",
                    sttSach++,
                    phieuMuonCollection[i].maDocGia,
                    tenDocGiaHienTai,
                    phieuMuonCollection[i].danhSachISBN[k],
                    tenSachHienTai,
                    tacGiaHienTai,
                    phieuMuonCollection[i].ngayMuon,
                    phieuMuonCollection[i].ngayTraDuKien);
            }
        }
    }
    
    printf("\n===============================================\n");
}

