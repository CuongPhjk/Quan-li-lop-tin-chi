#include "../KhaiBao.h"
#include "../utils/MergeSort.h"
#include <utility>

// ==========================================
// CHUẨN HÓA, TÌM KIẾM VÀ THAO TÁC CÂY NHỊ PHÂN
// ==========================================

Monhoc ChuanHoaMonHoc(const Monhoc& monHoc) {
    return {ChuanHoaMa(monHoc.MAMH), ChuanHoa(monHoc.TENMH),
            monHoc.STCLT, monHoc.STCTH};
}

// Trả về liên kết trong cây để có thể gắn lại đúng node khi ghi tệp thất bại.
treeMH& TimNhanhMonHoc(treeMH& root, const string& maMH) {
    treeMH* nhanh = &root;
    while (*nhanh && (*nhanh)->mh.MAMH != maMH) {
        nhanh = maMH < (*nhanh)->mh.MAMH ? &(*nhanh)->left : &(*nhanh)->right;
    }
    return *nhanh;
}

treeMH TimMonHoc(treeMH root, const string& maMH) {
    return TimNhanhMonHoc(root, maMH);
}

bool KiemTraXoaMon(treeMH root, treeMH node, string& loi) {
    loi.clear();
    if (!root) loi = "Danh sách môn học đang rỗng.";
    else if (!node) loi = "Không tìm thấy môn học.";
    else if (node->mh.soLopTinChi > 0) loi = "Môn học đang được sử dụng trong lớp tín chỉ.";
    return loi.empty();
}

// Nếu có hai con, đổi dữ liệu với node nhỏ nhất bên phải trước khi tách.
treeMH& NhanhCanTach(treeMH& node) {
    if (!node->left || !node->right) return node;
    treeMH* theMang = &node->right;
    while ((*theMang)->left) theMang = &(*theMang)->left;
    swap(node->mh, (*theMang)->mh);
    return *theMang;
}

treeMH TachNodeMonHoc(treeMH& nhanh) {
    treeMH node = nhanh;
    nhanh = node->left ? node->left : node->right;
    return node;
}

// ==========================================
// GIẢI PHÓNG CÂY VÀ MẢNG MÔN HỌC
// ==========================================

void GiaiPhongMonHocTheoTen(DS_MON_HOC& dsMonHoc) {
    delete[] dsMonHoc.theoTen;
    dsMonHoc.theoTen = nullptr;
}

void GiaiPhongCayMonHoc(treeMH& root)
{
    if (root == nullptr)
        return;
    GiaiPhongCayMonHoc(root->left);
    GiaiPhongCayMonHoc(root->right);
    delete root;
    root = nullptr;
}

void GiaiPhongDanhSachMonHoc(DS_MON_HOC& dsMonHoc) {
    GiaiPhongMonHocTheoTen(dsMonHoc);
    GiaiPhongCayMonHoc(dsMonHoc.root);
    dsMonHoc.soMonHoc = 0;
}

// ==========================================
// THÊM, XÓA, HIỆU CHỈNH MÔN HỌC
// ==========================================

bool ThemMonHoc(treeMH& root, int& n, const DS_LTC& dsLTC, Monhoc monHoc, string& loi) {
    loi.clear();
    Monhoc monHocChuanHoa = ChuanHoaMonHoc(monHoc);
    treeMH& monMoi = TimNhanhMonHoc(root, monHocChuanHoa.MAMH);
    if (monMoi != nullptr) {
        loi = "Mã môn học đã tồn tại.";
        return false;
    }
    monMoi = new nodeMH{monHocChuanHoa, nullptr, nullptr};
    // Tệp lớp tín chỉ cũ có thể đã chứa mã môn vừa được bổ sung.
    for (int i = 0; i < dsLTC.n; ++i) {
        if (dsLTC.nodes[i]->MAMH == monHocChuanHoa.MAMH) {
            ++monMoi->mh.soLopTinChi;
        }
    }
    ++n;
    return true;
}

bool XoaMonHoc(
    treeMH& root,
    int& n,
    string maMH,
    string& loi
)
{
    treeMH& node = TimNhanhMonHoc(root, ChuanHoaMa(maMH));
    if (!KiemTraXoaMon(root, node, loi)) return false;
    delete TachNodeMonHoc(NhanhCanTach(node));
    --n;
    return true;
}

bool HieuChinhMonHoc(Monhoc& mon, const Monhoc& moi, bool& doiTen) {
    const string ten = ChuanHoa(moi.TENMH);
    doiTen = mon.TENMH != ten;
    if (!doiTen && mon.STCLT == moi.STCLT && mon.STCTH == moi.STCTH) return false;
    mon.TENMH = ten;
    mon.STCLT = moi.STCLT;
    mon.STCTH = moi.STCTH;
    return true;
}

