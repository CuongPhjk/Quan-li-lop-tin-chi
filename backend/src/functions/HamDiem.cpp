#include "../KhaiBao.h"
#include "../utils/MergeSort.h"

#include <cstdlib>
#include <sstream>

namespace {

int TimViTriMonHoc(treeMH danhSach[], int soLuong, const string& maMon) {
    int trai = 0;
    int phai = soLuong - 1;
    while (trai <= phai) {
        int giua = trai + (phai - trai) / 2;
        const string& ma = danhSach[giua]->mh.MAMH;
        if (ma == maMon) return giua;
        if (ma < maMon) {
            trai = giua + 1;
        } else {
            phai = giua - 1;
        }
    }
    return -1;
}

}

void GiaiPhongBaoCaoDiem(BaoCaoDiemLop& baoCao) {
    for (int i = 0; i < baoCao.cotDiem.size(); ++i) {
        GiaiPhongMangKetQua(baoCao.cotDiem[i].diem);
    }
    GiaiPhongMangKetQua(baoCao.cotDiem);
    GiaiPhongMangKetQua(baoCao.sinhVien);
}

void GomDiem(DS_LTC& dsLTC, treeMH dsMonHoc, int soMonHoc, PTRSV sinhVien[], int soSinhVien,
             string& loi, BaoCaoDiemLop& baoCao) {
    GiaiPhongBaoCaoDiem(baoCao);
    if (soSinhVien == 0) return;
    baoCao.sinhVien.phanTu = new BaoCaoDiemLop::Dong[soSinhVien];
    for (int i = 0; i < soSinhVien; ++i) {
        const Sinhvien& sv = sinhVien[i]->sv;
        baoCao.sinhVien[baoCao.sinhVien.soLuong++] = {sv.MASV, sv.HO, sv.TEN};
    }

    int soMon;
    treeMH* monHoc = LayDanhSachMonHoc(dsMonHoc, soMonHoc, soMon);
    int* cotTheoMon = new int[soMon];
    for (int i = 0; i < soMon; ++i) cotTheoMon[i] = -1;
    const int soCotToiDa = soMon < dsLTC.n ? soMon : dsLTC.n;
    if (soCotToiDa > 0) baoCao.cotDiem.phanTu = new BaoCaoDiemLop::Cot[soCotToiDa];
    int* cotTheoLop = new int[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) cotTheoLop[i] = -1;

    for (int dong = 0; dong < soSinhVien; ++dong) {
        const string& maSV = sinhVien[dong]->sv.MASV;
        int viTriDau = TimViTriDangKyDauTien(dsLTC, maSV);
        if (viTriDau < 0) continue;

        double tongDiem = 0;
        int tongTinChi = 0;
        for (int i = viTriDau; i < dsLTC.soLuongTraCuu
             && dsLTC.dsTraCuu[i].node->dk.MASV == maSV; ++i) {
            const TraCuuDangKy& muc = dsLTC.dsTraCuu[i];
            const DangKy& dk = muc.node->dk;
            const Loptinchi& lopTC = *muc.lopTinChi;
            if (lopTC.HUYLOP || dk.HUYDK || !DiemHopLe(dk.DIEM)) continue;

            int& cot = cotTheoLop[muc.viTriLopTinChi];
            if (cot < 0) {
                int viTriMon = TimViTriMonHoc(monHoc, soMon, lopTC.MAMH);
                if (viTriMon < 0) {
                    loi = "Không tìm thấy thông tin môn học " + lopTC.MAMH + ".";
                    GiaiPhongBaoCaoDiem(baoCao);
                    delete[] cotTheoLop;
                    delete[] cotTheoMon;
                    delete[] monHoc;
                    return;
                }
                cot = cotTheoMon[viTriMon];
                if (cot < 0) {
                    cot = baoCao.cotDiem.soLuong++;
                    cotTheoMon[viTriMon] = cot;
                    BaoCaoDiemLop::Cot& cotMoi = baoCao.cotDiem[cot];
                    cotMoi.maMon = lopTC.MAMH;
                    cotMoi.tinChi = monHoc[viTriMon]->mh.tongTinChi();
                    cotMoi.diem.phanTu = new float[soSinhVien];
                    for (int hang = 0; hang < soSinhVien; ++hang) {
                        cotMoi.diem[cotMoi.diem.soLuong++] = -1.0F;
                    }
                }
            }

            BaoCaoDiemLop::Cot& cotDiem = baoCao.cotDiem[cot];
            float& diemCaoNhat = cotDiem.diem[dong];
            if (dk.DIEM <= diemCaoNhat) continue;

            if (diemCaoNhat < 0) {
                // Lần đầu có điểm hợp lệ của môn này.
                tongDiem += static_cast<double>(dk.DIEM) * cotDiem.tinChi;
                tongTinChi += cotDiem.tinChi;
            } else {
                // Học cải thiện: chỉ cộng phần điểm tăng thêm.
                tongDiem += (static_cast<double>(dk.DIEM) - diemCaoNhat) * cotDiem.tinChi;
            }
            diemCaoNhat = dk.DIEM;
        }
        if (tongTinChi > 0) {
            baoCao.sinhVien[dong].diemTrungBinh = tongDiem / tongTinChi;
        }
    }

    delete[] cotTheoLop;
    delete[] cotTheoMon;
    delete[] monHoc;
}

