#include "../KhaiBao.h"

// ==========================================
// TÌM KIẾM LỚP HÀNH CHÍNH
// ==========================================

int TimViTriLop(DS_LOP& dsLop, string maLop) {
    string maCanTim = ChuanHoaMa(maLop);
    for (int i = 0; i < dsLop.n; ++i) {
        if (dsLop.nodes[i].MALOP == maCanTim) {
            return i;
        }
    }
    return -1;
}

Lop* TimLop(DS_LOP& dsLop, string maLop) {
    int viTri = TimViTriLop(dsLop, maLop);
    return viTri < 0 ? nullptr : &dsLop.nodes[viTri];
}

// ==========================================
// THÊM, XÓA, HIỆU CHỈNH LỚP
// ==========================================

bool ThemLop(DS_LOP& dsLop, Lop lop, string& loi) {
    loi.clear();

    if (dsLop.n >= MAXLOP) {
        loi = "Danh sách lớp đã đầy.";
        return false;
    }

    lop.MALOP = ChuanHoaMa(lop.MALOP);
    lop.TENLOP = ChuanHoa(lop.TENLOP);

    if (TimViTriLop(dsLop, lop.MALOP) >= 0) {
        loi = "Mã lớp đã tồn tại.";
        return false;
    }

    lop.dssv = nullptr;
    lop.soSinhVien = 0;

    dsLop.nodes[dsLop.n] = lop;
    ++dsLop.n;

    return true;
}

bool XoaLopTaiViTri(DS_LOP& dsLop, int viTri, string& loi) {
    loi.clear();
    if (viTri < 0) {
        loi = "Không tìm thấy lớp.";
        return false;
    }
    if (dsLop.nodes[viTri].dssv != nullptr) {
        loi = "Không thể xóa lớp đang có sinh viên.";
        return false;
    }
    if (dsLop.maLopDangGiu == dsLop.nodes[viTri].MALOP) {
        GiaiPhongThuTuSinhVien(dsLop);
    }
    for (int i = viTri; i < dsLop.n - 1; ++i) {
        dsLop.nodes[i] = dsLop.nodes[i + 1];
    }
    dsLop.nodes[--dsLop.n] = Lop{};
    for (int i = 0; i < dsLop.soLuongTraCuu; ++i) {
        if (dsLop.dsTraCuu[i].viTriLop > viTri) {
            --dsLop.dsTraCuu[i].viTriLop;
        }
    }
    return true;
}

bool XoaLop(DS_LOP& dsLop, string maLop, string& loi) {
    return XoaLopTaiViTri(dsLop, TimViTriLop(dsLop, maLop), loi);
}

bool DoiTenLop(Lop* lop, const string& tenLopMoi, bool& daThayDoi, string& loi) {
    loi.clear();
    daThayDoi = false;
    if (lop == nullptr) {
        loi = "Không tìm thấy lớp.";
        return false;
    }
    string tenDaChuanHoa = ChuanHoa(tenLopMoi);
    if (lop->TENLOP == tenDaChuanHoa) return true;
    lop->TENLOP = tenDaChuanHoa;
    daThayDoi = true;
    return true;
}

// ==========================================
// NẠP DỮ LIỆU VÀ CẬP NHẬT FILE
// ==========================================

bool NapDanhSachLopSinhVien(DS_LOP& dsLop, string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string tenFile, string& loi) {
    ++phienBan.danhSachLop;
    ++phienBan.lopSinhVien;
    if (!DocDanhSachLopSinhVien(tenFile, dsLop, loi)) {
        return false;
    }
    tenFileLopSinhVien = tenFile;
    return true;
}

bool LuuThemLop(DS_LOP& ds, const string& tep, const Lop& lop, string& loi) {
    if (!ThemLop(ds, lop, loi)) return false;
    if (GhiDanhSachLopSinhVien(tep, ds, loi)) return true;
    string loiKhoiPhuc;
    XoaLop(ds, lop.MALOP, loiKhoiPhuc);
    return false;
}

bool LuuXoaLop(DS_LOP& ds, const string& tep, const string& maLop,
    Lop& cu, string& loi) {
    const int viTri = TimViTriLop(ds, maLop);
    if (viTri >= 0) cu = ds.nodes[viTri];
    if (!XoaLopTaiViTri(ds, viTri, loi)) return false;
    if (GhiDanhSachLopSinhVien(tep, ds, loi)) return true;
    // Ghi tệp thất bại, trả danh sách lớp và mảng tra cứu về trạng thái trước khi xóa.
    for (int i = ds.n; i > viTri; --i) ds.nodes[i] = ds.nodes[i - 1];
    ds.nodes[viTri] = cu;
    ++ds.n;
    for (int i = 0; i < ds.soLuongTraCuu; ++i) {
        if (ds.dsTraCuu[i].viTriLop >= viTri) ++ds.dsTraCuu[i].viTriLop;
    }
    return false;
}