// ==========================================
// NẠP DỮ LIỆU VÀ CẬP NHẬT FILE MÔN HỌC
// ==========================================

bool NapDanhSachMonHoc(DS_MON_HOC& dsMonHoc, const DS_LTC& dsLTC,
    string& tenFileMonHoc, PhienBanDuLieu& phienBan, string tenFile, string& loi) {
    GiaiPhongMonHocTheoTen(dsMonHoc);
    ++phienBan.monHoc;
    if (!DocDanhSachMonHoc(tenFile, dsMonHoc.root, dsMonHoc.soMonHoc, dsLTC, loi)) {
        return false;
    }
    tenFileMonHoc = tenFile;
    return true;
}

// Các hàm dưới đây dùng chung cho thao tác trên giao diện và hoàn tác.
// Chỉ lớp hàm ...VaLuu... mới đẩy lịch sử vào stack.
bool LuuThemMon(DS_MON_HOC& ds, const DS_LTC& dsLTC, const string& tep,
    Monhoc& mon, string& loi) {
    if (!ThemMonHoc(ds.root, ds.soMonHoc, dsLTC, mon, loi)) return false;
    treeMH& la = TimNhanhMonHoc(ds.root, ChuanHoaMa(mon.MAMH));
    mon = la->mh;
    if (!GhiDanhSachMonHoc(tep, ds.root, loi)) {
        delete la;
        la = nullptr;
        --ds.soMonHoc;
        return false;
    }
    GiaiPhongMonHocTheoTen(ds);
    return true;
}

bool LuuXoaMon(DS_MON_HOC& ds, const string& tep, const string& maMH,
    Monhoc& cu, string& loi) {
    treeMH& node = TimNhanhMonHoc(ds.root, ChuanHoaMa(maMH));
    if (!KiemTraXoaMon(ds.root, node, loi)) return false;
    treeMH& nhanh = NhanhCanTach(node);
    treeMH daTach = TachNodeMonHoc(nhanh);
    if (!GhiDanhSachMonHoc(tep, ds.root, loi)) {
        nhanh = daTach;
        if (node != daTach) swap(node->mh, daTach->mh);
        return false;
    }
    cu = daTach->mh;
    delete daTach;
    --ds.soMonHoc;
    GiaiPhongMonHocTheoTen(ds);
    return true;
}

bool LuuSuaMon(DS_MON_HOC& ds, const string& tep, string maMH,
    const Monhoc& moi, Monhoc& cu, bool& daThayDoi, string& loi) {
    treeMH node = TimMonHoc(ds.root, ChuanHoaMa(maMH));
    loi.clear();
    if (!node) {
        daThayDoi = false;
        loi = ds.root ? "Không tìm thấy môn học." : "Danh sách môn học đang rỗng.";
        return false;
    }
    cu = node->mh;
    bool doiTen;
    daThayDoi = HieuChinhMonHoc(node->mh, moi, doiTen);
    if (!daThayDoi) return true;
    if (!GhiDanhSachMonHoc(tep, ds.root, loi)) {
        node->mh = cu;
        daThayDoi = false;
        return false;
    }
    if (doiTen) GiaiPhongMonHocTheoTen(ds);
    return true;
}

bool ThemVaLuuMonHoc(DS_MON_HOC& ds, const DS_LTC& dsLTC, const string& tep,
    PhienBanDuLieu& phienBan, Monhoc mon, StackUndo& stack, string& loi) {
    if (!LuuThemMon(ds, dsLTC, tep, mon, loi)) return false;
    ++phienBan.monHoc;
    ThaoTac tt;
    tt.loai = THEM_MON;
    tt.mon = new Monhoc(mon);
    PushUndo(stack, tt);
    return true;
}

bool XoaVaLuuMonHoc(DS_MON_HOC& ds, const string& tep, PhienBanDuLieu& phienBan,
    string maMH, StackUndo& stack, string& loi) {
    Monhoc cu;
    if (!LuuXoaMon(ds, tep, maMH, cu, loi)) return false;
    ++phienBan.monHoc;
    ThaoTac tt;
    tt.loai = XOA_MON;
    tt.mon = new Monhoc(cu);
    PushUndo(stack, tt);
    return true;
}

bool CapNhatVaLuuMonHoc(DS_MON_HOC& ds, const string& tep, PhienBanDuLieu& phienBan,
    string maMH, Monhoc moi, bool& daThayDoi, StackUndo& stack, string& loi) {
    Monhoc cu;
    if (!LuuSuaMon(ds, tep, maMH, moi, cu, daThayDoi, loi)) return false;
    if (!daThayDoi) return true;
    ++phienBan.monHoc;
    ThaoTac tt;
    tt.loai = SUA_MON;
    tt.mon = new Monhoc(cu);
    PushUndo(stack, tt);
    return true;
}

