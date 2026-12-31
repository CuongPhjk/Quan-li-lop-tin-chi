#include "../KhaiBao.h"
#include "../utils/MergeSort.h"

#include <fstream>
#include <sstream>

// ==========================================
// XỬ LÝ DÒNG DỮ LIỆU CHUNG
// ==========================================

bool MoTepGhi(ofstream& tep, const string& tenFile, string& loi) {
    loi.clear();
    tep.open(tenFile);
    if (tep) return true;
    loi = "Không thể mở tệp dữ liệu để ghi: " + tenFile;
    return false;
}

bool DongTepGhi(ofstream& tep, const string& tenFile, string& loi) {
    tep.close();
    if (tep) return true;
    loi = "Không thể ghi hết dữ liệu vào tệp: " + tenFile;
    return false;
}

void ChuanHoaDong(string& dong, int soDong) {
    size_t doDai = dong.length();
    size_t dau = 0;
    size_t cuoi = doDai;
    if (soDong == 1 && doDai >= 3
        && dong[0] == '\xEF' && dong[1] == '\xBB' && dong[2] == '\xBF') {
        dau = 3;
    }
    if (cuoi > dau && dong[cuoi - 1] == '\r') --cuoi;
    if (dau == 0 && cuoi == doDai) return;

    string dongChuan;
    for (size_t i = dau; i < cuoi; ++i) dongChuan += dong[i];
    dong = dongChuan;
}

// ==========================================
// ĐỌC VÀ GHI FILE MÔN HỌC
// ==========================================

bool DocMotDongMonHoc(
    const string& dong,
    Monhoc& monHoc,
    string& loi
) {
    if (!LaChuoiUtf8HopLe(dong)) {
        loi = "Dữ liệu môn học phải dùng mã hóa UTF-8.";
        return false;
    }

    string cot[4];
    if (!TachChuoi(dong, '|', cot, 4)) {
        loi = "Mỗi dòng môn học phải có đúng 4 cột, ngăn cách bởi ký tự |.";
        return false;
    }

    monHoc.MAMH = ChuanHoaMa(cot[0]);
    monHoc.TENMH = ChuanHoa(cot[1]);
    if (!ChuyenSangSoNguyen(cot[2], monHoc.STCLT)
        || !ChuyenSangSoNguyen(cot[3], monHoc.STCTH)) {
        loi = "Số tín chỉ lý thuyết và thực hành phải là số nguyên.";
        return false;
    }
    if (!MaSinhVienHopLe(monHoc.MAMH, true) || DemSoKyTuUtf8(monHoc.MAMH) > 10) {
        loi = "Mã môn học trong tệp phải gồm chữ, số và tối đa 10 ký tự.";
        return false;
    }
    if (monHoc.TENMH.empty() || DemSoKyTuUtf8(monHoc.TENMH) > 50) {
        loi = "Tên môn học trong tệp phải có từ 1 đến 50 ký tự.";
        return false;
    }
    if (monHoc.STCLT < 1 || monHoc.STCLT > 20 || monHoc.STCTH < 0 || monHoc.STCTH > 20) {
        loi = "Số tín chỉ trong tệp không hợp lệ.";
        return false;
    }
    return true;
}

namespace {

struct DongMonHoc {
    Monhoc monHoc;
    int soDong;
};

bool MaMonDungTruoc(const DongMonHoc& a, const DongMonHoc& b) {
    return a.monHoc.MAMH < b.monHoc.MAMH;
}

void DungCayCanBang(treeMH& root, DongMonHoc ds[], int trai, int phai) {
    if (trai > phai) {
        root = nullptr;
        return;
    }

    int giua = trai + (phai - trai) / 2;
    root = new nodeMH{ds[giua].monHoc, nullptr, nullptr};
    DungCayCanBang(root->left, ds, trai, giua - 1);
    DungCayCanBang(root->right, ds, giua + 1, phai);
}

}

void GhiCayMonHoc(ofstream& tep, treeMH goc) {
    if (goc == nullptr) return;

    GhiCayMonHoc(tep, goc->left);
    tep << goc->mh.MAMH << '|'
        << goc->mh.TENMH << '|'
        << goc->mh.STCLT << '|'
        << goc->mh.STCTH << '\n';
    GhiCayMonHoc(tep, goc->right);
}

