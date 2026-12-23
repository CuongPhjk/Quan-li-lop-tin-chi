#pragma once

#include <iostream>
#include <string>
#include <cstddef>
#include <utility>

using namespace std;

const int MAXLOP = 10000;
const int MAXLTC = 10000;

struct Monhoc {
    string MAMH, TENMH;
    int STCLT, STCTH;

    int tongTinChi() const { return STCLT + STCTH; }
};

struct nodeMH {
    Monhoc mh;
    nodeMH *left;
    nodeMH *right;
};
typedef nodeMH *treeMH;

struct DangKy {
    string MASV;
    float DIEM = -1.0F;
    bool HUYDK = false;
};

struct nodeDK {
    DangKy dk;
    nodeDK *next;
};
typedef nodeDK *PTRDK;

struct Loptinchi {
    int MALOPTC;
    string MAMH, NIENKHOA;
    int HOCKY, NHOM, SOSVMIN, SOSVMAX;
    bool HUYLOP = false;
    PTRDK dssvdk = nullptr;
    int soDangKyHieuLuc = 0;  // Số node đăng ký có HUYDK == false.
    int soDangKy = 0;         // Tổng số node, kể cả đăng ký đã hủy.
};

struct TraCuuDangKy {
    PTRDK node;
    Loptinchi* lopTinChi;
    int viTriLopTinChi;
};

struct DS_LTC {
    Loptinchi *nodes[MAXLTC];
    int n = 0;
    int maTiepTheo = 1;
    Loptinchi** dsTheoBoKhoa = nullptr;
    int sucChuaBoKhoa = 0;

    TraCuuDangKy* dsTraCuu = nullptr;
    int soLuongTraCuu = 0;
    int sucChuaTraCuu = 0;
    bool daTaoTraCuu = false;
};

struct Sinhvien {
    string MASV, HO, TEN, PHAI, SODT;
};

struct nodeSV {
    Sinhvien sv;
    nodeSV *next;
};
typedef nodeSV *PTRSV;

struct Lop {
    string MALOP, TENLOP;
    PTRSV dssv = nullptr;
    int soSinhVien = 0;
};

struct TraCuuSinhVien {
    PTRSV node;
    int viTriLop;
};

struct DS_LOP {
    Lop nodes[MAXLOP];
    int n = 0;

    TraCuuSinhVien* dsTraCuu = nullptr;
    int soLuongTraCuu = 0;
    int sucChuaTraCuu = 0;

    // Mảng con trỏ sắp theo mã của lớp đang xem. Các node thuộc danh sách gốc.
    PTRSV* dsTheoMa = nullptr;
    int soLuongTheoMa = 0;
    string maLopDangGiu;
};

// ==========================================
// PHIÊN BẢN DỮ LIỆU VÀ THỨ TỰ MÔN HỌC
// ==========================================

struct PhienBanDuLieu {
    unsigned long long monHoc = 0;
    unsigned long long lopSinhVien = 0;
    unsigned long long lopTinChi = 0;
    unsigned long long dangKy = 0;
    unsigned long long diem = 0;
};

struct ThuTuMonHoc {
    treeMH* phanTu = nullptr;
    int soLuong = 0;
};

// ==========================================
// KIỂU KẾT QUẢ
// ==========================================

// Nơi giữ kết quả gọi GiaiPhongMangKetQua khi dùng xong.
template<class T>
struct MangKetQua {
    T* phanTu = nullptr;
    int soLuong = 0;

    int size() const { return soLuong; }
    bool empty() const { return soLuong == 0; }
    T& operator[](int i) { return phanTu[i]; }
    const T& operator[](int i) const { return phanTu[i]; }
    T* begin() { return phanTu; }
    const T* begin() const { return phanTu; }
    T* end() { return empty() ? begin() : begin() + soLuong; }
    const T* end() const { return empty() ? begin() : begin() + soLuong; }
};

struct LopThieuSiSo {
    Loptinchi* lop;
    int soDangKy;
};

enum class ThuTuDanhSach { MacDinh, TangDan, GiamDan };

struct ThongTinLop {
    string maLop, tenLop;
    int soSinhVien;
};

struct ThongTinLopTinChi {
    int maLop;
    string maMon, tenMon;
    int toiThieu, toiDa;
    bool daHuy;
};

struct BaoCaoDiemLop {
    struct Dong {
        string maSV, ho, ten;
        double diemTrungBinh = -1.0;
    };
    struct Cot {
        string maMon;
        int tinChi;
        MangKetQua<float> diem;
    };
    MangKetQua<Cot> cotDiem;
    MangKetQua<Dong> sinhVien;
};

