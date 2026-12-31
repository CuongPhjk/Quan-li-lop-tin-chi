#include "DuLieuKiemThu.h"
#include <cassert>
#include <filesystem>
#include <memory>

void KiemTraStack() {
    StackUndo stack;
    ThaoTac tt;
    assert(!PopUndo(stack, tt));
    for (int i = 1; i <= 25; ++i) {
        tt.loai = THEM_MON;
        tt.mon = new Monhoc{to_string(i), "Mon", 3, 0};
        PushUndo(stack, tt);
        assert(tt.loai == KHONG_CO && !tt.mon);
        assert(stack.soLuong == (i < 20 ? i : 20));
    }
    for (int i = 25; i >= 6; --i) {
        assert(PopUndo(stack, tt));
        assert(tt.mon->MAMH == to_string(i));
        HuyDuLieuThaoTac(tt);
    }
    assert(!stack.top && !stack.soLuong);
}

int main() {
    KiemTraStack();
    auto data = std::make_unique<DuLieuKiemThu>();
    auto& mon = data->dsMonHoc;
    auto& lop = data->dsLop;
    auto& ltc = data->dsLopTinChi;
    auto& pb = data->phienBanDuLieu;
    StackUndo stack;
    string loi;
    bool doi;
    const string mh = "undo_mh.txt", sv = "undo_sv.txt", tc = "undo_ltc.txt";

    assert(!HoanTacMonHoc(stack, mon, ltc, mh, pb, loi));
    assert(ThemVaLuuMonHoc(mon, ltc, mh, pb, {" mh1 ", "mon mot", 3, 0}, stack, loi));
    assert(stack.top->duLieu.mon->MAMH == "MH1");
    assert(!ThemVaLuuMonHoc(mon, ltc, mh, pb, {"MH1", "Trung", 1, 0}, stack, loi));
    assert(CapNhatVaLuuMonHoc(mon, mh, pb, "MH1", {"", "Mon mot", 3, 0}, doi, stack, loi));
    assert(!doi && stack.soLuong == 1);
    assert(CapNhatVaLuuMonHoc(mon, mh, pb, "MH1", {"", "Ten moi", 4, 0}, doi, stack, loi));
    assert(XoaVaLuuMonHoc(mon, mh, pb, "MH1", stack, loi));
    assert(!HoanTacMonHoc(stack, mon, ltc, "", pb, loi));
    assert(!mon.root && stack.soLuong == 3);
    assert(HoanTacMonHoc(stack, mon, ltc, mh, pb, loi));
    assert(!HoanTacMonHoc(stack, mon, ltc, "", pb, loi));
    assert(mon.root->mh.STCLT == 4 && stack.soLuong == 2);
    assert(HoanTacMonHoc(stack, mon, ltc, mh, pb, loi));
    assert(mon.root->mh.STCLT == 3 && mon.root->mh.TENMH == "Mon Mot");
    assert(!HoanTacMonHoc(stack, mon, ltc, "", pb, loi));
    assert(mon.soMonHoc == 1 && stack.soLuong == 1);
    assert(HoanTacMonHoc(stack, mon, ltc, mh, pb, loi));
    assert(!mon.root && !mon.soMonHoc && !stack.top && std::filesystem::file_size(mh) == 0);

    // Xóa node có hai con rồi lỗi ghi phải giữ nguyên cả các con trỏ đang được mượn.
    for (const char* ma : {"B", "A", "E", "C", "D"})
        assert(ThemMonHoc(mon.root, mon.soMonHoc, ltc, {ma, "Mon", 3, 0}, loi));
    treeMH goc = mon.root, theMang = goc->right->left;
    assert(!XoaVaLuuMonHoc(mon, "", pb, "B", stack, loi));
    assert(mon.root == goc && goc->mh.MAMH == "B" && goc->right->left == theMang);
    assert(theMang->mh.MAMH == "C" && theMang->right->mh.MAMH == "D" && mon.soMonHoc == 5);
    assert(!stack.top);
    GiaiPhongDanhSachMonHoc(mon);

    assert(ThemLop(lop, {"L1", "Lop mot"}, loi));
    assert(ThemLop(lop, {"L2", "Lop hai"}, loi));
    assert(ThemSinhVien(lop, "L2", {"SV1", "Le", "Binh", "Nam", "0901234567"}, loi));
    PTRSV dau = lop.nodes[1].dssv;
    assert(!XoaVaLuuLop(lop, "", pb, "L1", stack, loi));
    assert(lop.n == 2 && lop.nodes[0].MALOP == "L1" && !stack.top);
    assert(lop.nodes[1].dssv == dau && lop.dsTraCuu[0].viTriLop == 1);
    assert(XoaVaLuuLop(lop, sv, pb, "L1", stack, loi));
    assert(!HoanTacLop(stack, lop, "", pb, loi));
    assert(lop.n == 1 && lop.dsTraCuu[0].viTriLop == 0 && stack.top);
    assert(HoanTacLop(stack, lop, sv, pb, loi));
    assert(lop.n == 2 && lop.nodes[0].MALOP == "L2" && lop.nodes[1].MALOP == "L1");
    assert(lop.nodes[0].dssv == dau && lop.dsTraCuu[0].viTriLop == 0);
    assert(!lop.nodes[1].dssv && lop.nodes[1].soSinhVien == 0);
    assert(CapNhatVaLuuLop(lop, sv, pb, "L2", "Ten moi", doi, stack, loi));
    assert(!stack.top->duLieu.lop->dssv);
    assert(HoanTacLop(stack, lop, sv, pb, loi));
    assert(lop.nodes[0].TENLOP == "Lop Hai" && lop.nodes[0].dssv == dau);
    assert(ThemVaLuuLop(lop, sv, pb, {"L3", "Lop ba"}, stack, loi));
    assert(HoanTacLop(stack, lop, sv, pb, loi) && lop.n == 2);

    assert(ThemVaLuuSinhVien(lop, sv, pb, "L2", {" sv2 ", "Le", "An", "Nam", "0901234567"}, stack, loi));
    assert(lop.nodes[0].dssv->next == dau && stack.top->duLieu.sv->MASV == "SV2");
    assert(CapNhatVaLuuSinhVien(lop, sv, pb, "SV2", {"", "Le", "Cuong", "Nam", "0901234567"}, doi, stack, loi));
    assert(lop.nodes[0].dssv == dau);
    assert(XoaVaLuuSinhVien(lop, ltc, sv, pb, "SV2", stack, loi));
    assert(!HoanTacSinhVien(stack, lop, ltc, "L2", "", pb, loi));
    assert(lop.soLuongTraCuu == 1 && stack.soLuong == 3);
    assert(HoanTacSinhVien(stack, lop, ltc, "L2", sv, pb, loi));
    assert(dau->next && dau->next->sv.TEN == "Cuong");
    assert(!HoanTacSinhVien(stack, lop, ltc, "L2", "", pb, loi));
    assert(dau->next && dau->next->sv.TEN == "Cuong");
    assert(HoanTacSinhVien(stack, lop, ltc, "L2", sv, pb, loi));
    assert(lop.nodes[0].dssv->next == dau);
    assert(!HoanTacSinhVien(stack, lop, ltc, "L2", "", pb, loi));
    assert(lop.nodes[0].soSinhVien == 2 && stack.soLuong == 1);
    assert(HoanTacSinhVien(stack, lop, ltc, "L2", sv, pb, loi));
    assert(lop.nodes[0].dssv == dau && lop.soLuongTraCuu == 1 && !stack.top);
    assert(DocDanhSachLopSinhVien(sv, lop, loi));
    assert(lop.nodes[0].MALOP == "L2" && lop.nodes[1].MALOP == "L1");
    assert(lop.dsTraCuu[0].viTriLop == 0 && lop.nodes[0].dssv->sv.MASV == "SV1");

    assert(ThemMonHoc(mon.root, mon.soMonHoc, ltc, {"MH1", "Mon mot", 3, 0}, loi));
    assert(ThemMonHoc(mon.root, mon.soMonHoc, ltc, {"MH2", "Mon hai", 3, 0}, loi));
    Loptinchi lopTC{0, "MH1", NienKhoaHienTai(), 1, 1, 2, 30};
    for (int i = 1; i <= 3; ++i) {
        lopTC.NHOM = i;
        assert(ThemLopTinChi(ltc, mon.root, lopTC, loi));
    }
    assert(DangKyLopTinChi(ltc, lop, 3, "SV1", loi));
    PTRDK dk = ltc.nodes[2]->dssvdk;
    ltc.nodes[0]->HUYLOP = true;
    assert(HuyVaLuuLopThieuSiSo(ltc, tc, pb, ltc.nodes, 3, stack, loi));
    assert(stack.soLuong == 1 && stack.top->duLieu.huyLop->soLuong == 2);
    assert(XoaVaLuuLopTinChi(ltc, mon.root, tc, pb, 2, stack, loi));
    assert(ltc.dsTraCuu[0].viTriLopTinChi == 1 && mon.root->mh.soLopTinChi == 2);
    assert(!HoanTacLopTinChi(stack, ltc, mon.root, "", pb, loi));
    assert(ltc.n == 2 && ltc.dsTraCuu[0].viTriLopTinChi == 1 && stack.soLuong == 2);
    assert(HoanTacLopTinChi(stack, ltc, mon.root, tc, pb, loi));
    assert(ltc.nodes[1]->MALOPTC == 2 && ltc.nodes[1]->HUYLOP && ltc.maTiepTheo == 4);
    assert(ltc.dsTraCuu[0].viTriLopTinChi == 2 && mon.root->mh.soLopTinChi == 3);
    assert(!HoanTacHuyLop(stack, ltc, "", pb, loi));
    assert(ltc.nodes[1]->HUYLOP && ltc.nodes[2]->HUYLOP && stack.top);
    assert(HoanTacHuyLop(stack, ltc, tc, pb, loi));
    assert(ltc.nodes[0]->HUYLOP && !ltc.nodes[1]->HUYLOP && !ltc.nodes[2]->HUYLOP);
    lopTC.SOSVMAX = 40;
    assert(CapNhatVaLuuLopTinChi(ltc, mon.root, tc, pb, 3, lopTC, doi, stack, loi));
    assert(!stack.top->duLieu.ltc->dssvdk);
    assert(HoanTacLopTinChi(stack, ltc, mon.root, tc, pb, loi));
    assert(ltc.nodes[2]->dssvdk == dk && ltc.nodes[2]->SOSVMAX == 30);
    lopTC.MAMH = "MH2";
    assert(CapNhatVaLuuLopTinChi(ltc, mon.root, tc, pb, 2, lopTC, doi, stack, loi));
    assert(!HoanTacLopTinChi(stack, ltc, mon.root, "", pb, loi));
    assert(mon.root->mh.soLopTinChi == 2);
    assert(HoanTacLopTinChi(stack, ltc, mon.root, tc, pb, loi));
    assert(mon.root->mh.soLopTinChi == 3 && ltc.nodes[1]->NHOM == 2);
    assert(ThemVaLuuLopTinChi(ltc, mon.root, tc, pb, lopTC, stack, loi));
    assert(!HoanTacLopTinChi(stack, ltc, mon.root, "", pb, loi));
    assert(ltc.n == 4 && stack.top);
    assert(HoanTacLopTinChi(stack, ltc, mon.root, tc, pb, loi));
    assert(ltc.n == 3 && ltc.maTiepTheo == 5 && !stack.top);
    assert(DocDanhSachLopTinChi(tc, ltc, mon.root, loi));
    assert(ltc.n == 3 && ltc.maTiepTheo == 5 && ltc.nodes[2]->dssvdk->dk.MASV == "SV1");
    assert(HuyVaLuuLopThieuSiSo(ltc, tc, pb, ltc.nodes, 3, stack, loi));
    GiaiPhongStackUndo(stack);
    assert(!stack.top && stack.soLuong == 0);
    GiaiPhongStackUndo(stack);
    assert(!stack.top && stack.soLuong == 0);
    std::filesystem::remove(mh);
    std::filesystem::remove(sv);
    std::filesystem::remove(tc);
}
