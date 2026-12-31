#pragma once

#include <string>
#include <cstddef>

using namespace std;

const int MAXLOP = 10000;
const int MAXLTC = 10000;
const int MAXUNDO = 20;

const int THU_TU_MAC_DINH = 0;
const int THU_TU_TANG_DAN = 1;
const int THU_TU_GIAM_DAN = 2;

struct Monhoc {
    string MAMH, TENMH;
    int STCLT, STCTH;
    int soLopTinChi = 0;

    int tongTinChi() const { return STCLT + STCTH; }
};

struct nodeMH {
    Monhoc mh;
    nodeMH *left;
    nodeMH *right;
};
typedef nodeMH *treeMH;

struct DS_MON_HOC {
    treeMH root = nullptr;
    int soMonHoc = 0;
    treeMH* theoTen = nullptr;
};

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

struct BanNhapDiem {
    PTRDK* bangDiem = nullptr;
    string* diemDangNhap = nullptr;
    int* dsDongDaSua = nullptr;
    int soDong = 0;
    int soDongDaSua = 0;
    int maLopDangMo = 0;
};

struct DS_LTC {
    Loptinchi *nodes[MAXLTC];
    int n = 0;
    int maTiepTheo = 1;

    TraCuuDangKy* dsTraCuu = nullptr;
    int soLuongTraCuu = 0;
    int sucChuaTraCuu = 0;
    bool daTaoTraCuu = false;

    BanNhapDiem banNhap;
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

    PTRSV* dsTheoMa = nullptr;
    int soLuongTheoMa = 0;
    string maLopDangGiu;
};

// ==========================================
// PHIÊN BẢN DỮ LIỆU
// ==========================================

struct PhienBanDuLieu {
    int monHoc = 0;
    int danhSachLop = 0;
    int lopSinhVien = 0;
    int lopTinChi = 0;
    int dangKy = 0;
    int diem = 0;
};

// ==========================================
// HOÀN TÁC
// ==========================================

enum LoaiThaoTac {
    KHONG_CO,
    THEM_MON, XOA_MON, SUA_MON,
    THEM_LOP, XOA_LOP, SUA_LOP,
    THEM_SV, XOA_SV, SUA_SV,
    THEM_LTC, XOA_LTC, SUA_LTC,
    HUY_LOP
};

struct UndoHuyLop {
    int* dsMaLTC = nullptr;
    int soLuong = 0;
};

struct ThaoTac {
    LoaiThaoTac loai = KHONG_CO;
    union {
        Monhoc* mon = nullptr;
        Lop* lop;
        Sinhvien* sv;
        Loptinchi* ltc;
        UndoHuyLop* huyLop;
    };
};

struct NodeUndo {
    ThaoTac duLieu;
    NodeUndo* next = nullptr;
};

// Truyền stack bằng tham chiếu, gọi GiaiPhongStackUndo khi dùng xong.
struct StackUndo {
    NodeUndo* top = nullptr;
    int soLuong = 0;
};

void HuyDuLieuThaoTac(ThaoTac& tt);
// Push chuyển quyền sở hữu vào stack. Pop chuyển sang biến tt đang rỗng.
void PushUndo(StackUndo& stack, ThaoTac& tt);
bool PopUndo(StackUndo& stack, ThaoTac& tt);
void GiaiPhongStackUndo(StackUndo& stack);
void BoThaoTacDau(StackUndo& stack);

bool HoanTacMonHoc(StackUndo& stack, DS_MON_HOC& dsMonHoc, const DS_LTC& dsLTC,
    const string& tenFileMonHoc, PhienBanDuLieu& phienBan, string& loi);
bool HoanTacLop(StackUndo& stack, DS_LOP& dsLop, const string& tenFileLopSinhVien,
    PhienBanDuLieu& phienBan, string& loi);
bool HoanTacSinhVien(StackUndo& stack, DS_LOP& dsLop, DS_LTC& dsLTC, const string& maLopDangXem,
    const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan, string& loi);
bool HoanTacLopTinChi(StackUndo& stack, DS_LTC& dsLTC, treeMH dsMonHoc,
    const string& tenFileLopTinChi, PhienBanDuLieu& phienBan, string& loi);