bool DocDanhSachMonHoc(
    string tenFile,
    treeMH& dsMonHoc,
    int& n,
    const DS_LTC& dsLTC,
    string& loi
) {
    loi.clear();
    ifstream tep(tenFile);
    if (!tep) {
        loi = "Không thể mở tệp môn học để đọc: " + tenFile;
        return false;
    }

    GiaiPhongCayMonHoc(dsMonHoc);
    n = 0;

    string dong;
    int soDong = 0;
    int sucChua = 0;
    while (getline(tep, dong)) {
        ChuanHoaDong(dong, ++soDong);
        if (!XoaKhoangTrangDauCuoi(dong).empty()) ++sucChua;
    }
    if (!tep.eof()) {
        loi = "Không thể đọc hết tệp môn học: " + tenFile;
        return false;
    }

    tep.close();
    tep.open(tenFile);
    if (!tep) {
        loi = "Không thể đọc lại tệp môn học: " + tenFile;
        return false;
    }

    DongMonHoc* ds = new DongMonHoc[sucChua];
    int soLuong = 0;
    bool tangDan = true;
    soDong = 0;
    while (getline(tep, dong)) {
        ChuanHoaDong(dong, ++soDong);
        if (XoaKhoangTrangDauCuoi(dong).empty()) continue;

        if (soLuong == sucChua) {
            loi = "Tệp môn học đã thay đổi trong khi đọc.";
            break;
        }

        string loiDong;
        if (!DocMotDongMonHoc(dong, ds[soLuong].monHoc, loiDong)) {
            loi = "Lỗi tại dòng " + to_string(soDong) + ": " + loiDong;
            break;
        }

        ds[soLuong].soDong = soDong;
        if (soLuong > 0 && MaMonDungTruoc(ds[soLuong], ds[soLuong - 1])) {
            tangDan = false;
        }
        ++soLuong;
    }
    if (loi.empty() && !tep.eof()) {
        loi = "Không thể đọc hết tệp môn học: " + tenFile;
    }

    if (!tangDan) MergeSort(ds, soLuong, MaMonDungTruoc);

    // Merge Sort giữ thứ tự gốc của các mã bằng nhau.
    int dongTrung = 0;
    for (int i = 1; i < soLuong; ++i) {
        if (ds[i].monHoc.MAMH == ds[i - 1].monHoc.MAMH
            && (dongTrung == 0 || ds[i].soDong < dongTrung)) {
            dongTrung = ds[i].soDong;
        }
    }
    if (dongTrung != 0) {
        loi = "Lỗi tại dòng " + to_string(dongTrung) + ": Mã môn học đã tồn tại.";
    }

    if (!loi.empty()) {
        delete[] ds;
        return false;
    }

    DungCayCanBang(dsMonHoc, ds, 0, soLuong - 1);
    n = soLuong;
    delete[] ds;
    for (int i = 0; i < dsLTC.n; ++i) {
        treeMH monHoc = TimMonHoc(dsMonHoc, dsLTC.nodes[i]->MAMH);
        if (monHoc != nullptr) ++monHoc->mh.soLopTinChi;
    }
    return true;
}

bool GhiDanhSachMonHoc(string tenFile, treeMH dsMonHoc, string& loi) {
    ofstream tep;
    if (!MoTepGhi(tep, tenFile, loi)) return false;

    GhiCayMonHoc(tep, dsMonHoc);
    return DongTepGhi(tep, tenFile, loi);
}

// ==========================================
// ĐỌC VÀ GHI FILE LỚP HÀNH CHÍNH VÀ SINH VIÊN
// ==========================================

bool KiemTraSinhVienTrongTep(const Sinhvien& sinhVien, string& loi) {
    if (!MaSinhVienHopLe(sinhVien.MASV, true)) {
        loi = "Mã sinh viên chỉ được chứa chữ cái, chữ số và tối đa 15 ký tự.";
        return false;
    }
    if (sinhVien.HO.empty() || sinhVien.TEN.empty()
        || DemSoKyTuUtf8(sinhVien.HO) > 40
        || DemSoKyTuUtf8(sinhVien.TEN) > 15
        || sinhVien.HO.find('|') != string::npos
        || sinhVien.TEN.find('|') != string::npos) {
        loi = "Họ hoặc tên sinh viên không hợp lệ.";
        return false;
    }
    if (!PhaiHopLe(sinhVien.PHAI, true)) {
        loi = u8"Phái chỉ được là Nam hoặc Nữ.";
        return false;
    }
    if (!SoDienThoaiHopLe(sinhVien.SODT, true)) {
        loi = "Số điện thoại không được chứa chữ; chỉ được chứa chữ số, bắt đầu bằng 0 và dài từ 9 đến 11 số.";
        return false;
    }
    return true;
}

