#include "../include/library.h"
#include <direct.h>

// Hàm xóa ký tự xuống dòng ở cuối chuỗi
static void TrimNewline(char* line) {
    int len = (int)strlen(line);
    // Xóa từ cuối chuỗi lên, nếu gặp \n hoặc \r thì xóa
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        line[len - 1] = '\0';
        len--;
    }
}

// Hàm tạo thư mục data nếu chưa có
void EnsureDataDirectory() {
    _mkdir(DATA_DIR);
}

// ===== BOOK STORAGE =====
static bool ReadBookRecord(FILE* file, struct Book* book) {
    /*
        Format: isbn;tenSach;tacGia;nhaXB;namXB;theLoai;gia;soLuong
        Ví dụ: 1;Dế Mèn Phiêu Lưu Kí;Tô Hoài;NXB Kim Đồng;2020;Thiếu Nhi;150000;10
    */
    char line[512];
    if (!fgets(line, sizeof(line), file)) {
        return false;
    }
    TrimNewline(line);

    char* context = nullptr;
    char* token = strtok_s(line, ";", &context);
    if (!token) return false;
    book[0].isbn = atoi(token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    strcpy_s(book[0].tenSach, MAX_STRING_LENGTH, token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    strcpy_s(book[0].tacGia, MAX_STRING_LENGTH, token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    strcpy_s(book[0].nhaXuatBan, MAX_STRING_LENGTH, token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    book[0].namXuatBan = atoi(token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    strcpy_s(book[0].theLoai, MAX_STRING_LENGTH, token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    book[0].giaSach = atoi(token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    book[0].soLuongQuyen = atoi(token);

    return true;
}

bool LoadBooksFromFile() {
    // Mở file để đọc
    FILE* file = nullptr;
    if (fopen_s(&file, BOOK_DATA_FILE, "r") != 0) {
        return false; // Không mở được file
    }

    // Đọc từng dòng trong file
    soLuongSach = 0;
    struct Book book;
    while (soLuongSach < MAX_BOOKS) {
        // Đọc một dòng dữ liệu sách
        if (!ReadBookRecord(file, &book)) {
            break; // Hết file hoặc lỗi
        }
        // Lưu sách vào mảng
        sachCollection[soLuongSach] = book;
        soLuongSach++;
    }

    fclose(file);
    return true;
}

bool SaveBooksToFile() {
    // Tạo thư mục data nếu chưa có
    EnsureDataDirectory();
    
    // Mở file để ghi (ghi đè file cũ)
    FILE* file = nullptr;
    if (fopen_s(&file, BOOK_DATA_FILE, "w") != 0) {
        return false; // Không mở được file
    }

    // Ghi từng sách vào file
    for (int i = 0; i < soLuongSach; i++) {
        fprintf(file, "%d;%s;%s;%s;%d;%s;%d;%d\n",
            sachCollection[i].isbn,
            sachCollection[i].tenSach,
            sachCollection[i].tacGia,
            sachCollection[i].nhaXuatBan,
            sachCollection[i].namXuatBan,
            sachCollection[i].theLoai,
            sachCollection[i].giaSach,
            sachCollection[i].soLuongQuyen);
    }

    fclose(file);
    return true;
}

// ===== READER STORAGE =====
static bool ReadReaderRecord(FILE* file, struct Reader* reader) {
    /*
        Format: id;ten;ngaySinh;gioiTinh;cmnd;email;diaChi;ngayLapThe;ngayHetHan
        Ví dụ: 1;Nguyen Van A;1990/01/02;Nam;123456789;abc@gmail.com;123 ABC;2024/01/01;2028/01/01
    */
    char line[512];
    if (!fgets(line, sizeof(line), file)) {
        return false;
    }
    TrimNewline(line);

    char* context = nullptr;
    char* token = strtok_s(line, ";", &context);
    if (!token) return false;
    reader[0].id = atoi(token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    strcpy_s(reader[0].tenDocGia, MAX_STRING_LENGTH, token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    strcpy_s(reader[0].ngayThangNamSinh, sizeof(reader[0].ngayThangNamSinh), token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    strcpy_s(reader[0].gioiTinh, sizeof(reader[0].gioiTinh), token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    reader[0].cmnd = _strtoui64(token, nullptr, 10);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    strcpy_s(reader[0].email, MAX_STRING_LENGTH, token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    strcpy_s(reader[0].diaChi, MAX_STRING_LENGTH, token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    strcpy_s(reader[0].ngayLapThe, sizeof(reader[0].ngayLapThe), token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    strcpy_s(reader[0].ngayHetHan, sizeof(reader[0].ngayHetHan), token);

    return true;
}

bool LoadReadersFromFile() {
    // Mở file để đọc
    FILE* file = nullptr;
    if (fopen_s(&file, READER_DATA_FILE, "r") != 0) {
        return false; // Không mở được file
    }

    // Đọc từng dòng trong file
    soLuongDocGia = 0;
    struct Reader reader;
    while (soLuongDocGia < MAX_READERS) {
        // Đọc một dòng dữ liệu độc giả
        if (!ReadReaderRecord(file, &reader)) {
            break; // Hết file hoặc lỗi
        }
        // Lưu độc giả vào mảng
        docGiaCollection[soLuongDocGia] = reader;
        soLuongDocGia++;
    }

    fclose(file);
    return true;
}

bool SaveReadersToFile() {
    // Tạo thư mục data nếu chưa có
    EnsureDataDirectory();
    
    // Mở file để ghi (ghi đè file cũ)
    FILE* file = nullptr;
    if (fopen_s(&file, READER_DATA_FILE, "w") != 0) {
        return false; // Không mở được file
    }

    // Ghi từng độc giả vào file
    for (int i = 0; i < soLuongDocGia; i++) {
        fprintf(file, "%d;%s;%s;%s;%lld;%s;%s;%s;%s\n",
            docGiaCollection[i].id,
            docGiaCollection[i].tenDocGia,
            docGiaCollection[i].ngayThangNamSinh,
            docGiaCollection[i].gioiTinh,
            docGiaCollection[i].cmnd,
            docGiaCollection[i].email,
            docGiaCollection[i].diaChi,
            docGiaCollection[i].ngayLapThe,
            docGiaCollection[i].ngayHetHan);
    }

    fclose(file);
    return true;
}

// ===== LOAN STORAGE =====
static bool ReadLoanRecord(FILE* file, struct Loan* loan) {
    /*
        Dòng CSV cho phiếu mượn có cấu trúc:
        maDocGia;soLuong;trangThaiPhieu;ngayMuon;ngayTraDuKien;isbn1;isbn2;...;status1;status2;...
        Số lượng ISBN và trạng thái luôn đúng bằng "soLuong".
    */
    char line[1024];
    if (!fgets(line, sizeof(line), file)) {
        return false;
    }
    TrimNewline(line);

    char* context = nullptr;
    char* token = strtok_s(line, ";", &context);
    if (!token) return false;
    loan[0].maDocGia = atoi(token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    loan[0].soLuongSachMuon = atoi(token);
    if (loan[0].soLuongSachMuon < 0) loan[0].soLuongSachMuon = 0;
    if (loan[0].soLuongSachMuon > MAX_BOOKS_PER_BORROW) loan[0].soLuongSachMuon = MAX_BOOKS_PER_BORROW;

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    loan[0].trangThaiPhieuMuon = atoi(token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    strcpy_s(loan[0].ngayMuon, sizeof(loan[0].ngayMuon), token);

    token = strtok_s(nullptr, ";", &context);
    if (!token) return false;
    strcpy_s(loan[0].ngayTraDuKien, sizeof(loan[0].ngayTraDuKien), token);

    for (int i = 0; i < loan[0].soLuongSachMuon; i++) {
        token = strtok_s(nullptr, ";", &context);
        if (!token) return false;
        loan[0].danhSachISBN[i] = atoi(token);
    }

    for (int i = 0; i < loan[0].soLuongSachMuon; i++) {
        token = strtok_s(nullptr, ";", &context);
        if (!token) return false;
        loan[0].trangThaiTraSach[i] = atoi(token);
    }

    return true;
}

bool LoadLoansFromFile() {
    // Mở file để đọc
    FILE* file = nullptr;
    if (fopen_s(&file, LOAN_DATA_FILE, "r") != 0) {
        return false; // Không mở được file
    }

    // Đọc từng dòng trong file
    soLuongPhieuMuon = 0;
    struct Loan loan;
    while (soLuongPhieuMuon < MAX_LOANS) {
        // Đọc một dòng dữ liệu phiếu mượn
        if (!ReadLoanRecord(file, &loan)) {
            break; // Hết file hoặc lỗi
        }
        // Lưu phiếu mượn vào mảng
        phieuMuonCollection[soLuongPhieuMuon] = loan;
        soLuongPhieuMuon++;
    }

    fclose(file);
    return true;
}

bool SaveLoansToFile() {
    // Tạo thư mục data nếu chưa có
    EnsureDataDirectory();
    
    // Mở file để ghi (ghi đè file cũ)
    FILE* file = nullptr;
    if (fopen_s(&file, LOAN_DATA_FILE, "w") != 0) {
        return false; // Không mở được file
    }

    // Ghi từng phiếu mượn vào file
    for (int i = 0; i < soLuongPhieuMuon; i++) {
        // Ghi thông tin cơ bản của phiếu mượn
        fprintf(file, "%d;%d;%d;%s;%s",
            phieuMuonCollection[i].maDocGia,
            phieuMuonCollection[i].soLuongSachMuon,
            phieuMuonCollection[i].trangThaiPhieuMuon,
            phieuMuonCollection[i].ngayMuon,
            phieuMuonCollection[i].ngayTraDuKien);

        // Ghi danh sách ISBN của các sách mượn
        for (int k = 0; k < phieuMuonCollection[i].soLuongSachMuon; k++) {
            fprintf(file, ";%d", phieuMuonCollection[i].danhSachISBN[k]);
        }
        // Ghi trạng thái trả sách của từng sách
        for (int k = 0; k < phieuMuonCollection[i].soLuongSachMuon; k++) {
            fprintf(file, ";%d", phieuMuonCollection[i].trangThaiTraSach[k]);
        }

        // Xuống dòng cho phiếu mượn tiếp theo
        fputc('\n', file);
    }

    fclose(file);
    return true;
}

