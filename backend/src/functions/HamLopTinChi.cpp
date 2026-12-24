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

namespace {

Loptinchi* TimLopTheoBoKhoa(const DS_LTC& dsLTC, const Loptinchi& khoa) {
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi* lop = dsLTC.nodes[i];
        if (SoSanhBoKhoaLopTinChi(*lop, khoa) == 0) return lop;
    }
    return nullptr;
}

bool LopThuocKy(const Loptinchi& lop, const string& nienKhoa, int hocKy) {
    return (nienKhoa.empty() || lop.NIENKHOA == nienKhoa)
        && (hocKy <= 0 || lop.HOCKY == hocKy);
}

}  // namespace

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

void LayLopTinChiTheoKy(DS_LTC& dsLTC, const string& nienKhoa, int hocKy,
                        MangKetQua<Loptinchi*>& ketQua) {
    GiaiPhongMangKetQua(ketQua);
    if (dsLTC.n > 0) ketQua.phanTu = new Loptinchi*[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi* lop = dsLTC.nodes[i];
        if (LopThuocKy(*lop, nienKhoa, hocKy)) {
            ketQua[ketQua.soLuong++] = lop;
        }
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
    return TimLopTheoBoKhoa(dsLTC, khoa);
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
    treeMH monHoc = TimMonHoc(dsMonHoc, lopTinChi.MAMH);
    if (monHoc == nullptr) {
        loi = "Mã môn học không tồn tại.";
        return false;
    }
    if (TimLopTheoBoKhoa(dsLTC, lopTinChi) != nullptr) {
        loi = "Lớp tín chỉ đã tồn tại trong cùng niên khóa, học kỳ và nhóm.";
        return false;
    }
    if (dsLTC.maTiepTheo <= 0) {
        loi = "Không thể tạo thêm mã lớp tín chỉ.";
        return false;
    }
    lopTinChi.MALOPTC = dsLTC.maTiepTheo++;
    lopTinChi.HUYLOP = false;
    lopTinChi.dssvdk = nullptr;
    lopTinChi.soDangKyHieuLuc = 0;
    lopTinChi.soDangKy = 0;
    dsLTC.nodes[dsLTC.n] = new Loptinchi(lopTinChi);
    ++dsLTC.n;
    ++monHoc->mh.soLopTinChi;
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
    treeMH monMoi = nullptr;
    if (doiBoKhoa) {
        monMoi = TimMonHoc(dsMonHoc, duLieuMoi.MAMH);
        if (monMoi == nullptr) {
            loi = "Mã môn học không tồn tại.";
            return false;
        }
        if (TimLopTheoBoKhoa(dsLTC, duLieuMoi) != nullptr) {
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
    if (lopHienTai.MAMH != duLieuMoi.MAMH) {
        treeMH monCu = TimMonHoc(dsMonHoc, lopHienTai.MAMH);
        lopHienTai.MAMH = duLieuMoi.MAMH;
        if (monCu != nullptr) --monCu->mh.soLopTinChi;
        ++monMoi->mh.soLopTinChi;
    }
    lopHienTai.NIENKHOA = duLieuMoi.NIENKHOA;
    lopHienTai.HOCKY = duLieuMoi.HOCKY;
    lopHienTai.NHOM = duLieuMoi.NHOM;
    lopHienTai.SOSVMIN = duLieuMoi.SOSVMIN;
    lopHienTai.SOSVMAX = duLieuMoi.SOSVMAX;
    daThayDoi = true;
    return true;
}

bool XoaLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, int maLopTC, string& loi) {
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

    for (int i = 0; i < dsLTC.soLuongTraCuu; ++i) {
        if (dsLTC.dsTraCuu[i].viTriLopTinChi > viTri)
            --dsLTC.dsTraCuu[i].viTriLopTinChi;
    }
    treeMH monHoc = TimMonHoc(dsMonHoc, dsLTC.nodes[viTri]->MAMH);
    if (monHoc != nullptr) --monHoc->mh.soLopTinChi;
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

bool MaMonNhoHon(const string& trai, const string& phai) {
    return trai < phai;
}

bool NienKhoaMoiHon(const string& trai, const string& phai) {
    return trai > phai;
}

}  // namespace

bool NapDanhSachLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, string tenFile, string& loi) {
    ++phienBan.lopTinChi;
    ++phienBan.dangKy;
    ++phienBan.diem;
    if (!DocDanhSachLopTinChi(tenFile, dsLTC, dsMonHoc, loi)) {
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

bool XoaVaLuuLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, const string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, int maLopTC, string& loi) {
    if (!XoaLopTinChi(dsLTC, dsMonHoc, maLopTC, loi)) return false;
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
    if (dsLTC.n > 0) ketQua.phanTu = new ThongTinLopTinChi[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi& lop = *dsLTC.nodes[i];
        if (!LopThuocKy(lop, nienKhoa, hocKy) || (nhom > 0 && lop.NHOM != nhom)) continue;
        treeMH mon = TimMonHoc(dsMonHoc, lop.MAMH);
        string& tenMon = mon == nullptr ? lop.MAMH : mon->mh.TENMH;
        if (ChuaTuKhoa(std::to_string(lop.MALOPTC), tuKhoa) || ChuaTuKhoa(lop.MAMH, tuKhoa)
            || ChuaTuKhoa(tenMon, tuKhoa)) {
            ketQua[ketQua.soLuong++] = {lop.MALOPTC, lop.MAMH, tenMon, lop.SOSVMIN, lop.SOSVMAX, lop.HUYLOP};
        }
    }
}

void LayNienKhoa(DS_LTC& dsLTC, MangKetQua<string>& ketQua, bool chiLopDangMo) {
    GiaiPhongMangKetQua(ketQua);
    if (dsLTC.n > 0) ketQua.phanTu = new string[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi& lop = *dsLTC.nodes[i];
        if (!chiLopDangMo || !lop.HUYLOP) {
            ketQua[ketQua.soLuong++] = lop.NIENKHOA;
        }
    }
    SapXepVaLoaiTrung(ketQua, NienKhoaMoiHon);
}

void LayMonHocDangMo(DS_LTC& dsLTC, treeMH dsMonHoc, const string& nienKhoa, int hocKy,
    MangKetQua<Monhoc>& monHoc) {
    GiaiPhongMangKetQua(monHoc);
    if (nienKhoa.empty() || hocKy <= 0 || dsLTC.n == 0) return;

    MangKetQua<string> dsMaMon;
    dsMaMon.phanTu = new string[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi& lop = *dsLTC.nodes[i];
        if (LopThuocKy(lop, nienKhoa, hocKy) && !lop.HUYLOP) {
            dsMaMon[dsMaMon.soLuong++] = lop.MAMH;
        }
    }
    SapXepVaLoaiTrung(dsMaMon, MaMonNhoHon);

    if (!dsMaMon.empty()) monHoc.phanTu = new Monhoc[dsMaMon.size()];
    for (int i = 0; i < dsMaMon.size(); ++i) {
        string& maMon = dsMaMon[i];
        treeMH mon = TimMonHoc(dsMonHoc, maMon);
        monHoc[monHoc.soLuong++] = mon == nullptr ? Monhoc{maMon, maMon, 0, 0} : mon->mh;
    }
    GiaiPhongMangKetQua(dsMaMon);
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

    if (dsLTC.n > 0) nhom.phanTu = new int[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi& lop = *dsLTC.nodes[i];
        if (LopThuocKy(lop, nienKhoa, hocKy) && lop.MAMH == maMon && !lop.HUYLOP) {
            nhom[nhom.soLuong++] = lop.NHOM;
        }
    }
    MergeSort(nhom.begin(), nhom.size(), SoNhoHon);
}

void LayLopCanChuY(const DS_LTC& dsLTC, MangKetQua<LopCanChuY>& ketQua) {
    GiaiPhongMangKetQua(ketQua);
    if (dsLTC.n > 0) ketQua.phanTu = new LopCanChuY[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi& lop = *dsLTC.nodes[i];
        if (lop.HUYLOP) ketQua[ketQua.soLuong++] = {lop.MALOPTC, lop.MAMH, lop.NHOM, lop.soDangKyHieuLuc, lop.SOSVMIN};
    }
}

void GiaiPhongDanhSachLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc) {
    GiaiPhongMangTraCuuDangKy(dsLTC);
    for (int i = 0; i < dsLTC.n; ++i) {
        treeMH monHoc = TimMonHoc(dsMonHoc, dsLTC.nodes[i]->MAMH);
        if (monHoc != nullptr) --monHoc->mh.soLopTinChi;
        GiaiPhongDanhSachDangKy(dsLTC, *dsLTC.nodes[i]);
        delete dsLTC.nodes[i];
        dsLTC.nodes[i] = nullptr;
    }
    dsLTC.n = 0;
    dsLTC.maTiepTheo = 1;
}