struct LopCanChuY {
    int maLop;
    string maMon;
    int nhom, soDangKy, toiThieu;
};

struct LopDangKy {
    int maLop;
    string maMon, tenMon;
    int nhom, soDangKy, soChoTrong;
    bool daDangKy;
};

enum class TrangThaiDangKy { DangDangKy, DaHuyDangKy, LopDaHuy };

struct DongDangKy {
    string maSV, hoTen;
    TrangThaiDangKy trangThai;
};

struct DongDiem {
    string maSV, ho, ten;
    float diem;
    int viTriBanNhap = -1;
};

struct BanNhapDiem {
    DangKy* bangDiem = nullptr;
    string* diemDangNhap = nullptr;
    int* dsDongDaSua = nullptr;
    int soDong = 0;
    int soDongDaSua = 0;
    int maLopDangMo = 0;
    string nienKhoaDangMo, maMonDangMo;
    int hocKyDangMo = 0;
    int nhomDangMo = 0;
};

struct DiemCanLuu {
    PTRDK node;
    float diem;
    int viTriBanNhap;
};

// ==========================================
// HÀM TIỆN ÍCH
// ==========================================

template<class T>
void GiaiPhongMangKetQua(MangKetQua<T>& ketQua) {
    delete[] ketQua.phanTu;
    ketQua.phanTu = nullptr;
    ketQua.soLuong = 0;
}

string XoaKhoangTrangDauCuoi(const string& chuoi);
string XoaKhoangTrangThua(const string& chuoi);
string ChuyenThanhChuHoa(const string& chuoi);
string ChuyenThanhChuThuong(const string& chuoi);
// Tu khoa da duoc chuyen thanh chu thuong, giu nguyen dau tieng Viet.
bool ChuaTuKhoa(const string& noiDung, const string& tuKhoa);
string ChuanHoaMa(const string& ma);
string ChuanHoaHoTen(const string& hoTen);
bool ChuyenSangSoNguyen(const string& chuoi, int& ketQua);
int TachChuoiDemCot(const string& chuoi, char kyTuPhanCach, string dsKetQua[], int sucChua);
bool TachChuoi(
    const string& chuoi,
    char kyTuPhanCach,
    string dsKetQua[],
    int soPhanTu
);
bool LaChuoiUtf8HopLe(const string& chuoi);
std::size_t DemSoKyTuUtf8(const string& chuoi);
int SoSanhKhongPhanBietHoaThuong(
    const string& chuoi1,
    const string& chuoi2
);
bool MaHopLe(string ma, int doDaiToiDa, bool daChuanHoa = false);

// ==========================================
// LỚP VÀ SINH VIÊN
// ==========================================

bool TenLopHopLe(const string& tenLop, string& loi);
void GiaiPhongDanhSachLop(DS_LOP& dsLop);
int TimViTriLop(DS_LOP& dsLop, string maLop);
Lop* TimLop(DS_LOP& dsLop, string maLop);
bool ThemLop(DS_LOP& dsLop, Lop lop, string& loi);
bool ThemLopDaChuanHoa(DS_LOP& dsLop, Lop lop, string& loi);
bool HieuChinhLop(
    DS_LOP& dsLop,
    string maLop,
    string tenLopMoi,
    bool& daThayDoi,
    string& loi
);
bool XoaLop(DS_LOP& dsLop, string maLop, string& loi);
bool ThemVaLuuLop(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan, Lop lop,
    string& loi);
bool CapNhatVaLuuLop(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string maLop, string tenLopMoi, bool& daThayDoi, string& loi);
bool XoaVaLuuLop(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string maLop, string& loi);
bool TimThongTinLop(DS_LOP& dsLop, string maLop, Lop& ketQua);
void LocLop(const DS_LOP& dsLop, MangKetQua<ThongTinLop>& ketQua, string tuKhoa = {});

bool MaSinhVienHopLe(string maSV, bool daChuanHoa = false);
bool SoDienThoaiHopLe(string soDienThoai, bool daChuanHoa = false);
bool PhaiHopLe(string phai, bool daChuanHoa = false);
bool TimViTriTraCuuSinhVien(DS_LOP& dsLop, const string& maSV, int& viTri);
PTRSV TimSinhVienToanTruong(
    DS_LOP& dsLop,
    string maSV,
    int& viTriLop
);
PTRSV TimSinhVienTheoMa(DS_LOP& dsLop, string maSV);
void TaoMangTraCuuSinhVien(DS_LOP& dsLop);

