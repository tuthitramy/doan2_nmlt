#include "../include/library.h"
#include <time.h>

// ======== GLOBAL DATA ========
struct Reader docGiaCollection[MAX_READERS];
int soLuongDocGia = 0;

// ======== HELPER FUNCTIONS ========
void tinhNgayHetHan(char ngayLap[], char ngayHet[]) {
    int nam, thang, ngay;

    //chuỗi "ngayLap" có dạng "YYYY/MM/DD"
    if (sscanf_s(ngayLap, "%d/%d/%d", &nam, &thang, &ngay) == 3) {
        nam += 4;
        //sprintf_s() là hàm "ghi chuỗi có định dạng" vào biến ký tự khác
        sprintf_s(ngayHet, 20, "%04d/%02d/%02d", nam, thang, ngay);
    } else {
        strcpy_s(ngayHet, 20, "0000/00/00");
        printf("Ham bi loi, khong the tinh duoc ngay het han");
    }
}
void LayNgayHienTai(char ngayHienTai[]) {
    time_t t = time(NULL);
    strftime(ngayHienTai, 20, "%Y/%m/%d", localtime(&t));
}

// ======== INPUT DATA FUNCTIONS ========
void NhapTenDocGia(char* ten) {
    printf("===== Nhap ho ten: ");
    scanf_s(" %[^\n]", ten, MAX_STRING_LENGTH);
}

//Kiem tra nam nhuan de check xem thang 2 co 28 hay 29 ngay
//Validate cho ham SoNgayTrongThang
int LaNamNhuan(int nam) {
    return ((nam % 400 == 0) || (nam % 4 == 0 && nam % 100 != 0));
}

//Kiem tra tinh hop le so ngay cua tung thang
//Validate gia tri ngay cua ham NhapNgayThangNamSinh, NhapNgayLapThe
int SoNgayTrongThang(int thang, int nam) {
    switch (thang) {
    case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        return 31;
    case 4: case 6: case 9: case 11:
        return 30;
    case 2:
        if (LaNamNhuan(nam)) { return 29; }
        else { return 28; }
    default:
        return 0; // tháng không hợp lệ
    }
}

void NhapNgayThangNamSinh(char* birthday) {
    int ngay_sinh, thang_sinh, nam_sinh;
    int valid = 0;

    while (!valid) {
        printf("===== Nhap ngay sinh: ");
        scanf_s("%d", &ngay_sinh);
        printf("===== Nhap thang sinh: ");
        scanf_s("%d", &thang_sinh);
        printf("===== Nhap nam sinh: ");
        scanf_s("%d", &nam_sinh);

        //Kiem tra so ngay cua thang da nhap bang cach call function SoNgayTrongThang voi param thang_sinh, nam_sinh
        int max_ngay = SoNgayTrongThang(thang_sinh, nam_sinh);

        if (thang_sinh < 1 || thang_sinh > 12) {
            printf("Thang khong hop le! Vui long nhap lai.\n");
            continue;
        }
        if (ngay_sinh < 1 || ngay_sinh > max_ngay) {
            printf("Ngay khong hop le! Thang %d chi co %d ngay. Vui long nhap lai.\n", thang_sinh, max_ngay);
            continue;
        }
        if (nam_sinh < 1900) {
            printf("Nam sinh qua cu! Vui long nhap lai.\n");
            continue;
        }

        valid = 1;
    }

    // Format và lưu ngày sinh theo định dạng YYYY/MM/DD
    sprintf_s(birthday, 20, "%04d/%02d/%02d", nam_sinh, thang_sinh, ngay_sinh);
    printf("Ngay sinh hop le: %s\n", birthday);
}

