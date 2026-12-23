#include "../KhaiBao.h"
#include "../utils/MergeSort.h"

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

int TimViTriChenDangKy(DS_LTC& dsLTC, const string& maSV, int maLopTC) {
    int trai = 0;
    int phai = dsLTC.soLuongTraCuu;
    while (trai < phai) {
        int giua = trai + (phai - trai) / 2;
        const TraCuuDangKy& muc = dsLTC.dsTraCuu[giua];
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

PTRDK TimDangKy(DS_LTC& dsLTC, int maLopTC, const string& maSV, int& viTriChen) {
    ChuanBiMangTraCuuDangKy(dsLTC);
    viTriChen = TimViTriChenDangKy(dsLTC, maSV, maLopTC);
    if (viTriChen < dsLTC.soLuongTraCuu) {
        const TraCuuDangKy& muc = dsLTC.dsTraCuu[viTriChen];
        if (muc.node->dk.MASV == maSV && muc.lopTinChi->MALOPTC == maLopTC)
            return muc.node;
    }
    return nullptr;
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
        const TraCuuDangKy& muc = dsLTC.dsTraCuu[i];
        const Loptinchi& lop = *muc.lopTinChi;
        if (lop.MALOPTC != maLopTCBoQua && !lop.HUYLOP && !muc.node->dk.HUYDK
            && lop.NIENKHOA == nienKhoaDaChuanHoa && lop.HOCKY == hocKy
            && lop.MAMH == maMonDaChuanHoa) return true;
    }
    return false;
}

bool LopTinChiConCho(const Loptinchi& lopTinChi) {
    return !lopTinChi.HUYLOP
        && lopTinChi.soDangKyHieuLuc < lopTinChi.SOSVMAX;
}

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

void LayLopDangKy(DS_LTC& dsLTC, treeMH dsMonHoc, string maSV, const string& nienKhoa, int hocKy,
    MangKetQua<LopDangKy>& ketQua) {
    GiaiPhongMangKetQua(ketQua);
    maSV = ChuanHoaMa(maSV);
    if (nienKhoa.empty() || hocKy <= 0) return;
    MangKetQua<Loptinchi*> danhSach;
    LayLopTinChiTheoKy(dsLTC, nienKhoa, hocKy, danhSach);
    if (danhSach.empty()) {
        GiaiPhongMangKetQua(danhSach);
        return;
    }
    ketQua.phanTu = new LopDangKy[danhSach.size()];

    int viTri = TimViTriDangKyDauTien(dsLTC, maSV);
    int cuoi = viTri;
    while (cuoi >= 0 && cuoi < dsLTC.soLuongTraCuu
           && dsLTC.dsTraCuu[cuoi].node->dk.MASV == maSV) ++cuoi;
    for (int i = 0; i < danhSach.size(); ++i) {
        Loptinchi* lopTinChi = danhSach[i];
        const Loptinchi& lop = *lopTinChi;
        if (lop.HUYLOP) continue;
        // Hai danh sách đều tăng theo mã lớp tín chỉ trong đoạn đang xét.
        while (viTri < cuoi && dsLTC.dsTraCuu[viTri].lopTinChi->MALOPTC < lop.MALOPTC)
            ++viTri;
        bool daDangKy = viTri < cuoi && dsLTC.dsTraCuu[viTri].lopTinChi == lopTinChi
            && !dsLTC.dsTraCuu[viTri].node->dk.HUYDK;
        treeMH mon = TimMonHoc(dsMonHoc, lop.MAMH);
        ketQua[ketQua.soLuong++] = {lop.MALOPTC, lop.MAMH, mon ? mon->mh.TENMH : lop.MAMH,
                         lop.NHOM, lop.soDangKyHieuLuc, TinhSoChoTrong(lop), daDangKy};
    }
    GiaiPhongMangKetQua(danhSach);
}

void LaySinhVienDangKy(DS_LTC& dsLTC, DS_LOP& dsLop, int maLop, string& loi,
    MangKetQua<DongDangKy>& ketQua) {
    GiaiPhongMangKetQua(ketQua);
    loi.clear();
    Loptinchi* lop = TimLopTinChiTheoMa(dsLTC, maLop);
    if (lop == nullptr) {
        loi = "Không tìm thấy lớp tín chỉ.";
        return;
    }

    if (lop->soDangKy > 0) ketQua.phanTu = new DongDangKy[lop->soDangKy];
    for (PTRDK node = lop->dssvdk; node != nullptr; node = node->next) {
        const DangKy& dangKy = node->dk;
        int viTriLop;
        PTRSV nodeSinhVien = TimSinhVienToanTruong(dsLop, dangKy.MASV, viTriLop);
        if (nodeSinhVien == nullptr) {
            loi = "Không tìm thấy thông tin sinh viên " + dangKy.MASV;
            GiaiPhongMangKetQua(ketQua);
            return;
        }
        const Sinhvien& sinhVien = nodeSinhVien->sv;
        string hoTen = sinhVien.HO + " " + sinhVien.TEN;
        TrangThaiDangKy trangThai = dangKy.HUYDK ? TrangThaiDangKy::DaHuyDangKy
            : lop->HUYLOP ? TrangThaiDangKy::LopDaHuy : TrangThaiDangKy::DangDangKy;
        ketQua[ketQua.soLuong++] = {dangKy.MASV, hoTen, trangThai};
    }
}

void LocSinhVienDangKy(const MangKetQua<DongDangKy>& danhSach, string tuKhoa,
    MangKetQua<DongDangKy>& ketQua) {
    tuKhoa = ChuyenThanhChuThuong(XoaKhoangTrangDauCuoi(tuKhoa));
    DongDangKy* daLoc = danhSach.empty() ? nullptr : new DongDangKy[danhSach.size()];
    int soLuong = 0;
    for (int i = 0; i < danhSach.size(); ++i) {
        const DongDangKy& dong = danhSach[i];
        if (ChuaTuKhoa(dong.maSV, tuKhoa) || ChuaTuKhoa(dong.hoTen, tuKhoa)) daLoc[soLuong++] = dong;
    }
    GiaiPhongMangKetQua(ketQua);
    ketQua.phanTu = daLoc;
    ketQua.soLuong = soLuong;
}

void GiaiPhongMangTraCuuDangKy(DS_LTC& dsLTC) {
    delete[] dsLTC.dsTraCuu;
    dsLTC.dsTraCuu = nullptr;
    dsLTC.soLuongTraCuu = 0;
    dsLTC.sucChuaTraCuu = 0;
    dsLTC.daTaoTraCuu = false;
}

void GiaiPhongDanhSachDangKy(DS_LTC& dsLTC, Loptinchi& lop) {
    if (lop.dssvdk != nullptr) GiaiPhongMangTraCuuDangKy(dsLTC);
    while (lop.dssvdk != nullptr) {
        PTRDK nodeCanXoa = lop.dssvdk;
        lop.dssvdk = lop.dssvdk->next;
        delete nodeCanXoa;
    }
    lop.soDangKyHieuLuc = 0;
    lop.soDangKy = 0;
}
