#include "../KhaiBao.h"
#include "../utils/MergeSort.h"

// ==========================================
// CHUẨN HÓA, SO SÁNH, TÌM KIẾM VÀ KIỂM TRA LỚP TÍN CHỈ
// ==========================================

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

bool LopThuocKy(const Loptinchi& lop, const string& nienKhoa, int hocKy) {
    return (nienKhoa.empty() || lop.NIENKHOA == nienKhoa)
        && (hocKy <= 0 || lop.HOCKY == hocKy);
}

int TimViTriLopTinChiTheoMa(DS_LTC& dsLTC, int maLopTC) {
    int trai = 0;
    int phai = dsLTC.n - 1;

    while (trai <= phai) {
        int giua = trai + (phai - trai) / 2;
        int ma = dsLTC.nodes[giua]->MALOPTC;
        if (ma == maLopTC) return giua;
        if (ma < maLopTC) trai = giua + 1;
        else phai = giua - 1;
    }
    return -1;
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
    nienKhoa = XoaKhoangTrangDauCuoi(nienKhoa);
    maMH = ChuanHoaMa(maMH);

    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi* lop = dsLTC.nodes[i];
        if (lop->NIENKHOA == nienKhoa && lop->HOCKY == hocKy
            && lop->MAMH == maMH && lop->NHOM == nhom) {
            return lop;
        }
    }
    return nullptr;
}

int TinhSoChoTrong(const Loptinchi& lopTinChi) {
    int soChoTrong = lopTinChi.SOSVMAX - lopTinChi.soDangKyHieuLuc;
    return soChoTrong > 0 ? soChoTrong : 0;
}

// ==========================================
// THÊM, XÓA, HIỆU CHỈNH LỚP TÍN CHỈ
// ==========================================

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
    if (TimLopTinChi(dsLTC, lopTinChi.NIENKHOA, lopTinChi.HOCKY, lopTinChi.MAMH, lopTinChi.NHOM) != nullptr) {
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

Loptinchi* TachLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, int maLopTC, string& loi) {
    loi.clear();
    int viTri = TimViTriLopTinChiTheoMa(dsLTC, maLopTC);
    if (viTri < 0) {
        loi = "Không tìm thấy lớp tín chỉ.";
        return nullptr;
    }
    if (dsLTC.nodes[viTri]->dssvdk != nullptr) {
        loi = "Không thể xóa lớp tín chỉ đã có dữ liệu đăng ký.";
        return nullptr;
    }

    for (int i = 0; i < dsLTC.soLuongTraCuu; ++i) {
        if (dsLTC.dsTraCuu[i].viTriLopTinChi > viTri)
            --dsLTC.dsTraCuu[i].viTriLopTinChi;
    }
    treeMH monHoc = TimMonHoc(dsMonHoc, dsLTC.nodes[viTri]->MAMH);
    if (monHoc != nullptr) --monHoc->mh.soLopTinChi;
    Loptinchi* lop = dsLTC.nodes[viTri];
    for (int i = viTri; i < dsLTC.n - 1; ++i) {
        dsLTC.nodes[i] = dsLTC.nodes[i + 1];
    }
    dsLTC.nodes[--dsLTC.n] = nullptr;
    return lop;
}

bool XoaLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, int maLopTC, string& loi) {
    Loptinchi* lop = TachLopTinChi(dsLTC, dsMonHoc, maLopTC, loi);
    if (!lop) return false;
    delete lop;
    return true;
}

// Chèn lại lớp đã tách theo thứ tự mã, giữ nguyên mã tiếp theo và trạng thái hủy.
void ChenLaiLopTinChi(DS_LTC& ds, treeMH dsMonHoc, Loptinchi* lop) {
    int viTri = ds.n;
    while (viTri > 0 && ds.nodes[viTri - 1]->MALOPTC > lop->MALOPTC) {
        ds.nodes[viTri] = ds.nodes[viTri - 1];
        --viTri;
    }
    ds.nodes[viTri] = lop;
    ++ds.n;
    for (int i = 0; i < ds.soLuongTraCuu; ++i) {
        if (ds.dsTraCuu[i].viTriLopTinChi >= viTri) ++ds.dsTraCuu[i].viTriLopTinChi;
    }
    treeMH mon = TimMonHoc(dsMonHoc, lop->MAMH);
    if (mon) ++mon->mh.soLopTinChi;
}

