#include "../KhaiBao.h"
#include "../utils/MergeSort.h"

// ==========================================
// MẢNG TRA CỨU VÀ TÌM KIẾM ĐĂNG KÝ
// ==========================================

bool DangKyDungTruoc(const TraCuuDangKy& a, const TraCuuDangKy& b) {
    if (a.node->dk.MASV != b.node->dk.MASV)
        return a.node->dk.MASV < b.node->dk.MASV;
    return a.lopTinChi->MALOPTC < b.lopTinChi->MALOPTC;
}

void ChuanBiMangTraCuuDangKy(DS_LTC& dsLTC) {
    if (dsLTC.daTaoTraCuu) return;

    int soLuong = 0;
    for (int i = 0; i < dsLTC.n; ++i)
        soLuong += dsLTC.nodes[i]->soDangKy;

    TraCuuDangKy* mang = soLuong > 0 ? new TraCuuDangKy[soLuong] : nullptr;
    int k = 0;
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi* lop = dsLTC.nodes[i];
        for (PTRDK node = lop->dssvdk; node != nullptr; node = node->next) {
            mang[k++] = {node, lop, i};
        }
    }
    MergeSort(mang, soLuong, DangKyDungTruoc);
    dsLTC.dsTraCuu = mang;
    dsLTC.soLuongTraCuu = soLuong;
    dsLTC.sucChuaTraCuu = soLuong;
    dsLTC.daTaoTraCuu = true;
}

void MoRongMangTraCuuDangKy(DS_LTC& dsLTC) {
    if (dsLTC.soLuongTraCuu < dsLTC.sucChuaTraCuu) return;
    int sucChua = dsLTC.sucChuaTraCuu == 0 ? 1 : dsLTC.sucChuaTraCuu * 2;
    TraCuuDangKy* mangMoi = new TraCuuDangKy[sucChua];
    for (int i = 0; i < dsLTC.soLuongTraCuu; ++i)
        mangMoi[i] = dsLTC.dsTraCuu[i];
    delete[] dsLTC.dsTraCuu;
    dsLTC.dsTraCuu = mangMoi;
    dsLTC.sucChuaTraCuu = sucChua;
}

void GiaiPhongMangTraCuuDangKy(DS_LTC& dsLTC) {
    delete[] dsLTC.dsTraCuu;
    dsLTC.dsTraCuu = nullptr;
    dsLTC.soLuongTraCuu = 0;
    dsLTC.sucChuaTraCuu = 0;
    dsLTC.daTaoTraCuu = false;
}

int TimViTriChenDangKy(DS_LTC& dsLTC, const string& maSV, int maLopTC) {
    int trai = 0;
    int phai = dsLTC.soLuongTraCuu;
    while (trai < phai) {
        int giua = trai + (phai - trai) / 2;
        TraCuuDangKy& muc = dsLTC.dsTraCuu[giua];
        if (muc.node->dk.MASV < maSV
            || (muc.node->dk.MASV == maSV && muc.lopTinChi->MALOPTC < maLopTC)) {
            trai = giua + 1;
        } else {
            phai = giua;
        }
    }
    return trai;
}

int TimViTriDangKyDauTien(DS_LTC& dsLTC, const string& maSV) {
    ChuanBiMangTraCuuDangKy(dsLTC);
    // Mã lớp tín chỉ luôn dương, nên 0 tìm được đăng ký đầu tiên của sinh viên.
    int viTri = TimViTriChenDangKy(dsLTC, maSV, 0);
    if (viTri < dsLTC.soLuongTraCuu && dsLTC.dsTraCuu[viTri].node->dk.MASV == maSV)
        return viTri;
    return -1;
}

PTRDK TimDangKy(DS_LTC& dsLTC, int maLopTC, const string& maSV, int& viTriChen) {
    ChuanBiMangTraCuuDangKy(dsLTC);
    viTriChen = TimViTriChenDangKy(dsLTC, maSV, maLopTC);
    if (viTriChen < dsLTC.soLuongTraCuu) {
        TraCuuDangKy& muc = dsLTC.dsTraCuu[viTriChen];
        if (muc.node->dk.MASV == maSV && muc.lopTinChi->MALOPTC == maLopTC)
            return muc.node;
    }
    return nullptr;
}

