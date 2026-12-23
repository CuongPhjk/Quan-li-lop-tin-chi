#include "../KhaiBao.h"
#include "../utils/MergeSort.h"

void ChuanHoaThongTinLopTinChi(Loptinchi& lopTinChi) {
    lopTinChi.MAMH = ChuanHoaMa(lopTinChi.MAMH);
    lopTinChi.NIENKHOA = XoaKhoangTrangDauCuoi(lopTinChi.NIENKHOA);
}

int SoSanhBoKhoaLopTinChi(const Loptinchi& a, const Loptinchi& b) {
    if (a.NIENKHOA != b.NIENKHOA) return a.NIENKHOA < b.NIENKHOA ? -1 : 1;
    if (a.HOCKY != b.HOCKY) return a.HOCKY < b.HOCKY ? -1 : 1;
    if (a.MAMH != b.MAMH) return a.MAMH < b.MAMH ? -1 : 1;
    if (a.NHOM != b.NHOM) return a.NHOM < b.NHOM ? -1 : 1;
    return 0;
}

bool LopTinChiTheoBoKhoaDungTruoc(Loptinchi* a, Loptinchi* b) {
    return SoSanhBoKhoaLopTinChi(*a, *b) < 0;
}

bool LopTinChiTheoMaDungTruoc(Loptinchi* a, Loptinchi* b) {
    return a->MALOPTC < b->MALOPTC;
}

void ChuanBiMangLopTinChiTheoBoKhoa(DS_LTC& dsLTC) {
    if (dsLTC.dsTheoBoKhoa != nullptr || dsLTC.n == 0) return;
    dsLTC.dsTheoBoKhoa = new Loptinchi*[dsLTC.n];
    dsLTC.sucChuaBoKhoa = dsLTC.n;
    for (int i = 0; i < dsLTC.n; ++i) dsLTC.dsTheoBoKhoa[i] = dsLTC.nodes[i];
    MergeSort(dsLTC.dsTheoBoKhoa, dsLTC.n, LopTinChiTheoBoKhoaDungTruoc);
}

int TimViTriChenTheoMa(DS_LTC& dsLTC, int maLopTC) {
    int trai = 0, phai = dsLTC.n;
    while (trai < phai) {
        int giua = trai + (phai - trai) / 2;
        if (dsLTC.nodes[giua]->MALOPTC < maLopTC) trai = giua + 1;
        else phai = giua;
    }
    return trai;
}

int TimViTriLopTinChiTheoMa(DS_LTC& dsLTC, int maLopTC) {
    int viTri = TimViTriChenTheoMa(dsLTC, maLopTC);
    return viTri < dsLTC.n && dsLTC.nodes[viTri]->MALOPTC == maLopTC ? viTri : -1;
}

int TimViTriChenTheoBoKhoa(DS_LTC& dsLTC, const Loptinchi& khoa) {
    ChuanBiMangLopTinChiTheoBoKhoa(dsLTC);
    int trai = 0, phai = dsLTC.n;
    while (trai < phai) {
        int giua = trai + (phai - trai) / 2;
        if (SoSanhBoKhoaLopTinChi(*dsLTC.dsTheoBoKhoa[giua], khoa) < 0) trai = giua + 1;
        else phai = giua;
    }
    return trai;
}

void MoRongMangBoKhoa(DS_LTC& dsLTC) {
    if (dsLTC.n < dsLTC.sucChuaBoKhoa) return;
    int sucChua = dsLTC.sucChuaBoKhoa == 0 ? 1 : dsLTC.sucChuaBoKhoa * 2;
    if (sucChua > MAXLTC) sucChua = MAXLTC;
    Loptinchi** mangMoi = new Loptinchi*[sucChua];
    for (int i = 0; i < dsLTC.n; ++i) mangMoi[i] = dsLTC.dsTheoBoKhoa[i];
    delete[] dsLTC.dsTheoBoKhoa;
    dsLTC.dsTheoBoKhoa = mangMoi;
    dsLTC.sucChuaBoKhoa = sucChua;
}

