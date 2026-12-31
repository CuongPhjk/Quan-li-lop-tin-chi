#include "../KhaiBao.h"
#include "../utils/MergeSort.h"

// ==========================================
// CHUẨN HÓA, SO SÁNH VÀ THAO TÁC NODE SINH VIÊN
// ==========================================

Sinhvien ChuanHoaSinhVien(const Sinhvien& sinhVien) {
    return {ChuanHoaMa(sinhVien.MASV), ChuanHoa(sinhVien.HO),
            ChuanHoa(sinhVien.TEN), ChuanHoa(sinhVien.PHAI),
            XoaKhoangTrangDauCuoi(sinhVien.SODT)};
}

int SoSanhSinhVienTheoTen(const Sinhvien& sv1, const Sinhvien& sv2) {
    int ketQua = SoSanhKhongPhanBietHoaThuong(sv1.TEN, sv2.TEN);
    if (ketQua != 0) {
        return ketQua;
    }
    ketQua = SoSanhKhongPhanBietHoaThuong(sv1.HO, sv2.HO);
    if (ketQua != 0) {
        return ketQua;
    }
    return SoSanhKhongPhanBietHoaThuong(sv1.MASV, sv2.MASV);
}

void ChenDau(PTRSV& dsSV, PTRSV p){
    if (p==nullptr) return;
    p->next = dsSV;
    dsSV = p;
}

void ChenSau(PTRSV p, PTRSV q) {
    if (p == nullptr || q == nullptr) return;
    q->next = p->next;
    p->next = q;
}

void ChenNodeSinhVienTheoTen(PTRSV& dsSV, PTRSV nodeMoi) {
    if (dsSV == nullptr
        || SoSanhSinhVienTheoTen(nodeMoi->sv, dsSV->sv) < 0) {
        ChenDau(dsSV,nodeMoi);
        return;
    }
    PTRSV nodeTruoc = dsSV;
    while (nodeTruoc->next != nullptr && SoSanhSinhVienTheoTen(nodeTruoc->next->sv, nodeMoi->sv) < 0) {
        nodeTruoc = nodeTruoc->next;
    }
    ChenSau(nodeTruoc,nodeMoi);
}

PTRSV ChenSinhVienTheoTen(Lop& lop, Sinhvien sinhVien) {
    PTRSV nodeMoi = new nodeSV{sinhVien, nullptr};
    ChenNodeSinhVienTheoTen(lop.dssv, nodeMoi);
    ++lop.soSinhVien;
    return nodeMoi;
}

void GoNodeSinhVien(PTRSV& dsSV, PTRSV q) {
    if (dsSV == q) {
        dsSV = q->next;
    } else {
        PTRSV p = dsSV;
        while (p->next != q) {
            p = p->next;
        }
        p->next = q->next;
    }
    q->next = nullptr;
}

// ==========================================
// MẢNG TRA CỨU SINH VIÊN TOÀN TRƯỜNG
// ==========================================

bool TraCuuDungTruoc(const TraCuuSinhVien& a, const TraCuuSinhVien& b) {
    return a.node->sv.MASV < b.node->sv.MASV;
}

void TaoMangTraCuuSinhVien(DS_LOP& dsLop) {
    int soLuong = 0;
    for (int i = 0; i < dsLop.n; ++i) {
        soLuong += dsLop.nodes[i].soSinhVien;
    }

    TraCuuSinhVien* mang = soLuong > 0 ? new TraCuuSinhVien[soLuong] : nullptr;
    int viTri = 0;
    for (int i = 0; i < dsLop.n; ++i) {
        for (PTRSV node = dsLop.nodes[i].dssv; node != nullptr; node = node->next) {
            mang[viTri++] = {node, i};
        }
    }
    MergeSort(mang, soLuong, TraCuuDungTruoc);

    delete[] dsLop.dsTraCuu;
    dsLop.dsTraCuu = mang;
    dsLop.soLuongTraCuu = soLuong;
    dsLop.sucChuaTraCuu = soLuong;
}