int SoSanhSinhVienTheoTen(const Sinhvien& sv1, const Sinhvien& sv2);
void SapXepDanhSachSinhVienTheoTen(Lop& lop);
PTRSV ChenSinhVienTheoTen(Lop& lop, Sinhvien sinhVien);
bool ThemSinhVien(
    DS_LOP& dsLop,
    string maLop,
    Sinhvien sinhVien,
    string& loi
);
bool HieuChinhSinhVien(
    DS_LOP& dsLop,
    string maSV,
    Sinhvien duLieuMoi,
    bool& daThayDoi,
    string& loi
);
bool XoaSinhVien(
    DS_LOP& dsLop,
    DS_LTC& dsLTC,
    string maSV,
    string& loi
);
void GiaiPhongDanhSachSinhVien(PTRSV& dsSV);
bool ThemVaLuuSinhVien(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string maLop, Sinhvien sinhVien, string& loi);
bool CapNhatVaLuuSinhVien(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string maSV, Sinhvien duLieuMoi, bool& daThayDoi, string& loi);
bool XoaVaLuuSinhVien(DS_LOP& dsLop, DS_LTC& dsLTC, const string& tenFileLopSinhVien,
    PhienBanDuLieu& phienBan, string maSV, string& loi);
bool TimThongTinSinhVien(DS_LOP& dsLop, string maSV, Sinhvien& ketQua, string& maLop);

// Bên gọi chỉ giải phóng mảng con trỏ bằng delete[].
PTRSV* LayDanhSachSinhVien(Lop& lop, int& soLuong);
PTRSV* LayDanhSachSinhVien(DS_LOP& dsLop, string maLop, int& soLuong);
void SapXepConTroSinhVienTheoMa(PTRSV danhSach[], int soLuong);
void GiaiPhongThuTuSinhVien(DS_LOP& dsLop);
// Mảng thuộc DS_LOP và có thể được thay khi đổi lớp hoặc sửa danh sách.
PTRSV* LaySinhVienTheoMa(DS_LOP& dsLop, string maLop, int& soLuong);
void LocSinhVien(DS_LOP& dsLop, string maLop, string tuKhoa, ThuTuDanhSach thuTu,
    MangKetQua<Sinhvien>& ketQua);

// ==========================================
// MÔN HỌC
// ==========================================

Monhoc ChuanHoaMonHoc(const Monhoc& monHoc);
void GiaiPhongCayMonHoc(treeMH& root);
treeMH TimMonHoc(treeMH root, const string& maMH);
bool MonHocDaMoLopTinChi(DS_LTC& dsLTC, const string& maMH);
bool ThemMonHoc(treeMH& root, int& n, Monhoc monHoc, string& loi);
bool HieuChinhMonHoc(
    treeMH& root,
    string maMH,
    Monhoc duLieuMoi,
    bool& daThayDoi,
    bool& doiTen,
    string& loi
);
bool XoaMonHoc(
    treeMH& root,
    int& n,
    DS_LTC& dsLTC,
    string maMH,
    string& loi
);
bool ThemVaLuuMonHoc(treeMH& dsMonHoc, int& soMonHoc, ThuTuMonHoc& thuTuMonHoc,
    const string& tenFileMonHoc, PhienBanDuLieu& phienBan, Monhoc monHoc, string& loi);
bool CapNhatVaLuuMonHoc(treeMH dsMonHoc, ThuTuMonHoc& thuTuMonHoc, const string& tenFileMonHoc,
    PhienBanDuLieu& phienBan, string maMH, Monhoc duLieuMoi, bool& daThayDoi, string& loi);
bool XoaVaLuuMonHoc(treeMH& dsMonHoc, int& soMonHoc, DS_LTC& dsLTC, ThuTuMonHoc& thuTuMonHoc,
    const string& tenFileMonHoc, PhienBanDuLieu& phienBan, string maMH, string& loi);
bool TimThongTinMonHoc(treeMH dsMonHoc, string maMH, Monhoc& ketQua);

// Bên gọi chỉ giải phóng mảng con trỏ bằng delete[].
treeMH* LayDanhSachMonHoc(treeMH root, int n, int& soLuong);
void SapXepConTroMonHocTheoTen(treeMH danhSach[], int soLuong);
void GiaiPhongThuTuMonHoc(ThuTuMonHoc& thuTuMonHoc);
treeMH* LayMonHocTheoTen(treeMH dsMonHoc, int soMonHoc, ThuTuMonHoc& thuTuMonHoc, int& soLuong);
void LocMonHoc(treeMH dsMonHoc, int soMonHoc, ThuTuMonHoc& thuTuMonHoc, MangKetQua<Monhoc>& ketQua,
    string tuKhoa = {}, int lyThuyet = -1, int thucHanh = -1,
    ThuTuDanhSach thuTu = ThuTuDanhSach::MacDinh);