void ChenLopTheoBoKhoa(DS_LTC& dsLTC, int viTri, Loptinchi* lop) {
    for (int i = dsLTC.n; i > viTri; --i) dsLTC.dsTheoBoKhoa[i] = dsLTC.dsTheoBoKhoa[i - 1];
    dsLTC.dsTheoBoKhoa[viTri] = lop;
}

// Chỉ dùng các khóa liên tiếp từ niên khóa đến mã môn để tìm đoạn.
int SoSanhTienToLopTinChi(const Loptinchi& lop, const string& nienKhoa,
                         int hocKy, const string& maMon) {
    if (lop.NIENKHOA != nienKhoa) return lop.NIENKHOA < nienKhoa ? -1 : 1;
    if (hocKy <= 0) return 0;
    if (lop.HOCKY != hocKy) return lop.HOCKY < hocKy ? -1 : 1;
    if (!maMon.empty() && lop.MAMH != maMon) return lop.MAMH < maMon ? -1 : 1;
    return 0;
}

void TimKhoangLopTinChi(DS_LTC& dsLTC, const string& nienKhoa, int hocKy,
                       const string& maMon, int& dau, int& cuoi) {
    ChuanBiMangLopTinChiTheoBoKhoa(dsLTC);
    dau = 0;
    cuoi = dsLTC.n;
    if (nienKhoa.empty()) return;

    int trai = 0, phai = dsLTC.n;
    while (trai < phai) {
        int giua = trai + (phai - trai) / 2;
        if (SoSanhTienToLopTinChi(*dsLTC.dsTheoBoKhoa[giua], nienKhoa, hocKy, maMon) < 0)
            trai = giua + 1;
        else phai = giua;
    }
    dau = trai;
    phai = dsLTC.n;
    while (trai < phai) {
        int giua = trai + (phai - trai) / 2;
        if (SoSanhTienToLopTinChi(*dsLTC.dsTheoBoKhoa[giua], nienKhoa, hocKy, maMon) <= 0)
            trai = giua + 1;
        else phai = giua;
    }
    cuoi = trai;
}

void LayLopTinChiTheoKy(DS_LTC& dsLTC, const string& nienKhoa, int hocKy,
                        MangKetQua<Loptinchi*>& ketQua) {
    GiaiPhongMangKetQua(ketQua);
    int dau, cuoi;
    TimKhoangLopTinChi(dsLTC, nienKhoa, hocKy, "", dau, cuoi);
    if (cuoi > dau) ketQua.phanTu = new Loptinchi*[cuoi - dau];
    if (nienKhoa.empty() || (dau == 0 && cuoi == dsLTC.n)) {
        for (int i = 0; i < dsLTC.n; ++i) {
            Loptinchi* lop = dsLTC.nodes[i];
            if ((nienKhoa.empty() || lop->NIENKHOA == nienKhoa)
                && (hocKy <= 0 || lop->HOCKY == hocKy))
                ketQua[ketQua.soLuong++] = lop;
        }
    } else {
        for (int i = dau; i < cuoi; ++i)
            ketQua[ketQua.soLuong++] = dsLTC.dsTheoBoKhoa[i];
        // Các bảng lớp tín chỉ hiển thị theo mã lớp.
        MergeSort(ketQua.begin(), ketQua.size(), LopTinChiTheoMaDungTruoc);
    }
}

Loptinchi* TimLopTinChiTheoMa(DS_LTC& dsLTC, int maLopTC) {
    int viTri = TimViTriLopTinChiTheoMa(dsLTC, maLopTC);
    return viTri < 0 ? nullptr : dsLTC.nodes[viTri];
}

