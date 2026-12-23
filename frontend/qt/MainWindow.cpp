#include "MainWindow.h"
#include "AcademicPages.h"
#include "CatalogPages.h"

MainWindow::MainWindow(DS_LOP& dsLop, DS_LTC& dsLTC, treeMH& dsMonHoc, int& soMonHoc,
    ThuTuMonHoc& thuTuMonHoc, PhienBanDuLieu& phienBan, BanNhapDiem& banNhap,
    string& tenFileLopSinhVien, string& tenFileMonHoc, string& tenFileLopTinChi,
    const string& error) {
    setWindowTitle("Hệ thống quản lý tín chỉ sinh viên");
    setMinimumSize(1050, 680);
    resize(1536, 900);
    pages_ = new QStackedWidget(this);
    setCentralWidget(pages_);
    auto add = [this](const QString& id, Page* page) {
        navigation_.insert(id, page);
        pages_->addWidget(page);
        connect(page, &Page::navigationRequested, this, &MainWindow::showPage);
    };
    add("dashboard", new DashboardPage(phienBan, dsLop, dsLTC, soMonHoc));
    add("subject", new CatalogPage(phienBan, CatalogPage::Subject, dsLop, dsLTC, dsMonHoc, soMonHoc,
        thuTuMonHoc, tenFileLopSinhVien, tenFileMonHoc, tenFileLopTinChi));
    creditPage_ = new CatalogPage(phienBan, CatalogPage::CreditClass, dsLop, dsLTC, dsMonHoc, soMonHoc,
        thuTuMonHoc, tenFileLopSinhVien, tenFileMonHoc, tenFileLopTinChi);
    add("credit_class", creditPage_);
    add("student", new CatalogPage(phienBan, CatalogPage::Student, dsLop, dsLTC, dsMonHoc, soMonHoc,
        thuTuMonHoc, tenFileLopSinhVien, tenFileMonHoc, tenFileLopTinChi));
    add("registration", new RegistrationPage(phienBan, dsLop, dsLTC, dsMonHoc, tenFileLopTinChi));
    scorePage_ = new ScorePage(phienBan, dsLop, dsLTC, dsMonHoc, tenFileLopTinChi, banNhap);
    add("score", scorePage_);
    add("report", new ReportPage(phienBan, dsLop, dsLTC, dsMonHoc, soMonHoc));
    showPage("dashboard");
    if (!error.empty()) QMessageBox::warning(this, "Không thể đọc dữ liệu", QString::fromStdString(error));
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (scorePage_->confirmLeave()) event->accept();
    else event->ignore();
}

void MainWindow::showPage(const QString& id) {
    if (pages_->currentWidget() == scorePage_ && id != "score" && !scorePage_->confirmLeave()) {
        scorePage_->select("score");
        return;
    }
    const QString key = id == "open_credit_class" ? "credit_class" : id;
    Page* page = navigation_.value(key);
    if (!page) return;
    if (pages_->currentWidget() != page || (key != "score" && key != "report")) page->refresh();
    pages_->setCurrentWidget(page);
    page->select(key);
    if (id == "open_credit_class") QTimer::singleShot(0, creditPage_, [this] { creditPage_->openAdd(); });
}

