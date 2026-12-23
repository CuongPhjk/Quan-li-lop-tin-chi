#include "DuLieuKiemThu.h"
#include <cassert>
#include <memory>
#include "../../backend/src/KhaiBao.h"

int main() {
    auto data = std::make_unique<DuLieuKiemThu>();
    string error;
    bool daThayDoi;
    assert(ThemVaLuuLop(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, Lop{"L1", "Lop mot"}, error));
    assert(ThemVaLuuLop(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, Lop{"L2", "Lop hai"}, error));
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", Sinhvien{"SV3", "Le", "An", "Nam", "0901234567"}, error));
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", Sinhvien{"SV1", "Le", "Cuong", "Nam", "0901234567"}, error));
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", Sinhvien{"SV2", "Le", "Binh", "Nam", "0901234567"}, error));
    int count;
    PTRSV originalHead = data->dsLop.nodes[0].dssv;
    PTRSV originalNext = originalHead->next;
    PTRSV* sorted = LaySinhVienTheoMa(data->dsLop, " l1 ", count);
    assert(count == 3);
    assert(sorted[0]->sv.MASV == "SV1" && sorted[1]->sv.MASV == "SV2" && sorted[2]->sv.MASV == "SV3");
    assert(data->dsLop.nodes[0].dssv == originalHead && originalHead->next == originalNext);
    assert(LaySinhVienTheoMa(data->dsLop, "L1", count) == sorted);
    // A name-order export must not discard this class's ID-order cache.
    PTRSV* byName = LayDanhSachSinhVien(data->dsLop, "L1", count);
    assert(byName[0]->sv.MASV == "SV3" && byName[1]->sv.MASV == "SV2");
    delete[] byName;
    assert(LaySinhVienTheoMa(data->dsLop, "L1", count) == sorted);
    MangKetQua<Sinhvien> theoTen;
    LocSinhVien(data->dsLop, " l1 ", "", ThuTuDanhSach::MacDinh, theoTen);
    assert(theoTen.size() == 3 && theoTen[0].MASV == "SV3"
        && theoTen[1].MASV == "SV2" && theoTen[2].MASV == "SV1");
    MangKetQua<Sinhvien> locTheoTen;
    LocSinhVien(data->dsLop, "L1", " lE bInH ", ThuTuDanhSach::MacDinh, locTheoTen);
    assert(locTheoTen.size() == 1 && locTheoTen[0].MASV == "SV2");
    MangKetQua<Sinhvien> locTheoMa;
    LocSinhVien(data->dsLop, "L1", "sv1", ThuTuDanhSach::MacDinh, locTheoMa);
    assert(locTheoMa.size() == 1 && locTheoMa[0].MASV == "SV1");
    assert(LaySinhVienTheoMa(data->dsLop, "L1", count) == sorted);
    assert(data->dsLop.nodes[0].dssv == originalHead && originalHead->next == originalNext);
    MangKetQua<Sinhvien> ketQuaSinhVien;
    LocSinhVien(data->dsLop, "L2", "", ThuTuDanhSach::MacDinh, ketQuaSinhVien);
    assert(ketQuaSinhVien.empty());
    LocSinhVien(data->dsLop, "missing", "", ThuTuDanhSach::MacDinh, ketQuaSinhVien);
    assert(ketQuaSinhVien.empty());
    assert(data->dsLop.dsTheoMa == sorted && data->dsLop.maLopDangGiu == "L1");
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu,
                           "L2", Sinhvien{"OUTSIDE", "Le", "An", "Nam", "0901234567"}, error));
    assert(data->dsLop.dsTheoMa == sorted && TimSinhVienTheoMa(data->dsLop, "OUTSIDE") != nullptr);
    assert(XoaVaLuuSinhVien(data->dsLop, data->dsLopTinChi, data->tenFileLopSinhVien,
                          data->phienBanDuLieu, "OUTSIDE", error));
    assert(data->dsLop.dsTheoMa == sorted && TimSinhVienTheoMa(data->dsLop, "OUTSIDE") == nullptr);
    // Editing fields, even moving a node in the linked list, preserves node addresses.
    assert(CapNhatVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "SV3", Sinhvien{"SV3", "Le", "Zung", "Nam", "0912345678"}, daThayDoi, error));
    assert(LaySinhVienTheoMa(data->dsLop, "L1", count) == sorted);
    assert(sorted[2] == originalHead && sorted[2]->sv.TEN == "Zung");
    assert(data->dsLop.nodes[0].dssv->sv.MASV == "SV2");
    // Changing the cached class through the core functions also invalidates its cache.
    assert(XoaSinhVien(data->dsLop, data->dsLopTinChi, "SV2", error));
    assert(data->dsLop.dsTheoMa == nullptr);
    LaySinhVienTheoMa(data->dsLop, "L1", count);
    assert(count == 2);
    assert(ThemSinhVien(data->dsLop, "L1", Sinhvien{"SV4", "Le", "Dung", "Nam", "0901234567"}, error));
    assert(data->dsLop.dsTheoMa == nullptr);
    sorted = LaySinhVienTheoMa(data->dsLop, "L1", count);
    assert(count == 3 && sorted[0]->sv.MASV == "SV1" && sorted[1]->sv.MASV == "SV3" && sorted[2]->sv.MASV == "SV4");
    assert(LaySinhVienTheoMa(data->dsLop, "L2", count) == nullptr && count == 0);
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L2", Sinhvien{"ONLY", "Le", "An", "Nam", "0901234567"}, error));
    sorted = LaySinhVienTheoMa(data->dsLop, "L2", count);
    assert(count == 1 && sorted[0]->sv.MASV == "ONLY");
    assert(LaySinhVienTheoMa(data->dsLop, "missing", count) == nullptr && count == 0);
    sorted = LaySinhVienTheoMa(data->dsLop, "L1", count);
    data->clear();
    assert(LaySinhVienTheoMa(data->dsLop, "L1", count) == nullptr && count == 0);
    assert(ThemVaLuuLop(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, Lop{"L1", "New class"}, error));
    for (int i = 30; i >= 0; --i) {
        assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", Sinhvien{"CODE" + to_string(i), "Le", "An", "Nam", "0901234567"}, error));
    }
    sorted = LaySinhVienTheoMa(data->dsLop, "L1", count);
    assert(count == 31);
    for (int i = 1; i < count; ++i) assert(sorted[i-1]->sv.MASV < sorted[i]->sv.MASV);
    GiaiPhongThuTuSinhVien(data->dsLop);
    GiaiPhongThuTuSinhVien(data->dsLop);
    sorted = LaySinhVienTheoMa(data->dsLop, "L1", count);
    assert(count == 31);
    data->clear();  // Dọn lần nữa để kiểm tra giải phóng an toàn.
    GiaiPhongMangKetQua(theoTen);
    GiaiPhongMangKetQua(locTheoTen);
    GiaiPhongMangKetQua(locTheoMa);
    GiaiPhongMangKetQua(ketQuaSinhVien);
    return 0;
}