Loptinchi* TimLopTinChi(
    DS_LTC& dsLTC,
    string nienKhoa,
    int hocKy,
    string maMH,
    int nhom
) {
    Loptinchi khoa{};
    khoa.NIENKHOA = XoaKhoangTrangDauCuoi(nienKhoa);
    khoa.HOCKY = hocKy;
    khoa.MAMH = ChuanHoaMa(maMH);
    khoa.NHOM = nhom;
    int viTri = TimViTriChenTheoBoKhoa(dsLTC, khoa);
    if (viTri < dsLTC.n && SoSanhBoKhoaLopTinChi(*dsLTC.dsTheoBoKhoa[viTri], khoa) == 0)
        return dsLTC.dsTheoBoKhoa[viTri];
    return nullptr;
}

bool ThemLopTinChi(
    DS_LTC& dsLTC,
    treeMH dsMonHoc,
    Loptinchi lopTinChi,
    string& loi
) {
    loi.clear();
    if (dsLTC.n >= MAXLTC) {
        loi = "Danh sách lớp tín chỉ đã đầy.";
        return false;
    }
    ChuanHoaThongTinLopTinChi(lopTinChi);
    if (TimMonHoc(dsMonHoc, lopTinChi.MAMH) == nullptr) {
        loi = "Mã môn học không tồn tại.";
        return false;
    }
    int viTriChen = TimViTriChenTheoBoKhoa(dsLTC, lopTinChi);
    if (viTriChen < dsLTC.n && SoSanhBoKhoaLopTinChi(*dsLTC.dsTheoBoKhoa[viTriChen], lopTinChi) == 0) {
        loi = "Lớp tín chỉ đã tồn tại trong cùng niên khóa, học kỳ và nhóm.";
        return false;
    }
    if (dsLTC.maTiepTheo <= 0) {
        loi = "Không thể tạo thêm mã lớp tín chỉ.";
        return false;
    }
    MoRongMangBoKhoa(dsLTC);
    lopTinChi.MALOPTC = dsLTC.maTiepTheo++;
    lopTinChi.HUYLOP = false;
    lopTinChi.dssvdk = nullptr;
    lopTinChi.soDangKyHieuLuc = 0;
    lopTinChi.soDangKy = 0;
    Loptinchi* lopMoi = new Loptinchi(lopTinChi);
    dsLTC.nodes[dsLTC.n] = lopMoi;
    ChenLopTheoBoKhoa(dsLTC, viTriChen, lopMoi);
    ++dsLTC.n;
    return true;
}

