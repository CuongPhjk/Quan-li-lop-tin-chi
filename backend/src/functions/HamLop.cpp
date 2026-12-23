#include "../KhaiBao.h"


int TimViTriLopDaChuanHoa(DS_LOP& dsLop, const string& maCanTim) {

    for (int i = 0; i < dsLop.n; ++i) {
        if (dsLop.nodes[i].MALOP == maCanTim) {
            return i;
        }
    }
    return -1;
}

int TimViTriLop(DS_LOP& dsLop, string maLop) {
    return TimViTriLopDaChuanHoa(dsLop, ChuanHoaMa(maLop));
}

Lop* TimLop(DS_LOP& dsLop, string maLop) {
    int viTri = TimViTriLop(dsLop, maLop);
    return viTri < 0 ? nullptr : &dsLop.nodes[viTri];
}

bool ThemLopDaChuanHoa(DS_LOP& dsLop, Lop lop, string& loi) {
    loi.clear();

    if (dsLop.n >= MAXLOP) {
        loi = "Danh sách lớp đã đầy.";
        return false;
    }

    lop.dssv = nullptr;
    lop.soSinhVien = 0;

    if (TimViTriLopDaChuanHoa(dsLop, lop.MALOP) >= 0) {
        loi = "Mã lớp đã tồn tại.";
        return false;
    }

    dsLop.nodes[dsLop.n] = lop;
    ++dsLop.n;

    return true;
}

bool ThemLop(DS_LOP& dsLop, Lop lop, string& loi) {
    lop.MALOP = ChuanHoaMa(lop.MALOP);
    lop.TENLOP = XoaKhoangTrangThua(lop.TENLOP);
    return ThemLopDaChuanHoa(dsLop, lop, loi);
}

bool HieuChinhLop(
    DS_LOP& dsLop,
    string maLop,
    string tenLopMoi,
    bool& daThayDoi,
    string& loi
) {
    loi.clear();
    daThayDoi = false;
    Lop* lop = TimLop(dsLop, maLop);
    if (lop == nullptr) {
        loi = "Không tìm thấy lớp.";
        return false;
    }
    string tenDaChuanHoa = XoaKhoangTrangThua(tenLopMoi);
    if (lop->TENLOP == tenDaChuanHoa) return true;
    lop->TENLOP = tenDaChuanHoa;
    daThayDoi = true;
    return true;
}

bool XoaLop(DS_LOP& dsLop, string maLop, string& loi) {
    loi.clear();
    int viTri = TimViTriLop(dsLop, maLop);
    if (viTri < 0) {
        loi = "Không tìm thấy lớp.";
        return false;
    }
    if (dsLop.nodes[viTri].dssv != nullptr) {
        loi = "Không thể xóa lớp đang có sinh viên.";
        return false;
    }
    for (int i = viTri; i < dsLop.n - 1; ++i) {
        dsLop.nodes[i] = dsLop.nodes[i + 1];
    }
    dsLop.nodes[--dsLop.n] = Lop{};
    for (int i = 0; i < dsLop.soLuongTraCuu; ++i) {
        if (dsLop.dsTraCuu[i].viTriLop > viTri) {
            --dsLop.dsTraCuu[i].viTriLop;
        }
    }
    return true;
}

void GiaiPhongDanhSachLop(DS_LOP& dsLop) {
    GiaiPhongThuTuSinhVien(dsLop);
    delete[] dsLop.dsTraCuu;
    dsLop.dsTraCuu = nullptr;
    dsLop.soLuongTraCuu = 0;
    dsLop.sucChuaTraCuu = 0;
    for (int i = 0; i < dsLop.n; ++i) {
        GiaiPhongDanhSachSinhVien(dsLop.nodes[i].dssv);
        dsLop.nodes[i] = Lop{};
    }
    dsLop.n = 0;
}