bool LuuSuaLop(DS_LOP& ds, const string& tep, const string& maLop,
    const string& tenMoi, Lop& cu, bool& daThayDoi, string& loi) {
    Lop* lop = TimLop(ds, maLop);
    if (lop) cu = {lop->MALOP, lop->TENLOP};
    if (!DoiTenLop(lop, tenMoi, daThayDoi, loi)) return false;
    if (!daThayDoi || GhiDanhSachLopSinhVien(tep, ds, loi)) return true;
    lop->TENLOP = cu.TENLOP;
    daThayDoi = false;
    return false;
}

bool ThemVaLuuLop(DS_LOP& ds, const string& tep, PhienBanDuLieu& phienBan,
    Lop lop, StackUndo& stack, string& loi) {
    if (!LuuThemLop(ds, tep, lop, loi)) return false;
    ++phienBan.danhSachLop;
    ThaoTac tt;
    tt.loai = THEM_LOP;
    tt.lop = new Lop(ds.nodes[ds.n - 1]);
    PushUndo(stack, tt);
    return true;
}

bool XoaVaLuuLop(DS_LOP& ds, const string& tep, PhienBanDuLieu& phienBan,
    string maLop, StackUndo& stack, string& loi) {
    Lop cu;
    if (!LuuXoaLop(ds, tep, maLop, cu, loi)) return false;
    ++phienBan.danhSachLop;
    ThaoTac tt;
    tt.loai = XOA_LOP;
    tt.lop = new Lop(cu);
    PushUndo(stack, tt);
    return true;
}

bool CapNhatVaLuuLop(DS_LOP& ds, const string& tep, PhienBanDuLieu& phienBan,
    string maLop, string tenMoi, bool& daThayDoi, StackUndo& stack, string& loi) {
    Lop cu;
    if (!LuuSuaLop(ds, tep, maLop, tenMoi, cu, daThayDoi, loi)) return false;
    if (!daThayDoi) return true;
    ++phienBan.danhSachLop;
    ThaoTac tt;
    tt.loai = SUA_LOP;
    tt.lop = new Lop(cu);
    PushUndo(stack, tt);
    return true;
}

bool HoanTacLop(StackUndo& stack, DS_LOP& ds, const string& tep,
    PhienBanDuLieu& phienBan, string& loi) {
    const ThaoTac* tt = stack.top ? &stack.top->duLieu : nullptr;
    Lop cu;
    bool thayDoi;
    switch (tt ? tt->loai : KHONG_CO) {
        case THEM_LOP:
            if (!LuuXoaLop(ds, tep, tt->lop->MALOP, cu, loi)) return false;
            break;
        case XOA_LOP:
            if (!LuuThemLop(ds, tep, *tt->lop, loi)) return false;
            break;
        case SUA_LOP:
            if (!LuuSuaLop(ds, tep, tt->lop->MALOP, tt->lop->TENLOP, cu, thayDoi, loi)) return false;
            break;
        default:
            loi = "Không có thao tác lớp để hoàn tác.";
            return false;
    }
    ++phienBan.danhSachLop;
    BoThaoTacDau(stack);
    return true;
}

// ==========================================
// LỌC DANH SÁCH LỚP
// ==========================================

const Lop* LayLopTiepTheo(const DS_LOP& dsLop, int& viTri) {
    if (viTri >= dsLop.n) return nullptr;
    return &dsLop.nodes[viTri++];
}

Lop* LocLop(const DS_LOP& dsLop, int& soKetQua, string tuKhoa) {
    soKetQua = 0;
    Lop* ketQua = nullptr;
    tuKhoa = ChuyenThanhChuThuong(XoaKhoangTrangDauCuoi(tuKhoa));
    if (dsLop.n > 0) ketQua = new Lop[dsLop.n];
    for (int i = 0; i < dsLop.n; ++i) {
        const Lop& lop = dsLop.nodes[i];
        if (ChuaTuKhoa(lop.MALOP, tuKhoa) || ChuaTuKhoa(lop.TENLOP, tuKhoa)) {
            ketQua[soKetQua++] = {lop.MALOP, lop.TENLOP, nullptr, lop.soSinhVien};
        }
    }
    return ketQua;
}

// ==========================================
// GIẢI PHÓNG DANH SÁCH LỚP
// ==========================================

void GiaiPhongDanhSachLop(DS_LOP& dsLop) {
    GiaiPhongThuTuSinhVien(dsLop);
    GiaiPhongMang(dsLop.dsTraCuu, dsLop.soLuongTraCuu);
    dsLop.sucChuaTraCuu = 0;
    for (int i = 0; i < dsLop.n; ++i) {
        GiaiPhongDanhSachSinhVien(dsLop.nodes[i].dssv);
        dsLop.nodes[i] = Lop{};
    }
    dsLop.n = 0;
}