bool HieuChinhLopTinChi(
    DS_LTC& dsLTC,
    treeMH dsMonHoc,
    int maLopTC,
    Loptinchi duLieuMoi,
    bool& daThayDoi,
    string& loi
) {
    loi.clear();
    daThayDoi = false;
    int viTri = TimViTriLopTinChiTheoMa(dsLTC, maLopTC);
    if (viTri < 0) {
        loi = "Không tìm thấy lớp tín chỉ.";
        return false;
    }
    ChuanHoaThongTinLopTinChi(duLieuMoi);
    Loptinchi& lopHienTai = *dsLTC.nodes[viTri];
    bool doiBoKhoa = SoSanhBoKhoaLopTinChi(lopHienTai, duLieuMoi) != 0;
    if (!doiBoKhoa && lopHienTai.SOSVMIN == duLieuMoi.SOSVMIN
        && lopHienTai.SOSVMAX == duLieuMoi.SOSVMAX) {
        return true;
    }
    int viTriMoi = -1;
    if (doiBoKhoa) {
        if (TimMonHoc(dsMonHoc, duLieuMoi.MAMH) == nullptr) {
            loi = "Mã môn học không tồn tại.";
            return false;
        }
        viTriMoi = TimViTriChenTheoBoKhoa(dsLTC, duLieuMoi);
        if (viTriMoi < dsLTC.n
            && SoSanhBoKhoaLopTinChi(*dsLTC.dsTheoBoKhoa[viTriMoi], duLieuMoi) == 0) {
            loi = "Lớp tín chỉ đã tồn tại trong cùng niên khóa, học kỳ và nhóm.";
            return false;
        }
    }
    if (lopHienTai.dssvdk != nullptr && doiBoKhoa) {
        loi = "Không thể đổi môn học, niên khóa, học kỳ hoặc nhóm khi đã có đăng ký.";
        return false;
    }
    if (lopHienTai.soDangKyHieuLuc > duLieuMoi.SOSVMAX) {
        loi = "Sĩ số tối đa mới nhỏ hơn số sinh viên đăng ký hiện tại.";
        return false;
    }
    if (doiBoKhoa) {
        int viTriCu = TimViTriChenTheoBoKhoa(dsLTC, lopHienTai);
        if (viTriMoi > viTriCu) --viTriMoi;
        for (int i = viTriCu; i < viTriMoi; ++i)
            dsLTC.dsTheoBoKhoa[i] = dsLTC.dsTheoBoKhoa[i + 1];
        for (int i = viTriCu; i > viTriMoi; --i)
            dsLTC.dsTheoBoKhoa[i] = dsLTC.dsTheoBoKhoa[i - 1];
        dsLTC.dsTheoBoKhoa[viTriMoi] = &lopHienTai;
    }
    lopHienTai.MAMH = duLieuMoi.MAMH;
    lopHienTai.NIENKHOA = duLieuMoi.NIENKHOA;
    lopHienTai.HOCKY = duLieuMoi.HOCKY;
    lopHienTai.NHOM = duLieuMoi.NHOM;
    lopHienTai.SOSVMIN = duLieuMoi.SOSVMIN;
    lopHienTai.SOSVMAX = duLieuMoi.SOSVMAX;
    daThayDoi = true;
    return true;
}

bool XoaLopTinChi(DS_LTC& dsLTC, int maLopTC, string& loi) {
    loi.clear();
    int viTri = TimViTriLopTinChiTheoMa(dsLTC, maLopTC);
    if (viTri < 0) {
        loi = "Không tìm thấy lớp tín chỉ.";
        return false;
    }
    if (dsLTC.nodes[viTri]->dssvdk != nullptr) {
        loi = "Không thể xóa lớp tín chỉ đã có dữ liệu đăng ký.";
        return false;
    }

    int viTriBoKhoa = TimViTriChenTheoBoKhoa(dsLTC, *dsLTC.nodes[viTri]);
    for (int i = viTriBoKhoa; i < dsLTC.n - 1; ++i)
        dsLTC.dsTheoBoKhoa[i] = dsLTC.dsTheoBoKhoa[i + 1];
    dsLTC.dsTheoBoKhoa[dsLTC.n - 1] = nullptr;

    for (int i = 0; i < dsLTC.soLuongTraCuu; ++i) {
        if (dsLTC.dsTraCuu[i].viTriLopTinChi > viTri)
            --dsLTC.dsTraCuu[i].viTriLopTinChi;
    }
    delete dsLTC.nodes[viTri];
    for (int i = viTri; i < dsLTC.n - 1; ++i) {
        dsLTC.nodes[i] = dsLTC.nodes[i + 1];
    }
    dsLTC.nodes[--dsLTC.n] = nullptr;
    return true;
}

int TinhSoChoTrong(const Loptinchi& lopTinChi) {
    int soChoTrong = lopTinChi.SOSVMAX - lopTinChi.soDangKyHieuLuc;
    return soChoTrong > 0 ? soChoTrong : 0;
}

bool HuyLopTinChi(Loptinchi& lop, string& loi) {
    loi.clear();
    if (lop.HUYLOP) {
        loi = "Lớp tín chỉ đã bị hủy trước đó.";
        return false;
    }
    lop.HUYLOP = true;
    return true;
}

