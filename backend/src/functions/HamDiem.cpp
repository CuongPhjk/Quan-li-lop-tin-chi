#include "../KhaiBao.h"

#include <charconv>

// ==========================================
// HỖ TRỢ NHẬP ĐIỂM VÀ QUẢN LÝ BẢN NHÁP
// ==========================================

bool DocDiemNhap(string noiDung, float& diem) {
    string chuoi = XoaKhoangTrangDauCuoi(noiDung);
    if (chuoi.empty()) {
        diem = -1.0;
        return true;
    }

    double giaTri = 0;
    double heSo = 0.1;
    bool sauDauCham = false;
    bool coChuSo = false;
    int batDau = chuoi[0] == '+' ? 1 : 0;
    diem = -2.0;

    int doDai = chuoi.length();
    for (int i = batDau; i < doDai; ++i) {
        char c = chuoi[i];
        if (c == '.' && !sauDauCham) {
            sauDauCham = true;
            continue;
        }
        if (c < '0' || c > '9') return false;

        coChuSo = true;
        int so = c - '0';
        if (!sauDauCham) {
            giaTri = giaTri * 10 + so;
        } else {
            giaTri += so * heSo;
            heSo /= 10;
        }
    }

    if (!coChuSo || !DiemHopLe(giaTri)) return false;
    diem = giaTri;
    return true;
}

string DiemThanhChuoi(float diem) {
    // Dạng thập phân ngắn nhất đọc lại đúng giá trị float, kể cả điểm cũ.
    char chuoi[64];
    auto ketQua = std::to_chars(chuoi, chuoi + sizeof(chuoi), diem, std::chars_format::fixed);
    return string(chuoi, ketQua.ptr);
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
}

bool CoDiemChuaLuu(const BanNhapDiem& banNhap) {
    return banNhap.soDongDaSua > 0;
}


void LayHoTenBangDiem(DS_LOP& dsLop, const string& maSV, string& ho, string& ten) {
    PTRSV sinhVien = TimSinhVienTheoMa(dsLop, maSV);
    ho = sinhVien ? sinhVien->sv.HO : "";
    ten = sinhVien ? sinhVien->sv.TEN : "(Không tìm thấy sinh viên)";
}

// ==========================================
// TẢI BẢNG ĐIỂM, HIỆU CHỈNH VÀ LƯU ĐIỂM
// ==========================================

PTRDK BatDauNhapDiem(DS_LTC& dsLTC, string nienKhoa, int hocKy, string maMH,
    int nhom, string& loi) {
    BanNhapDiem& banNhap = dsLTC.banNhap;
    loi.clear();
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
    int soLuong = lop->soDangKyHieuLuc;
    if (soLuong == 0) return nullptr;

    banNhap.bangDiem = new PTRDK[soLuong];
    banNhap.diemDangNhap = new string[soLuong];
    banNhap.dsDongDaSua = new int[soLuong];
    return lop->dssvdk;
}

bool LayDongNhapDiemTiepTheo(DS_LOP& dsLop, BanNhapDiem& banNhap, PTRDK& node,
    int& viTri, string& maSV, string& ho, string& ten, float& diem) {
    while (node != nullptr) {
        PTRDK hienTai = node;
        node = node->next;
        if (hienTai->dk.HUYDK) continue;

        viTri = banNhap.soDong++;
        banNhap.bangDiem[viTri] = hienTai;
        maSV = hienTai->dk.MASV;
        diem = hienTai->dk.DIEM;
        if (diem >= 0) banNhap.diemDangNhap[viTri] = DiemThanhChuoi(diem);
        LayHoTenBangDiem(dsLop, maSV, ho, ten);
        return true;
    }
    return false;
}