bool SinhVienDaDangKy(DS_LTC& dsLTC, string maSV) {
    return TimViTriDangKyDauTien(dsLTC, ChuanHoaMa(maSV)) >= 0;
}

bool SinhVienDaDangKyMonTrongHocKy(
    DS_LTC& dsLTC,
    string maSV,
    string maMH,
    string nienKhoa,
    int hocKy,
    int maLopTCBoQua
) {
    string maMonDaChuanHoa = ChuanHoaMa(maMH);
    string nienKhoaDaChuanHoa = XoaKhoangTrangDauCuoi(nienKhoa);
    maSV = ChuanHoaMa(maSV);
    int viTri = TimViTriDangKyDauTien(dsLTC, maSV);
    for (int i = viTri; i >= 0 && i < dsLTC.soLuongTraCuu
         && dsLTC.dsTraCuu[i].node->dk.MASV == maSV; ++i) {
        TraCuuDangKy& muc = dsLTC.dsTraCuu[i];
        Loptinchi& lop = *muc.lopTinChi;
        if (lop.MALOPTC != maLopTCBoQua && !lop.HUYLOP && !muc.node->dk.HUYDK
            && lop.NIENKHOA == nienKhoaDaChuanHoa && lop.HOCKY == hocKy
            && lop.MAMH == maMonDaChuanHoa) return true;
    }
    return false;
}

// ==========================================
// ĐĂNG KÝ VÀ HỦY ĐĂNG KÝ
// ==========================================

bool DangKyLopTinChi(
    DS_LTC& dsLTC,
    DS_LOP& dsLop,
    int maLopTC,
    string maSV,
    string& loi
) {
    loi.clear();
    string maDaChuanHoa = ChuanHoaMa(maSV);
    int viTriLop;
    if (TimSinhVienToanTruong(dsLop, maDaChuanHoa, viTriLop) == nullptr) {
        loi = "Mã sinh viên không tồn tại.";
        return false;
    }
    int viTriLopTC = TimViTriLopTinChiTheoMa(dsLTC, maLopTC);
    if (viTriLopTC < 0) {
        loi = "Không tìm thấy lớp tín chỉ.";
        return false;
    }
    Loptinchi* lop = dsLTC.nodes[viTriLopTC];
    if (lop->HUYLOP) {
        loi = "Lớp tín chỉ đã bị hủy.";
        return false;
    }
    int viTriChen;
    PTRDK dangKyCu = TimDangKy(dsLTC, maLopTC, maDaChuanHoa, viTriChen);
    if (dangKyCu != nullptr && !dangKyCu->dk.HUYDK) {
        loi = "Sinh viên đã đăng ký lớp tín chỉ này.";
        return false;
    }
    if (!LopTinChiConCho(*lop)) {
        loi = "Lớp tín chỉ đã hết chỗ.";
        return false;
    }
    if (SinhVienDaDangKyMonTrongHocKy(
        dsLTC, maDaChuanHoa, lop->MAMH,
        lop->NIENKHOA, lop->HOCKY, lop->MALOPTC
    )) {
        loi = "Sinh viên đã đăng ký môn học này trong cùng học kỳ.";
        return false;
    }
    if (dangKyCu != nullptr) {
        dangKyCu->dk.HUYDK = false;
        dangKyCu->dk.DIEM = -1.0F;
        ++lop->soDangKyHieuLuc;
        return true;
    }

    MoRongMangTraCuuDangKy(dsLTC);
    PTRDK nodeMoi = new nodeDK{{maDaChuanHoa, -1.0F, false}, nullptr};
    if (lop->dssvdk == nullptr) {
        lop->dssvdk = nodeMoi;
    } else {
        PTRDK cuoi = lop->dssvdk;
        while (cuoi->next != nullptr) cuoi = cuoi->next;
        cuoi->next = nodeMoi;
    }
    for (int i = dsLTC.soLuongTraCuu; i > viTriChen; --i)
        dsLTC.dsTraCuu[i] = dsLTC.dsTraCuu[i - 1];
    dsLTC.dsTraCuu[viTriChen] = {nodeMoi, lop, viTriLopTC};
    ++dsLTC.soLuongTraCuu;
    ++lop->soDangKy;
    ++lop->soDangKyHieuLuc;
    return true;
}