// Chỉ đọc lại file khi đã phát hiện mã trùng để báo đúng dòng xuất hiện lần hai.
int TimDongSinhVienTrungMa(const string& tenFile, DS_LOP& dsLop, int soDongCuoiHopLe) {
    ifstream tep(tenFile);
    if (!tep) return 0;

    bool* daGap = new bool[dsLop.soLuongTraCuu]{};
    int dongTrung = 0;
    int soDong = 0;
    string dong;
    while (soDong < soDongCuoiHopLe && getline(tep, dong)) {
        ChuanHoaDong(dong, ++soDong);
        string cot[5];
        if (!TachChuoi(dong, '|', cot, 5)) continue;

        int viTri;
        if (TimViTriTraCuuSinhVien(dsLop, ChuanHoaMa(cot[0]), viTri)) {
            if (daGap[viTri]) {
                dongTrung = soDong;
                break;
            }
            daGap[viTri] = true;
        }
    }
    delete[] daGap;
    return dongTrung;
}

bool DocDanhSachLopSinhVien(string tenFile, DS_LOP& dsLop, string& loi) {
    loi.clear();
    ifstream tep(tenFile);
    if (!tep) {
        loi = "Không thể mở tệp lớp sinh viên: " + tenFile;
        return false;
    }
    GiaiPhongDanhSachLop(dsLop);
    string dong, maLop;
    int soDong = 0;
    int soDongCuoiHopLe = 0;
    PTRSV cuoi = nullptr;
    while (getline(tep, dong)) {
        ChuanHoaDong(dong, ++soDong);
        if (XoaKhoangTrangDauCuoi(dong).empty()) continue;
        string loiDong;
        if (!LaChuoiUtf8HopLe(dong)) {
            loiDong = "Dữ liệu phải dùng mã hóa UTF-8.";
        } else if (dong == "#") {
            if (maLop.empty()) loiDong = "Dấu # không có lớp tương ứng.";
            else {
                maLop.clear();
                cuoi = nullptr;
            }
        } else if (maLop.empty()) {
            string cot[2];
            if (!TachChuoi(dong, '|', cot, 2)) {
                loiDong = "Dòng lớp phải có 2 cột: mã lớp, tên lớp.";
            } else {
                string ma = ChuanHoaMa(cot[0]);
                string ten = XoaKhoangTrangThua(cot[1]);
                if (!MaHopLe(ma, 15, true)) {
                    loiDong = "Mã lớp trong tệp không hợp lệ, tối đa 15 ký tự.";
                } else if (TenLopHopLe(ten, loiDong)
                           && ThemLop(dsLop, Lop{ma, ten, nullptr}, loiDong)) {
                    maLop = ma;
                }
            }
        } else {
            string cot[5];
            if (!TachChuoi(dong, '|', cot, 5)) {
                loiDong = "Dòng sinh viên phải có 5 cột; kết thúc lớp bằng #.";
            } else {
                Sinhvien sv{ChuanHoaMa(cot[0]), ChuanHoa(cot[1]),
                    ChuanHoa(cot[2]), ChuanHoa(cot[3]), XoaKhoangTrangDauCuoi(cot[4])};
                if (KiemTraSinhVienTrongTep(sv, loiDong)) {
                    Lop& lop = dsLop.nodes[dsLop.n - 1];
                    PTRSV nodeMoi = new nodeSV{sv, nullptr};
                    if (cuoi == nullptr) {
                        lop.dssv = nodeMoi;
                    } else {
                        cuoi->next = nodeMoi;
                    }
                    cuoi = nodeMoi;
                    ++lop.soSinhVien;
                    soDongCuoiHopLe = soDong;
                }
            }
        }
        if (!loiDong.empty()) {
            loi = "Lỗi tại dòng " + to_string(soDong) + ": " + loiDong;
            break;
        }
    }
    if (loi.empty()) {
        if (!tep.eof()) loi = "Không thể đọc hết tệp lớp sinh viên.";
        else if (!maLop.empty()) loi = "Thiếu dấu # kết thúc lớp " + maLop + ".";
    }

    TaoMangTraCuuSinhVien(dsLop);
    for (int i = 1; i < dsLop.soLuongTraCuu; ++i) {
        if (dsLop.dsTraCuu[i].node->sv.MASV == dsLop.dsTraCuu[i - 1].node->sv.MASV) {
            int dongTrung = TimDongSinhVienTrungMa(tenFile, dsLop, soDongCuoiHopLe);
            loi = dongTrung > 0
                ? "Lỗi tại dòng " + to_string(dongTrung) + ": Mã sinh viên đã tồn tại trong toàn trường."
                : "Mã sinh viên đã tồn tại trong toàn trường.";
            break;
        }
    }
    if (!loi.empty()) {
        GiaiPhongDanhSachLop(dsLop);
        return false;
    }
    return true;
}