bool HoanTacMonHoc(StackUndo& stack, DS_MON_HOC& ds, const DS_LTC& dsLTC,
    const string& tep, PhienBanDuLieu& phienBan, string& loi) {
    const ThaoTac* tt = stack.top ? &stack.top->duLieu : nullptr;
    Monhoc cu;
    bool thayDoi;
    switch (tt ? tt->loai : KHONG_CO) {
        case THEM_MON:
            if (!LuuXoaMon(ds, tep, tt->mon->MAMH, cu, loi)) return false;
            break;
        case XOA_MON:
            cu = *tt->mon;
            if (!LuuThemMon(ds, dsLTC, tep, cu, loi)) return false;
            break;
        case SUA_MON:
            if (!LuuSuaMon(ds, tep, tt->mon->MAMH, *tt->mon, cu, thayDoi, loi)) return false;
            break;
        default:
            loi = "Không có thao tác môn học để hoàn tác.";
            return false;
    }
    ++phienBan.monHoc;
    BoThaoTacDau(stack);
    return true;
}

// ==========================================
// LẤY DANH SÁCH, SẮP XẾP VÀ LỌC MÔN HỌC
// ==========================================

string LayTenMonHoc(treeMH dsMonHoc, const string& maMH) {
    treeMH monHoc = TimMonHoc(dsMonHoc, maMH);
    return monHoc == nullptr ? maMH : monHoc->mh.TENMH;
}

void ChepMonHocTheoMa(treeMH root, treeMH ketQua[], int& viTri) {
    if (root == nullptr) return;
    ChepMonHocTheoMa(root->left, ketQua, viTri);
    ketQua[viTri++] = root;
    ChepMonHocTheoMa(root->right, ketQua, viTri);
}

treeMH* LayDanhSachMonHoc(treeMH root, int n) {
    if (n == 0) return nullptr;
    treeMH* ketQua = new treeMH[n];
    int viTri = 0;
    ChepMonHocTheoMa(root, ketQua, viTri);
    return ketQua;
}

bool MonHocDungTruoc(treeMH a, treeMH b) {
    int ketQua = SoSanhKhongPhanBietHoaThuong(a->mh.TENMH, b->mh.TENMH);
    if (ketQua != 0) return ketQua < 0;
    return a->mh.MAMH < b->mh.MAMH;
}

bool MonHocPhuHopBoLoc(const Monhoc& mon, const string& tuKhoa, int lyThuyet, int thucHanh) {
    if ((lyThuyet >= 0 && mon.STCLT != lyThuyet) || (thucHanh >= 0 && mon.STCTH != thucHanh)) {
        return false;
    }
    return ChuaTuKhoa(mon.MAMH, tuKhoa) || ChuaTuKhoa(mon.TENMH, tuKhoa);
}

void LocMonHocTheoMa(treeMH root, treeMH ketQua[], int& soKetQua,
    const string& tuKhoa, int lyThuyet, int thucHanh) {
    if (root == nullptr) return;

    LocMonHocTheoMa(root->left, ketQua, soKetQua, tuKhoa, lyThuyet, thucHanh);
    if (MonHocPhuHopBoLoc(root->mh, tuKhoa, lyThuyet, thucHanh)) {
        ketQua[soKetQua++] = root;
    }
    LocMonHocTheoMa(root->right, ketQua, soKetQua, tuKhoa, lyThuyet, thucHanh);
}

treeMH* LocMonHoc(DS_MON_HOC& dsMonHoc, int& soKetQua,
    string tuKhoa, int lyThuyet, int thucHanh, int thuTu) {
    soKetQua = 0;
    treeMH* ketQua = nullptr;
    tuKhoa = ChuyenThanhChuThuong(XoaKhoangTrangDauCuoi(tuKhoa));

    int soMonHoc = dsMonHoc.soMonHoc;
    if (soMonHoc <= 0) return ketQua;

    ketQua = new treeMH[soMonHoc];
    if (thuTu == THU_TU_MAC_DINH) {
        LocMonHocTheoMa(dsMonHoc.root, ketQua, soKetQua, tuKhoa, lyThuyet, thucHanh);
        return ketQua;
    }

    if (dsMonHoc.theoTen == nullptr) {
        dsMonHoc.theoTen = LayDanhSachMonHoc(dsMonHoc.root, soMonHoc);
        MergeSort(dsMonHoc.theoTen, soMonHoc, MonHocDungTruoc);
    }
    treeMH* danhSach = dsMonHoc.theoTen;
    bool giamDan = thuTu == THU_TU_GIAM_DAN;
    for (int i = 0; i < soMonHoc; ++i) {
        treeMH node = danhSach[giamDan ? soMonHoc - 1 - i : i];
        if (MonHocPhuHopBoLoc(node->mh, tuKhoa, lyThuyet, thucHanh)) {
            ketQua[soKetQua++] = node;
        }
    }
    return ketQua;
}