bool HoanTacHuyLop(StackUndo& stack, DS_LTC& dsLTC, const string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, string& loi);

// ==========================================
// KIỂU KẾT QUẢ
// ==========================================

struct BaoCaoDiemLop {
    struct Dong {
        PTRSV node = nullptr;
        double diemTrungBinh = -1.0;
    };
    struct Cot {
        string maMon;
        int tinChi;
        float* diem = nullptr;
    };
    Cot* cotDiem = nullptr;
    int soCot = 0;
    Dong* sinhVien = nullptr;
    int soSinhVien = 0;
};

// ==========================================
// HÀM TIỆN ÍCH
// ==========================================

// Chỉ giải phóng mảng kết quả. Các node được trỏ tới vẫn thuộc danh sách gốc.
template<class T>
void GiaiPhongMang(T*& mang, int& soLuong) {
    delete[] mang;
    mang = nullptr;
    soLuong = 0;
}

string XoaKhoangTrangDauCuoi(const string& chuoi);
string XoaKhoangTrangThua(const string& chuoi);
string ChuyenThanhChuHoa(const string& chuoi);
string ChuyenThanhChuThuong(const string& chuoi);
// Tu khoa da duoc chuyen thanh chu thuong, giu nguyen dau tieng Viet.
bool ChuaTuKhoa(const string& noiDung, const string& tuKhoa);
string ChuanHoaMa(const string& ma);
string ChuanHoa(const string& chuoi);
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
bool XoaLop(DS_LOP& dsLop, string maLop, string& loi);
bool ThemVaLuuLop(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan, Lop lop,
    StackUndo& stack, string& loi);
bool CapNhatVaLuuLop(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string maLop, string tenLopMoi, bool& daThayDoi, StackUndo& stack, string& loi);
bool XoaVaLuuLop(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string maLop, StackUndo& stack, string& loi);
const Lop* LayLopTiepTheo(const DS_LOP& dsLop, int& viTri);
Lop* LocLop(const DS_LOP& dsLop, int& soKetQua, string tuKhoa = {});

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
    string maLop, Sinhvien sinhVien, StackUndo& stack, string& loi);
bool CapNhatVaLuuSinhVien(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string maSV, Sinhvien duLieuMoi, bool& daThayDoi, StackUndo& stack, string& loi);
bool XoaVaLuuSinhVien(DS_LOP& dsLop, DS_LTC& dsLTC, const string& tenFileLopSinhVien,
    PhienBanDuLieu& phienBan, string maSV, StackUndo& stack, string& loi);
bool TimThongTinSinhVien(DS_LOP& dsLop, string maSV, Sinhvien& ketQua, string& maLop);

// Bên gọi chỉ giải phóng mảng con trỏ bằng delete[].
PTRSV* LayDanhSachSinhVien(DS_LOP& dsLop, string maLop, int& soLuong, bool* lopTonTai = nullptr);
void GiaiPhongThuTuSinhVien(DS_LOP& dsLop);
// Mảng thuộc DS_LOP và có thể được thay khi đổi lớp hoặc sửa danh sách.
PTRSV* LaySinhVienTheoMa(DS_LOP& dsLop, string maLop, int& soLuong, bool* lopTonTai = nullptr);
// Mảng kết quả chứa địa chỉ node gốc, phải lọc lại sau khi danh sách thay đổi.
PTRSV* LocSinhVien(DS_LOP& dsLop, string maLop, string tuKhoa, int thuTu,
    int& soKetQua);

// ==========================================
// MÔN HỌC
// ==========================================

void GiaiPhongCayMonHoc(treeMH& root);
void GiaiPhongDanhSachMonHoc(DS_MON_HOC& dsMonHoc);
treeMH TimMonHoc(treeMH root, const string& maMH);
bool ThemMonHoc(treeMH& root, int& n, const DS_LTC& dsLTC, Monhoc monHoc, string& loi);
bool XoaMonHoc(
    treeMH& root,
    int& n,
    string maMH,
    string& loi
);
bool ThemVaLuuMonHoc(DS_MON_HOC& dsMonHoc, const DS_LTC& dsLTC,
    const string& tenFileMonHoc, PhienBanDuLieu& phienBan, Monhoc monHoc, StackUndo& stack, string& loi);