// ==========================================
// LỚP TÍN CHỈ
// ==========================================

bool NienKhoaHopLe(const string& nienKhoa);
string NienKhoaHienTai();
bool HocKyHopLe(int hocKy);
bool NhomHopLe(int nhom);
bool SiSoHopLe(int soSVMin, int soSVMax);
void GiaiPhongDanhSachLopTinChi(DS_LTC& dsLTC);
int TimViTriLopTinChiTheoMa(DS_LTC& dsLTC, int maLopTC);
Loptinchi* TimLopTinChiTheoMa(DS_LTC& dsLTC, int maLopTC);
int SoSanhBoKhoaLopTinChi(const Loptinchi& a, const Loptinchi& b);
void ChuanBiMangLopTinChiTheoBoKhoa(DS_LTC& dsLTC);
void TimKhoangLopTinChi(DS_LTC& dsLTC, const string& nienKhoa, int hocKy,
                       const string& maMon, int& dau, int& cuoi);
Loptinchi* TimLopTinChi(
    DS_LTC& dsLTC,
    string nienKhoa,
    int hocKy,
    string maMH,
    int nhom
);

bool ThemLopTinChi(
    DS_LTC& dsLTC,
    treeMH dsMonHoc,
    Loptinchi lopTinChi,
    string& loi
);
bool HieuChinhLopTinChi(
    DS_LTC& dsLTC,
    treeMH dsMonHoc,
    int maLopTC,
    Loptinchi duLieuMoi,
    bool& daThayDoi,
    string& loi
);
bool XoaLopTinChi(DS_LTC& dsLTC, int maLopTC, string& loi);
int TinhSoChoTrong(const Loptinchi& lopTinChi);
bool LopTinChiConCho(const Loptinchi& lopTinChi);
bool HuyLopTinChi(Loptinchi& lop, string& loi);
void LayLopTinChiTheoKy(DS_LTC& dsLTC, const string& nienKhoa, int hocKy,
                        MangKetQua<Loptinchi*>& ketQua);
void LayLopThieuSiSo(DS_LTC& dsLTC, string nienKhoa, int hocKy, MangKetQua<LopThieuSiSo>& ketQua);
bool HuyLopThieuSiSo(DS_LTC& dsLTC, string nienKhoa, int hocKy,
                     const int maDaXacNhan[], int soMa, string& loi);

bool ThemVaLuuLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, const string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, Loptinchi lopTinChi, string& loi);
bool CapNhatVaLuuLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, const string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, int maLopTC, Loptinchi duLieuMoi, bool& daThayDoi, string& loi);
bool XoaVaLuuLopTinChi(DS_LTC& dsLTC, const string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    int maLopTC, string& loi);
bool TimThongTinLopTinChi(DS_LTC& dsLTC, int maLopTC, Loptinchi& ketQua);
bool HuyVaLuuLopThieuSiSo(DS_LTC& dsLTC, const string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    string nienKhoa, int hocKy, const int maDaXacNhan[], int soMa, string& loi);
void LocLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, string tuKhoa, string nienKhoa, int nhom, int hocKy,
    MangKetQua<ThongTinLopTinChi>& ketQua);
void LayNienKhoa(DS_LTC& dsLTC, MangKetQua<string>& ketQua, bool chiLopDangMo = false);
void LayMonHocDangMo(DS_LTC& dsLTC, treeMH dsMonHoc, const string& nienKhoa, int hocKy,
    MangKetQua<Monhoc>& monHoc);
void LayNhom(const DS_LTC& dsLTC, MangKetQua<int>& nhom);
void LayNhomDangMo(DS_LTC& dsLTC, const string& nienKhoa, int hocKy, const string& maMon,
    MangKetQua<int>& nhom);
void LayLopCanChuY(const DS_LTC& dsLTC, MangKetQua<LopCanChuY>& ketQua);

// ==========================================
// ĐĂNG KÝ
// ==========================================

void ChuanBiMangTraCuuDangKy(DS_LTC& dsLTC);
void GiaiPhongMangTraCuuDangKy(DS_LTC& dsLTC);
void GiaiPhongDanhSachDangKy(DS_LTC& dsLTC, Loptinchi& lop);
int TimViTriDangKyDauTien(DS_LTC& dsLTC, const string& maSV);
// Mã sinh viên đã chuẩn hóa. viTriChen cũng là vị trí chèn nếu chưa có đăng ký.
PTRDK TimDangKy(DS_LTC& dsLTC, int maLopTC, const string& maSV, int& viTriChen);
bool SinhVienDaDangKy(DS_LTC& dsLTC, string maSV);
bool SinhVienDaDangKyMonTrongHocKy(
    DS_LTC& dsLTC,
    string maSV,
    string maMH,
    string nienKhoa,
    int hocKy,
    int maLopTCBoQua = -1
);