bool GhiDanhSachLopSinhVien(string tenFile, DS_LOP& dsLop, string& loi) {
    ofstream tep;
    if (!MoTepGhi(tep, tenFile, loi)) return false;

    for (int i = 0; i < dsLop.n; ++i) {
        Lop& lop = dsLop.nodes[i];
        tep << lop.MALOP << '|' << lop.TENLOP << '\n';
        for (PTRSV node = lop.dssv; node != nullptr; node = node->next) {
            Sinhvien& sv = node->sv;
            tep << sv.MASV << '|' << sv.HO << '|' << sv.TEN << '|'
                << sv.PHAI << '|' << sv.SODT << '\n';
        }
        tep << "#\n";
    }
    return DongTepGhi(tep, tenFile, loi);
}

// ==========================================
// ĐỌC VÀ GHI FILE LỚP TÍN CHỈ, ĐĂNG KÝ VÀ ĐIỂM
// ==========================================

bool DocMotDongLopTinChi(
    const string& dong,
    Loptinchi& lopTinChi,
    string& loi
) {
    // Dòng đã được kiểm tra UTF-8 trong DocDanhSachLopTinChi.
    string cot[8];
    if (!TachChuoi(dong, '|', cot, 8)) {
        loi = "Mỗi dòng lớp tín chỉ phải có đúng 8 cột.";
        return false;
    }

    int huyLop = 0;
    if (!ChuyenSangSoNguyen(cot[0], lopTinChi.MALOPTC)
        || !ChuyenSangSoNguyen(cot[3], lopTinChi.HOCKY)
        || !ChuyenSangSoNguyen(cot[4], lopTinChi.NHOM)
        || !ChuyenSangSoNguyen(cot[5], lopTinChi.SOSVMIN)
        || !ChuyenSangSoNguyen(cot[6], lopTinChi.SOSVMAX)
        || !ChuyenSangSoNguyen(cot[7], huyLop)) {
        loi = "Mã lớp, học kỳ, nhóm, sĩ số và trạng thái phải là số nguyên.";
        return false;
    }

    lopTinChi.MAMH = ChuanHoaMa(cot[1]);
    lopTinChi.NIENKHOA = XoaKhoangTrangDauCuoi(cot[2]);
    lopTinChi.HUYLOP = huyLop == 1;
    lopTinChi.dssvdk = nullptr;
    lopTinChi.soDangKyHieuLuc = 0;
    lopTinChi.soDangKy = 0;

    if (lopTinChi.MALOPTC <= 0) {
        loi = "Mã lớp tín chỉ phải lớn hơn 0.";
        return false;
    }
    if (lopTinChi.MAMH.empty()) {
        loi = "Mã môn học không được để trống.";
        return false;
    }
    if (!NienKhoaHopLe(lopTinChi.NIENKHOA)) {
        loi = "Niên khóa phải có dạng YYYY-YYYY và hai năm liên tiếp.";
        return false;
    }
    if (!HocKyHopLe(lopTinChi.HOCKY)
        || !NhomHopLe(lopTinChi.NHOM)) {
        loi = "Học kỳ phải từ 1 đến 3 và nhóm phải lớn hơn 0.";
        return false;
    }
    if (!SiSoHopLe(lopTinChi.SOSVMIN, lopTinChi.SOSVMAX)) {
        loi = "Sĩ số phải thỏa mãn 0 < tối thiểu <= tối đa.";
        return false;
    }
    if (huyLop != 0 && huyLop != 1) {
        loi = "Trạng thái hủy lớp chỉ được là 0 hoặc 1.";
        return false;
    }
    return true;
}

