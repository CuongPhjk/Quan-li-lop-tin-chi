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

// ==========================================
// ĐĂNG KÝ LỚP TÍN CHỈ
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
    if (TimSinhVienTheoMa(dsLop, maDaChuanHoa) == nullptr) {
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
    ChuanBiMangTraCuuDangKy(dsLTC);
    int viTriChen = TimViTriChenDangKy(dsLTC, maDaChuanHoa, 0);
    PTRDK dangKyCu = nullptr;
    bool trungMon = false;

    for (int i = viTriChen; i < dsLTC.soLuongTraCuu
         && dsLTC.dsTraCuu[i].node->dk.MASV == maDaChuanHoa; ++i) {
        TraCuuDangKy& muc = dsLTC.dsTraCuu[i];
        Loptinchi& lopDaDangKy = *muc.lopTinChi;

        if (lopDaDangKy.MALOPTC == maLopTC) {
            dangKyCu = muc.node;
            if (!dangKyCu->dk.HUYDK) {
                loi = "Sinh viên đã đăng ký lớp tín chỉ này.";
                return false;
            }
        }
        if (lopDaDangKy.MALOPTC < maLopTC) {
            viTriChen = i + 1;
        }
        if (!lopDaDangKy.HUYLOP && !muc.node->dk.HUYDK
            && lopDaDangKy.MAMH == lop->MAMH
            && lopDaDangKy.NIENKHOA == lop->NIENKHOA
            && lopDaDangKy.HOCKY == lop->HOCKY) {
            trungMon = true;
        }
    }

    if (lop->soDangKyHieuLuc >= lop->SOSVMAX) {
        loi = "Lớp tín chỉ đã hết chỗ.";
        return false;
    }
    if (trungMon) {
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

// ==========================================
// CẬP NHẬT VÀ LƯU FILE ĐĂNG KÝ
// ==========================================

bool DangKyVaLuu(DS_LTC& dsLTC, DS_LOP& dsLop, const string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    int maLopTC, string maSV, string& loi) {
    if (!DangKyLopTinChi(dsLTC, dsLop, maLopTC, maSV, loi)) {
        return false;
    }
    ++phienBan.dangKy;
    return GhiDanhSachLopTinChi(tenFileLopTinChi, dsLTC, loi);
}

// ==========================================
// LẤY DANH SÁCH VÀ THÔNG TIN ĐĂNG KÝ
// ==========================================

int BatDauDuyetLopDangKy(DS_LTC& dsLTC, string& maSV) {
    maSV = ChuanHoaMa(maSV);
    if (dsLTC.n == 0) return -1;
    return TimViTriDangKyDauTien(dsLTC, maSV);
}

const Loptinchi* LayDongLopDangKyTiepTheo(const DS_LTC& dsLTC, const string& maSV,
    const string& nienKhoa, int hocKy, int& viTriLop, int& viTriDangKy, bool& daDangKy) {
    daDangKy = false;
    if (nienKhoa.empty() || hocKy <= 0) return nullptr;

    while (viTriLop < dsLTC.n) {
        const Loptinchi* lop = dsLTC.nodes[viTriLop++];
        if (lop->HUYLOP || lop->NIENKHOA != nienKhoa || lop->HOCKY != hocKy) continue;

        // Lớp tín chỉ và đoạn đăng ký của sinh viên đều tăng theo mã lớp.
        while (viTriDangKy >= 0 && viTriDangKy < dsLTC.soLuongTraCuu) {
            const TraCuuDangKy& muc = dsLTC.dsTraCuu[viTriDangKy];
            if (muc.node->dk.MASV != maSV || muc.lopTinChi->MALOPTC > lop->MALOPTC) break;

            ++viTriDangKy;
            if (muc.lopTinChi == lop) {
                daDangKy = !muc.node->dk.HUYDK;
                break;
            }
        }

        return lop;
    }

    return nullptr;
}

string TrangThaiSinhVienDangKy(const DangKy& dangKy, bool lopDaHuy, bool& conHieuLuc) {
    conHieuLuc = !dangKy.HUYDK && !lopDaHuy;
    if (dangKy.HUYDK) return "Đã hủy";
    if (lopDaHuy) return "Lớp đã hủy";
    return "Đang đăng ký";
}

PTRDK BatDauDanhSachDangKy(DS_LTC& dsLTC, int maLop, string& tuKhoa,
    int& tongSo, bool& lopDaHuy, string& loi) {
    loi.clear();
    tongSo = 0;
    lopDaHuy = false;
    Loptinchi* lop = TimLopTinChiTheoMa(dsLTC, maLop);
    if (lop == nullptr) {
        loi = "Không tìm thấy lớp tín chỉ.";
        return nullptr;
    }

    tuKhoa = ChuyenThanhChuThuong(XoaKhoangTrangDauCuoi(tuKhoa));
    tongSo = lop->soDangKy;
    lopDaHuy = lop->HUYLOP;
    return lop->dssvdk;
}

bool LayDongDangKyTiepTheo(DS_LOP& dsLop, PTRDK& node, const string& tuKhoa,
    bool lopDaHuy, string& maSV, string& hoTen, string& trangThai,
    bool& conHieuLuc, string& loi) {
    loi.clear();
    while (node != nullptr) {
        PTRDK hienTai = node;
        node = node->next;

        PTRSV sinhVien = TimSinhVienTheoMa(dsLop, hienTai->dk.MASV);
        if (sinhVien == nullptr) {
            loi = "Không tìm thấy thông tin sinh viên " + hienTai->dk.MASV;
            node = nullptr;
            return false;
        }

        maSV = hienTai->dk.MASV;
        hoTen = sinhVien->sv.HO + " " + sinhVien->sv.TEN;
        if (!ChuaTuKhoa(maSV, tuKhoa) && !ChuaTuKhoa(hoTen, tuKhoa)) continue;

        trangThai = TrangThaiSinhVienDangKy(hienTai->dk, lopDaHuy, conHieuLuc);
        return true;
    }
    return false;
}

// ==========================================
// GIẢI PHÓNG DANH SÁCH ĐĂNG KÝ
// ==========================================

void GiaiPhongDanhSachDangKy(DS_LTC& dsLTC, Loptinchi& lop) {
    if (dsLTC.banNhap.maLopDangMo == lop.MALOPTC) BoBanNhapDiem(dsLTC.banNhap);
    if (lop.dssvdk != nullptr) {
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
