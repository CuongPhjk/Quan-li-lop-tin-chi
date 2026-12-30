#include "../KhaiBao.h"
#include "../utils/MergeSort.h"
using namespace std;

// ==========================================
// CHUẨN HÓA, TÌM KIẾM VÀ THAO TÁC CÂY NHỊ PHÂN
// ==========================================

Monhoc ChuanHoaMonHoc(const Monhoc& monHoc) {
    return {ChuanHoaMa(monHoc.MAMH), ChuanHoa(monHoc.TENMH),
            monHoc.STCLT, monHoc.STCTH};
}

treeMH TimMonHoc(treeMH root, const string& maMH)
{
    while (root != nullptr)
    {
        if (maMH == root->mh.MAMH)
            return root;

        if (maMH < root->mh.MAMH)
            root = root->left;
        else
            root = root->right;
    }

    return nullptr;
}

treeMH ThemNodeMonHoc(treeMH& root, const Monhoc& monHoc)
{
    if (root == nullptr)
    {
        root = new nodeMH{monHoc, nullptr, nullptr};
        return root;
    }
    if (monHoc.MAMH < root->mh.MAMH)
        return ThemNodeMonHoc(root->left, monHoc);

    if (monHoc.MAMH > root->mh.MAMH)
        return ThemNodeMonHoc(root->right, monHoc);
    return nullptr;
}

treeMH TachNodeTheMang(treeMH& root)
{
    if (root->left != nullptr)
        return TachNodeTheMang(root->left);

    treeMH nodeTheMang = root;
    root = root->right;
    nodeTheMang->right = nullptr;
    return nodeTheMang;
}

bool XoaNodeMonHoc(treeMH& root, const string& maMH, string& loi)
{
    if (root == nullptr) {
        loi = "Không tìm thấy môn học.";
        return false;
    }

    if (maMH < root->mh.MAMH)
        return XoaNodeMonHoc(root->left, maMH, loi);

    if (maMH > root->mh.MAMH)
        return XoaNodeMonHoc(root->right, maMH, loi);

    if (root->mh.soLopTinChi > 0) {
        loi = "Môn học đang được sử dụng trong lớp tín chỉ.";
        return false;
    }

    if (root->left == nullptr)
    {
        treeMH temp = root;
        root = root->right;
        delete temp;
        return true;
    }

    if (root->right == nullptr)
    {
        treeMH temp = root;
        root = root->left;
        delete temp;
        return true;
    }

    treeMH nodeTheMang = TachNodeTheMang(root->right);
    root->mh = nodeTheMang->mh;
    delete nodeTheMang;
    return true;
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
    treeMH monMoi = ThemNodeMonHoc(root, monHocChuanHoa);
    if (monMoi == nullptr) {
        loi = "Mã môn học đã tồn tại.";
        return false;
    }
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
    loi.clear();

    if (root == nullptr)
    {
        loi = "Danh sách môn học đang rỗng.";
        return false;
    }

    maMH = ChuanHoaMa(maMH);
    if (!XoaNodeMonHoc(root, maMH, loi)) return false;
    --n;
    return true;
}

bool HieuChinhMonHoc(
    treeMH& root,
    string maMH,
    Monhoc duLieuMoi,
    bool& daThayDoi,
    bool& doiTen,
    string& loi
) {
    loi.clear();
    daThayDoi = false;
    doiTen = false;
    Monhoc monHocChuanHoa = duLieuMoi;
    monHocChuanHoa.MAMH = maMH;
    monHocChuanHoa = ChuanHoaMonHoc(monHocChuanHoa);
    if (root == nullptr) {
        loi = "Danh sách môn học đang rỗng.";
        return false;
    }
    treeMH monHocCanSua = TimMonHoc(root, monHocChuanHoa.MAMH);
    if (monHocCanSua == nullptr) {
        loi = "Không tìm thấy môn học.";
        return false;
    }
    Monhoc& monHocHienTai = monHocCanSua->mh;
    doiTen = monHocHienTai.TENMH != monHocChuanHoa.TENMH;
    if (!doiTen && monHocHienTai.STCLT == monHocChuanHoa.STCLT && monHocHienTai.STCTH == monHocChuanHoa.STCTH) {
        return true;
    }
    monHocHienTai.TENMH = monHocChuanHoa.TENMH;
    monHocHienTai.STCLT = monHocChuanHoa.STCLT;
    monHocHienTai.STCTH = monHocChuanHoa.STCTH;
    daThayDoi = true;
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

bool ThemVaLuuMonHoc(DS_MON_HOC& dsMonHoc, const DS_LTC& dsLTC,
    const string& tenFileMonHoc, PhienBanDuLieu& phienBan, Monhoc monHoc, string& loi) {
    if (!ThemMonHoc(dsMonHoc.root, dsMonHoc.soMonHoc, dsLTC, monHoc, loi)) return false;
    GiaiPhongMonHocTheoTen(dsMonHoc);
    ++phienBan.monHoc;
    return GhiDanhSachMonHoc(tenFileMonHoc, dsMonHoc.root, loi);
}

bool XoaVaLuuMonHoc(DS_MON_HOC& dsMonHoc, const string& tenFileMonHoc, PhienBanDuLieu& phienBan, string maMH, string& loi) {
    if (!XoaMonHoc(dsMonHoc.root, dsMonHoc.soMonHoc, maMH, loi)) return false;
    GiaiPhongMonHocTheoTen(dsMonHoc);
    ++phienBan.monHoc;
    return GhiDanhSachMonHoc(tenFileMonHoc, dsMonHoc.root, loi);
}

bool CapNhatVaLuuMonHoc(DS_MON_HOC& dsMonHoc, const string& tenFileMonHoc,
    PhienBanDuLieu& phienBan, string maMH, Monhoc duLieuMoi, bool& daThayDoi, string& loi) {
    bool doiTen;
    if (!HieuChinhMonHoc(dsMonHoc.root, maMH, duLieuMoi, daThayDoi, doiTen, loi)) {
        return false;
    }
    if (!daThayDoi) return true;
    if (doiTen) GiaiPhongMonHocTheoTen(dsMonHoc);
    ++phienBan.monHoc;
    return GhiDanhSachMonHoc(tenFileMonHoc, dsMonHoc.root, loi);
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

void SapXepConTroMonHocTheoTen(treeMH danhSach[], int soLuong) {
    MergeSort(danhSach, soLuong, MonHocDungTruoc);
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
        SapXepConTroMonHocTheoTen(dsMonHoc.theoTen, soMonHoc);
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