bool DocDongDangKy(const string& dong, Loptinchi& lop, PTRDK& cuoi, string& loi) {
    string cot[4];
    int soCot = TachChuoiDemCot(dong, '|', cot, 4);
    if (soCot != 3 && soCot != 4) {
        loi = "Dòng đăng ký phải có 3 cột: mã SV, điểm, hủy đăng ký.";
        return false;
    }
    bool cuBonCot = soCot == 4;
    string maSV = ChuanHoaMa(cot[0]);
    int huy = 0, daDiem = 0;
    float diem = 0;
    if (!MaSinhVienHopLe(maSV, true)) {
        loi = "Mã sinh viên đăng ký không hợp lệ.";
        return false;
    }
    if (!ChuyenSangSoNguyen(cot[2], huy)
        || (cuBonCot && !ChuyenSangSoNguyen(cot[3], daDiem))
        || (huy != 0 && huy != 1) || (daDiem != 0 && daDiem != 1)) {
        loi = "Trạng thái đăng ký và điểm chỉ được là 0 hoặc 1.";
        return false;
    }
    istringstream chuoiDiem(cot[1]);
    char kyTuDu;
    if (!(chuoiDiem >> diem) || (chuoiDiem >> kyTuDu)
        || (diem != -1.0F && !DiemHopLe(diem))) {
        loi = "Điểm phải từ 0 đến 10 hoặc -1 nếu chưa nhập.";
        return false;
    }
    if (cuBonCot && !daDiem) diem = -1.0F;
    PTRDK moi = new nodeDK{{maSV, diem, huy == 1}, nullptr};
    if (cuoi == nullptr) lop.dssvdk = moi;
    else cuoi->next = moi;
    cuoi = moi;
    ++lop.soDangKy;
    if (!moi->dk.HUYDK) ++lop.soDangKyHieuLuc;
    return true;
}

namespace {

struct DongLopTinChi {
    Loptinchi* lop;
    int soDong;
};

bool LopTinChiDungTruocTheoMa(const DongLopTinChi& a, const DongLopTinChi& b) {
    if (a.lop->MALOPTC != b.lop->MALOPTC) return a.lop->MALOPTC < b.lop->MALOPTC;
    return a.soDong < b.soDong;
}

bool LopTinChiDungTruocTheoBoKhoa(const DongLopTinChi& a, const DongLopTinChi& b) {
    int ketQua = SoSanhBoKhoaLopTinChi(*a.lop, *b.lop);
    if (ketQua != 0) return ketQua < 0;
    return a.soDong < b.soDong;
}

int KiemTraTrungLopTinChi(DS_LTC& dsLTC, DongLopTinChi ds[], int soLuong, int dongTheoViTri[], string& loi) {
    int dongTrung = 0;
    int dongTruoc = 0;

    MergeSort(ds, soLuong, LopTinChiDungTruocTheoMa);
    for (int i = 0; i < soLuong; ++i) {
        dsLTC.nodes[i] = ds[i].lop;
        dongTheoViTri[i] = ds[i].soDong;
    }
    for (int i = 1; i < soLuong; ++i) {
        if (ds[i].lop->MALOPTC == ds[i - 1].lop->MALOPTC
            && (dongTrung == 0 || ds[i].soDong < dongTrung)) {
            dongTrung = ds[i].soDong;
            dongTruoc = ds[i - 1].soDong;
            loi = "Mã lớp tín chỉ bị trùng.";
        }
    }

    MergeSort(ds, soLuong, LopTinChiDungTruocTheoBoKhoa);
    for (int i = 1; i < soLuong; ++i) {
        if (SoSanhBoKhoaLopTinChi(*ds[i].lop, *ds[i - 1].lop) == 0
            && (dongTrung == 0 || ds[i].soDong < dongTrung
                || (ds[i].soDong == dongTrung && ds[i - 1].soDong < dongTruoc))) {
            dongTrung = ds[i].soDong;
            dongTruoc = ds[i - 1].soDong;
            loi = "Lớp tín chỉ bị trùng môn, niên khóa, học kỳ và nhóm.";
        }
    }
    return dongTrung;
}

// Chỉ đọc lại file khi có đăng ký bị trùng để xác định đúng dòng lỗi.
int TimDongDangKyTrungMa(const string& tenFile, DS_LTC& dsLTC,
                         Loptinchi* lop, int dongLop) {
    ifstream tep(tenFile);
    if (!tep) return 0;

    string dong;
    int soDong = 0;
    while (soDong < dongLop && getline(tep, dong)) ++soDong;

    PTRDK node = lop->dssvdk;
    while (node != nullptr && getline(tep, dong)) {
        ChuanHoaDong(dong, ++soDong);
        if (XoaKhoangTrangDauCuoi(dong).empty()) continue;
        if (dong == "#") break;

        int viTriDau = TimViTriDangKyDauTien(dsLTC, node->dk.MASV);
        for (int i = viTriDau; i >= 0 && i < dsLTC.soLuongTraCuu
             && dsLTC.dsTraCuu[i].node->dk.MASV == node->dk.MASV; ++i) {
            if (dsLTC.dsTraCuu[i].lopTinChi == lop) {
                if (dsLTC.dsTraCuu[i].node != node) return soDong;
                break;
            }
        }
        node = node->next;
    }
    return 0;
}

}  // namespace