void MoRongMangTraCuu(DS_LOP& dsLop) {
    if (dsLop.soLuongTraCuu < dsLop.sucChuaTraCuu) return;

    int sucChuaMoi = dsLop.sucChuaTraCuu == 0 ? 1 : dsLop.sucChuaTraCuu * 2;
    TraCuuSinhVien* mangMoi = new TraCuuSinhVien[sucChuaMoi];
    for (int i = 0; i < dsLop.soLuongTraCuu; ++i) {
        mangMoi[i] = dsLop.dsTraCuu[i];
    }
    delete[] dsLop.dsTraCuu;
    dsLop.dsTraCuu = mangMoi;
    dsLop.sucChuaTraCuu = sucChuaMoi;
}

// Nếu không tìm thấy, viTri là vị trí chèn để mảng vẫn tăng dần theo mã.
bool TimViTriTraCuuSinhVien(DS_LOP& dsLop, const string& maSV, int& viTri) {
    int trai = 0;
    int phai = dsLop.soLuongTraCuu - 1;
    while (trai <= phai) {
        int giua = trai + (phai - trai) / 2;
        string& ma = dsLop.dsTraCuu[giua].node->sv.MASV;
        if (ma == maSV) {
            viTri = giua;
            return true;
        }
        if (ma < maSV) trai = giua + 1;
        else phai = giua - 1;
    }
    viTri = trai;
    return false;
}

PTRSV TimSinhVienToanTruong(
    DS_LOP& dsLop,
    string maSV,
    int& viTriLop
) {
    viTriLop = -1;
    int viTri;
    if (!TimViTriTraCuuSinhVien(dsLop, ChuanHoaMa(maSV), viTri)) {
        return nullptr;
    }
    viTriLop = dsLop.dsTraCuu[viTri].viTriLop;
    return dsLop.dsTraCuu[viTri].node;
}

PTRSV TimSinhVienTheoMa(DS_LOP& dsLop, string maSV) {
    int viTriLop;
    return TimSinhVienToanTruong(dsLop, maSV, viTriLop);
}

// ==========================================
// GIẢI PHÓNG BỘ NHỚ VÀ HỖ TRỢ XÓA SINH VIÊN
// ==========================================

void GiaiPhongThuTuSinhVien(DS_LOP& dsLop) {
    GiaiPhongMang(dsLop.dsTheoMa, dsLop.soLuongTheoMa);
    dsLop.maLopDangGiu.clear();
}

void GiaiPhongDanhSachSinhVien(PTRSV& dsSV) {
    while (dsSV != nullptr) {
        PTRSV nodeCanXoa = dsSV;
        dsSV = dsSV->next;
        delete nodeCanXoa;
    }
}

PTRSV TachSinhVienTaiViTri(DS_LOP& dsLop, int viTri) {
    TraCuuSinhVien sinhVienCanXoa = dsLop.dsTraCuu[viTri];
    Lop& lop = dsLop.nodes[sinhVienCanXoa.viTriLop];
    if (dsLop.maLopDangGiu == lop.MALOP) {
        GiaiPhongThuTuSinhVien(dsLop);
    }
    GoNodeSinhVien(lop.dssv, sinhVienCanXoa.node);
    --lop.soSinhVien;
    for (int i = viTri; i < dsLop.soLuongTraCuu - 1; ++i) {
        dsLop.dsTraCuu[i] = dsLop.dsTraCuu[i + 1];
    }
    dsLop.dsTraCuu[--dsLop.soLuongTraCuu] = {nullptr, -1};
    return sinhVienCanXoa.node;
}

// ==========================================
// THÊM, XÓA, HIỆU CHỈNH SINH VIÊN
// ==========================================

void ChenTraCuuSinhVien(DS_LOP& dsLop, PTRSV nodeMoi, int viTriLop, int viTriChen) {
    for (int i = dsLop.soLuongTraCuu; i > viTriChen; --i) {
        dsLop.dsTraCuu[i] = dsLop.dsTraCuu[i - 1];
    }
    dsLop.dsTraCuu[viTriChen] = {nodeMoi, viTriLop};
    ++dsLop.soLuongTraCuu;
}