// Chỉ thay các trường được chỉnh sửa, giữ nguyên danh sách đăng ký và điểm.
void GanThongTinLopTinChi(treeMH dsMonHoc, Loptinchi& lopHienTai,
    const Loptinchi& duLieuMoi, treeMH monMoi) {
    if (lopHienTai.MAMH != duLieuMoi.MAMH) {
        treeMH monCu = TimMonHoc(dsMonHoc, lopHienTai.MAMH);
        lopHienTai.MAMH = duLieuMoi.MAMH;
        if (monCu != nullptr) --monCu->mh.soLopTinChi;
        if (monMoi) ++monMoi->mh.soLopTinChi;
    }
    lopHienTai.NIENKHOA = duLieuMoi.NIENKHOA;
    lopHienTai.HOCKY = duLieuMoi.HOCKY;
    lopHienTai.NHOM = duLieuMoi.NHOM;
    lopHienTai.SOSVMIN = duLieuMoi.SOSVMIN;
    lopHienTai.SOSVMAX = duLieuMoi.SOSVMAX;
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
        if (TimLopTinChi(dsLTC, duLieuMoi.NIENKHOA, duLieuMoi.HOCKY, duLieuMoi.MAMH, duLieuMoi.NHOM) != nullptr) {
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
    GanThongTinLopTinChi(dsMonHoc, lopHienTai, duLieuMoi, monMoi);
    daThayDoi = true;
    return true;
}

// ==========================================
// XEM TRƯỚC VÀ HỦY LỚP THIẾU SĨ SỐ
// ==========================================

Loptinchi** LayLopThieuSiSo(DS_LTC& dsLTC, string nienKhoa, int hocKy, int& soKetQua) {
    soKetQua = 0;
    Loptinchi** ketQua = nullptr;
    nienKhoa = XoaKhoangTrangDauCuoi(nienKhoa);
    if (nienKhoa.empty() || hocKy <= 0) return ketQua;
    if (dsLTC.n > 0) ketQua = new Loptinchi*[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi* lop = dsLTC.nodes[i];
        if (LopThuocKy(*lop, nienKhoa, hocKy) && !lop->HUYLOP && lop->soDangKyHieuLuc < lop->SOSVMIN) {
            ketQua[soKetQua++] = lop;
        }
    }
    return ketQua;
}

bool HuyLopThieuSiSo(Loptinchi* const danhSach[], int soLuong, string& loi, UndoHuyLop& huy) {
    loi.clear();
    for (int i = 0; i < soLuong; ++i) {
        Loptinchi* lop = danhSach[i];
        if (lop->HUYLOP) continue;
        huy.dsMaLTC[huy.soLuong++] = lop->MALOPTC;
        lop->HUYLOP = true;
    }
    if (!huy.soLuong) loi = "Không có lớp tín chỉ nào được xác nhận hủy.";
    return huy.soLuong > 0;
}

// ==========================================
// NẠP DỮ LIỆU VÀ CẬP NHẬT FILE LỚP TÍN CHỈ
// ==========================================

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

bool LuuXoaLTC(DS_LTC& ds, treeMH dsMonHoc, const string& tep, int ma,
    Loptinchi*& lop, string& loi) {
    lop = TachLopTinChi(ds, dsMonHoc, ma, loi);
    if (!lop) return false;
    if (GhiDanhSachLopTinChi(tep, ds, loi)) return true;
    ChenLaiLopTinChi(ds, dsMonHoc, lop);
    lop = nullptr;
    return false;
}

bool LuuSuaLTC(DS_LTC& ds, treeMH dsMonHoc, const string& tep, int ma,
    const Loptinchi& moi, Loptinchi& cu, bool& daThayDoi, string& loi) {
    Loptinchi* lop = TimLopTinChiTheoMa(ds, ma);
    if (lop) {
        cu = *lop;
        cu.dssvdk = nullptr;
    }
    if (!HieuChinhLopTinChi(ds, dsMonHoc, ma, moi, daThayDoi, loi)) return false;
    if (!daThayDoi || GhiDanhSachLopTinChi(tep, ds, loi)) return true;
    GanThongTinLopTinChi(dsMonHoc, *lop, cu, TimMonHoc(dsMonHoc, cu.MAMH));
    daThayDoi = false;
    return false;
}

bool ThemVaLuuLopTinChi(DS_LTC& ds, treeMH dsMonHoc, const string& tep,
    PhienBanDuLieu& phienBan, Loptinchi lop, StackUndo& stack, string& loi) {
    if (!ThemLopTinChi(ds, dsMonHoc, lop, loi)) return false;
    Loptinchi* moi = ds.nodes[ds.n - 1];
    if (!GhiDanhSachLopTinChi(tep, ds, loi)) {
        ds.maTiepTheo = moi->MALOPTC;
        string loiKhoiPhuc;
        XoaLopTinChi(ds, dsMonHoc, moi->MALOPTC, loiKhoiPhuc);
        return false;
    }
    ++phienBan.lopTinChi;
    ThaoTac tt;
    tt.loai = THEM_LTC;
    tt.ltc = new Loptinchi(*moi);
    PushUndo(stack, tt);
    return true;
}

bool XoaVaLuuLopTinChi(DS_LTC& ds, treeMH dsMonHoc, const string& tep,
    PhienBanDuLieu& phienBan, int ma, StackUndo& stack, string& loi) {
    ThaoTac tt;
    tt.loai = XOA_LTC;
    tt.ltc = nullptr;
    if (!LuuXoaLTC(ds, dsMonHoc, tep, ma, tt.ltc, loi)) return false;
    ++phienBan.lopTinChi;
    PushUndo(stack, tt);
    return true;
}

bool CapNhatVaLuuLopTinChi(DS_LTC& ds, treeMH dsMonHoc, const string& tep,
    PhienBanDuLieu& phienBan, int ma, Loptinchi moi, bool& daThayDoi, StackUndo& stack, string& loi) {
    Loptinchi cu;
    if (!LuuSuaLTC(ds, dsMonHoc, tep, ma, moi, cu, daThayDoi, loi)) return false;
    if (!daThayDoi) return true;
    ++phienBan.lopTinChi;
    ThaoTac tt;
    tt.loai = SUA_LTC;
    tt.ltc = new Loptinchi(cu);
    PushUndo(stack, tt);
    return true;
}

bool HoanTacLopTinChi(StackUndo& stack, DS_LTC& ds, treeMH dsMonHoc,
    const string& tep, PhienBanDuLieu& phienBan, string& loi) {
    ThaoTac* tt = stack.top ? &stack.top->duLieu : nullptr;
    Loptinchi cu;
    Loptinchi* daXoa;
    bool thayDoi;
    switch (tt ? tt->loai : KHONG_CO) {
        case THEM_LTC:
            if (!LuuXoaLTC(ds, dsMonHoc, tep, tt->ltc->MALOPTC, daXoa, loi)) return false;
            delete daXoa;
            break;
        case XOA_LTC: {
            Loptinchi* lop = tt->ltc;
            if (ds.n >= MAXLTC || TimLopTinChiTheoMa(ds, lop->MALOPTC)
                || TimLopTinChi(ds, lop->NIENKHOA, lop->HOCKY, lop->MAMH, lop->NHOM)) {
                loi = "Không thể khôi phục lớp tín chỉ.";
                return false;
            }
            ChenLaiLopTinChi(ds, dsMonHoc, lop);
            if (!GhiDanhSachLopTinChi(tep, ds, loi)) {
                string loiKhoiPhuc;
                TachLopTinChi(ds, dsMonHoc, lop->MALOPTC, loiKhoiPhuc);
                return false;
            }
            tt->ltc = nullptr;  // Danh sách đã nhận lại quyền sở hữu lớp.
            break;
        }
        case SUA_LTC:
            if (!LuuSuaLTC(ds, dsMonHoc, tep, tt->ltc->MALOPTC, *tt->ltc, cu, thayDoi, loi)) return false;
            break;
        default:
            loi = "Không có thao tác lớp tín chỉ để hoàn tác.";
            return false;
    }
    ++phienBan.lopTinChi;
    BoThaoTacDau(stack);
    return true;
}

bool HuyVaLuuLopThieuSiSo(DS_LTC& ds, const string& tep, PhienBanDuLieu& phienBan,
    Loptinchi* const danhSach[], int soLuong, StackUndo& stack, string& loi) {
    if (!danhSach || soLuong <= 0) {
        loi = "Không có lớp tín chỉ nào được xác nhận hủy.";
        return false;
    }
    for (int i = 0; i < soLuong; ++i) {
        Loptinchi* lop = danhSach[i];
        if (!lop || TimLopTinChiTheoMa(ds, lop->MALOPTC) != lop) {
            loi = "Danh sách lớp cần hủy không hợp lệ.";
            return false;
        }
    }
    ThaoTac tt;
    tt.loai = HUY_LOP;
    tt.huyLop = new UndoHuyLop{new int[soLuong], 0};
    UndoHuyLop& huy = *tt.huyLop;
    if (!HuyLopThieuSiSo(danhSach, soLuong, loi, huy)
        || !GhiDanhSachLopTinChi(tep, ds, loi)) {
        for (int i = 0; i < huy.soLuong; ++i)
            TimLopTinChiTheoMa(ds, huy.dsMaLTC[i])->HUYLOP = false;
        HuyDuLieuThaoTac(tt);
        return false;
    }
    ++phienBan.lopTinChi;
    PushUndo(stack, tt);
    return true;
}

bool HoanTacHuyLop(StackUndo& stack, DS_LTC& ds, const string& tep,
    PhienBanDuLieu& phienBan, string& loi) {
    if (!stack.top || stack.top->duLieu.loai != HUY_LOP) {
        loi = "Không có thao tác hủy lớp để hoàn tác.";
        return false;
    }
    const UndoHuyLop& huy = *stack.top->duLieu.huyLop;
    for (int i = 0; i < huy.soLuong; ++i) {
        Loptinchi* lop = TimLopTinChiTheoMa(ds, huy.dsMaLTC[i]);
        if (!lop || !lop->HUYLOP) {
            loi = "Danh sách lớp đã thay đổi, không thể hoàn tác hủy lớp.";
            return false;
        }
    }
    for (int i = 0; i < huy.soLuong; ++i)
        TimLopTinChiTheoMa(ds, huy.dsMaLTC[i])->HUYLOP = false;
    if (!GhiDanhSachLopTinChi(tep, ds, loi)) {
        for (int i = 0; i < huy.soLuong; ++i)
            TimLopTinChiTheoMa(ds, huy.dsMaLTC[i])->HUYLOP = true;
        return false;
    }
    ++phienBan.lopTinChi;
    BoThaoTacDau(stack);
    return true;
}

// ==========================================
// LỌC VÀ HIỂN THỊ DANH SÁCH LỚP TÍN CHỈ
// ==========================================

Loptinchi** LocLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc, string tuKhoa, string nienKhoa, int nhom, int hocKy,
    int& soKetQua) {
    soKetQua = 0;
    Loptinchi** ketQua = nullptr;
    tuKhoa = ChuyenThanhChuThuong(XoaKhoangTrangDauCuoi(tuKhoa));
    if (dsLTC.n > 0) ketQua = new Loptinchi*[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi& lop = *dsLTC.nodes[i];
        if (!LopThuocKy(lop, nienKhoa, hocKy) || (nhom > 0 && lop.NHOM != nhom)) continue;
        if (tuKhoa.empty() || ChuaTuKhoa(std::to_string(lop.MALOPTC), tuKhoa)
            || ChuaTuKhoa(lop.MAMH, tuKhoa) || ChuaTuKhoa(LayTenMonHoc(dsMonHoc, lop.MAMH), tuKhoa)) {
            ketQua[soKetQua++] = dsLTC.nodes[i];
        }
    }
    return ketQua;
}

