#include "../KhaiBao.h"
#include "../utils/MergeSort.h"

Sinhvien ChuanHoaSinhVien(const Sinhvien& sinhVien) {
    return {ChuanHoaMa(sinhVien.MASV), ChuanHoaHoTen(sinhVien.HO),
            ChuanHoaHoTen(sinhVien.TEN), ChuanHoaHoTen(sinhVien.PHAI),
            XoaKhoangTrangDauCuoi(sinhVien.SODT)};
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
    while (nodeTruoc->next != nullptr
           && SoSanhSinhVienTheoTen(
               nodeTruoc->next->sv, nodeMoi->sv
           ) <= 0) {
        nodeTruoc = nodeTruoc->next;
    }
    ChenSau(nodeTruoc,nodeMoi);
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

PTRSV ChenSinhVienTheoTen(Lop& lop, Sinhvien sinhVien) {
    PTRSV nodeMoi = new nodeSV{sinhVien, nullptr};
    ChenNodeSinhVienTheoTen(lop.dssv, nodeMoi);
    ++lop.soSinhVien;
    return nodeMoi;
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
    for (int i = dsLop.soLuongTraCuu; i > viTriChen; --i) {
        dsLop.dsTraCuu[i] = dsLop.dsTraCuu[i - 1];
    }
    dsLop.dsTraCuu[viTriChen] = {nodeMoi, viTriLop};
    ++dsLop.soLuongTraCuu;
    if (dsLop.maLopDangGiu == lop.MALOP) {
        GiaiPhongThuTuSinhVien(dsLop);
    }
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
    Sinhvien daChuanHoa = ChuanHoaSinhVien(duLieuMoi);
    daChuanHoa.MASV = nodeCanSua->sv.MASV;
    Sinhvien& hienTai = nodeCanSua->sv;
    bool doiHoTen = hienTai.HO != daChuanHoa.HO || hienTai.TEN != daChuanHoa.TEN;
    if (!doiHoTen && hienTai.PHAI == daChuanHoa.PHAI && hienTai.SODT == daChuanHoa.SODT) {
        return true;
    }

    if (doiHoTen && SoSanhSinhVienTheoTen(hienTai, daChuanHoa) != 0) {
        PTRSV& dau = dsLop.nodes[viTriLop].dssv;
        GoNodeSinhVien(dau, nodeCanSua);
        nodeCanSua->sv = daChuanHoa;
        ChenNodeSinhVienTheoTen(dau, nodeCanSua);
    } else {
        nodeCanSua->sv = daChuanHoa;
    }
    daThayDoi = true;
    return true;
}

bool SinhVienDaDangKy(DS_LTC& dsLTC, string maSV) {
    return TimViTriDangKyDauTien(dsLTC, ChuanHoaMa(maSV)) >= 0;
}

void XoaSinhVienTaiViTri(DS_LOP& dsLop, int viTri) {
    TraCuuSinhVien muc = dsLop.dsTraCuu[viTri];
    Lop& lop = dsLop.nodes[muc.viTriLop];
    if (dsLop.maLopDangGiu == lop.MALOP) {
        GiaiPhongThuTuSinhVien(dsLop);
    }

    GoNodeSinhVien(lop.dssv, muc.node);
    --lop.soSinhVien;
    for (int i = viTri; i < dsLop.soLuongTraCuu - 1; ++i) {
        dsLop.dsTraCuu[i] = dsLop.dsTraCuu[i + 1];
    }
    dsLop.dsTraCuu[--dsLop.soLuongTraCuu] = {nullptr, -1};
    delete muc.node;
}

bool XoaSinhVien(
    DS_LOP& dsLop,
    DS_LTC& dsLTC,
    string maSV,
    string& loi
) {
    loi.clear();
    int viTri;
    if (!TimViTriTraCuuSinhVien(dsLop, ChuanHoaMa(maSV), viTri)) {
        loi = "Không tìm thấy sinh viên.";
        return false;
    }
    if (SinhVienDaDangKy(dsLTC, dsLop.dsTraCuu[viTri].node->sv.MASV)) {
        loi = "Không thể xóa sinh viên đã có dữ liệu đăng ký.";
        return false;
    }
    XoaSinhVienTaiViTri(dsLop, viTri);
    return true;
}

PTRSV* LayDanhSachSinhVien(Lop& lop, int& soLuong) {
    soLuong = lop.soSinhVien;
    if (soLuong == 0) return nullptr;
    PTRSV* ketQua = new PTRSV[soLuong];
    int i = 0;
    for (PTRSV node = lop.dssv; node != nullptr; node = node->next)
        ketQua[i++] = node;
    return ketQua;
}

bool SinhVienTheoTenDungTruoc(PTRSV a, PTRSV b) {
    return SoSanhSinhVienTheoTen(a->sv, b->sv) < 0;
}

void SapXepDanhSachSinhVienTheoTen(Lop& lop) {
    int soLuong;
    PTRSV* ds = LayDanhSachSinhVien(lop, soLuong);
    if (soLuong < 2) {
        delete[] ds;
        return;
    }

    MergeSort(ds, soLuong, SinhVienTheoTenDungTruoc);
    lop.dssv = ds[0];
    for (int i = 0; i < soLuong - 1; ++i) {
        ds[i]->next = ds[i + 1];
    }
    ds[soLuong - 1]->next = nullptr;
    delete[] ds;
}

bool SinhVienDungTruoc(PTRSV a, PTRSV b) {
    return a->sv.MASV < b->sv.MASV;
}

void SapXepConTroSinhVienTheoMa(PTRSV danhSach[], int soLuong) {
    MergeSort(danhSach, soLuong, SinhVienDungTruoc);
}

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

static bool LuuDanhSachLopSinhVien(DS_LOP& dsLop, const string& tenFileLopSinhVien, string& loi) {
    return tenFileLopSinhVien.empty()
        || GhiDanhSachLopSinhVien(tenFileLopSinhVien, dsLop, loi);
}

bool ThemVaLuuLop(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan, Lop lop,
    string& loi) {
    if (!ThemLop(dsLop, lop, loi)) return false;
    ++phienBan.danhSachLop;
    return LuuDanhSachLopSinhVien(dsLop, tenFileLopSinhVien, loi);
}

bool CapNhatVaLuuLop(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string maLop, string tenLopMoi, bool& daThayDoi, string& loi) {
    if (!HieuChinhLop(dsLop, maLop, tenLopMoi, daThayDoi, loi)) return false;
    if (!daThayDoi) return true;
    ++phienBan.danhSachLop;
    return LuuDanhSachLopSinhVien(dsLop, tenFileLopSinhVien, loi);
}

bool XoaVaLuuLop(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string maLop, string& loi) {
    if (!XoaLop(dsLop, maLop, loi)) return false;
    ++phienBan.danhSachLop;
    return LuuDanhSachLopSinhVien(dsLop, tenFileLopSinhVien, loi);
}

bool TimThongTinLop(DS_LOP& dsLop, string maLop, Lop& ketQua) {
    Lop* lop = TimLop(dsLop, maLop);
    if (lop == nullptr) {
        return false;
    }
    ketQua = *lop;
    return true;
}

bool ThemVaLuuSinhVien(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string maLop, Sinhvien sinhVien, string& loi) {
    if (!ThemSinhVien(dsLop, maLop, sinhVien, loi)) return false;
    ++phienBan.danhSachLop;
    ++phienBan.lopSinhVien;
    return LuuDanhSachLopSinhVien(dsLop, tenFileLopSinhVien, loi);
}

bool CapNhatVaLuuSinhVien(DS_LOP& dsLop, const string& tenFileLopSinhVien, PhienBanDuLieu& phienBan,
    string maSV, Sinhvien duLieuMoi, bool& daThayDoi, string& loi) {
    if (!HieuChinhSinhVien(dsLop, maSV, duLieuMoi, daThayDoi, loi)) return false;
    if (!daThayDoi) return true;
    ++phienBan.lopSinhVien;
    return LuuDanhSachLopSinhVien(dsLop, tenFileLopSinhVien, loi);
}

bool XoaVaLuuSinhVien(DS_LOP& dsLop, DS_LTC& dsLTC, const string& tenFileLopSinhVien,
    PhienBanDuLieu& phienBan, string maSV, string& loi) {
    if (!XoaSinhVien(dsLop, dsLTC, maSV, loi)) return false;
    ++phienBan.danhSachLop;
    ++phienBan.lopSinhVien;
    return LuuDanhSachLopSinhVien(dsLop, tenFileLopSinhVien, loi);
}

bool TimThongTinSinhVien(DS_LOP& dsLop, string maSV, Sinhvien& ketQua, string& maLop) {
    int viTriLop;
    PTRSV node = TimSinhVienToanTruong(dsLop, maSV, viTriLop);
    if (node == nullptr) return false;
    ketQua = node->sv;
    maLop = dsLop.nodes[viTriLop].MALOP;
    return true;
}

PTRSV* LayDanhSachSinhVien(DS_LOP& dsLop, string maLop, int& soLuong) {
    soLuong = 0;
    Lop* lop = TimLop(dsLop, maLop);
    return lop == nullptr ? nullptr : LayDanhSachSinhVien(*lop, soLuong);
}

void GiaiPhongThuTuSinhVien(DS_LOP& dsLop) {
    delete[] dsLop.dsTheoMa;
    dsLop.dsTheoMa = nullptr;
    dsLop.soLuongTheoMa = 0;
    dsLop.maLopDangGiu.clear();
}

PTRSV* LaySinhVienTheoMa(DS_LOP& dsLop, string maLop, int& soLuong) {
    string ma = ChuanHoaMa(maLop);
    if (dsLop.maLopDangGiu != ma) {
        Lop* lop = TimLop(dsLop, ma);
        if (lop == nullptr || lop->soSinhVien == 0) {
            soLuong = 0;
            return nullptr;
        }
        GiaiPhongThuTuSinhVien(dsLop);
        dsLop.dsTheoMa = LayDanhSachSinhVien(*lop, dsLop.soLuongTheoMa);
        SapXepConTroSinhVienTheoMa(dsLop.dsTheoMa, dsLop.soLuongTheoMa);
        dsLop.maLopDangGiu = ma;
    }
    soLuong = dsLop.soLuongTheoMa;
    return dsLop.dsTheoMa;
}

void LocLop(const DS_LOP& dsLop, MangKetQua<Lop>& ketQua, string tuKhoa) {
    GiaiPhongMangKetQua(ketQua);
    tuKhoa = ChuyenThanhChuThuong(XoaKhoangTrangDauCuoi(tuKhoa));
    if (dsLop.n > 0) ketQua.phanTu = new Lop[dsLop.n];
    for (int i = 0; i < dsLop.n; ++i) {
        const Lop& lop = dsLop.nodes[i];
        if (ChuaTuKhoa(lop.MALOP, tuKhoa) || ChuaTuKhoa(lop.TENLOP, tuKhoa)) {
            ketQua[ketQua.soLuong++] = {lop.MALOP, lop.TENLOP, nullptr, lop.soSinhVien};
        }
    }
}

void LocSinhVien(DS_LOP& dsLop, string maLop, string tuKhoa, int thuTu,
    MangKetQua<Sinhvien>& ketQua) {
    GiaiPhongMangKetQua(ketQua);
    tuKhoa = ChuyenThanhChuThuong(XoaKhoangTrangDauCuoi(tuKhoa));
    if (thuTu == THU_TU_MAC_DINH) {
        Lop* lop = TimLop(dsLop, maLop);
        if (lop == nullptr || lop->soSinhVien == 0) return;

        ketQua.phanTu = new Sinhvien[lop->soSinhVien];
        for (PTRSV node = lop->dssv; node != nullptr; node = node->next) {
            Sinhvien& sinhVien = node->sv;
            if (ChuaTuKhoa(sinhVien.MASV, tuKhoa) || ChuaTuKhoa(sinhVien.HO + " " + sinhVien.TEN, tuKhoa)) {
                ketQua[ketQua.soLuong++] = sinhVien;
            }
        }
        return;
    }

    int soLuong;
    PTRSV* danhSach = LaySinhVienTheoMa(dsLop, maLop, soLuong);
    if (soLuong > 0) ketQua.phanTu = new Sinhvien[soLuong];
    bool giamDan = thuTu == THU_TU_GIAM_DAN;
    for (int i = 0; i < soLuong; ++i) {
        Sinhvien& sinhVien = danhSach[giamDan ? soLuong - 1 - i : i]->sv;
        if (ChuaTuKhoa(sinhVien.MASV, tuKhoa) || ChuaTuKhoa(sinhVien.HO + " " + sinhVien.TEN, tuKhoa)) {
            ketQua[ketQua.soLuong++] = sinhVien;
        }
    }
}

void GiaiPhongDanhSachSinhVien(PTRSV& dsSV) {
    while (dsSV != nullptr) {
        PTRSV nodeCanXoa = dsSV;
        dsSV = dsSV->next;
        delete nodeCanXoa;
    }
}