bool CapNhatVaLuuMonHoc(DS_MON_HOC& dsMonHoc, const string& tenFileMonHoc,
    PhienBanDuLieu& phienBan, string maMH, Monhoc duLieuMoi, bool& daThayDoi, StackUndo& stack, string& loi);
bool XoaVaLuuMonHoc(DS_MON_HOC& dsMonHoc, const string& tenFileMonHoc, PhienBanDuLieu& phienBan, string maMH, StackUndo& stack, string& loi);
string LayTenMonHoc(treeMH dsMonHoc, const string& maMH);

// Bên gọi chỉ giải phóng mảng con trỏ bằng delete[].
treeMH* LayDanhSachMonHoc(treeMH root, int n);
// Mảng kết quả chứa địa chỉ node gốc, phải lọc lại sau khi cây môn học thay đổi.
treeMH* LocMonHoc(DS_MON_HOC& dsMonHoc, int& soKetQua,
    string tuKhoa = {}, int lyThuyet = -1, int thucHanh = -1,
    int thuTu = THU_TU_MAC_DINH);

// ==========================================
// LỚP TÍN CHỈ
// ==========================================

bool NienKhoaHopLe(const string& nienKhoa);
string NienKhoaHienTai();
bool HocKyHopLe(int hocKy);
bool NhomHopLe(int nhom);
bool SiSoHopLe(int soSVMin, int soSVMax);
void GiaiPhongDanhSachLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc);
int TimViTriLopTinChiTheoMa(DS_LTC& dsLTC, int maLopTC);
Loptinchi* TimLopTinChiTheoMa(DS_LTC& dsLTC, int maLopTC);
int SoSanhBoKhoaLopTinChi(const Loptinchi& a, const Loptinchi& b);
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
bool XoaLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, int maLopTC, string& loi);
int TinhSoChoTrong(const Loptinchi& lopTinChi);
Loptinchi** LayLopThieuSiSo(DS_LTC& dsLTC, string nienKhoa, int hocKy, int& soKetQua);

bool ThemVaLuuLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, const string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, Loptinchi lopTinChi, StackUndo& stack, string& loi);
bool CapNhatVaLuuLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, const string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, int maLopTC, Loptinchi duLieuMoi, bool& daThayDoi, StackUndo& stack, string& loi);
bool XoaVaLuuLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, const string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, int maLopTC, StackUndo& stack, string& loi);
bool HuyVaLuuLopThieuSiSo(DS_LTC& dsLTC, const string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    Loptinchi* const danhSach[], int soLuong, StackUndo& stack, string& loi);
// Mảng kết quả chứa địa chỉ lớp gốc, phải lọc lại sau khi danh sách thay đổi.
Loptinchi** LocLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, string tuKhoa, string nienKhoa, int nhom, int hocKy,
    int& soKetQua);
string* LayNienKhoa(DS_LTC& dsLTC, int& soKetQua, bool chiLopDangMo = false);
string* LayMaMonDangMo(const DS_LTC& dsLTC, const string& nienKhoa, int hocKy,
    int& soKetQua);
int* LayNhom(const DS_LTC& dsLTC, int& soKetQua);
int* LayNhomDangMo(DS_LTC& dsLTC, const string& nienKhoa, int hocKy, const string& maMon,
    int& soKetQua);
const Loptinchi* LayLopCanChuYTiepTheo(const DS_LTC& dsLTC, int& viTri);

// ==========================================
// ĐĂNG KÝ
// ==========================================

void ChuanBiMangTraCuuDangKy(DS_LTC& dsLTC);
void GiaiPhongMangTraCuuDangKy(DS_LTC& dsLTC);
void GiaiPhongDanhSachDangKy(DS_LTC& dsLTC, Loptinchi& lop);
int TimViTriDangKyDauTien(DS_LTC& dsLTC, const string& maSV);
// Mã sinh viên đã chuẩn hóa.
PTRDK TimDangKy(DS_LTC& dsLTC, int maLopTC, const string& maSV);
bool SinhVienDaDangKy(DS_LTC& dsLTC, string maSV);