void LayLopThieuSiSo(DS_LTC& dsLTC, string nienKhoa, int hocKy, MangKetQua<LopThieuSiSo>& ketQua) {
    GiaiPhongMangKetQua(ketQua);
    nienKhoa = XoaKhoangTrangDauCuoi(nienKhoa);
    if (nienKhoa.empty() || hocKy <= 0) return;
    MangKetQua<Loptinchi*> danhSach;
    LayLopTinChiTheoKy(dsLTC, nienKhoa, hocKy, danhSach);
    if (!danhSach.empty()) ketQua.phanTu = new LopThieuSiSo[danhSach.size()];
    for (int i = 0; i < danhSach.size(); ++i) {
        Loptinchi* lop = danhSach[i];
        if (!lop->HUYLOP && lop->soDangKyHieuLuc < lop->SOSVMIN) {
            ketQua[ketQua.soLuong++] = {lop, lop->soDangKyHieuLuc};
        }
    }
    GiaiPhongMangKetQua(danhSach);
}

bool HuyLopThieuSiSo(DS_LTC& dsLTC, string nienKhoa, int hocKy,
                     const int maDaXacNhan[], int soMa, string& loi) {
    loi.clear();
    if (maDaXacNhan == nullptr || soMa <= 0) {
        loi = "Không có lớp tín chỉ nào được xác nhận hủy.";
        return false;
    }

    // Kiểm tra lại toàn bộ danh sách sau khi người dùng xác nhận.
    MangKetQua<LopThieuSiSo> danhSach;
    LayLopThieuSiSo(dsLTC, nienKhoa, hocKy, danhSach);
    if (danhSach.size() != soMa) {
        loi = "Danh sách lớp thiếu sĩ số đã thay đổi. Vui lòng xem lại trước khi hủy.";
        GiaiPhongMangKetQua(danhSach);
        return false;
    }
    for (int i = 0; i < soMa; ++i) {
        if (danhSach[i].lop->MALOPTC != maDaXacNhan[i]) {
            loi = "Danh sách lớp thiếu sĩ số đã thay đổi. Vui lòng xem lại trước khi hủy.";
            GiaiPhongMangKetQua(danhSach);
            return false;
        }
    }

    // Các lớp đều đã được kiểm tra còn mở. Dùng trực tiếp con trỏ tìm được.
    for (int i = 0; i < danhSach.size(); ++i) {
        HuyLopTinChi(*danhSach[i].lop, loi);
    }
    GiaiPhongMangKetQua(danhSach);
    return true;
}

namespace {

template<class T, class SoSanh>
void SapXepVaLoaiTrung(MangKetQua<T>& danhSach, SoSanh dungTruoc) {
    if (danhSach.size() < 2) return;
    MergeSort(danhSach.begin(), danhSach.size(), dungTruoc);

    int soLuong = 1;
    for (int i = 1; i < danhSach.size(); ++i) {
        if (dungTruoc(danhSach[soLuong - 1], danhSach[i])) {
            danhSach[soLuong++] = danhSach[i];
        }
    }
    danhSach.soLuong = soLuong;
}

bool SoNhoHon(int trai, int phai) {
    return trai < phai;
}

}  // namespace

bool NapDanhSachLopTinChi(DS_LTC& dsLTC, string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    string tenFile, string& loi) {
    ++phienBan.lopTinChi;
    ++phienBan.dangKy;
    ++phienBan.diem;
    if (!DocDanhSachLopTinChi(tenFile, dsLTC, loi)) {
        return false;
    }
    tenFileLopTinChi = tenFile;
    return true;
}

static bool LuuDanhSachLopTinChi(DS_LTC& dsLTC, const string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    string& loi) {
    ++phienBan.lopTinChi;
    return tenFileLopTinChi.empty()
        || GhiDanhSachLopTinChi(
            tenFileLopTinChi, dsLTC, loi
        );
}