void NhapGioiTinh(char* gioiTinh) {
    int choice;
    int valid_flag = 0;

    while (!valid_flag) {
        printf("===== Nhap gioi tinh:\n");
        printf("1. Nam\n");
        printf("2. Nu\n");
        printf("3. Khac\n");
        printf("Lua chon cua ban: ");
        scanf_s("%d", &choice);

        switch (choice) {
        case 1:
            strcpy_s(gioiTinh, 10, "Nam");
            valid_flag = 1;
            printf("Gioi tinh: Nam\n");
            break;
        case 2:
            strcpy_s(gioiTinh, 10, "Nu");
            valid_flag = 1;
            printf("Gioi tinh: Nu\n");
            break;
        case 3:
            strcpy_s(gioiTinh, 10, "Khac");
            valid_flag = 1;
            printf("Gioi tinh: Khac \n");
            break;
        default:
            printf("Lua chon khong hop le. Vui long chon 1 hoac 2 hoac 3.\n");
            break;
        }
    }
}
//CMND là kiểu long long để lưu trữ số lớn từ 10 chữ số trở lên
void NhapCMND(long long* soCMND) {
    printf("===== Nhap CMND: ");
    scanf_s(" %lld", soCMND);
}

void NhapEmail(char* mail) {
    printf("==== Nhap Email: ");
    scanf_s(" %[^\n]", mail, MAX_STRING_LENGTH);
}

void NhapDiaChi(char* diachi) {
    printf("===== Nhap dia chi: ");
    scanf_s(" %[^\n]", diachi, MAX_STRING_LENGTH);
}

void NhapNgayLapThe(char* ngayLap) {
    printf("===== Nhap ngay thanh lap the (dd/mm/yyyy):\n ");
    int ngay_tao_the, thang_tao_the, nam_tao_the;
    int valid = 0;
    while (!valid) {
        printf("===== Nhap ngay tao the: ");
        scanf_s("%d", &ngay_tao_the);
        printf("===== Nhap thang tao the: ");
        scanf_s("%d", &thang_tao_the);
        printf("===== Nhap nam tao the: ");
        scanf_s("%d", &nam_tao_the);

        int max_ngay = SoNgayTrongThang(thang_tao_the, nam_tao_the);

        if (thang_tao_the < 1 || thang_tao_the > 12) {
            printf("Thang khong hop le! Vui long nhap lai.\n");
            continue;
        }
        if (ngay_tao_the < 1 || ngay_tao_the > max_ngay) {
            printf("Ngay khong hop le! Thang %d chi co %d ngay. Vui long nhap lai.\n", thang_tao_the, max_ngay);
            continue;
        }
        if (nam_tao_the < 2000) {
            printf("Nam da nhap khong ho tro! Vui long nhap lai.\n");
            continue;
        }

        valid = 1;
    }

    // Format và lưu thoi gian tao the theo định dạng YYYY/MM/DD
    sprintf_s(ngayLap, 20, "%04d/%02d/%02d", nam_tao_the, thang_tao_the, ngay_tao_the);
    printf("Ngay tao the hop le: %s\n", ngayLap);
}

// ======== FUNCTIONS QUẢN LÍ ĐỘC GIẢ========
void ThemDocGiaMoi() {
    if (soLuongDocGia >= MAX_READERS) {
        printf("Danh sach doc gia da day!\n");
        return;
    }

    int index = soLuongDocGia;
    docGiaCollection[index].id = index + 1;

    printf("\n===== THEM MOI DOC GIA =====\n");
    NhapTenDocGia(docGiaCollection[index].tenDocGia);
    NhapNgayThangNamSinh(docGiaCollection[index].ngayThangNamSinh);
    NhapGioiTinh(docGiaCollection[index].gioiTinh);
    NhapCMND(&docGiaCollection[index].cmnd);
    NhapEmail(docGiaCollection[index].email);
    NhapDiaChi(docGiaCollection[index].diaChi);
    NhapNgayLapThe(docGiaCollection[index].ngayLapThe);
    tinhNgayHetHan(docGiaCollection[index].ngayLapThe, docGiaCollection[index].ngayHetHan);

    soLuongDocGia++;

    SaveReadersToFile();
    printf("\nThem doc gia thanh cong!\n");
    printf("Ngay het han the: %s\n", docGiaCollection[index].ngayHetHan);
}