bool DangKyLopTinChi(
    DS_LTC& dsLTC,
    DS_LOP& dsLop,
    int maLopTC,
    string maSV,
    string& loi
);
bool HuyDangKy(
    DS_LTC& dsLTC,
    int maLopTC,
    string maSV,
    string& loi
);
bool DangKyVaLuu(DS_LTC& dsLTC, DS_LOP& dsLop, const string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    int maLopTC, string maSV, string& loi);
bool HuyDangKyVaLuu(DS_LTC& dsLTC, const string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    int maLopTC, string maSV, string& loi);
void LayLopDangKy(DS_LTC& dsLTC, treeMH dsMonHoc, string maSV, const string& nienKhoa, int hocKy,
    MangKetQua<LopDangKy>& ketQua);
void LaySinhVienDangKy(DS_LTC& dsLTC, DS_LOP& dsLop, int maLop, string& loi,
    MangKetQua<DongDangKy>& ketQua);
void LocSinhVienDangKy(const MangKetQua<DongDangKy>& danhSach, string tuKhoa,
    MangKetQua<DongDangKy>& ketQua);

// ==========================================
// ĐIỂM VÀ BÁO CÁO
// ==========================================

bool DiemHopLe(float diem);
void BoBanNhapDiem(BanNhapDiem& banNhap);
// Mảng thuộc bản nháp và có thể được thay khi tải bảng khác.
DangKy* TaiBangDiem(DS_LTC& dsLTC, BanNhapDiem& banNhap, string nienKhoa, int hocKy, string maMH,
    int nhom, int& soLuong, string& loi);
bool SuaBanNhapDiem(BanNhapDiem& banNhap, int viTri, string diemNhap, string& loi);
bool CoDiemChuaLuu(const BanNhapDiem& banNhap);
bool LuuDiem(DS_LTC& dsLTC, BanNhapDiem& banNhap, const string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, string& loi);
void TaiDongDiem(DS_LTC& dsLTC, DS_LOP& dsLop, BanNhapDiem& banNhap, string nienKhoa, int hocKy,
    string maMH, int nhom, string& loi, MangKetQua<DongDiem>& ketQua);
void LayDongDiemIn(DS_LTC& dsLTC, DS_LOP& dsLop, string nienKhoa, int hocKy, string maMH, int nhom,
    string& loi, MangKetQua<DongDiem>& ketQua);

void GomDiem(DS_LTC& dsLTC, treeMH dsMonHoc, int soMonHoc, PTRSV sinhVien[], int soSinhVien,
             string& loi, BaoCaoDiemLop& baoCao);
void LapBaoCaoDiem(DS_LOP& dsLop, DS_LTC& dsLTC, treeMH dsMonHoc, int soMonHoc, string maLop,
    string& loi, BaoCaoDiemLop& baoCao);
void GiaiPhongBaoCaoDiem(BaoCaoDiemLop& baoCao);

// ==========================================
// XỬ LÝ TỆP
// ==========================================

bool DocDanhSachMonHoc(string tenFile, treeMH& dsMonHoc, int& n, string& loi);
bool GhiDanhSachMonHoc(string tenFile, treeMH dsMonHoc, string& loi);
bool NapDanhSachMonHoc(treeMH& dsMonHoc, int& soMonHoc, ThuTuMonHoc& thuTuMonHoc, string& tenFileMonHoc,
    PhienBanDuLieu& phienBan, string tenFile, string& loi);

bool DocDanhSachLopSinhVien(string tenFile, DS_LOP& dsLop, string& loi);
bool GhiDanhSachLopSinhVien(string tenFile, DS_LOP& dsLop, string& loi);
bool NapDanhSachLopSinhVien(DS_LOP& dsLop, string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string tenFile, string& loi);

bool DocDanhSachLopTinChi(string tenFile, DS_LTC& dsLTC, string& loi);
bool GhiDanhSachLopTinChi(string tenFile, DS_LTC& dsLTC, string& loi,
                         Loptinchi* lopNhapDiem = nullptr,
                         const DiemCanLuu diemCanLuu[] = nullptr, int soLuong = 0);
bool NapDanhSachLopTinChi(DS_LTC& dsLTC, string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    string tenFile, string& loi);
