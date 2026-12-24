#include "../KhaiBao.h"
#include "../utils/MergeSort.h"
using namespace std;

Monhoc ChuanHoaMonHoc(const Monhoc& monHoc) {
    return {ChuanHoaMa(monHoc.MAMH), XoaKhoangTrangThua(monHoc.TENMH),
            monHoc.STCLT, monHoc.STCTH};
}

treeMH TimNodeTheMang(treeMH root)
{
    while (root->left != nullptr)
    {
        root = root->left;
    }
    return root;
}

bool XoaNodeMonHoc(treeMH& root, const string& maMH)
{
    if (root == nullptr)
        return false;

    if (maMH < root->mh.MAMH)
        return XoaNodeMonHoc(root->left, maMH);

    if (maMH > root->mh.MAMH)
        return XoaNodeMonHoc(root->right, maMH);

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

    treeMH successor = TimNodeTheMang(root->right);
    string maSuccessor = successor->mh.MAMH;
    root->mh = successor->mh;
    XoaNodeMonHoc(root->right, maSuccessor);
    return true;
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

bool ThemMonHoc(treeMH& root, int& n, const DS_LTC& dsLTC, Monhoc monHoc, string& loi) {
    loi.clear();
    Monhoc daChuanHoa = ChuanHoaMonHoc(monHoc);
    treeMH monMoi = ThemNodeMonHoc(root, daChuanHoa);
    if (monMoi == nullptr) {
        loi = "Mã môn học đã tồn tại.";
        return false;
    }

    // Tệp lớp tín chỉ cũ có thể đã chứa mã môn vừa được bổ sung.
    for (int i = 0; i < dsLTC.n; ++i) {
        if (dsLTC.nodes[i]->MAMH == daChuanHoa.MAMH) {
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
    treeMH monHoc = TimMonHoc(root, maMH);
    if (monHoc == nullptr) {
        loi = "Không tìm thấy môn học.";
        return false;
    }
    if (monHoc->mh.soLopTinChi > 0) {
        loi = "Môn học đang được sử dụng trong lớp tín chỉ.";
        return false;
    }

    XoaNodeMonHoc(root, maMH);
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
    Monhoc daChuanHoa = duLieuMoi;
    daChuanHoa.MAMH = maMH;
    daChuanHoa = ChuanHoaMonHoc(daChuanHoa);
    if (root == nullptr) {
        loi = "Danh sách môn học đang rỗng.";
        return false;
    }
    treeMH monHocCanSua = TimMonHoc(root, daChuanHoa.MAMH);
    if (monHocCanSua == nullptr) {
        loi = "Không tìm thấy môn học.";
        return false;
    }
    Monhoc& hienTai = monHocCanSua->mh;
    doiTen = hienTai.TENMH != daChuanHoa.TENMH;
    if (!doiTen && hienTai.STCLT == daChuanHoa.STCLT && hienTai.STCTH == daChuanHoa.STCTH) {
        return true;
    }
    hienTai.TENMH = daChuanHoa.TENMH;
    hienTai.STCLT = daChuanHoa.STCLT;
    hienTai.STCTH = daChuanHoa.STCTH;
    daThayDoi = true;
    return true;
}

void ChepMonHocTheoMa(treeMH root, treeMH ketQua[], int& viTri) {
    if (root == nullptr) return;
    ChepMonHocTheoMa(root->left, ketQua, viTri);
    ketQua[viTri++] = root;
    ChepMonHocTheoMa(root->right, ketQua, viTri);
}

treeMH* LayDanhSachMonHoc(treeMH root, int n, int& soLuong) {
    soLuong = n;
    if (soLuong == 0) return nullptr;
    treeMH* ketQua = new treeMH[soLuong];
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

bool NapDanhSachMonHoc(treeMH& dsMonHoc, int& soMonHoc, const DS_LTC& dsLTC,
    ThuTuMonHoc& thuTuMonHoc, string& tenFileMonHoc, PhienBanDuLieu& phienBan, string tenFile, string& loi) {
    GiaiPhongThuTuMonHoc(thuTuMonHoc);
    ++phienBan.monHoc;
    if (!DocDanhSachMonHoc(tenFile, dsMonHoc, soMonHoc, dsLTC, loi)) {
        return false;
    }
    tenFileMonHoc = tenFile;
    return true;
}

static bool LuuDanhSachMonHoc(treeMH dsMonHoc, const string& tenFileMonHoc, PhienBanDuLieu& phienBan,
    string& loi) {
    ++phienBan.monHoc;
    return tenFileMonHoc.empty()
        || GhiDanhSachMonHoc(tenFileMonHoc, dsMonHoc, loi);
}

bool ThemVaLuuMonHoc(treeMH& dsMonHoc, int& soMonHoc, const DS_LTC& dsLTC, ThuTuMonHoc& thuTuMonHoc,
    const string& tenFileMonHoc, PhienBanDuLieu& phienBan, Monhoc monHoc, string& loi) {
    if (!ThemMonHoc(dsMonHoc, soMonHoc, dsLTC, monHoc, loi)) return false;
    GiaiPhongThuTuMonHoc(thuTuMonHoc);
    return LuuDanhSachMonHoc(dsMonHoc, tenFileMonHoc, phienBan, loi);
}

bool CapNhatVaLuuMonHoc(treeMH dsMonHoc, ThuTuMonHoc& thuTuMonHoc, const string& tenFileMonHoc,
    PhienBanDuLieu& phienBan, string maMH, Monhoc duLieuMoi, bool& daThayDoi, string& loi) {
    bool doiTen;
    if (!HieuChinhMonHoc(dsMonHoc, maMH, duLieuMoi, daThayDoi, doiTen, loi)) {
        return false;
    }
    if (!daThayDoi) return true;
    if (doiTen) GiaiPhongThuTuMonHoc(thuTuMonHoc);
    return LuuDanhSachMonHoc(dsMonHoc, tenFileMonHoc, phienBan, loi);
}

bool XoaVaLuuMonHoc(treeMH& dsMonHoc, int& soMonHoc, ThuTuMonHoc& thuTuMonHoc,
    const string& tenFileMonHoc, PhienBanDuLieu& phienBan, string maMH, string& loi) {
    if (!XoaMonHoc(dsMonHoc, soMonHoc, maMH, loi)) {
        return false;
    }
    GiaiPhongThuTuMonHoc(thuTuMonHoc);
    return LuuDanhSachMonHoc(dsMonHoc, tenFileMonHoc, phienBan, loi);
}

bool TimThongTinMonHoc(treeMH dsMonHoc, string maMH, Monhoc& ketQua) {
    treeMH node = TimMonHoc(dsMonHoc, ChuanHoaMa(maMH));
    if (node == nullptr) {
        return false;
    }
    ketQua = node->mh;
    return true;
}

void GiaiPhongThuTuMonHoc(ThuTuMonHoc& thuTuMonHoc) {
    delete[] thuTuMonHoc.phanTu;
    thuTuMonHoc.phanTu = nullptr;
    thuTuMonHoc.soLuong = 0;
}

treeMH* LayMonHocTheoTen(treeMH dsMonHoc, int soMonHoc, ThuTuMonHoc& thuTuMonHoc, int& soLuong) {
    if (thuTuMonHoc.phanTu == nullptr) {
        thuTuMonHoc.phanTu = LayDanhSachMonHoc(dsMonHoc, soMonHoc, thuTuMonHoc.soLuong);
        SapXepConTroMonHocTheoTen(thuTuMonHoc.phanTu, thuTuMonHoc.soLuong);
    }
    soLuong = thuTuMonHoc.soLuong;
    return thuTuMonHoc.phanTu;
}

void LocMonHoc(treeMH dsMonHoc, int soMonHoc, ThuTuMonHoc& thuTuMonHoc, MangKetQua<Monhoc>& ketQua,
    string tuKhoa, int lyThuyet, int thucHanh, ThuTuDanhSach thuTu) {
    GiaiPhongMangKetQua(ketQua);
    tuKhoa = ChuyenThanhChuThuong(XoaKhoangTrangDauCuoi(tuKhoa));
    int soLuong = 0;
    MangKetQua<treeMH> theoMa;
    treeMH* danhSach = nullptr;
    if (thuTu == ThuTuDanhSach::MacDinh) {
        theoMa.phanTu = LayDanhSachMonHoc(dsMonHoc, soMonHoc, theoMa.soLuong);
        soLuong = theoMa.size();
        danhSach = theoMa.begin();
    } else {
        danhSach = LayMonHocTheoTen(dsMonHoc, soMonHoc, thuTuMonHoc, soLuong);
    }

    if (soLuong > 0) ketQua.phanTu = new Monhoc[soLuong];
    bool giamDan = thuTu == ThuTuDanhSach::GiamDan;
    for (int i = 0; i < soLuong; ++i) {
        Monhoc& mon = danhSach[giamDan ? soLuong - 1 - i : i]->mh;
        if ((lyThuyet >= 0 && mon.STCLT != lyThuyet) || (thucHanh >= 0 && mon.STCTH != thucHanh)) continue;
        if (ChuaTuKhoa(mon.MAMH, tuKhoa) || ChuaTuKhoa(mon.TENMH, tuKhoa)) ketQua[ketQua.soLuong++] = mon;
    }
    GiaiPhongMangKetQua(theoMa);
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