bool DocDanhSachLopTinChi(string tenFile, DS_LTC& dsLTC, treeMH dsMonHoc, string& loi) {
    loi.clear();
    if (CoDiemChuaLuu(dsLTC.banNhap)) {
        loi = "Vui lòng lưu hoặc bỏ điểm đang sửa trước khi nạp lại danh sách lớp tín chỉ.";
        return false;
    }
    ifstream tep(tenFile);
    if (!tep) {
        loi = "Không thể mở tệp lớp tín chỉ: " + tenFile;
        return false;
    }
    GiaiPhongDanhSachLopTinChi(dsLTC, dsMonHoc);
    int soLopTrongTep = 0;
    int maTiepTheoTrongTep = 0;
    string cotMa[2];
    DongLopTinChi* lopTrongTep = new DongLopTinChi[MAXLTC];
    Loptinchi* lop = nullptr;
    PTRDK cuoi = nullptr;
    string dong;
    int soDong = 0;
    while (getline(tep, dong)) {
        ChuanHoaDong(dong, ++soDong);
        if (XoaKhoangTrangDauCuoi(dong).empty()) continue;
        string loiDong;
        if (!LaChuoiUtf8HopLe(dong)) {
            loiDong = "Dữ liệu phải dùng mã hóa UTF-8.";
        } else if (soDong == 1 && TachChuoi(dong, '|', cotMa, 2)
                   && cotMa[0] == "MA_TIEP_THEO") {
            if (!ChuyenSangSoNguyen(cotMa[1], maTiepTheoTrongTep)
                || maTiepTheoTrongTep <= 0) {
                loiDong = "Mã lớp tín chỉ tiếp theo phải là số nguyên dương.";
            }
        } else if (dong == "#") {
            if (lop == nullptr) loiDong = "Dấu # không có lớp tín chỉ tương ứng.";
            else {
                lop = nullptr;
                cuoi = nullptr;
            }
        } else if (lop == nullptr) {
            Loptinchi thongTin{};
            if (dsLTC.n >= MAXLTC) {
                loiDong = "Danh sách lớp tín chỉ vượt quá kích thước tối đa.";
            } else if (DocMotDongLopTinChi(dong, thongTin, loiDong)) {
                lop = new Loptinchi(thongTin);
                dsLTC.nodes[dsLTC.n++] = lop;
                treeMH monHoc = TimMonHoc(dsMonHoc, lop->MAMH);
                if (monHoc != nullptr) ++monHoc->mh.soLopTinChi;
                lopTrongTep[soLopTrongTep++] = {lop, soDong};
                if (lop->MALOPTC >= dsLTC.maTiepTheo) {
                    dsLTC.maTiepTheo = lop->MALOPTC + 1;
                }
            }
        } else {
            DocDongDangKy(dong, *lop, cuoi, loiDong);
        }
        if (!loiDong.empty()) {
            loi = "Lỗi tại dòng " + to_string(soDong) + ": " + loiDong;
            break;
        }
    }
    if (loi.empty()) {
        if (!tep.eof()) loi = "Không thể đọc hết tệp lớp tín chỉ.";
        else if (lop != nullptr) loi = "Thiếu dấu # kết thúc lớp tín chỉ.";
        else if (maTiepTheoTrongTep > 0) {
            if (maTiepTheoTrongTep < dsLTC.maTiepTheo) {
                loi = "Mã lớp tín chỉ tiếp theo phải lớn hơn mọi mã lớp hiện có.";
            } else {
                dsLTC.maTiepTheo = maTiepTheoTrongTep;
            }
        }
    }

    int* dongTheoViTri = new int[dsLTC.n];
    string loiTrung;
    int dongTrung = KiemTraTrungLopTinChi(dsLTC, lopTrongTep,
        soLopTrongTep, dongTheoViTri, loiTrung);
    ChuanBiMangTraCuuDangKy(dsLTC);

    int viTriLopTrung = -1;
    for (int i = 1; i < dsLTC.soLuongTraCuu; ++i) {
        TraCuuDangKy& a = dsLTC.dsTraCuu[i - 1];
        TraCuuDangKy& b = dsLTC.dsTraCuu[i];
        if (a.node->dk.MASV == b.node->dk.MASV && a.lopTinChi == b.lopTinChi
            && (viTriLopTrung < 0
                || dongTheoViTri[b.viTriLopTinChi] < dongTheoViTri[viTriLopTrung])) {
            viTriLopTrung = b.viTriLopTinChi;
        }
    }

    if (viTriLopTrung >= 0) {
        Loptinchi* lopTrung = dsLTC.nodes[viTriLopTrung];
        int dongLop = dongTheoViTri[viTriLopTrung];
        if (dongTrung == 0 || dongLop < dongTrung) {
            int dongDangKyTrung = TimDongDangKyTrungMa(tenFile, dsLTC, lopTrung, dongLop);
            if (dongTrung == 0 || (dongDangKyTrung > 0 && dongDangKyTrung < dongTrung)) {
                dongTrung = dongDangKyTrung;
                loiTrung = "Sinh viên bị trùng trong lớp tín chỉ.";
            }
        }
    }
    if (!loiTrung.empty()) {
        loi = dongTrung > 0 ? "Lỗi tại dòng " + to_string(dongTrung) + ": " + loiTrung : loiTrung;
    }
    delete[] dongTheoViTri;
    if (!loi.empty()) {
        delete[] lopTrongTep;
        GiaiPhongDanhSachLopTinChi(dsLTC, dsMonHoc);
        return false;
    }

    delete[] lopTrongTep;
    return true;
}

