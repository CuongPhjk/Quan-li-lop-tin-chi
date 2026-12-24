#pragma once

#include "KhaiBao.h"

struct DuLieuKiemThu {
    DS_LOP dsLop{};
    DS_LTC dsLopTinChi{};
    treeMH dsMonHoc = nullptr;
    int n = 0;
    ThuTuMonHoc thuTuMonHoc;
    PhienBanDuLieu phienBanDuLieu;
    BanNhapDiem banNhap;
    string tenFileMonHoc, tenFileLopSinhVien, tenFileLopTinChi;

    DuLieuKiemThu() = default;
    DuLieuKiemThu(const DuLieuKiemThu&) = delete;
    DuLieuKiemThu& operator=(const DuLieuKiemThu&) = delete;

    ~DuLieuKiemThu() {
        BoBanNhapDiem(banNhap);
        clear();
    }

    void clear() {
        GiaiPhongThuTuMonHoc(thuTuMonHoc);
        GiaiPhongDanhSachLopTinChi(dsLopTinChi, dsMonHoc);
        GiaiPhongDanhSachLop(dsLop);
        GiaiPhongCayMonHoc(dsMonHoc);
        n = 0;
        tenFileMonHoc.clear();
        tenFileLopSinhVien.clear();
        tenFileLopTinChi.clear();
        ++phienBanDuLieu.monHoc;
        ++phienBanDuLieu.lopSinhVien;
        ++phienBanDuLieu.lopTinChi;
        ++phienBanDuLieu.dangKy;
        ++phienBanDuLieu.diem;
    }
};