const Loptinchi* LayLopCanChuYTiepTheo(const DS_LTC& dsLTC, int& viTri) {
    while (viTri < dsLTC.n) {
        const Loptinchi* lop = dsLTC.nodes[viTri++];
        if (lop->HUYLOP) return lop;
    }
    return nullptr;
}

// ==========================================
// HỖ TRỢ SẮP XẾP VÀ LOẠI TRÙNG CÁC LỰA CHỌN
// ==========================================

template<class T, class SoSanh>
void SapXepVaLoaiTrung(T danhSach[], int& soLuong, SoSanh dungTruoc) {
    if (soLuong < 2) return;
    MergeSort(danhSach, soLuong, dungTruoc);

    int soKhacNhau = 1;
    for (int i = 1; i < soLuong; ++i) {
        if (dungTruoc(danhSach[soKhacNhau - 1], danhSach[i])) {
            danhSach[soKhacNhau++] = danhSach[i];
        }
    }
    soLuong = soKhacNhau;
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

// ==========================================
// LẤY NIÊN KHÓA, MÔN HỌC VÀ NHÓM CHO COMBOBOX
// ==========================================

string* LayNienKhoa(DS_LTC& dsLTC, int& soKetQua, bool chiLopDangMo) {
    soKetQua = 0;
    string* ketQua = nullptr;
    if (dsLTC.n > 0) ketQua = new string[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi& lop = *dsLTC.nodes[i];
        if (!chiLopDangMo || !lop.HUYLOP) {
            ketQua[soKetQua++] = lop.NIENKHOA;
        }
    }
    SapXepVaLoaiTrung(ketQua, soKetQua, NienKhoaMoiHon);
    return ketQua;
}

int* LayNhom(const DS_LTC& dsLTC, int& soKetQua) {
    soKetQua = 0;
    int* nhom = nullptr;
    if (dsLTC.n > 0) nhom = new int[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) nhom[soKetQua++] = dsLTC.nodes[i]->NHOM;
    SapXepVaLoaiTrung(nhom, soKetQua, SoNhoHon);
    return nhom;
}

string* LayMaMonDangMo(const DS_LTC& dsLTC, const string& nienKhoa, int hocKy,
    int& soKetQua) {
    soKetQua = 0;
    if (nienKhoa.empty() || hocKy <= 0 || dsLTC.n == 0) return nullptr;

    string* dsMaMon = new string[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) {
        const Loptinchi& lop = *dsLTC.nodes[i];
        if (LopThuocKy(lop, nienKhoa, hocKy) && !lop.HUYLOP) {
            dsMaMon[soKetQua++] = lop.MAMH;
        }
    }
    SapXepVaLoaiTrung(dsMaMon, soKetQua, MaMonNhoHon);

    if (soKetQua == 0) {
        delete[] dsMaMon;
        return nullptr;
    }
    return dsMaMon;
}

int* LayNhomDangMo(DS_LTC& dsLTC, const string& nienKhoa, int hocKy, const string& maMon,
    int& soKetQua) {
    soKetQua = 0;
    int* nhom = nullptr;
    if (nienKhoa.empty() || hocKy <= 0 || maMon.empty()) return nhom;

    if (dsLTC.n > 0) nhom = new int[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi& lop = *dsLTC.nodes[i];
        if (LopThuocKy(lop, nienKhoa, hocKy) && lop.MAMH == maMon && !lop.HUYLOP) {
            nhom[soKetQua++] = lop.NHOM;
        }
    }
    SapXepVaLoaiTrung(nhom, soKetQua, SoNhoHon);
    return nhom;
}

// ==========================================
// GIẢI PHÓNG DANH SÁCH LỚP TÍN CHỈ
// ==========================================

void GiaiPhongDanhSachLopTinChi(DS_LTC& dsLTC, treeMH dsMonHoc) {
    BoBanNhapDiem(dsLTC.banNhap);
    GiaiPhongMangTraCuuDangKy(dsLTC);
    for (int i = 0; i < dsLTC.n; ++i) {
        treeMH monHoc = TimMonHoc(dsMonHoc, dsLTC.nodes[i]->MAMH);
        if (monHoc != nullptr) {
            int& soLopTinChi = monHoc->mh.soLopTinChi;
            soLopTinChi = soLopTinChi > 0 ? soLopTinChi - 1 : 0;
        }
        GiaiPhongDanhSachDangKy(dsLTC, *dsLTC.nodes[i]);
        delete dsLTC.nodes[i];
        dsLTC.nodes[i] = nullptr;
    }
    dsLTC.n = 0;
    dsLTC.maTiepTheo = 1;
}
