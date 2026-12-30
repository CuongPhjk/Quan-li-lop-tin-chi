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

bool XoaLop(DS_LOP& dsLop, string maLop, string& loi) {
    loi.clear();
    int viTri = TimViTriLop(dsLop, maLop);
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

bool HieuChinhLop(
    DS_LOP& dsLop,
    string maLop,
    string tenLopMoi,
    bool& daThayDoi,
    string& loi
) {
    loi.clear();
    daThayDoi = false;
    Lop* lop = TimLop(dsLop, maLop);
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

bool ThemVaLuuLop(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan, Lop lop,
    string& loi) {
    if (!ThemLop(dsLop, lop, loi)) return false;
    ++phienBan.danhSachLop;
    return GhiDanhSachLopSinhVien(tenFileLopSinhVien, dsLop, loi);
}

bool XoaVaLuuLop(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string maLop, string& loi) {
    if (!XoaLop(dsLop, maLop, loi)) return false;
    ++phienBan.danhSachLop;
    return GhiDanhSachLopSinhVien(tenFileLopSinhVien, dsLop, loi);
}

bool CapNhatVaLuuLop(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string maLop, string tenLopMoi, bool& daThayDoi, string& loi) {
    if (!HieuChinhLop(dsLop, maLop, tenLopMoi, daThayDoi, loi)) return false;
    if (!daThayDoi) return true;
    ++phienBan.danhSachLop;
    return GhiDanhSachLopSinhVien(tenFileLopSinhVien, dsLop, loi);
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
    delete[] dsLop.dsTraCuu;
    dsLop.dsTraCuu = nullptr;
    dsLop.soLuongTraCuu = 0;
    dsLop.sucChuaTraCuu = 0;
    for (int i = 0; i < dsLop.n; ++i) {
        GiaiPhongDanhSachSinhVien(dsLop.nodes[i].dssv);
        dsLop.nodes[i] = Lop{};
    }
    dsLop.n = 0;
}
