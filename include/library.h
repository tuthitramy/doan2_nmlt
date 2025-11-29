#ifndef LIBRARY_H
#define LIBRARY_H

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAX_READERS 100
#define MAX_BOOKS 100
#define MAX_STRING_LENGTH 100
#define MAX_BOOKS_PER_BORROW 10
#define MAX_LOANS 100

#define DATA_DIR "data"
#define BOOK_DATA_FILE "data/books.txt"
#define READER_DATA_FILE "data/readers.txt"
#define LOAN_DATA_FILE "data/loans.txt"

// ===== STRUCTS =====
struct Book {
    int isbn;
    char tenSach[MAX_STRING_LENGTH];
    char tacGia[MAX_STRING_LENGTH];
    char nhaXuatBan[MAX_STRING_LENGTH];
    int namXuatBan;
    char theLoai[MAX_STRING_LENGTH];
    int giaSach;
    int soLuongQuyen;
};

struct Reader {
    int id;
    char tenDocGia[MAX_STRING_LENGTH];
    char ngayThangNamSinh[20];
    char gioiTinh[10];
    long long cmnd;
    char email[MAX_STRING_LENGTH];
    char diaChi[MAX_STRING_LENGTH];
    char ngayLapThe[20];
    char ngayHetHan[20];
};

struct Loan {
    int maDocGia;
    int soLuongSachMuon;
    int danhSachISBN[MAX_BOOKS_PER_BORROW];
    int trangThaiTraSach[MAX_BOOKS_PER_BORROW]; // 0: chưa trả, 1: đã trả
    char ngayMuon[20];
    char ngayTraDuKien[20];
    int trangThaiPhieuMuon; // 0: chưa hoàn thành, 1: đã hoàn thành
};


// ===== BIẾN TOÀN CỤC =====
// Biến sách (được khai báo trong book.cpp)
extern struct Book sachCollection[MAX_BOOKS];
extern int soLuongSach;

// Biến độc giả (được khai báo trong reader.cpp)
extern struct Reader docGiaCollection[MAX_READERS];
extern int soLuongDocGia;

// Biến mượn/trả sách (được khai báo trong borrow.cpp)
extern struct Loan phieuMuonCollection[MAX_LOANS];
extern int soLuongPhieuMuon;

// ===== HÀM LƯU TRỮ FILE =====
bool LoadBooksFromFile();
bool SaveBooksToFile();
bool LoadReadersFromFile();
bool SaveReadersToFile();
bool LoadLoansFromFile();
bool SaveLoansToFile();
void EnsureDataDirectory();

// ===== HÀM MENU =====
void MenuChinh(); 
void MenuDocGia();
void MenuSach();
void MenuPhieuMuonTraSach();
void MenuThongKe();

// ===== HÀM QUẢN LÍ ĐỘC GIẢ =====
void HienThiDanhSachDocGia();
void ThemDocGiaMoi();
void ChinhSuaDocGiaTheoID();
void XoaDocGia();
void TimKiemDocGiaTheoCMND();
void TimKiemDocGiaTheoTen();
int KiemTraSachDangMuon(int docGiaID);


// ===== HÀM NHẬP DỮ LIỆU ĐỘC GIẢ =====
void NhapTenDocGia(char* ten);
void NhapNgayThangNamSinh(char* birthday);
void NhapGioiTinh(char* gioiTinh);
void NhapCMND(long long* soCMND);
void NhapEmail(char* mail);
void NhapDiaChi(char* diachi);
void NhapNgayLapThe(char* ngayLap);
void tinhNgayHetHan(char ngayLap[], char ngayHet[]);
int TinhSoNgayTreHan(char ngayHetHan[], char ngayHienTai[]);
bool TheConHan(char ngayHetHan[], char ngayHienTai[]);
int SoSanhNgay(char ngay1[], char ngay2[]);
void LayNgayHienTai(char ngayHienTai[]);
int TimIndexDocGiaTheoID(int id);

// ===== HÀM KIỂM TRA NGÀY THÁNG NĂM =====
int LaNamNhuan(int nam);
int SoNgayTrongThang(int thang, int nam);

// ===== HÀM QUẢN LÍ THÔNG TIN SÁCH =====
void HienThiDanhSachSach();
void ThemSachMoi();
void ChinhSuaThongTinSachTheoISBN();
void XoaThongTinSachTheoISBN();
void TimKiemSachTheoISBN();
void TimKiemSachTheoTen();


// ===== HÀM NHẬP DỮ LIỆU SÁCH =====
void NhapTenSach(char *tenSach);
void NhapTacGia(char *tacGia);
void NhapNhaXuatBan(char *nhaXuatBan);
void NhapNamXuatBan(int *namXuatBan);
void NhapTheLoai(char *theLoai);
void NhapGiaSach(int *giaSach);
void NhapSoLuong(int *soLuong);

// ===== HÀM MƯỢN/TRẢ SÁCH =====
int KiemTraTheConHanTheoMaDocGia(int id);
void LapPhieuMuonSach();
int NhapMaDocGiaVaKiemTraThe();
void ChonDanhSachSachMuon(int danhSachISBN[], int* soLuongSachMuon);
void NhapNgayMuonSach(char ngayMuon[]);
void TinhNgayTraDuKien(char ngayMuon[], char ngayTraDuKien[]);
int TinhSoNgayTreHan(char ngayTraDuKien[], char ngayTraThucTe[]);
int TinhPhiTreHan(int soNgayTre);
int TinhPhiMatSach(int isbn);
void TimTenSachTheoISBN(int isbn, char outputTenSach[]);
void XuLyTraSach(int maDocGia, int isbn, char ngayTraThucTe[], int trangThai);
void TaoPhieuTraSach();

// ===== HÀM MOCK DATA =====
void KhoiTaoMockDataDocGia();
void KhoiTaoMockDataSach();
void KhoiTaoMockDataPhieuMuon();

// ===== HÀM THỐNG KÊ THÔNG TIN =====
void ThongKeSoLuongSachTrongThuVien();
void ThongKeSoLuongSachTheoTheLoai();
void ThongKeTongSoDocGia();
void ThongKeSoDocGiaTheoGioiTinh();
void ThongKeSoSachDangDuocMuon();
void ThongKeDocGiaTreHan();

#endif // LIBRARY_H