void HienThiDanhSachDocGia() {
    printf("\n===== DANH SACH DOC GIA =====\n");
    if (soLuongDocGia == 0) {
        printf("Khong co doc gia nao trong thu vien.\n");
        return;
    }

    printf("%-4s | %-22s | %-15s | %-10s | %-15s | %-12s | %-12s | %-28s | %-20s\n",
        "ID", "Ho ten", "Ngay sinh", "Gioi tinh", "CMND",
        "Lap the", "Ngay het han", "Email", "Dia chi");
    printf("------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < soLuongDocGia; i++) {
        printf("%-4d | %-22s | %-15s | %-10s | %-15lld | %-12s | %-12s | %-28s | %-20s\n",
            docGiaCollection[i].id,
            docGiaCollection[i].tenDocGia,
            docGiaCollection[i].ngayThangNamSinh,
            docGiaCollection[i].gioiTinh,
            docGiaCollection[i].cmnd,
            docGiaCollection[i].ngayLapThe,
            docGiaCollection[i].ngayHetHan,
            docGiaCollection[i].email,
            docGiaCollection[i].diaChi);
    }
}

void ChinhSuaDocGiaTheoID() {
    if (soLuongDocGia == 0) {
        printf("Khong co doc gia nao trong thu vien.\n");
        return;
    }

    int idCanSua;
    printf("\n===== CHINH SUA THONG TIN DOC GIA =====\n");
    printf("Nhap ID doc gia can chinh sua: ");
    scanf_s("%d", &idCanSua);

    int index = TimIndexDocGiaTheoID(idCanSua);

    if (index == -1) {
        printf("Khong tim thay doc gia co ID: %d\n", idCanSua);
        return;
    }

    printf("\nThong tin hien tai cua doc gia ID %d:\n", idCanSua);
    printf("Ho ten: %s\n", docGiaCollection[index].tenDocGia);
    printf("Ngay sinh: %s\n", docGiaCollection[index].ngayThangNamSinh);
    printf("Gioi tinh: %s\n", docGiaCollection[index].gioiTinh);
    printf("CMND: %lld\n", docGiaCollection[index].cmnd);
    printf("Email: %s\n", docGiaCollection[index].email);
    printf("Dia chi: %s\n", docGiaCollection[index].diaChi);
    printf("Ngay lap the: %s\n", docGiaCollection[index].ngayLapThe);
    printf("Ngay het han: %s\n", docGiaCollection[index].ngayHetHan);

    // Menu chọn thông tin cần sửa
    int chon;
    do {
        printf("\n----- CHON THONG TIN CAN SUA -----");
        printf("\n1. Ho ten");
        printf("\n2. Ngay sinh");
        printf("\n3. Gioi tinh");
        printf("\n4. CMND");
        printf("\n5. Email");
        printf("\n6. Dia chi");
        printf("\n7. Ngay lap the");
        printf("\n0. Hoan thanh chinh sua");
        printf("\n----------------------------------");
        printf("\nChon: ");
        scanf_s("%d", &chon);

        switch (chon) {
        case 1:
            printf("Nhap ho ten moi: ");
            NhapTenDocGia(docGiaCollection[index].tenDocGia);
            break;
        case 2:
            printf("Nhap ngay sinh moi: ");
            NhapNgayThangNamSinh(docGiaCollection[index].ngayThangNamSinh);
            break;
        case 3:
            printf("Nhap gioi tinh moi: ");
            NhapGioiTinh(docGiaCollection[index].gioiTinh);
            break;
        case 4:
            printf("Nhap CMND moi: ");
            NhapCMND(&docGiaCollection[index].cmnd);
            break;
        case 5:
            printf("Nhap email moi: ");
            NhapEmail(docGiaCollection[index].email);
            break;
        case 6:
            printf("Nhap dia chi moi: ");
            NhapDiaChi(docGiaCollection[index].diaChi);
            break;
        case 7:
            printf("Nhap ngay lap the moi: ");
            NhapNgayLapThe(docGiaCollection[index].ngayLapThe);
            tinhNgayHetHan(docGiaCollection[index].ngayLapThe, docGiaCollection[index].ngayHetHan);
            break;
        case 0:
            printf("Chinh sua hoan thanh!\n");
            break;
        default:
            printf("Lua chon khong hop le!\n");
        }
    } while (chon != 0);
    SaveReadersToFile();
}