bool GhiDanhSachLopTinChi(string tenFile, DS_LTC& dsLTC, string& loi,
                         Loptinchi* lopNhapDiem, const float diemMoi[]) {
    ofstream tep;
    if (!MoTepGhi(tep, tenFile, loi)) return false;

    tep << "MA_TIEP_THEO|" << dsLTC.maTiepTheo << '\n';

    BanNhapDiem& banNhap = dsLTC.banNhap;
    int soLuong = diemMoi == nullptr ? 0 : banNhap.soDongDaSua;
    int soDiemDaGhi = 0;
    for (int i = 0; i < dsLTC.n; ++i) {
        Loptinchi* lop = dsLTC.nodes[i];
        tep << lop->MALOPTC << '|' << lop->MAMH << '|'
            << lop->NIENKHOA << '|' << lop->HOCKY << '|' << lop->NHOM << '|'
            << lop->SOSVMIN << '|' << lop->SOSVMAX << '|'
            << (lop->HUYLOP ? 1 : 0) << '\n';
        for (PTRDK node = lop->dssvdk; node != nullptr; node = node->next) {
            DangKy& dk = node->dk;
            float diem = dk.DIEM;
            if (lop == lopNhapDiem && soDiemDaGhi < soLuong) {
                int viTri = banNhap.dsDongDaSua[soDiemDaGhi];
                if (node == banNhap.bangDiem[viTri]) {
                    diem = diemMoi[soDiemDaGhi];
                    ++soDiemDaGhi;
                }
            }
            tep << dk.MASV << '|' << DiemThanhChuoi(diem) << '|'
                << (dk.HUYDK ? 1 : 0) << '\n';
        }
        tep << "#\n";
    }
    if (!DongTepGhi(tep, tenFile, loi)) return false;
    if (soDiemDaGhi != soLuong) {
        loi = "Không tìm thấy đủ dòng điểm cần lưu.";
        return false;
    }
    return true;
}
