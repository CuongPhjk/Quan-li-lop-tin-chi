#pragma once

#include "KhaiBao.h"

struct DuLieuKiemThu {
    DS_LOP dsLop{};
    DS_LTC dsLopTinChi{};
    DS_MON_HOC dsMonHoc;
    PhienBanDuLieu phienBanDuLieu;
    string tenFileMonHoc, tenFileLopSinhVien, tenFileLopTinChi;

    DuLieuKiemThu() = default;
    DuLieuKiemThu(const DuLieuKiemThu&) = delete;
    DuLieuKiemThu& operator=(const DuLieuKiemThu&) = delete;

    ~DuLieuKiemThu() {
        clear();
    }

    void clear() {
        GiaiPhongDanhSachLopTinChi(dsLopTinChi, dsMonHoc.root);
        GiaiPhongDanhSachLop(dsLop);
        GiaiPhongDanhSachMonHoc(dsMonHoc);
        tenFileMonHoc.clear();
        tenFileLopSinhVien.clear();
        tenFileLopTinChi.clear();
        ++phienBanDuLieu.monHoc;
        ++phienBanDuLieu.danhSachLop;
        ++phienBanDuLieu.lopSinhVien;
        ++phienBanDuLieu.lopTinChi;
        ++phienBanDuLieu.dangKy;
        ++phienBanDuLieu.diem;
    }
};
