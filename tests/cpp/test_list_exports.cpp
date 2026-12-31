#include "DuLieuKiemThu.h"
#include <cassert>
#include <filesystem>
#include <memory>

int main() {
    StackUndo undoStack;
    auto data = std::make_unique<DuLieuKiemThu>();
    const auto fileLopSinhVien = std::filesystem::current_path() / "test_list_exports_students.txt";
    data->tenFileLopSinhVien = fileLopSinhVien.string();
    const auto fileMonHoc = std::filesystem::current_path() / "test_list_exports_subjects.txt";
    data->tenFileMonHoc = fileMonHoc.string();
    const auto fileLopTinChiBanDau = std::filesystem::current_path() / "test_list_exports_sections.txt";
    data->tenFileLopTinChi = fileLopTinChiBanDau.string();
    int count = -1;
    assert(LayDanhSachMonHoc(data->dsMonHoc.root, data->dsMonHoc.soMonHoc) == nullptr && data->dsMonHoc.soMonHoc == 0);
    int ketQuaLopCount = 0;
    Lop* ketQuaLop = LocLop(data->dsLop, ketQuaLopCount);
    assert(ketQuaLop == nullptr && ketQuaLopCount == 0);
    int ketQuaLopTinChiCount = 0;
    Loptinchi** ketQuaLopTinChi = LocLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, "", "", 0, 0, ketQuaLopTinChiCount);
    assert(ketQuaLopTinChiCount == 0);
    int viTriLopChon = 0;
    int viTriChuY = 0;
    assert(LayLopTiepTheo(data->dsLop, viTriLopChon) == nullptr);
    assert(LayLopCanChuYTiepTheo(data->dsLopTinChi, viTriChuY) == nullptr);
    assert(LayDanhSachSinhVien(data->dsLop, "missing", count) == nullptr && count == 0);
    string error;
    bool daThayDoi;
    assert(ThemVaLuuMonHoc(data->dsMonHoc, data->dsLopTinChi, data->tenFileMonHoc, data->phienBanDuLieu, Monhoc{"MH2", "Mon hai", 3, 0}, undoStack, error));
    assert(ThemVaLuuMonHoc(data->dsMonHoc, data->dsLopTinChi, data->tenFileMonHoc, data->phienBanDuLieu, Monhoc{"MH1", "Mon mot", 3, 0}, undoStack, error));
    treeMH* mh = LayDanhSachMonHoc(data->dsMonHoc.root, data->dsMonHoc.soMonHoc);
    assert(data->dsMonHoc.soMonHoc == 2 && mh[0]->mh.MAMH == "MH1" && mh[1]->mh.MAMH == "MH2");
    assert(mh[0] == TimMonHoc(data->dsMonHoc.root, "MH1"));
    delete[] mh;
    treeMH original = TimMonHoc(data->dsMonHoc.root, "MH1");
    assert(original != nullptr && original->mh.TENMH == "Mon Mot");
    assert(data->dsMonHoc.soMonHoc == 2);
    assert(!ThemVaLuuMonHoc(data->dsMonHoc, data->dsLopTinChi, data->tenFileMonHoc, data->phienBanDuLieu, Monhoc{"MH1", "Duplicate", 3, 0}, undoStack, error));
    assert(data->dsMonHoc.soMonHoc == 2);
    assert(ThemVaLuuLop(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, Lop{"L1", "Lop mot", nullptr}, undoStack, error));
    assert(LayDanhSachSinhVien(data->dsLop, "L1", count) == nullptr && count == 0);
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", Sinhvien{"SV2", "Le", "An", "Nam", "0901234567"}, undoStack, error));
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", Sinhvien{"SV1", "Le", "Binh", "Nam", "0901234567"}, undoStack, error));
    int danhSachLopCount = 0;
    Lop* danhSachLop = LocLop(data->dsLop, danhSachLopCount);
    assert(danhSachLopCount == 1 && danhSachLop[0].MALOP == "L1" && danhSachLop[0].TENLOP == "Lop Mot");
    assert(danhSachLop[0].soSinhVien == 2 && danhSachLop[0].dssv == nullptr);
    assert(LayLopTiepTheo(data->dsLop, viTriLopChon) == &data->dsLop.nodes[0]);
    assert(LayLopTiepTheo(data->dsLop, viTriLopChon) == nullptr);
    assert(ThemLop(data->dsLop, {"L2", "Lop hai"}, error));
    viTriLopChon = 0;
    assert(LayLopTiepTheo(data->dsLop, viTriLopChon) == &data->dsLop.nodes[0]);
    assert(LayLopTiepTheo(data->dsLop, viTriLopChon) == &data->dsLop.nodes[1]);
    assert(LayLopTiepTheo(data->dsLop, viTriLopChon) == nullptr);
    assert(XoaLop(data->dsLop, "L2", error));
    PTRSV* sv = LayDanhSachSinhVien(data->dsLop, "L1", count);
    assert(count == 2 && sv[0]->sv.MASV == "SV2" && sv[1]->sv.MASV == "SV1");
    assert(sv[0] == data->dsLop.nodes[0].dssv);
    delete[] sv;
    assert(data->dsLop.soLuongTraCuu == 2);
    int lopLocCount = 0;
    Lop* lopLoc = LocLop(data->dsLop, lopLocCount, "  lOp MoT  ");
    assert(lopLocCount == 1 && lopLoc[0].soSinhVien == 2);
    int theoMaCount = 0;
    PTRSV* theoMa = LocSinhVien(data->dsLop, "L1", "sV", THU_TU_TANG_DAN, theoMaCount);
    assert(theoMaCount == 2 && theoMa[0] == data->dsLop.dsTheoMa[0] && theoMa[0]->sv.MASV == "SV1");
    int theoMaGiamCount = 0;
    PTRSV* theoMaGiam = LocSinhVien(data->dsLop, "L1", "lE", THU_TU_GIAM_DAN, theoMaGiamCount);
    assert(theoMaGiamCount == 2 && theoMaGiam[0] == data->dsLop.dsTheoMa[1] && theoMaGiam[0]->sv.MASV == "SV2");
    int ketQuaSinhVienCount = 0;
    PTRSV* ketQuaSinhVien = LocSinhVien(data->dsLop, "L1", "not found", THU_TU_MAC_DINH, ketQuaSinhVienCount);
    assert(ketQuaSinhVienCount == 0);
    int ketQuaMonHocCount = 0;
    treeMH* ketQuaMonHoc = LocMonHoc(data->dsMonHoc, ketQuaMonHocCount, "  Mon M", 3, 0);
    assert(ketQuaMonHocCount == 1 && ketQuaMonHoc[0] == TimMonHoc(data->dsMonHoc.root, "MH1"));
    GiaiPhongMang(ketQuaMonHoc, ketQuaMonHocCount);
    assert(ketQuaMonHoc == nullptr && ketQuaMonHocCount == 0);
    assert(TimMonHoc(data->dsMonHoc.root, "MH1") == original);
    ketQuaMonHoc = LocMonHoc(data->dsMonHoc, ketQuaMonHocCount, "mon", 2, 0);
    assert(ketQuaMonHocCount == 0);
    assert(CapNhatVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "SV1", Sinhvien{"SV1", "Le", "Zung", "Nam", "0912345678"}, daThayDoi, undoStack, error));
    assert(data->dsLop.nodes[0].soSinhVien == 2);
    assert(!ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", Sinhvien{"SV1", "Le", "An", "Nam", "0901234567"}, undoStack, error));
    assert(data->dsLop.nodes[0].soSinhVien == 2);
    assert(XoaVaLuuSinhVien(data->dsLop, data->dsLopTinChi, data->tenFileLopSinhVien, data->phienBanDuLieu, "SV1", undoStack, error));
    assert(data->dsLop.nodes[0].soSinhVien == 1);
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", Sinhvien{"SV1", "Le", "Binh", "Nam", "0901234567"}, undoStack, error));
    assert(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi, data->phienBanDuLieu, Loptinchi{0, "MH1", NienKhoaHienTai(), 1, 1, 1, 3, false, nullptr}, undoStack, error));
    assert(DangKyLopTinChi(data->dsLopTinChi, data->dsLop, 1, "SV2", error));
    int ltcCount = 0;
    Loptinchi** ltc = LocLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, "", "", 0, 0, ltcCount);
    assert(ltcCount == 1 && ltc[0] == data->dsLopTinChi.nodes[0]);
    assert(ltc[0]->MALOPTC == 1 && ltc[0]->MAMH == "MH1");
    assert(ltc[0]->soDangKyHieuLuc == 1 && ltc[0]->dssvdk != nullptr);
    assert(LayTenMonHoc(data->dsMonHoc.root, ltc[0]->MAMH) == "Mon Mot");
    assert(LayTenMonHoc(data->dsMonHoc.root, "MH3") == "MH3");
    assert(TimLopTinChiTheoMa(data->dsLopTinChi, 1) == data->dsLopTinChi.nodes[0]);
    assert(TimDangKy(data->dsLopTinChi, 1, "SV2") == data->dsLopTinChi.nodes[0]->dssvdk);
    string maSVDuyet = "sv2";
    int viTriLopDuyet = 0;
    int viTriDangKyDuyet = BatDauDuyetLopDangKy(data->dsLopTinChi, maSVDuyet);
    bool daDangKy;
    const Loptinchi* lopDuyet = LayDongLopDangKyTiepTheo(data->dsLopTinChi, maSVDuyet,
        NienKhoaHienTai(), 1, viTriLopDuyet, viTriDangKyDuyet, daDangKy);
    assert(lopDuyet == data->dsLopTinChi.nodes[0] && daDangKy && lopDuyet->soDangKyHieuLuc == 1);
    assert(TinhSoChoTrong(*lopDuyet) == 2);
    assert(LayDongLopDangKyTiepTheo(data->dsLopTinChi, maSVDuyet, NienKhoaHienTai(), 1,
                                   viTriLopDuyet, viTriDangKyDuyet, daDangKy) == nullptr);
    GiaiPhongMang(ketQuaLopTinChi, ketQuaLopTinChiCount);
    ketQuaLopTinChi = LocLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, "mon mot", NienKhoaHienTai(), 1, 1, ketQuaLopTinChiCount);
    assert(ketQuaLopTinChiCount == 1);
    GiaiPhongMang(ketQuaLopTinChi, ketQuaLopTinChiCount);
    ketQuaLopTinChi = LocLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, "mon mot", NienKhoaHienTai(), 2, 1, ketQuaLopTinChiCount);
    assert(ketQuaLopTinChiCount == 0);
    int ketQuaNienKhoaCount = 0;
    string* ketQuaNienKhoa = LayNienKhoa(data->dsLopTinChi, ketQuaNienKhoaCount, true);
    assert(ketQuaNienKhoaCount == 1);
    int ketQuaMonDangMoCount = 0;
    string* ketQuaMonDangMo = LayMaMonDangMo(data->dsLopTinChi, NienKhoaHienTai(), 1, ketQuaMonDangMoCount);
    assert(ketQuaMonDangMoCount == 1 && ketQuaMonDangMo[0] == "MH1");
    assert(LayTenMonHoc(data->dsMonHoc.root, ketQuaMonDangMo[0]) == "Mon Mot");
    int ketQuaNhomDangMoCount = 0;
    int* ketQuaNhomDangMo = LayNhomDangMo(data->dsLopTinChi, NienKhoaHienTai(), 1, "MH1", ketQuaNhomDangMoCount);
    assert(ketQuaNhomDangMo[0] == 1);
    int tongSoDangKy;
    bool lopDaHuy, conHieuLuc;
    string tuKhoaDangKy, maSVDangKy, hoTenDangKy, trangThaiDangKy;
    PTRDK nodeDangKy = BatDauDanhSachDangKy(data->dsLopTinChi, 1, tuKhoaDangKy,
                                            tongSoDangKy, lopDaHuy, error);
    assert(error.empty() && tongSoDangKy == 1 && !lopDaHuy);
    assert(nodeDangKy == data->dsLopTinChi.nodes[0]->dssvdk);
    assert(LayDongDangKyTiepTheo(data->dsLop, nodeDangKy, tuKhoaDangKy, lopDaHuy,
                                maSVDangKy, hoTenDangKy, trangThaiDangKy, conHieuLuc, error));
    assert(maSVDangKy == "SV2" && hoTenDangKy == "Le An" && nodeDangKy == nullptr);
    assert(trangThaiDangKy == "Đang đăng ký" && conHieuLuc);

    tuKhoaDangKy = "  LE A  ";
    nodeDangKy = BatDauDanhSachDangKy(data->dsLopTinChi, 1, tuKhoaDangKy,
                                      tongSoDangKy, lopDaHuy, error);
    assert(tuKhoaDangKy == "le a");
    assert(LayDongDangKyTiepTheo(data->dsLop, nodeDangKy, tuKhoaDangKy, lopDaHuy,
                                maSVDangKy, hoTenDangKy, trangThaiDangKy, conHieuLuc, error));
    assert(maSVDangKy == "SV2" && hoTenDangKy == "Le An");
    assert(!LayDongDangKyTiepTheo(data->dsLop, nodeDangKy, tuKhoaDangKy, lopDaHuy,
                                 maSVDangKy, hoTenDangKy, trangThaiDangKy, conHieuLuc, error));
    assert(error.empty());

    tuKhoaDangKy = "SV1";
    nodeDangKy = BatDauDanhSachDangKy(data->dsLopTinChi, 1, tuKhoaDangKy,
                                      tongSoDangKy, lopDaHuy, error);
    assert(!LayDongDangKyTiepTheo(data->dsLop, nodeDangKy, tuKhoaDangKy, lopDaHuy,
                                 maSVDangKy, hoTenDangKy, trangThaiDangKy, conHieuLuc, error));
    assert(error.empty() && nodeDangKy == nullptr && tongSoDangKy == 1);
    assert(!XoaVaLuuSinhVien(data->dsLop, data->dsLopTinChi, data->tenFileLopSinhVien, data->phienBanDuLieu, "SV2", undoStack, error));
    assert(data->dsLop.nodes[0].soSinhVien == 2);
    assert(data->dsLopTinChi.daTaoTraCuu);
    GiaiPhongDanhSachDangKy(data->dsLopTinChi, *data->dsLopTinChi.nodes[0]);
    assert(data->dsLopTinChi.nodes[0]->dssvdk == nullptr);
    assert(data->dsLopTinChi.nodes[0]->soDangKyHieuLuc == 0);
    assert(data->dsLopTinChi.nodes[0]->soDangKy == 0);
    assert(data->dsLopTinChi.dsTraCuu == nullptr && !data->dsLopTinChi.daTaoTraCuu);
    assert(!SinhVienDaDangKy(data->dsLopTinChi, "SV2"));
    GiaiPhongDanhSachDangKy(data->dsLopTinChi, *data->dsLopTinChi.nodes[0]);
    assert(DangKyLopTinChi(data->dsLopTinChi, data->dsLop, 1, "SV1", error));
    // Tạo trạng thái đăng ký đã hủy cho dữ liệu kiểm thử.
    TimDangKy(data->dsLopTinChi, 1, "SV1")->dk.HUYDK = true;
    --data->dsLopTinChi.nodes[0]->soDangKyHieuLuc;
    assert(DangKyLopTinChi(data->dsLopTinChi, data->dsLop, 1, "SV2", error));
    data->dsLopTinChi.nodes[0]->HUYLOP = true;
    viTriLopDuyet = 0;
    viTriDangKyDuyet = BatDauDuyetLopDangKy(data->dsLopTinChi, maSVDuyet);
    assert(LayDongLopDangKyTiepTheo(data->dsLopTinChi, maSVDuyet, NienKhoaHienTai(), 1,
                                   viTriLopDuyet, viTriDangKyDuyet, daDangKy) == nullptr);
    assert(!daDangKy);
    GiaiPhongMang(ketQuaNienKhoa, ketQuaNienKhoaCount);
    ketQuaNienKhoa = LayNienKhoa(data->dsLopTinChi, ketQuaNienKhoaCount, true);
    assert(ketQuaNienKhoaCount == 0);
    GiaiPhongMang(ketQuaMonDangMo, ketQuaMonDangMoCount);
    ketQuaMonDangMo = LayMaMonDangMo(data->dsLopTinChi, NienKhoaHienTai(), 1, ketQuaMonDangMoCount);
    assert(ketQuaMonDangMo == nullptr && ketQuaMonDangMoCount == 0);
    viTriChuY = 0;
    const Loptinchi* chuY = LayLopCanChuYTiepTheo(data->dsLopTinChi, viTriChuY);
    assert(chuY == data->dsLopTinChi.nodes[0] && chuY->soDangKyHieuLuc == 1);
    assert(LayLopCanChuYTiepTheo(data->dsLopTinChi, viTriChuY) == nullptr);
    assert(data->dsLopTinChi.nodes[0]->soDangKyHieuLuc == 1);
    assert(data->dsLopTinChi.nodes[0]->soDangKy == 2);
    tuKhoaDangKy.clear();
    nodeDangKy = BatDauDanhSachDangKy(data->dsLopTinChi, 1, tuKhoaDangKy,
                                      tongSoDangKy, lopDaHuy, error);
    assert(error.empty() && tongSoDangKy == 2 && lopDaHuy);
    assert(nodeDangKy == chuY->dssvdk);
    assert(LayDongDangKyTiepTheo(data->dsLop, nodeDangKy, tuKhoaDangKy, lopDaHuy,
                                maSVDangKy, hoTenDangKy, trangThaiDangKy, conHieuLuc, error));
    assert(maSVDangKy == "SV1" && trangThaiDangKy == "Đã hủy" && !conHieuLuc);
    assert(nodeDangKy == chuY->dssvdk->next);
    assert(LayDongDangKyTiepTheo(data->dsLop, nodeDangKy, tuKhoaDangKy, lopDaHuy,
                                maSVDangKy, hoTenDangKy, trangThaiDangKy, conHieuLuc, error));
    assert(maSVDangKy == "SV2" && trangThaiDangKy == "Lớp đã hủy" && !conHieuLuc);
    assert(nodeDangKy == nullptr);
    assert(SinhVienDaDangKy(data->dsLopTinChi, "SV1"));
    assert(SinhVienDaDangKy(data->dsLopTinChi, "SV2"));
    assert(!XoaVaLuuSinhVien(data->dsLop, data->dsLopTinChi, data->tenFileLopSinhVien, data->phienBanDuLieu, "SV1", undoStack, error));
    assert(!XoaVaLuuSinhVien(data->dsLop, data->dsLopTinChi, data->tenFileLopSinhVien, data->phienBanDuLieu, "SV2", undoStack, error));
    const auto year = NienKhoaHienTai();
    assert(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi, data->phienBanDuLieu, Loptinchi{0, "MH1", year, 1, 2, 1, 3, false, nullptr}, undoStack, error));
    int underfilledCount = 0;
    Loptinchi** underfilled = LayLopThieuSiSo(data->dsLopTinChi, year, 1, underfilledCount);
    assert(underfilledCount == 1 && underfilled[0] == TimLopTinChiTheoMa(data->dsLopTinChi, 2));
    assert(underfilled[0]->soDangKyHieuLuc == 0);
    int chuaXacNhanCount = 0;
    Loptinchi** chuaXacNhan = nullptr;
    int phienBanTruocHuy = data->phienBanDuLieu.lopTinChi;
    assert(!HuyVaLuuLopThieuSiSo(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, chuaXacNhan, chuaXacNhanCount, undoStack, error));
    assert(!underfilled[0]->HUYLOP && data->phienBanDuLieu.lopTinChi == phienBanTruocHuy);
    assert(HuyVaLuuLopThieuSiSo(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, underfilled, underfilledCount, undoStack, error));
    assert(underfilled[0]->HUYLOP);
    int ketQuaLopThieuSiSoCount = 0;
    Loptinchi** ketQuaLopThieuSiSo = LayLopThieuSiSo(data->dsLopTinChi, year, 1, ketQuaLopThieuSiSoCount);
    assert(ketQuaLopThieuSiSoCount == 0);

    const string olderYear = "2000-2001";
    assert(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi, data->phienBanDuLieu, Loptinchi{0, "MH2", year, 2, 3, 1, 3}, undoStack, error));
    assert(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi, data->phienBanDuLieu, Loptinchi{0, "MH2", year, 1, 3, 1, 3}, undoStack, error));
    assert(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi, data->phienBanDuLieu, Loptinchi{0, "MH1", year, 1, 4, 1, 3}, undoStack, error));
    assert(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi, data->phienBanDuLieu, Loptinchi{0, "MH1", year, 1, 3, 1, 3}, undoStack, error));
    assert(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi, data->phienBanDuLieu, Loptinchi{0, "MH2", olderYear, 2, 3, 1, 3}, undoStack, error));
    int yearsCount = 0;
    string* years = LayNienKhoa(data->dsLopTinChi, yearsCount, true);
    assert(yearsCount == 2 && years[0] == year && years[1] == olderYear);
    int coursesCount = 0;
    string* courses = LayMaMonDangMo(data->dsLopTinChi, year, 1, coursesCount);
    assert(coursesCount == 2 && courses[0] == "MH1" && courses[1] == "MH2");
    assert(LayTenMonHoc(data->dsMonHoc.root, courses[1]) == "Mon Hai");
    assert(LayMaMonDangMo(data->dsLopTinChi, "", 1, count) == nullptr && count == 0);
    assert(LayMaMonDangMo(data->dsLopTinChi, year, 0, count) == nullptr && count == 0);
    int groupsCount = 0;
    int* groups = LayNhom(data->dsLopTinChi, groupsCount);
    assert(groupsCount == 4 && groups[0] == 1 && groups[1] == 2 && groups[2] == 3 && groups[3] == 4);
    int openGroupsCount = 0;
    int* openGroups = LayNhomDangMo(data->dsLopTinChi, year, 1, "MH1", openGroupsCount);
    assert(openGroupsCount == 2 && openGroups[0] == 3 && openGroups[1] == 4);

    // Giả lập dữ liệu RAM trùng nhóm. Danh sách lựa chọn chỉ trả mỗi nhóm một lần.
    Loptinchi* lopTrungNhom = underfilled[0];
    int nhomCu = lopTrungNhom->NHOM;
    lopTrungNhom->NHOM = 3;
    lopTrungNhom->HUYLOP = false;
    GiaiPhongMang(openGroups, openGroupsCount);
    openGroups = LayNhomDangMo(data->dsLopTinChi, year, 1, "MH1", openGroupsCount);
    assert(openGroupsCount == 2 && openGroups[0] == 3 && openGroups[1] == 4);
    lopTrungNhom->NHOM = nhomCu;
    lopTrungNhom->HUYLOP = true;

    // Hủy nhiều lớp sau xác nhận, kiểm tra đủ sĩ số và ghi file một lần.
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 4, "SV1", error));
    maSVDuyet = "SV1";
    viTriLopDuyet = 0;
    viTriDangKyDuyet = BatDauDuyetLopDangKy(data->dsLopTinChi, maSVDuyet);
    for (int maLop = 4; maLop <= 6; ++maLop) {
        lopDuyet = LayDongLopDangKyTiepTheo(data->dsLopTinChi, maSVDuyet, year, 1,
                                           viTriLopDuyet, viTriDangKyDuyet, daDangKy);
        assert(lopDuyet != nullptr && lopDuyet->MALOPTC == maLop);
        assert(daDangKy == (maLop == 4));
    }
    assert(LayDongLopDangKyTiepTheo(data->dsLopTinChi, maSVDuyet, year, 1,
                                   viTriLopDuyet, viTriDangKyDuyet, daDangKy) == nullptr);
    GiaiPhongMang(ltc, ltcCount);
    ltc = LocLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, "", "", 0, 1, ltcCount);
    assert(ltcCount == 5 && ltc[0]->MALOPTC == 1 && ltc[1]->MALOPTC == 2
           && ltc[2]->MALOPTC == 4 && ltc[3]->MALOPTC == 5 && ltc[4]->MALOPTC == 6);
    int thieuSiSoCount = 0;
    Loptinchi** thieuSiSo = LayLopThieuSiSo(data->dsLopTinChi, year, 1, thieuSiSoCount);
    assert(thieuSiSoCount == 2 && thieuSiSo[0]->MALOPTC == 5 && thieuSiSo[1]->MALOPTC == 6);
    assert(!thieuSiSo[0]->HUYLOP && !thieuSiSo[1]->HUYLOP);
    Loptinchi** mangXemTruoc = thieuSiSo;
    namespace fs = std::filesystem;
    const auto fileHuy = fs::current_path() / "test_huy_lop_thieu_si_so.txt";
    data->tenFileLopTinChi = fileHuy.u8string();
    const auto phienBan = data->phienBanDuLieu.lopTinChi;
    assert(HuyVaLuuLopThieuSiSo(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, thieuSiSo, thieuSiSoCount, undoStack, error));
    assert(thieuSiSo == mangXemTruoc && thieuSiSo[0]->HUYLOP && thieuSiSo[1]->HUYLOP);
    assert(data->phienBanDuLieu.lopTinChi == phienBan + 1);
    assert(!TimLopTinChiTheoMa(data->dsLopTinChi, 4)->HUYLOP);
    assert(TimLopTinChiTheoMa(data->dsLopTinChi, 5)->HUYLOP);
    assert(TimLopTinChiTheoMa(data->dsLopTinChi, 6)->HUYLOP);
    assert(!TimLopTinChiTheoMa(data->dsLopTinChi, 3)->HUYLOP);
    assert(!TimLopTinChiTheoMa(data->dsLopTinChi, 7)->HUYLOP);
    viTriChuY = 0;
    for (int maLop : {1, 2, 5, 6}) {
        chuY = LayLopCanChuYTiepTheo(data->dsLopTinChi, viTriChuY);
        assert(chuY == TimLopTinChiTheoMa(data->dsLopTinChi, maLop));
    }
    assert(LayLopCanChuYTiepTheo(data->dsLopTinChi, viTriChuY) == nullptr);
    DS_LTC daLuu{};
    assert(DocDanhSachLopTinChi(fileHuy.u8string(), daLuu, nullptr, error));
    assert(!TimLopTinChiTheoMa(daLuu, 4)->HUYLOP);
    assert(TimLopTinChiTheoMa(daLuu, 5)->HUYLOP && TimLopTinChiTheoMa(daLuu, 6)->HUYLOP);
    GiaiPhongDanhSachLopTinChi(daLuu, nullptr);
    assert(fs::remove(fileHuy));

    data->tenFileMonHoc = "subjects.txt";
    data->tenFileLopSinhVien = "students.txt";
    data->tenFileLopTinChi = "credits.txt";
    DuLieuKiemThu& sharedData = *data;
    assert(sharedData.tenFileMonHoc == "subjects.txt");
    assert(sharedData.tenFileLopSinhVien == "students.txt");
    assert(sharedData.tenFileLopTinChi == "credits.txt");
    data->clear();
    assert(data->tenFileMonHoc.empty());
    assert(data->tenFileLopSinhVien.empty());
    assert(data->tenFileLopTinChi.empty());
    assert(data->dsMonHoc.root == nullptr && data->dsMonHoc.soMonHoc == 0);
    assert(data->dsLop.n == 0 && data->dsLop.nodes[0].dssv == nullptr && data->dsLop.nodes[0].soSinhVien == 0);
    assert(data->dsLopTinChi.n == 0 && data->dsLopTinChi.nodes[0] == nullptr);
    assert(data->dsLopTinChi.maTiepTheo == 1);
    assert(data->dsLopTinChi.dsTraCuu == nullptr && !data->dsLopTinChi.daTaoTraCuu);
    data->clear();  // Repeated cleanup and destruction must remain safe.
    GiaiPhongMang(ketQuaLop, ketQuaLopCount);
    GiaiPhongMang(ketQuaLopTinChi, ketQuaLopTinChiCount);
    GiaiPhongMang(danhSachLop, danhSachLopCount);
    GiaiPhongMang(lopLoc, lopLocCount);
    GiaiPhongMang(theoMa, theoMaCount);
    GiaiPhongMang(theoMaGiam, theoMaGiamCount);
    GiaiPhongMang(ketQuaSinhVien, ketQuaSinhVienCount);
    GiaiPhongMang(ketQuaMonHoc, ketQuaMonHocCount);
    GiaiPhongMang(ltc, ltcCount);
    GiaiPhongMang(ketQuaNienKhoa, ketQuaNienKhoaCount);
    GiaiPhongMang(ketQuaMonDangMo, ketQuaMonDangMoCount);
    GiaiPhongMang(ketQuaNhomDangMo, ketQuaNhomDangMoCount);
    GiaiPhongMang(underfilled, underfilledCount);
    GiaiPhongMang(ketQuaLopThieuSiSo, ketQuaLopThieuSiSoCount);
    GiaiPhongMang(years, yearsCount);
    GiaiPhongMang(courses, coursesCount);
    GiaiPhongMang(groups, groupsCount);
    GiaiPhongMang(openGroups, openGroupsCount);
    GiaiPhongMang(thieuSiSo, thieuSiSoCount);
    assert(std::filesystem::remove(fileLopSinhVien));
    assert(std::filesystem::remove(fileMonHoc));
    assert(std::filesystem::remove(fileLopTinChiBanDau));
    GiaiPhongStackUndo(undoStack);
    return 0;
}