void XoaDocGia() {
    if (soLuongDocGia == 0) {
        printf("Khong co doc gia nao trong thu vien.\n");
        return;
    }

    int idCanXoa;
    printf("\n===== XOA DOC GIA =====\n");
    printf("Nhap ID doc gia can xoa: ");
    scanf_s("%d", &idCanXoa);

    int index = TimIndexDocGiaTheoID(idCanXoa);

    if (index == -1) {
        printf("Khong tim thay doc gia co ID: %d\n", idCanXoa);
        return;
    }

    // Kiểm tra xem độc giả có sách đang mượn (chưa trả) không
    int coSachChuaTra = 0;
    int tongSoSachChuaTra = 0;
    
    for (int i = 0; i < soLuongPhieuMuon; i++) {
        if (phieuMuonCollection[i].maDocGia == idCanXoa) {
            // Kiểm tra từng sách trong phiếu mượn
            for (int k = 0; k < phieuMuonCollection[i].soLuongSachMuon; k++) {
                if (phieuMuonCollection[i].trangThaiTraSach[k] == 0) { // Sách chưa trả
                    coSachChuaTra = 1;
                    tongSoSachChuaTra++;
                }
            }
        }
    }
    
    // Nếu có sách chưa trả, không cho phép xóa
    if (coSachChuaTra) {
        printf("\n===== KHONG THE XOA DOC GIA =====\n");
        printf("Doc gia co ID %d dang co %d quyen sach chua tra!\n", idCanXoa, tongSoSachChuaTra);
        printf("Vui long tra het sach truoc khi xoa doc gia.\n");
        printf("=====================================\n");
        return;
    }
    
    // Hiển thị thông tin độc giả sẽ bị xóa
    printf("\nThong tin doc gia se bi xoa:\n");
    printf("ID: %d\n", docGiaCollection[index].id);
    printf("Ho ten: %s\n", docGiaCollection[index].tenDocGia);
    printf("CMND: %lld\n", docGiaCollection[index].cmnd);
    printf("(Doc gia nay da tra het sach hoac chua muon sach nao)\n");

    // Xác nhận xóa
    int xacNhan;
    printf("\nBan co chac chan muon xoa doc gia nay? (1: Co, 0: Khong): ");
    scanf_s("%d", &xacNhan);

    if (xacNhan == 1) {
        // Dịch chuyển các phần tử lên để lấp chỗ trống
        for (int i = index; i < soLuongDocGia - 1; i++) {
            docGiaCollection[i] = docGiaCollection[i + 1];
        }
        soLuongDocGia--;
        
        // Cập nhật lại ID để đảm bảo tính liên tục (ID bắt đầu từ 1)
        for (int i = 0; i < soLuongDocGia; i++) {
            docGiaCollection[i].id = i + 1;
        }
        
        printf("Xoa doc gia thanh cong!\n");
        SaveReadersToFile();
    } else {
        printf("Huy bo viec xoa doc gia.\n");
    }
}

void TimKiemDocGiaTheoCMND() {
    if (soLuongDocGia == 0) {
        printf("Khong co doc gia nao trong thu vien.\n");
        return;
    }

    long long cmndCanTim;
    printf("\n===== TIM KIEM DOC GIA THEO CMND =====\n");
    printf("Nhap CMND can tim: ");
    scanf_s("%lld", &cmndCanTim);

    int timThay = 0;
    for (int i = 0; i < soLuongDocGia; i++) {
        if (docGiaCollection[i].cmnd == cmndCanTim) {
            if (timThay == 0) {
                printf("\nKet qua tim kiem:\n");
                printf("%-4s %-22s %-15s %-10s %-15s %-12s %-12s %-28s %-20s\n",
                    "ID", "Ho ten", "Ngay sinh", "Gioi tinh", "CMND", "Lap the", "Ngay het han", "Email", "Dia chi");
                printf("-------------------------------------------------------------------------------------------------------------------------------\n");
            }
            printf("%-4d %-22s %-15s %-10s %-15lld %-12s %-12s %-28s %-20s\n",
                docGiaCollection[i].id,
                docGiaCollection[i].tenDocGia,
                docGiaCollection[i].ngayThangNamSinh,
                docGiaCollection[i].gioiTinh,
                docGiaCollection[i].cmnd,
                docGiaCollection[i].ngayLapThe,
                docGiaCollection[i].ngayHetHan,
                docGiaCollection[i].email,
                docGiaCollection[i].diaChi);
            timThay = 1;
        }
    }

    if (timThay == 0) {
        printf("Khong tim thay doc gia co CMND: %lld\n", cmndCanTim);
    }
}