namespace {

bool DiemCanLuuDungTruoc(const DiemCanLuu& trai, const DiemCanLuu& phai) {
    return trai.node->dk.MASV < phai.node->dk.MASV;
}

bool DocDiemNhap(string noiDung, float& diem) {
    string chuoi = XoaKhoangTrangDauCuoi(noiDung);
    if (chuoi.empty()) {
        diem = -1.0F;
        return true;
    }
    char* cuoi = nullptr;
    diem = std::strtof(chuoi.c_str(), &cuoi);
    return cuoi != chuoi.c_str() && *cuoi == '\0' && DiemHopLe(diem);
}

string DiemThanhChuoi(float diem) {
    if (diem < 0) return "";
    std::ostringstream chuoi;
    chuoi << diem;
    return chuoi.str();
}

}

PTRSV TimSinhVienTheoMa(DS_LOP& dsLop, string maSV) {
    int viTriLop;
    return TimSinhVienToanTruong(dsLop, maSV, viTriLop);
}

void BoBanNhapDiem(BanNhapDiem& banNhap) {
    delete[] banNhap.bangDiem;
    delete[] banNhap.diemDangNhap;
    delete[] banNhap.dsDongDaSua;
    banNhap.bangDiem = nullptr;
    banNhap.diemDangNhap = nullptr;
    banNhap.dsDongDaSua = nullptr;
    banNhap.soDong = 0;
    banNhap.soDongDaSua = 0;
    banNhap.maLopDangMo = 0;
    banNhap.nienKhoaDangMo.clear();
    banNhap.maMonDangMo.clear();
    banNhap.hocKyDangMo = 0;
    banNhap.nhomDangMo = 0;
}

DangKy* TaiBangDiem(DS_LTC& dsLTC, BanNhapDiem& banNhap, string nienKhoa, int hocKy, string maMH,
    int nhom, int& soLuong, string& loi) {
    loi.clear();
    soLuong = 0;
    if (CoDiemChuaLuu(banNhap)) {
        loi = "Vui lòng lưu hoặc bỏ điểm đang sửa trước khi tải bảng khác.";
        return nullptr;
    }
    BoBanNhapDiem(banNhap);
    Loptinchi* lop = TimLopTinChi(dsLTC, nienKhoa, hocKy, maMH, nhom);
    if (lop == nullptr) {
        loi = "Không tìm thấy lớp tín chỉ phù hợp.";
        return nullptr;
    }
    if (lop->HUYLOP) {
        loi = "Không thể nhập điểm cho lớp tín chỉ đã hủy.";
        return nullptr;
    }

    banNhap.maLopDangMo = lop->MALOPTC;
    banNhap.nienKhoaDangMo = lop->NIENKHOA;
    banNhap.maMonDangMo = lop->MAMH;
    banNhap.hocKyDangMo = lop->HOCKY;
    banNhap.nhomDangMo = lop->NHOM;
    banNhap.soDong = lop->soDangKyHieuLuc;
    soLuong = banNhap.soDong;
    if (banNhap.soDong == 0) return nullptr;

    banNhap.bangDiem = new DangKy[banNhap.soDong];
    banNhap.diemDangNhap = new string[banNhap.soDong];
    banNhap.dsDongDaSua = new int[banNhap.soDong];
    int viTri = 0;
    for (PTRDK node = lop->dssvdk; node != nullptr; node = node->next) {
        if (node->dk.HUYDK) continue;
        banNhap.bangDiem[viTri] = node->dk;
        banNhap.diemDangNhap[viTri] = DiemThanhChuoi(node->dk.DIEM);
        ++viTri;
    }
    return banNhap.bangDiem;
}