bool SuaBanNhapDiem(BanNhapDiem& banNhap, int viTri, string diemNhap, string& loi) {
    loi.clear();
    if (viTri < 0 || viTri >= banNhap.soDong) {
        loi = "Dòng điểm không tồn tại trong bảng đang mở.";
        return false;
    }
    int trai = 0;
    int phai = banNhap.soDongDaSua;
    while (trai < phai) {
        int giua = trai + (phai - trai) / 2;
        if (banNhap.dsDongDaSua[giua] < viTri) trai = giua + 1;
        else phai = giua;
    }
    // Trạng thái trước khi sửa nằm trong danh sách dòng đã sửa.
    bool daSua = trai < banNhap.soDongDaSua && banNhap.dsDongDaSua[trai] == viTri;
    banNhap.diemDangNhap[viTri] = diemNhap;
    float diem;
    bool dangSua = !DocDiemNhap(diemNhap, diem) || diem != banNhap.bangDiem[viTri]->dk.DIEM;
    if (daSua == dangSua) return true;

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

bool LuuDiem(DS_LTC& dsLTC, const string& tenFileLopTinChi,
    PhienBanDuLieu& phienBan, string& loi) {
    BanNhapDiem& banNhap = dsLTC.banNhap;
    loi.clear();
    if (!CoDiemChuaLuu(banNhap)) {
        loi = "Không có điểm nào thay đổi.";
        return false;
    }
    Loptinchi* lop = TimLopTinChiTheoMa(dsLTC, banNhap.maLopDangMo);
    if (lop == nullptr) {
        loi = "Lớp tín chỉ đang nhập điểm đã thay đổi. Vui lòng tải lại bảng.";
        return false;
    }
    if (lop->HUYLOP) {
        loi = "Không thể lưu điểm cho lớp tín chỉ đã hủy.";
        return false;
    }

    int soLuong = banNhap.soDongDaSua;
    float* diemMoi = new float[soLuong];
    for (int i = 0; i < soLuong; ++i) {
        int viTri = banNhap.dsDongDaSua[i];
        DocDiemNhap(banNhap.diemDangNhap[viTri], diemMoi[i]);
    }

    if (!GhiDanhSachLopTinChi(tenFileLopTinChi, dsLTC, loi, lop, diemMoi)) {
        delete[] diemMoi;
        return false;
    }
    for (int i = 0; i < soLuong; ++i) {
        int viTri = banNhap.dsDongDaSua[i];
        banNhap.bangDiem[viTri]->dk.DIEM = diemMoi[i];
    }
    ++phienBan.diem;
    banNhap.soDongDaSua = 0;
    delete[] diemMoi;
    return true;
}

// ==========================================
// LẤY THÔNG TIN VÀ IN BẢNG ĐIỂM MÔN HỌC
// ==========================================

PTRDK BatDauBangDiemIn(DS_LTC& dsLTC, string nienKhoa, int hocKy, string maMH, int nhom,
    string& loi) {
    loi.clear();
    Loptinchi* lop = TimLopTinChi(dsLTC, nienKhoa, hocKy, maMH, nhom);
    if (lop == nullptr || lop->HUYLOP) {
        loi = "Không tìm thấy lớp tín chỉ còn hiệu lực.";
        return nullptr;
    }
    return lop->dssvdk;
}

bool LayDongDiemInTiepTheo(DS_LOP& dsLop, PTRDK& node, string& maSV,
    string& ho, string& ten, float& diem) {
    while (node != nullptr) {
        PTRDK hienTai = node;
        node = node->next;
        if (hienTai->dk.HUYDK || (hienTai->dk.DIEM != -1 && !DiemHopLe(hienTai->dk.DIEM))) continue;

        maSV = hienTai->dk.MASV;
        LayHoTenBangDiem(dsLop, maSV, ho, ten);
        diem = hienTai->dk.DIEM;
        return true;
    }
    return false;
}

// ==========================================
// GOM ĐIỂM VÀ LẬP BÁO CÁO ĐIỂM THEO LỚP HÀNH CHÍNH
// ==========================================

void GiaiPhongBaoCaoDiem(BaoCaoDiemLop& baoCao) {
    for (int i = 0; i < baoCao.soCot; ++i) {
        delete[] baoCao.cotDiem[i].diem;
    }
    GiaiPhongMang(baoCao.cotDiem, baoCao.soCot);
    GiaiPhongMang(baoCao.sinhVien, baoCao.soSinhVien);
}

void GomDiem(DS_LTC& dsLTC, treeMH dsMonHoc, int soMonHoc, PTRSV sinhVien[], int soSinhVien,
             string& loi, BaoCaoDiemLop& baoCao) {
    GiaiPhongBaoCaoDiem(baoCao);
    if (soSinhVien == 0) return;
    baoCao.sinhVien = new BaoCaoDiemLop::Dong[soSinhVien];
    for (int i = 0; i < soSinhVien; ++i) {
        baoCao.sinhVien[baoCao.soSinhVien++].node = sinhVien[i];
    }

    int soCotToiDa = soMonHoc < dsLTC.n ? soMonHoc : dsLTC.n;
    if (soCotToiDa > 0) baoCao.cotDiem = new BaoCaoDiemLop::Cot[soCotToiDa];
    int* cotTheoLop = new int[dsLTC.n];
    for (int i = 0; i < dsLTC.n; ++i) cotTheoLop[i] = -1;

    for (int dong = 0; dong < soSinhVien; ++dong) {
        string& maSV = sinhVien[dong]->sv.MASV;
        int viTriDau = TimViTriDangKyDauTien(dsLTC, maSV);
        if (viTriDau < 0) continue;

        double tongDiem = 0;
        int tongTinChi = 0;
        for (int i = viTriDau; i < dsLTC.soLuongTraCuu
             && dsLTC.dsTraCuu[i].node->dk.MASV == maSV; ++i) {
            TraCuuDangKy& muc = dsLTC.dsTraCuu[i];
            DangKy& dk = muc.node->dk;
            Loptinchi& lopTC = *muc.lopTinChi;
            if (lopTC.HUYLOP || dk.HUYDK || !DiemHopLe(dk.DIEM)) continue;

            int& cot = cotTheoLop[muc.viTriLopTinChi];
            if (cot < 0) {
                for (int j = 0; j < baoCao.soCot; ++j) {
                    if (baoCao.cotDiem[j].maMon == lopTC.MAMH) {
                        cot = j;
                        break;
                    }
                }
                if (cot < 0) {
                    treeMH monHoc = TimMonHoc(dsMonHoc, lopTC.MAMH);
                    if (monHoc == nullptr || baoCao.soCot >= soCotToiDa) {
                        loi = monHoc == nullptr
                            ? "Không tìm thấy thông tin môn học " + lopTC.MAMH + "."
                            : "Số cột điểm vượt quá số môn học của báo cáo.";
                        GiaiPhongBaoCaoDiem(baoCao);
                        delete[] cotTheoLop;
                        return;
                    }
                    cot = baoCao.soCot++;
                    BaoCaoDiemLop::Cot& cotMoi = baoCao.cotDiem[cot];
                    cotMoi.maMon = lopTC.MAMH;
                    cotMoi.tinChi = monHoc->mh.tongTinChi();
                    cotMoi.diem = new float[soSinhVien];
                    for (int hang = 0; hang < soSinhVien; ++hang) {
                        cotMoi.diem[hang] = -1.0F;
                    }
                }
            }

            BaoCaoDiemLop::Cot& cotDiem = baoCao.cotDiem[cot];
            float& diemCaoNhat = cotDiem.diem[dong];
            if (dk.DIEM <= diemCaoNhat) continue;

            double diemMoi = dk.DIEM;

            if (diemCaoNhat < 0) {
                // Lần đầu có điểm hợp lệ của môn này.
                tongDiem += diemMoi * cotDiem.tinChi;
                tongTinChi += cotDiem.tinChi;
            } else {
                // Học cải thiện: chỉ cộng phần điểm tăng thêm.
                tongDiem += (diemMoi - diemCaoNhat) * cotDiem.tinChi;
            }
            diemCaoNhat = dk.DIEM;
        }
        if (tongTinChi > 0) {
            baoCao.sinhVien[dong].diemTrungBinh = tongDiem / tongTinChi;
        }
    }

    delete[] cotTheoLop;
}

void LapBaoCaoDiem(DS_LOP& dsLop, DS_LTC& dsLTC, treeMH dsMonHoc, int soMonHoc, string maLop,
    string& loi, BaoCaoDiemLop& baoCao) {
    loi.clear();
    int soSinhVien;
    bool lopTonTai;
    PTRSV* sinhVien = LaySinhVienTheoMa(dsLop, maLop, soSinhVien, &lopTonTai);
    if (!lopTonTai) {
        loi = "Không tìm thấy lớp hành chính.";
        GiaiPhongBaoCaoDiem(baoCao);
        return;
    }
    GomDiem(dsLTC, dsMonHoc, soMonHoc, sinhVien, soSinhVien, loi, baoCao);
}