bool ThemVaLuuLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, const string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, Loptinchi lopTinChi, string& loi) {
    if (!ThemLopTinChi(dsLTC, dsMonHoc, lopTinChi, loi)) return false;
    return LuuDanhSachLopTinChi(dsLTC, tenFileLopTinChi, phienBan, loi);
}

bool CapNhatVaLuuLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, const string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, int maLopTC, Loptinchi duLieuMoi, bool& daThayDoi, string& loi) {
    if (!HieuChinhLopTinChi(dsLTC, dsMonHoc,
                           maLopTC, duLieuMoi, daThayDoi, loi)) return false;
    if (!daThayDoi) return true;
    return LuuDanhSachLopTinChi(dsLTC, tenFileLopTinChi, phienBan, loi);
}

bool XoaVaLuuLopTinChi(DS_LTC& dsLTC, const string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    int maLopTC, string& loi) {
    if (!XoaLopTinChi(dsLTC, maLopTC, loi)) return false;
    return LuuDanhSachLopTinChi(dsLTC, tenFileLopTinChi, phienBan, loi);
}

bool TimThongTinLopTinChi(DS_LTC& dsLTC, int maLopTC, Loptinchi& ketQua) {
    Loptinchi* lop = TimLopTinChiTheoMa(dsLTC, maLopTC);
    if (lop == nullptr) {
        return false;
    }
    ketQua = *lop;
    return true;
}

bool HuyVaLuuLopThieuSiSo(DS_LTC& dsLTC, const string& tenFileLopTinChi, PhienBanDuLieu& phienBan,
    string nienKhoa, int hocKy, const int maDaXacNhan[], int soMa, string& loi) {
    if (!HuyLopThieuSiSo(dsLTC, nienKhoa, hocKy, maDaXacNhan, soMa, loi)) {
        return false;
    }
    return LuuDanhSachLopTinChi(dsLTC, tenFileLopTinChi, phienBan, loi);
}

void LocLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, string tuKhoa, string nienKhoa, int nhom, int hocKy,
    MangKetQua<ThongTinLopTinChi>& ketQua) {
    GiaiPhongMangKetQua(ketQua);
    tuKhoa = ChuyenThanhChuThuong(XoaKhoangTrangDauCuoi(tuKhoa));
    MangKetQua<Loptinchi*> daLoc;
    Loptinchi** ds = dsLTC.nodes;
    int soLuong = dsLTC.n;
    if (!nienKhoa.empty() || hocKy > 0) {
        LayLopTinChiTheoKy(dsLTC, nienKhoa, hocKy, daLoc);
        ds = daLoc.begin();
        soLuong = daLoc.size();
    }
    if (soLuong > 0) ketQua.phanTu = new ThongTinLopTinChi[soLuong];
    for (int i = 0; i < soLuong; ++i) {
        const Loptinchi& lop = *ds[i];
        if (nhom > 0 && lop.NHOM != nhom) continue;
        treeMH mon = TimMonHoc(dsMonHoc, lop.MAMH);
        const string& tenMon = mon == nullptr ? lop.MAMH : mon->mh.TENMH;
        if (ChuaTuKhoa(std::to_string(lop.MALOPTC), tuKhoa) || ChuaTuKhoa(lop.MAMH, tuKhoa)
            || ChuaTuKhoa(tenMon, tuKhoa)) {
            ketQua[ketQua.soLuong++] = {lop.MALOPTC, lop.MAMH, tenMon, lop.SOSVMIN, lop.SOSVMAX, lop.HUYLOP};
        }
    }
    GiaiPhongMangKetQua(daLoc);
}

