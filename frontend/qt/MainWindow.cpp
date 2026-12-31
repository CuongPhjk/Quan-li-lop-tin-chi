#include "MainWindow.h"
#include "AcademicPages.h"
#include "CatalogPages.h"

MainWindow::MainWindow(DS_LOP& dsLop, DS_LTC& dsLTC, DS_MON_HOC& dsMonHoc,
    PhienBanDuLieu& phienBan,
    string& tenFileLopSinhVien, string& tenFileMonHoc, string& tenFileLopTinChi,
    StackUndo& undoStack, const string& error) : undoStack_(undoStack) {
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
    add("dashboard", new DashboardPage(phienBan, dsLop, dsLTC, dsMonHoc.soMonHoc));
    add("subject", new CatalogPage(phienBan, CatalogPage::Subject, dsLop, dsLTC, dsMonHoc,
        tenFileLopSinhVien, tenFileMonHoc, tenFileLopTinChi, undoStack));
    creditPage_ = new CatalogPage(phienBan, CatalogPage::CreditClass, dsLop, dsLTC, dsMonHoc,
        tenFileLopSinhVien, tenFileMonHoc, tenFileLopTinChi, undoStack);
    add("credit_class", creditPage_);
    studentPage_ = new CatalogPage(phienBan, CatalogPage::Student, dsLop, dsLTC, dsMonHoc,
        tenFileLopSinhVien, tenFileMonHoc, tenFileLopTinChi, undoStack);
    add("student", studentPage_);
    add("registration", new RegistrationPage(phienBan, dsLop, dsLTC, dsMonHoc.root, tenFileLopTinChi));
    scorePage_ = new ScorePage(phienBan, dsLop, dsLTC, dsMonHoc.root, tenFileLopTinChi);
    add("score", scorePage_);
    add("report", new ReportPage(phienBan, dsLop, dsLTC, dsMonHoc.root, dsMonHoc.soMonHoc));
    showPage("dashboard");
    if (!error.empty())
        confirm(this, "Không thể đọc dữ liệu", QString::fromStdString(error), false, "Đóng", {});
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (!scorePage_->confirmLeave(true)) {
        event->ignore();
        return;
    }
    GiaiPhongStackUndo(undoStack_);
    event->accept();
}

void MainWindow::showPage(const QString& id) {
    if (pages_->currentWidget() == scorePage_ && id != "score" && !scorePage_->confirmLeave(true)) {
        scorePage_->select("score");
        return;
    }
    QString key = id;
    CatalogPage* formPage = nullptr;
    if (id == "open_credit_class") {
        key = "credit_class";
        formPage = creditPage_;
    } else if (id == "add_class") {
        key = "student";
        formPage = studentPage_;
    }
    Page* page = navigation_.value(key);
    if (!page) return;
    if (pages_->currentWidget() != page) GiaiPhongStackUndo(undoStack_);
    if (pages_->currentWidget() != page || (key != "score" && key != "report")) page->refresh();
    pages_->setCurrentWidget(page);
    page->select(key);
    if (formPage) QTimer::singleShot(0, formPage, [this, formPage] {
        if (pages_->currentWidget() == formPage) formPage->openAdd();
    });
}