bool HuyDangKy(
    DS_LTC& dsLTC,
    int maLopTC,
    string maSV,
    string& loi
) {
    loi.clear();
    Loptinchi* lop = TimLopTinChiTheoMa(dsLTC, maLopTC);
    if (lop == nullptr) {
        loi = "Không tìm thấy lớp tín chỉ.";
        return false;
    }
    int viTriDangKy;
    PTRDK dangKy = TimDangKy(dsLTC, maLopTC, ChuanHoaMa(maSV), viTriDangKy);
    if (dangKy == nullptr || dangKy->dk.HUYDK) {
        loi = "Sinh viên chưa đăng ký lớp tín chỉ này.";
        return false;
    }
    dangKy->dk.HUYDK = true;
    --lop->soDangKyHieuLuc;
    return true;
}

// ==========================================
// CẬP NHẬT VÀ LƯU FILE ĐĂNG KÝ
// ==========================================

static bool LuuDanhSachDangKy(DS_LTC& dsLTC, const string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    string& loi) {
    ++phienBan.dangKy;
    return tenFileLopTinChi.empty()
        || GhiDanhSachLopTinChi(
            tenFileLopTinChi, dsLTC, loi
        );
}

bool DangKyVaLuu(DS_LTC& dsLTC, DS_LOP& dsLop, const string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    int maLopTC, string maSV, string& loi) {
    if (!DangKyLopTinChi(dsLTC, dsLop, maLopTC, maSV, loi)) {
        return false;
    }
    return LuuDanhSachDangKy(dsLTC, tenFileLopTinChi, phienBan, loi);
}

bool HuyDangKyVaLuu(DS_LTC& dsLTC, const string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    int maLopTC, string maSV, string& loi) {
    if (!HuyDangKy(dsLTC, maLopTC, maSV, loi)) return false;
    return LuuDanhSachDangKy(dsLTC, tenFileLopTinChi, phienBan, loi);
}

// ==========================================
// HỖ TRỢ MẢNG DANH SÁCH SINH VIÊN ĐĂNG KÝ
// ==========================================

void GiaiPhongMangSinhVienDangKy(DS_LTC& dsLTC) {
    delete[] dsLTC.mangSinhVienDangKy;
    dsLTC.mangSinhVienDangKy = nullptr;
    dsLTC.sucChuaSinhVienDangKy = 0;
}

PTRDK* ChuanBiMangSinhVienDangKy(DS_LTC& dsLTC, int sucChua) {
    if (sucChua > dsLTC.sucChuaSinhVienDangKy) {
        GiaiPhongMangSinhVienDangKy(dsLTC);
        dsLTC.mangSinhVienDangKy = new PTRDK[sucChua];
        dsLTC.sucChuaSinhVienDangKy = sucChua;
    }
    return dsLTC.mangSinhVienDangKy;
}

// ==========================================
// LẤY DANH SÁCH VÀ THÔNG TIN ĐĂNG KÝ
// ==========================================