void LayNienKhoa(DS_LTC& dsLTC, MangKetQua<string>& ketQua, bool chiLopDangMo) {
    GiaiPhongMangKetQua(ketQua);
    ChuanBiMangLopTinChiTheoBoKhoa(dsLTC);
    if (dsLTC.n > 0) ketQua.phanTu = new string[dsLTC.n];
    for (int i = dsLTC.n - 1; i >= 0; --i) {
        const Loptinchi& lop = *dsLTC.dsTheoBoKhoa[i];
        if (chiLopDangMo && lop.HUYLOP) continue;
        if (ketQua.empty() || ketQua[ketQua.size() - 1] != lop.NIENKHOA)
            ketQua[ketQua.soLuong++] = lop.NIENKHOA;
    }
}

void LayMonHocDangMo(DS_LTC& dsLTC, treeMH dsMonHoc, const string& nienKhoa, int hocKy,
    MangKetQua<Monhoc>& monHoc) {
    GiaiPhongMangKetQua(monHoc);
    if (nienKhoa.empty() || hocKy <= 0) return;
    int dau, cuoi;
    TimKhoangLopTinChi(dsLTC, nienKhoa, hocKy, "", dau, cuoi);
    if (cuoi > dau) monHoc.phanTu = new Monhoc[cuoi - dau];
    for (int i = dau; i < cuoi; ++i) {
        const Loptinchi& lop = *dsLTC.dsTheoBoKhoa[i];
        if (lop.HUYLOP) continue;
        if (!monHoc.empty() && monHoc[monHoc.size() - 1].MAMH == lop.MAMH) continue;
        treeMH mon = TimMonHoc(dsMonHoc, lop.MAMH);
        monHoc[monHoc.soLuong++] = mon == nullptr ? Monhoc{lop.MAMH, lop.MAMH, 0, 0} : mon->mh;
    }
}

void LayNhom(const DS_LTC& dsLTC, MangKetQua<int>& nhom) {
    GiaiPhongMangKetQua(nhom);
    if (dsLTC.n > 0) nhom.phanTu = new int[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) nhom[nhom.soLuong++] = dsLTC.nodes[i]->NHOM;
    SapXepVaLoaiTrung(nhom, SoNhoHon);
}

void LayNhomDangMo(DS_LTC& dsLTC, const string& nienKhoa, int hocKy, const string& maMon,
    MangKetQua<int>& nhom) {
    GiaiPhongMangKetQua(nhom);
    if (nienKhoa.empty() || hocKy <= 0 || maMon.empty()) return;
    int dau, cuoi;
    TimKhoangLopTinChi(dsLTC, nienKhoa, hocKy, maMon, dau, cuoi);
    if (cuoi > dau) nhom.phanTu = new int[cuoi - dau];
    for (int i = dau; i < cuoi; ++i) {
        const Loptinchi& lop = *dsLTC.dsTheoBoKhoa[i];
        if (!lop.HUYLOP) nhom[nhom.soLuong++] = lop.NHOM;
    }
}

void LayLopCanChuY(const DS_LTC& dsLTC, MangKetQua<LopCanChuY>& ketQua) {
    GiaiPhongMangKetQua(ketQua);
    if (dsLTC.n > 0) ketQua.phanTu = new LopCanChuY[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) {
        const Loptinchi& lop = *dsLTC.nodes[i];
        if (lop.HUYLOP) ketQua[ketQua.soLuong++] = {lop.MALOPTC, lop.MAMH, lop.NHOM, lop.soDangKyHieuLuc, lop.SOSVMIN};
    }
}

void GiaiPhongDanhSachLopTinChi(DS_LTC& dsLTC) {
    delete[] dsLTC.dsTheoBoKhoa;
    dsLTC.dsTheoBoKhoa = nullptr;
    dsLTC.sucChuaBoKhoa = 0;
    GiaiPhongMangTraCuuDangKy(dsLTC);
    for (int i = 0; i < dsLTC.n; ++i) {
        GiaiPhongDanhSachDangKy(dsLTC, *dsLTC.nodes[i]);
        delete dsLTC.nodes[i];
        dsLTC.nodes[i] = nullptr;
    }
    dsLTC.n = 0;
    dsLTC.maTiepTheo = 1;
}