bool ThemSinhVien(
    DS_LOP& dsLop,
    string maLop,
    Sinhvien sinhVien,
    string& loi
) {
    loi.clear();
    int viTriLop = TimViTriLop(dsLop, maLop);
    if (viTriLop < 0) {
        loi = "Mã lớp không tồn tại.";
        return false;
    }
    Sinhvien sv = ChuanHoaSinhVien(sinhVien);
    int viTriChen;
    if (TimViTriTraCuuSinhVien(dsLop, sv.MASV, viTriChen)) {
        loi = "Mã sinh viên đã tồn tại trong toàn trường.";
        return false;
    }

    Lop& lop = dsLop.nodes[viTriLop];
    MoRongMangTraCuu(dsLop);
    PTRSV nodeMoi = ChenSinhVienTheoTen(lop, sv);
    ChenTraCuuSinhVien(dsLop, nodeMoi, viTriLop, viTriChen);
    if (dsLop.maLopDangGiu == lop.MALOP) {
        GiaiPhongThuTuSinhVien(dsLop);
    }
    return true;
}

bool KiemTraXoaSinhVien(
    DS_LOP& dsLop,
    DS_LTC& dsLTC,
    string maSV,
    int& viTri,
    string& loi
) {
    loi.clear();
    if (!TimViTriTraCuuSinhVien(dsLop, ChuanHoaMa(maSV), viTri)) {
        loi = "Không tìm thấy sinh viên.";
        return false;
    }
    if (SinhVienDaDangKy(dsLTC, dsLop.dsTraCuu[viTri].node->sv.MASV)) {
        loi = "Không thể xóa sinh viên đã có dữ liệu đăng ký.";
        return false;
    }
    return true;
}

bool XoaSinhVien(DS_LOP& dsLop, DS_LTC& dsLTC, string maSV, string& loi) {
    int viTri;
    if (!KiemTraXoaSinhVien(dsLop, dsLTC, maSV, viTri, loi)) return false;
    delete TachSinhVienTaiViTri(dsLop, viTri);
    return true;
}

bool HieuChinhSinhVien(
    DS_LOP& dsLop,
    string maSV,
    Sinhvien duLieuMoi,
    bool& daThayDoi,
    string& loi
) {
    loi.clear();
    daThayDoi = false;
    int viTriLop;
    PTRSV nodeCanSua = TimSinhVienToanTruong(dsLop, maSV, viTriLop);
    if (nodeCanSua == nullptr) {
        loi = "Không tìm thấy sinh viên.";
        return false;
    }
    Sinhvien sinhVienChuanHoa = ChuanHoaSinhVien(duLieuMoi);
    sinhVienChuanHoa.MASV = nodeCanSua->sv.MASV;
    Sinhvien& sinhVien = nodeCanSua->sv;
    bool doiHoTen = sinhVien.HO != sinhVienChuanHoa.HO || sinhVien.TEN != sinhVienChuanHoa.TEN;
    if (!doiHoTen && sinhVien.PHAI == sinhVienChuanHoa.PHAI && sinhVien.SODT == sinhVienChuanHoa.SODT) {
        return true;
    }

    if (doiHoTen && SoSanhSinhVienTheoTen(sinhVien, sinhVienChuanHoa) != 0) {
        PTRSV& dau = dsLop.nodes[viTriLop].dssv;
        GoNodeSinhVien(dau, nodeCanSua);
        nodeCanSua->sv = sinhVienChuanHoa;
        ChenNodeSinhVienTheoTen(dau, nodeCanSua);
    } else {
        nodeCanSua->sv = sinhVienChuanHoa;
    }
    daThayDoi = true;
    return true;
}

// ==========================================
// CẬP NHẬT VÀ LƯU FILE SINH VIÊN
// ==========================================

bool LuuThemSV(DS_LOP& ds, const string& tep, const string& maLop,
    const Sinhvien& sv, string& loi) {
    if (!ThemSinhVien(ds, maLop, sv, loi)) return false;
    if (GhiDanhSachLopSinhVien(tep, ds, loi)) return true;
    int viTri;
    if (TimViTriTraCuuSinhVien(ds, ChuanHoaMa(sv.MASV), viTri))
        delete TachSinhVienTaiViTri(ds, viTri);
    return false;
}