bool DangKyLopTinChi(
    DS_LTC& dsLTC,
    DS_LOP& dsLop,
    int maLopTC,
    string maSV,
    string& loi
);
bool DangKyVaLuu(DS_LTC& dsLTC, DS_LOP& dsLop, const string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    int maLopTC, string maSV, string& loi);
// Chuẩn hóa maSV và trả vị trí đăng ký đầu tiên, hoặc -1 nếu chưa có đăng ký.
int BatDauDuyetLopDangKy(DS_LTC& dsLTC, string& maSV);
// Trước lượt duyệt, đặt viTriLop = 0 và viTriDangKy bằng kết quả của BatDauDuyetLopDangKy.
// Dùng lại maSV đã chuẩn hóa và hai vị trí được hàm cập nhật. Giữ nguyên dữ liệu gốc.
const Loptinchi* LayDongLopDangKyTiepTheo(const DS_LTC& dsLTC, const string& maSV,
    const string& nienKhoa, int hocKy, int& viTriLop, int& viTriDangKy, bool& daDangKy);
// Duyệt trực tiếp danh sách đăng ký gốc trong lúc dữ liệu không thay đổi.
PTRDK BatDauDanhSachDangKy(DS_LTC& dsLTC, int maLop, string& tuKhoa,
    int& tongSo, bool& lopDaHuy, string& loi);
bool LayDongDangKyTiepTheo(DS_LOP& dsLop, PTRDK& node, const string& tuKhoa,
    bool lopDaHuy, string& maSV, string& hoTen, string& trangThai,
    bool& conHieuLuc, string& loi);

// ==========================================
// ĐIỂM VÀ BÁO CÁO
// ==========================================

bool DiemHopLe(float diem);
string DiemThanhChuoi(float diem);
void BoBanNhapDiem(BanNhapDiem& banNhap);
PTRDK BatDauNhapDiem(DS_LTC& dsLTC, string nienKhoa, int hocKy, string maMH,
    int nhom, string& loi);
bool LayDongNhapDiemTiepTheo(DS_LOP& dsLop, BanNhapDiem& banNhap, PTRDK& node,
    int& viTri, string& maSV, string& ho, string& ten, float& diem);
bool SuaBanNhapDiem(BanNhapDiem& banNhap, int viTri, string diemNhap, string& loi);
bool CoDiemChuaLuu(const BanNhapDiem& banNhap);
bool LuuDiem(DS_LTC& dsLTC, const string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, string& loi);
// Duyệt trực tiếp danh sách đăng ký còn hiệu lực, kể cả sinh viên chưa có điểm.
PTRDK BatDauBangDiemIn(DS_LTC& dsLTC, string nienKhoa, int hocKy, string maMH, int nhom,
    string& loi);
bool LayDongDiemInTiepTheo(DS_LOP& dsLop, PTRDK& node, string& maSV,
    string& ho, string& ten, float& diem);

void LapBaoCaoDiem(DS_LOP& dsLop, DS_LTC& dsLTC, treeMH dsMonHoc, int soMonHoc, string maLop,
    string& loi, BaoCaoDiemLop& baoCao);
void GiaiPhongBaoCaoDiem(BaoCaoDiemLop& baoCao);

// ==========================================
// XỬ LÝ TỆP
// ==========================================

bool DocDanhSachMonHoc(string tenFile, treeMH& dsMonHoc, int& n, const DS_LTC& dsLTC, string& loi);
bool GhiDanhSachMonHoc(string tenFile, treeMH dsMonHoc, string& loi);
bool NapDanhSachMonHoc(DS_MON_HOC& dsMonHoc, const DS_LTC& dsLTC,
    string& tenFileMonHoc, PhienBanDuLieu& phienBan, string tenFile, string& loi);

bool DocDanhSachLopSinhVien(string tenFile, DS_LOP& dsLop, string& loi);
bool GhiDanhSachLopSinhVien(string tenFile, DS_LOP& dsLop, string& loi);
bool NapDanhSachLopSinhVien(DS_LOP& dsLop, string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string tenFile, string& loi);

bool DocDanhSachLopTinChi(string tenFile, DS_LTC& dsLTC, treeMH dsMonHoc, string& loi);
bool GhiDanhSachLopTinChi(string tenFile, DS_LTC& dsLTC, string& loi,
                         Loptinchi* lopNhapDiem = nullptr,
                         const float diemMoi[] = nullptr);
bool NapDanhSachLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, string tenFile, string& loi);