void TimKiemDocGiaTheoTen() {
    if (soLuongDocGia == 0) {
        printf("Khong co doc gia nao trong thu vien.\n");
        return;
    }

    char tenCanTim[MAX_STRING_LENGTH];
    printf("\n===== TIM KIEM DOC GIA THEO TEN =====\n");
    printf("Nhap ten doc gia can tim: ");
    scanf_s(" %[^\n]", tenCanTim, MAX_STRING_LENGTH);

    int timThay = 0;
    for (int i = 0; i < soLuongDocGia; i++) {
        if (strcmp(tenCanTim, docGiaCollection[i].tenDocGia) == 0) {
            //Nếu là lần đầu tiên tìm thấy kết quả thì hiển thị header
            if (timThay == 0) {
                printf("\nKet qua tim kiem:\n");
                printf("%-4s | %-22s | %-15s | %-10s | %-15s | %-12s | %-20s | %-28s | %-20s\n",
                    "ID", "Ho ten", "Ngay sinh", "Gioi tinh", "CMND",
                    "Lap the", "Ngay het han", "Email", "Dia chi");
                printf("------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
            }

            printf("%-4d | %-22s | %-15s | %-10s | %-15lld | %-12s | %-20s | %-28s | %-20s\n",
                docGiaCollection[i].id,
                docGiaCollection[i].tenDocGia,
                docGiaCollection[i].ngayThangNamSinh,
                docGiaCollection[i].gioiTinh,
                docGiaCollection[i].cmnd,
                docGiaCollection[i].ngayLapThe,
                docGiaCollection[i].ngayHetHan,
                docGiaCollection[i].email,
                docGiaCollection[i].diaChi);
            timThay = 1;
        }
    }
    //Nếu không tìm thấy kết quả thì hiển thị thông báo
    if (timThay == 0) {
        printf("Khong tim thay doc gia co ten chua: %s\n", tenCanTim);
    }
}
int SoSanhNgay(char ngay1[], char ngay2[]) {
    int y1, m1, d1, y2, m2, d2;

    // Tách năm, tháng, ngày từ chuỗi "yyyy/mm/dd"
    sscanf(ngay1, "%d/%d/%d", &y1, &m1, &d1);
    sscanf(ngay2, "%d/%d/%d", &y2, &m2, &d2);

    // So sánh năm
    if (y1 > y2) {
        return 1;   // ngày 1 nằm sau ngày 2
    }
    else if (y1 < y2) {
        return -1;  // ngày 1 nằm trước ngày 2
    }

    // Nếu năm bằng nhau thì so sánh tháng
    if (m1 > m2) {
        return 1;
    }
    else if (m1 < m2) {
        return -1;
    }

    // Nếu tháng cũng bằng nhau thì so sánh ngày
    if (d1 > d2) {
        return 1;
    }
    else if (d1 < d2) {
        return -1;
    }

    // Nếu năm, tháng, ngày đều bằng nhau
    return 0;
}
// Kiểm tra thẻ còn hạn không
bool TheConHan(char ngayHetHan[], char ngayHienTai[]) {
    if (SoSanhNgay(ngayHetHan, ngayHienTai) >= 0)
        return 1; // còn hạn
    else
        return 0; // hết hạn
}
int TimIndexDocGiaTheoID(int id) {
    for (int i = 0; i < soLuongDocGia; i++) {
        if (docGiaCollection[i].id == id)
            return i; // trả về vị trí của độc giả trong mảng
    }
    return -1; // không tìm thấy
}