bool LuuXoaSV(DS_LOP& ds, DS_LTC& dsLTC, const string& tep,
    const string& maSV, Sinhvien& cu, string& loi) {
    int viTri;
    if (!KiemTraXoaSinhVien(ds, dsLTC, maSV, viTri, loi)) return false;
    int viTriLop = ds.dsTraCuu[viTri].viTriLop;
    PTRSV node = TachSinhVienTaiViTri(ds, viTri);
    if (!GhiDanhSachLopSinhVien(tep, ds, loi)) {
        Lop& lop = ds.nodes[viTriLop];
        ChenNodeSinhVienTheoTen(lop.dssv, node);
        ++lop.soSinhVien;
        ChenTraCuuSinhVien(ds, node, viTriLop, viTri);
        return false;
    }
    cu = node->sv;
    delete node;
    return true;
}

bool LuuSuaSV(DS_LOP& ds, const string& tep, const string& maSV,
    const Sinhvien& moi, Sinhvien& cu, bool& daThayDoi, string& loi) {
    PTRSV node = TimSinhVienTheoMa(ds, maSV);
    if (node) cu = node->sv;
    if (!HieuChinhSinhVien(ds, maSV, moi, daThayDoi, loi)) return false;
    if (!daThayDoi || GhiDanhSachLopSinhVien(tep, ds, loi)) return true;
    string loiKhoiPhuc;
    HieuChinhSinhVien(ds, maSV, cu, daThayDoi, loiKhoiPhuc);
    daThayDoi = false;
    return false;
}

bool ThemVaLuuSinhVien(DS_LOP& ds, const string& tep, PhienBanDuLieu& phienBan,
    string maLop, Sinhvien sv, StackUndo& stack, string& loi) {
    if (!LuuThemSV(ds, tep, maLop, sv, loi)) return false;
    ++phienBan.danhSachLop;
    ++phienBan.lopSinhVien;
    ThaoTac tt;
    tt.loai = THEM_SV;
    tt.sv = new Sinhvien(TimSinhVienTheoMa(ds, sv.MASV)->sv);
    PushUndo(stack, tt);
    return true;
}

bool XoaVaLuuSinhVien(DS_LOP& ds, DS_LTC& dsLTC, const string& tep,
    PhienBanDuLieu& phienBan, string maSV, StackUndo& stack, string& loi) {
    Sinhvien cu;
    if (!LuuXoaSV(ds, dsLTC, tep, maSV, cu, loi)) return false;
    ++phienBan.danhSachLop;
    ++phienBan.lopSinhVien;
    ThaoTac tt;
    tt.loai = XOA_SV;
    tt.sv = new Sinhvien(cu);
    PushUndo(stack, tt);
    return true;
}

bool CapNhatVaLuuSinhVien(DS_LOP& ds, const string& tep, PhienBanDuLieu& phienBan,
    string maSV, Sinhvien moi, bool& daThayDoi, StackUndo& stack, string& loi) {
    Sinhvien cu;
    if (!LuuSuaSV(ds, tep, maSV, moi, cu, daThayDoi, loi)) return false;
    if (!daThayDoi) return true;
    ++phienBan.lopSinhVien;
    ThaoTac tt;
    tt.loai = SUA_SV;
    tt.sv = new Sinhvien(cu);
    PushUndo(stack, tt);
    return true;
}

bool HoanTacSinhVien(StackUndo& stack, DS_LOP& ds, DS_LTC& dsLTC, const string& maLopDangXem,
    const string& tep, PhienBanDuLieu& phienBan, string& loi) {
    const ThaoTac* tt = stack.top ? &stack.top->duLieu : nullptr;
    Sinhvien cu;
    bool thayDoi;
    switch (tt ? tt->loai : KHONG_CO) {
        case THEM_SV:
            if (!LuuXoaSV(ds, dsLTC, tep, tt->sv->MASV, cu, loi)) return false;
            ++phienBan.danhSachLop;
            break;
        case XOA_SV:
            if (!LuuThemSV(ds, tep, maLopDangXem, *tt->sv, loi)) return false;
            ++phienBan.danhSachLop;
            break;
        case SUA_SV:
            if (!LuuSuaSV(ds, tep, tt->sv->MASV, *tt->sv, cu, thayDoi, loi)) return false;
            break;
        default:
            loi = "Không có thao tác sinh viên để hoàn tác.";
            return false;
    }
    ++phienBan.lopSinhVien;
    BoThaoTacDau(stack);
    return true;
}