static bool DongDiemDaSua(const BanNhapDiem& banNhap, int viTri) {
    float diem;
    return !DocDiemNhap(banNhap.diemDangNhap[viTri], diem) || diem != banNhap.bangDiem[viTri].DIEM;
}

bool SuaBanNhapDiem(BanNhapDiem& banNhap, int viTri, string diemNhap, string& loi) {
    loi.clear();
    if (viTri < 0 || viTri >= banNhap.soDong) {
        loi = "Dòng điểm không tồn tại trong bảng đang mở.";
        return false;
    }
    bool daSua = DongDiemDaSua(banNhap, viTri);
    banNhap.diemDangNhap[viTri] = diemNhap;
    bool dangSua = DongDiemDaSua(banNhap, viTri);
    if (daSua == dangSua) return true;

    int trai = 0;
    int phai = banNhap.soDongDaSua;
    while (trai < phai) {
        int giua = trai + (phai - trai) / 2;
        if (banNhap.dsDongDaSua[giua] < viTri) trai = giua + 1;
        else phai = giua;
    }
    if (dangSua) {
        for (int i = banNhap.soDongDaSua; i > trai; --i)
            banNhap.dsDongDaSua[i] = banNhap.dsDongDaSua[i - 1];
        banNhap.dsDongDaSua[trai] = viTri;
        ++banNhap.soDongDaSua;
    } else {
        for (int i = trai; i < banNhap.soDongDaSua - 1; ++i)
            banNhap.dsDongDaSua[i] = banNhap.dsDongDaSua[i + 1];
        --banNhap.soDongDaSua;
    }
    return true;
}

bool CoDiemChuaLuu(const BanNhapDiem& banNhap) {
    return banNhap.soDongDaSua > 0;
}

bool LuuDiem(DS_LTC& dsLTC, BanNhapDiem& banNhap, const string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, string& loi) {
    loi.clear();
    if (!CoDiemChuaLuu(banNhap)) {
        loi = "Không có điểm nào thay đổi.";
        return false;
    }
    Loptinchi* lop = TimLopTinChiTheoMa(dsLTC, banNhap.maLopDangMo);
    if (lop == nullptr || lop->NIENKHOA != banNhap.nienKhoaDangMo
        || lop->HOCKY != banNhap.hocKyDangMo || lop->MAMH != banNhap.maMonDangMo
        || lop->NHOM != banNhap.nhomDangMo) {
        loi = "Lớp tín chỉ đang nhập điểm đã thay đổi. Vui lòng tải lại bảng.";
        return false;
    }
    if (lop->HUYLOP) {
        loi = "Không thể lưu điểm cho lớp tín chỉ đã hủy.";
        return false;
    }

    int soLuong = banNhap.soDongDaSua;
    DiemCanLuu* diemCanLuu = new DiemCanLuu[soLuong];
    for (int i = 0; i < soLuong; ++i) {
        int viTri = banNhap.dsDongDaSua[i];
        const string& maSV = banNhap.bangDiem[viTri].MASV;
        float diem;
        if (!DocDiemNhap(banNhap.diemDangNhap[viTri], diem)) {
            loi = "Điểm của sinh viên " + maSV + " phải từ 0 đến 10.";
            delete[] diemCanLuu;
            return false;
        }
        int viTriDangKy;
        PTRDK node = TimDangKy(dsLTC, banNhap.maLopDangMo, maSV, viTriDangKy);
        if (node == nullptr || node->dk.HUYDK) {
            loi = "Có sinh viên không còn đăng ký trong lớp tín chỉ này.";
            delete[] diemCanLuu;
            return false;
        }
        diemCanLuu[i] = {node, diem, viTri};
    }

    if (!tenFileLopTinChi.empty()) {
        // Tìm điểm cần ghi theo mã sinh viên, kể cả khi file được nạp lại theo thứ tự khác.
        MergeSort(diemCanLuu, soLuong, DiemCanLuuDungTruoc);
        if (!GhiDanhSachLopTinChi(tenFileLopTinChi, dsLTC, loi, lop, diemCanLuu, soLuong)) {
            delete[] diemCanLuu;
            return false;
        }
    }
    for (int i = 0; i < soLuong; ++i) {
        const DiemCanLuu& muc = diemCanLuu[i];
        muc.node->dk.DIEM = muc.diem;
        banNhap.bangDiem[muc.viTriBanNhap].DIEM = muc.diem;
    }
    ++phienBan.diem;
    banNhap.soDongDaSua = 0;
    delete[] diemCanLuu;
    return true;
}

