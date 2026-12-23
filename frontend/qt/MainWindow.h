#pragma once

#include "KhaiBao.h"
#include "Widgets.h"

class CatalogPage;
class ScorePage;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(DS_LOP& dsLop, DS_LTC& dsLTC, treeMH& dsMonHoc, int& soMonHoc,
    ThuTuMonHoc& thuTuMonHoc, PhienBanDuLieu& phienBan, BanNhapDiem& banNhap,
    string& tenFileLopSinhVien, string& tenFileMonHoc, string& tenFileLopTinChi,
    const string& error);
protected:
    void closeEvent(QCloseEvent* event) override;
private:
    void showPage(const QString& id);

    QStackedWidget* pages_;
    QHash<QString, Page*> navigation_;
    CatalogPage* creditPage_;
    ScorePage* scorePage_;
};