// ==========================================
// LẤY THÔNG TIN, SẮP XẾP VÀ LỌC SINH VIÊN
// ==========================================

bool TimThongTinSinhVien(DS_LOP& dsLop, string maSV, Sinhvien& ketQua, string& maLop) {
    int viTriLop;
    PTRSV node = TimSinhVienToanTruong(dsLop, maSV, viTriLop);
    if (node == nullptr) return false;
    ketQua = node->sv;
    maLop = dsLop.nodes[viTriLop].MALOP;
    return true;
}

PTRSV* LayDanhSachSinhVien(DS_LOP& dsLop, string maLop, int& soLuong, bool* lopTonTai) {
    soLuong = 0;
    Lop* lop = TimLop(dsLop, maLop);
    if (lopTonTai != nullptr) *lopTonTai = lop != nullptr;
    if (lop == nullptr) return nullptr;

    soLuong = lop->soSinhVien;
    if (soLuong == 0) return nullptr;

    PTRSV* ketQua = new PTRSV[soLuong];
    int i = 0;
    for (PTRSV node = lop->dssv; node != nullptr; node = node->next) {
        ketQua[i++] = node;
    }
    return ketQua;
}

bool SinhVienDungTruoc(PTRSV a, PTRSV b) {
    return a->sv.MASV < b->sv.MASV;
}

PTRSV* LaySinhVienTheoMa(DS_LOP& dsLop, string maLop, int& soLuong, bool* lopTonTai) {
    string ma = ChuanHoaMa(maLop);
    if (dsLop.dsTheoMa == nullptr || dsLop.maLopDangGiu != ma) {
        int soLuongMoi;
        PTRSV* danhSach = LayDanhSachSinhVien(dsLop, ma, soLuongMoi, lopTonTai);
        if (danhSach == nullptr) {
            soLuong = 0;
            return nullptr;
        }

        GiaiPhongThuTuSinhVien(dsLop);
        dsLop.dsTheoMa = danhSach;
        dsLop.soLuongTheoMa = soLuongMoi;
        MergeSort(dsLop.dsTheoMa, dsLop.soLuongTheoMa, SinhVienDungTruoc);
        dsLop.maLopDangGiu = ma;
    }
    if (lopTonTai != nullptr) *lopTonTai = true;
    soLuong = dsLop.soLuongTheoMa;
    return dsLop.dsTheoMa;
}

bool SinhVienPhuHopBoLoc(const Sinhvien& sv, const string& tuKhoa) {
    return ChuaTuKhoa(sv.MASV, tuKhoa) || ChuaTuKhoa(sv.HO + " " + sv.TEN, tuKhoa);
}

PTRSV* LocSinhVien(DS_LOP& dsLop, string maLop, string tuKhoa, int thuTu,
    int& soKetQua) {
    soKetQua = 0;
    PTRSV* ketQua = nullptr;
    tuKhoa = ChuyenThanhChuThuong(XoaKhoangTrangDauCuoi(tuKhoa));
    if (thuTu == THU_TU_MAC_DINH) {
        Lop* lop = TimLop(dsLop, maLop);
        if (lop == nullptr || lop->soSinhVien == 0) return ketQua;

        ketQua = new PTRSV[lop->soSinhVien];
        for (PTRSV node = lop->dssv; node != nullptr; node = node->next) {
            if (SinhVienPhuHopBoLoc(node->sv, tuKhoa)) ketQua[soKetQua++] = node;
        }
        return ketQua;
    }

    int soLuong;
    PTRSV* danhSach = LaySinhVienTheoMa(dsLop, maLop, soLuong);
    if (soLuong > 0) ketQua = new PTRSV[soLuong];
    bool giamDan = thuTu == THU_TU_GIAM_DAN;
    for (int i = 0; i < soLuong; ++i) {
        PTRSV node = danhSach[giamDan ? soLuong - 1 - i : i];
        if (SinhVienPhuHopBoLoc(node->sv, tuKhoa)) ketQua[soKetQua++] = node;
    }
    return ketQua;
}