static DongDiem TaoDongDiem(DS_LOP& dsLop, const DangKy& dangKy) {
    const nodeSV* sinhVien = TimSinhVienTheoMa(dsLop, dangKy.MASV);
    return {dangKy.MASV, sinhVien ? sinhVien->sv.HO : "",
            sinhVien ? sinhVien->sv.TEN : "(Không tìm thấy sinh viên)", dangKy.DIEM};
}

void TaiDongDiem(DS_LTC& dsLTC, DS_LOP& dsLop, BanNhapDiem& banNhap, string nienKhoa, int hocKy,
    string maMH, int nhom, string& loi, MangKetQua<DongDiem>& ketQua) {
    GiaiPhongMangKetQua(ketQua);
    int soLuong = 0;
    DangKy* danhSach = TaiBangDiem(dsLTC, banNhap, nienKhoa, hocKy, maMH, nhom, soLuong, loi);
    if (soLuong > 0) ketQua.phanTu = new DongDiem[soLuong];
    for (int i = 0; i < soLuong; ++i) {
        ketQua[i] = TaoDongDiem(dsLop, danhSach[i]);
        ketQua[i].viTriBanNhap = i;
        ++ketQua.soLuong;
    }
}

void LayDongDiemIn(DS_LTC& dsLTC, DS_LOP& dsLop, string nienKhoa, int hocKy, string maMH, int nhom,
    string& loi, MangKetQua<DongDiem>& ketQua) {
    GiaiPhongMangKetQua(ketQua);
    loi.clear();
    Loptinchi* lop = TimLopTinChi(dsLTC, nienKhoa, hocKy, maMH, nhom);
    if (lop == nullptr || lop->HUYLOP) {
        loi = "Không tìm thấy lớp tín chỉ còn hiệu lực.";
        return;
    }

    if (lop->soDangKyHieuLuc > 0) ketQua.phanTu = new DongDiem[lop->soDangKyHieuLuc];
    for (PTRDK node = lop->dssvdk; node != nullptr; node = node->next) {
        if (!node->dk.HUYDK && DiemHopLe(node->dk.DIEM)) {
            ketQua[ketQua.soLuong++] = TaoDongDiem(dsLop, node->dk);
        }
    }
}

void LapBaoCaoDiem(DS_LOP& dsLop, DS_LTC& dsLTC, treeMH dsMonHoc, int soMonHoc, string maLop,
    string& loi, BaoCaoDiemLop& baoCao) {
    loi.clear();
    if (TimLop(dsLop, maLop) == nullptr) {
        loi = "Không tìm thấy lớp hành chính.";
        GiaiPhongBaoCaoDiem(baoCao);
        return;
    }
    int soSinhVien;
    PTRSV* sinhVien = LaySinhVienTheoMa(dsLop, maLop, soSinhVien);
    GomDiem(dsLTC, dsMonHoc, soMonHoc, sinhVien, soSinhVien, loi, baoCao);
}
