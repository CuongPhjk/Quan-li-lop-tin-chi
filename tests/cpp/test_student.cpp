#include "DuLieuKiemThu.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <string>

#include "../../backend/src/KhaiBao.h"

int main() {
    DuLieuKiemThu duLieu;
    std::string loi;
    bool daThayDoi;

    assert(ThemLop(
        duLieu.dsLop, Lop{" d22cqcn01 ", u8"  công NGHỆ thông tin ", nullptr}, loi
    ));
    assert(ThemLop(
        duLieu.dsLop, Lop{"D21CQCN01", "Ky thuat may tinh", nullptr}, loi
    ));
    assert(duLieu.dsLop.nodes[0].MALOP == "D22CQCN01");
    assert(duLieu.dsLop.nodes[0].TENLOP == u8"Công Nghệ Thông Tin");
    assert(duLieu.dsLop.nodes[1].MALOP == "D21CQCN01");
    assert(TimViTriLop(duLieu.dsLop, " d21cqcn01 ") == 1);
    assert(TimViTriLop(duLieu.dsLop, "LOPKHONGCO") == -1);
    assert(!ThemLop(
        duLieu.dsLop, Lop{" d21cqcn01 ", "Trung ma", nullptr}, loi
    ));

    assert(ThemSinhVien(
        duLieu.dsLop, "D21CQCN01",
        Sinhvien{" n21dccn003 ", " le ", " binh ", "Nam", "0912345678"},
        loi
    ));
    assert(ThemSinhVien(
        duLieu.dsLop, "D21CQCN01",
        Sinhvien{"N21DCCN002", "Tran Thi", "An", u8"Nữ", "0987654321"},
        loi
    ));
    assert(ThemSinhVien(
        duLieu.dsLop, "D21CQCN01",
        Sinhvien{"N21DCCN001", "Nguyen Van", "An", "Nam", "0901234567"},
        loi
    ));
    PTRSV danhSach = duLieu.dsLop.nodes[1].dssv;
    assert(danhSach->sv.MASV == "N21DCCN001");
    assert(danhSach->next->sv.MASV == "N21DCCN002");
    assert(danhSach->next->next->sv.MASV == "N21DCCN003");
    assert(!ThemSinhVien(
        duLieu.dsLop, "D22CQCN01",
        Sinhvien{"N21DCCN001", "Nguoi", "Trung", "Nam", "0901234567"},
        loi
    ));

    Sinhvien duLieuMoi{
        "KHONG_DOI_MA", "Do", "A", "Nam", "0909999999"
    };
    assert(HieuChinhSinhVien(
        duLieu.dsLop, "N21DCCN003", duLieuMoi, daThayDoi, loi
    ));
    assert(duLieu.dsLop.nodes[1].dssv->sv.MASV == "N21DCCN003");
    assert(duLieu.dsLop.nodes[1].dssv->sv.TEN == "A");
    assert(!XoaLop(duLieu.dsLop, "D21CQCN01", loi));

    Loptinchi* lopTinChi = new Loptinchi{};
    lopTinChi->MALOPTC = 1;
    lopTinChi->dssvdk = new nodeDK{{"N21DCCN001", 0.0F, false}, nullptr};
    lopTinChi->soDangKyHieuLuc = 1;
    lopTinChi->soDangKy = 1;
    duLieu.dsLopTinChi.nodes[0] = lopTinChi;
    duLieu.dsLopTinChi.n = 1;
    assert(!XoaSinhVien(
        duLieu.dsLop, duLieu.dsLopTinChi, "N21DCCN001", loi
    ));
    assert(XoaSinhVien(
        duLieu.dsLop, duLieu.dsLopTinChi, "N21DCCN002", loi
    ));

    std::filesystem::path fileSinhVien =
        std::filesystem::current_path() / "lopsinhvien_test.txt";
    {
        std::ofstream tep(fileSinhVien);
        tep << "D21CQCN01|Cong nghe thong tin\n"
            << "N21DCCN002|Tran Thi|Binh|Nu|0987654321\n#\n";
    }
    DuLieuKiemThu duLieuFile;
    // A malformed student must not partially load its parent class.
    assert(!NapDanhSachLopSinhVien(duLieuFile.dsLop, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu, fileSinhVien.string(), loi));
    assert(duLieuFile.dsLop.n == 0);
    {
        std::ofstream tep(fileSinhVien, std::ios::trunc);
        tep << " d21cqcn01 |  Cong   nghe thong tin \n"
            << u8"N21DCCN002|Trần Thị|Bình|Nữ|0987654321\n#\n";
    }
    assert(NapDanhSachLopSinhVien(duLieuFile.dsLop, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu, fileSinhVien.string(), loi));
    assert(duLieuFile.dsLop.n == 1);
    assert(duLieuFile.dsLop.nodes[0].MALOP == "D21CQCN01");
    assert(duLieuFile.dsLop.nodes[0].TENLOP == "Cong Nghe Thong Tin");
    assert(duLieuFile.dsLop.soLuongTraCuu == 1);
    assert(duLieuFile.dsLop.soLuongTraCuu == 1 && duLieuFile.dsLop.sucChuaTraCuu == 1);
    assert(duLieuFile.dsLop.dsTraCuu[0].node == duLieuFile.dsLop.nodes[0].dssv);
    assert(ThemVaLuuSinhVien(duLieuFile.dsLop, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu,
        "D21CQCN01",
        Sinhvien{"N21DCCN001", "Nguyen Van", "An", "Nam", "0901234567"},
        loi
    ));
    int soLuongSinhVien;
    PTRSV* mangSinhVien = LayDanhSachSinhVien(duLieuFile.dsLop, "D21CQCN01", soLuongSinhVien);
    assert(soLuongSinhVien == 2);
    assert(mangSinhVien[0]->sv.TEN == "An");
    assert(mangSinhVien[1]->sv.TEN == u8"Bình");
    delete[] mangSinhVien;
    assert(duLieuFile.dsLop.soLuongTraCuu == 2 && duLieuFile.dsLop.sucChuaTraCuu == 2);
    assert(duLieuFile.dsLop.dsTraCuu[0].node->sv.MASV == "N21DCCN001");
    {
        std::ifstream tep(fileSinhVien);
        string dong;
        std::getline(tep, dong);
        assert(dong == "D21CQCN01|Cong Nghe Thong Tin");
    }
    // Đọc lại file vừa ghi: giữ thứ tự tên do thao tác thêm sinh viên tạo ra.
    assert(NapDanhSachLopSinhVien(duLieuFile.dsLop, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu, fileSinhVien.string(), loi));
    assert(duLieuFile.dsLop.nodes[0].dssv->sv.TEN == "An");
    assert(duLieuFile.dsLop.nodes[0].dssv->next->sv.TEN == u8"Bình");
    assert(XoaVaLuuSinhVien(duLieuFile.dsLop, duLieuFile.dsLopTinChi, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu, "N21DCCN001", loi));
    assert(duLieuFile.dsLop.soLuongTraCuu == 1 && duLieuFile.dsLop.sucChuaTraCuu == 2);

    // Dữ liệu giống nhau không cần ghi file, kể cả khi đường dẫn không ghi được.
    auto tenFileCu = duLieuFile.tenFileLopSinhVien;
    duLieuFile.tenFileLopSinhVien = (fileSinhVien / "sinhvien.txt").string();
    assert(CapNhatVaLuuLop(duLieuFile.dsLop, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu, "D21CQCN01", "  Cong   nghe thong tin ", daThayDoi, loi));
    assert(!daThayDoi);
    assert(CapNhatVaLuuSinhVien(duLieuFile.dsLop, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu, "N21DCCN002",
        {"N21DCCN002", u8"Trần Thị", u8"Bình", u8"Nữ", "0987654321"}, daThayDoi, loi));
    assert(!daThayDoi);
    assert(!CapNhatVaLuuLop(duLieuFile.dsLop, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu, "D21CQCN01", u8"quản TRỊ kinh doanh 2", daThayDoi, loi));
    assert(daThayDoi && duLieuFile.dsLop.nodes[0].TENLOP == u8"Quản Trị Kinh Doanh 2");
    assert(!ThemVaLuuSinhVien(duLieuFile.dsLop, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu, "D21CQCN01",
        {"SV01", "Le", "An", "Nam", "0901234567"}, loi));
    int viTriLop;
    assert(TimSinhVienToanTruong(duLieuFile.dsLop, "SV01", viTriLop) != nullptr);
    assert(duLieuFile.dsLop.soLuongTraCuu == 2);
    assert(!XoaVaLuuSinhVien(duLieuFile.dsLop, duLieuFile.dsLopTinChi, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu, "N21DCCN002", loi));
    assert(TimSinhVienToanTruong(duLieuFile.dsLop, "N21DCCN002", viTriLop) == nullptr);
    assert(duLieuFile.dsLop.soLuongTraCuu == 1);
    duLieuFile.tenFileLopSinhVien = tenFileCu;

    // Xóa lớp trống đứng trước lớp có sinh viên làm thay đổi chỉ số lớp.
    assert(XoaLop(duLieu.dsLop, "D22CQCN01", loi));
    PTRSV sinhVien = TimSinhVienToanTruong(duLieu.dsLop, "n21dccn003", viTriLop);
    assert(sinhVien != nullptr && viTriLop == 0);
    assert(sinhVien == duLieu.dsLop.nodes[0].dssv);
    assert(duLieu.dsLop.soLuongTraCuu == 2);
    assert(duLieu.dsLop.dsTraCuu[0].node->sv.MASV == "N21DCCN001");

    // File sửa ngoài chương trình: giữ thứ tự các dòng, mảng tra cứu vẫn tăng theo mã.
    {
        std::ofstream tep(fileSinhVien, std::ios::trunc);
        tep << "L2|Lop hai\nSV03|Le|An|Nam|0901234567\n#\n"
            << "L1|Lop mot\nSV01|Le|Dung|Nam|0901234567\n"
            << "SV02|Le|Binh|Nam|0901234567\n#\n";
    }
    assert(NapDanhSachLopSinhVien(duLieuFile.dsLop, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu, fileSinhVien.string(), loi));
    assert(duLieuFile.dsLop.soLuongTraCuu == 3 && duLieuFile.dsLop.sucChuaTraCuu == 3);
    assert(duLieuFile.dsLop.dsTraCuu[0].node->sv.MASV == "SV01");
    assert(duLieuFile.dsLop.dsTraCuu[0].viTriLop == 1);
    assert(duLieuFile.dsLop.dsTraCuu[2].node->sv.MASV == "SV03");
    assert(duLieuFile.dsLop.nodes[1].dssv->sv.MASV == "SV01");
    assert(duLieuFile.dsLop.nodes[1].dssv->next->sv.MASV == "SV02");
    assert(duLieuFile.dsLop.nodes[1].dssv->next->next == nullptr);
    {
        std::ofstream tep(fileSinhVien, std::ios::trunc);
        tep << "L1|Lop mot\nSV01|Le|An|Nam|0901234567\n#\n"
            << "L2|Lop hai\nsv01|Le|Binh|Nam|0901234567\n#\n";
    }
    assert(!NapDanhSachLopSinhVien(duLieuFile.dsLop, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu, fileSinhVien.string(), loi));
    assert(loi == u8"Lỗi tại dòng 5: Mã sinh viên đã tồn tại trong toàn trường.");
    assert(duLieuFile.dsLop.dsTraCuu == nullptr && duLieuFile.dsLop.soLuongTraCuu == 0);
    assert(duLieuFile.dsLop.sucChuaTraCuu == 0 && duLieuFile.dsLop.n == 0);

    // Báo dòng trùng đầu tiên trong file, dù mã đó không đứng đầu sau Merge Sort.
    {
        std::ofstream tep(fileSinhVien, std::ios::trunc);
        tep << "L1|Lop mot\nSV09|Le|An|Nam|0901234567\n"
            << "SV01|Le|Binh|Nam|0901234567\n"
            << "sv09|Le|Cuong|Nam|0901234567\n"
            << "SV01|Le|Dung|Nam|0901234567\n"
            << "Sai format\n";
    }
    assert(!NapDanhSachLopSinhVien(duLieuFile.dsLop, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu, fileSinhVien.string(), loi));
    assert(loi == u8"Lỗi tại dòng 4: Mã sinh viên đã tồn tại trong toàn trường.");
    assert(duLieuFile.dsLop.n == 0 && duLieuFile.dsLop.dsTraCuu == nullptr);

    // Lớp trống và các lớp có thứ tự tên sẵn; đọc nối cuối, kể cả khi trùng họ tên.
    {
        std::ofstream tep(fileSinhVien, std::ios::trunc);
        tep << "L0|Lop rong\n#\n"
            << "L1|Lop mot\nSV06|Le|An|Nam|0901234567\n"
            << "SV05|Le|Binh|Nam|0901234567\n#\n"
            << "L2|Lop hai\nSV01|Le|An|Nam|0901234567\n"
            << "SV02|Le|An|Nam|0901234567\n"
            << "SV03|Le|Dung|Nam|0901234567\n#\n";
    }
    assert(NapDanhSachLopSinhVien(duLieuFile.dsLop, duLieuFile.tenFileLopSinhVien, duLieuFile.phienBanDuLieu, fileSinhVien.string(), loi));
    assert(duLieuFile.dsLop.soLuongTraCuu == 5 && duLieuFile.dsLop.n == 3);
    assert(duLieuFile.dsLop.nodes[0].dssv == nullptr);
    assert(duLieuFile.dsLop.nodes[1].dssv->sv.MASV == "SV06");
    PTRSV dau = duLieuFile.dsLop.nodes[2].dssv;
    assert(dau->sv.MASV == "SV01" && dau->next->sv.MASV == "SV02");
    assert(dau->next->next->sv.MASV == "SV03" && dau->next->next->next == nullptr);
    assert(TimSinhVienToanTruong(duLieuFile.dsLop, "SV01", viTriLop) == dau);
    assert(viTriLop == 2 && duLieuFile.dsLop.nodes[2].soSinhVien == 3);

    // Đường dẫn rỗng phải báo lỗi khi có thao tác cần ghi file.
    assert(CapNhatVaLuuLop(duLieuFile.dsLop, "", duLieuFile.phienBanDuLieu, "L0", "Lop rong", daThayDoi, loi));
    assert(!daThayDoi);
    assert(!CapNhatVaLuuLop(duLieuFile.dsLop, "", duLieuFile.phienBanDuLieu, "L0", "Lop rong moi", daThayDoi, loi));
    assert(daThayDoi && loi == u8"Không thể mở tệp dữ liệu để ghi: ");
    assert(!XoaVaLuuLop(duLieuFile.dsLop, "", duLieuFile.phienBanDuLieu, "L0", loi));
    assert(loi == u8"Không thể mở tệp dữ liệu để ghi: ");

    std::filesystem::remove(fileSinhVien);
    std::filesystem::remove("lop_test_temp.txt");
    std::filesystem::remove("lop_test_backup.txt");
    std::filesystem::remove("sinhvien_test_temp.txt");
    std::filesystem::remove("sinhvien_test_backup.txt");
    return 0;
}