void LayLopDangKy(DS_LTC& dsLTC, string maSV, const string& nienKhoa, int hocKy,
    MangKetQua<Loptinchi*>& lopDangMo, MangKetQua<Loptinchi*>& lopDaDangKy) {
    GiaiPhongMangKetQua(lopDangMo);
    GiaiPhongMangKetQua(lopDaDangKy);
    if (dsLTC.n == 0 || nienKhoa.empty() || hocKy <= 0) return;

    maSV = ChuanHoaMa(maSV);
    int viTri = TimViTriDangKyDauTien(dsLTC, maSV);
    int cuoi = viTri;
    while (cuoi >= 0 && cuoi < dsLTC.soLuongTraCuu
           && dsLTC.dsTraCuu[cuoi].node->dk.MASV == maSV) ++cuoi;

    lopDangMo.phanTu = new Loptinchi*[dsLTC.n];
    if (viTri < cuoi) lopDaDangKy.phanTu = new Loptinchi*[cuoi - viTri];
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi* lop = dsLTC.nodes[i];
        if (lop->HUYLOP || lop->NIENKHOA != nienKhoa || lop->HOCKY != hocKy) continue;
        lopDangMo[lopDangMo.soLuong++] = lop;

        // Hai danh sách đều tăng theo mã lớp tín chỉ trong đoạn đang xét.
        while (viTri < cuoi && dsLTC.dsTraCuu[viTri].lopTinChi->MALOPTC < lop->MALOPTC)
            ++viTri;
        if (viTri < cuoi && dsLTC.dsTraCuu[viTri].lopTinChi == lop
            && !dsLTC.dsTraCuu[viTri].node->dk.HUYDK) {
            lopDaDangKy[lopDaDangKy.soLuong++] = lop;
        }
    }
}

const PTRDK* LaySinhVienDangKy(DS_LTC& dsLTC, DS_LOP& dsLop, int maLop, string tuKhoa,
    int& soLuong, int& tongSo, bool& lopDaHuy, string& loi) {
    loi.clear();
    soLuong = 0;
    tongSo = 0;
    lopDaHuy = false;
    Loptinchi* lop = TimLopTinChiTheoMa(dsLTC, maLop);
    if (lop == nullptr) {
        loi = "Không tìm thấy lớp tín chỉ.";
        return nullptr;
    }

    PTRDK* danhSach = ChuanBiMangSinhVienDangKy(dsLTC, lop->soDangKy);
    tuKhoa = ChuyenThanhChuThuong(XoaKhoangTrangDauCuoi(tuKhoa));
    int soKhop = 0;
    for (PTRDK node = lop->dssvdk; node != nullptr; node = node->next) {
        const string& maSV = node->dk.MASV;
        PTRSV sinhVien = TimSinhVienTheoMa(dsLop, maSV);
        if (sinhVien == nullptr) {
            loi = "Không tìm thấy thông tin sinh viên " + maSV;
            return nullptr;
        }
        if (ChuaTuKhoa(maSV, tuKhoa) || ChuaTuKhoa(sinhVien->sv.HO + " " + sinhVien->sv.TEN, tuKhoa)) {
            danhSach[soKhop++] = node;
        }
    }
    soLuong = soKhop;
    tongSo = lop->soDangKy;
    lopDaHuy = lop->HUYLOP;
    return soLuong > 0 ? danhSach : nullptr;
}

string LayHoTenSinhVienDangKy(DS_LOP& dsLop, const string& maSV) {
    PTRSV node = TimSinhVienTheoMa(dsLop, maSV);
    if (node == nullptr) return "";
    return node->sv.HO + " " + node->sv.TEN;
}

string TrangThaiSinhVienDangKy(const DangKy& dangKy, bool lopDaHuy, bool& conHieuLuc) {
    conHieuLuc = !dangKy.HUYDK && !lopDaHuy;
    if (dangKy.HUYDK) return "Đã hủy";
    if (lopDaHuy) return "Lớp đã hủy";
    return "Đang đăng ký";
}

// ==========================================
// GIẢI PHÓNG DANH SÁCH ĐĂNG KÝ
// ==========================================

void GiaiPhongDanhSachDangKy(DS_LTC& dsLTC, Loptinchi& lop) {
    if (dsLTC.banNhap.maLopDangMo == lop.MALOPTC) BoBanNhapDiem(dsLTC.banNhap);
    if (lop.dssvdk != nullptr) {
        GiaiPhongMangSinhVienDangKy(dsLTC);
        GiaiPhongMangTraCuuDangKy(dsLTC);
    }
    while (lop.dssvdk != nullptr) {
        PTRDK nodeCanXoa = lop.dssvdk;
        lop.dssvdk = lop.dssvdk->next;
        delete nodeCanXoa;
    }
    lop.soDangKyHieuLuc = 0;
    lop.soDangKy = 0;
}
