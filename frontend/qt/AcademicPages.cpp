#include "AcademicPages.h"
#include "PageStyles.h"
#include <memory>

namespace {
QString q(const std::string& text) { return QString::fromStdString(text); }
QString n(int value) { return QString::number(value); }
QVBoxLayout* cardBody(QFrame* frame, int margin = 12, int vertical = 10, int spacing = 10) {
    QVBoxLayout* layout = new QVBoxLayout(frame);
    layout->setContentsMargins(margin, vertical, margin, margin == 15 ? 15 : vertical);
    layout->setSpacing(spacing);
    return layout;
}
QString grade(double value, int decimals = -1) {
    if (value < 0) return "—";
    return decimals < 0 ? QString::number(value, 'g', 6) : QString::number(value, 'f', decimals);
}
template<class Add>
void fillCombo(QComboBox* combo, Add addItems) {
    QVariant previous = combo->currentData();
    QSignalBlocker guard(combo);
    combo->clear();
    addItems(*combo);
    if (int index = combo->findData(previous); index >= 0) combo->setCurrentIndex(index);
}
}

DashboardPage::DashboardPage(const PhienBanDuLieu& versions, DS_LOP& dsLop, DS_LTC& dsLTC, int& soMonHoc)
    : Page(versions, Subjects | ClassList | Students | CreditClasses | Registrations, true),
      dsLop_(dsLop),
      dsLTC_(dsLTC),
      soMonHoc_(soMonHoc) {
    QHBoxLayout* pageHeading = new QHBoxLayout;
    pageHeading->addWidget(label("Trang chủ", "pageTitle"));
    pageHeading->addStretch();
    pageHeading->addWidget(label("Học kỳ 1 · Niên khóa 2026–2027", "dashboardTerm"));
    body->addLayout(pageHeading);
    QHBoxLayout* stats = new QHBoxLayout;
    stats->setSpacing(13);
    const char* definitions[][2] = {
        {"erp_users.svg", "Sinh viên"},
        {"building.svg", "Lớp hành chính"},
        {"erp_book.svg", "Môn học"},
        {"erp_graduation.svg", "Lớp tín chỉ"}
    };
    for (int i = 0; i < 4; ++i) {
        const char* const* item = definitions[i];
        QFrame* widget = card("statCard");
        widget->setMinimumHeight(72);
        QHBoxLayout* row = new QHBoxLayout(widget);
        row->setContentsMargins(12, 8, 12, 8);
        row->setSpacing(10);
        QLabel* icon = iconLabel(item[0], "#0756d8", 25);
        QVBoxLayout* captions = new QVBoxLayout;
        captions->setSpacing(0);
        counters_[i] = label("0", "statValue");
        captions->addWidget(counters_[i]);
        captions->addWidget(label(item[1], "statCaption"));
        row->addWidget(icon);
        row->addLayout(captions, 1);
        stats->addWidget(widget, 1);
    }
    body->addLayout(stats);
    QHBoxLayout* lower = new QHBoxLayout;
    lower->setSpacing(10);
    QFrame* attention = card("dashboardCard");
    attention->setMinimumHeight(280);
    QVBoxLayout* left = cardBody(attention, 8, 8, 8);
    QHBoxLayout* title = new QHBoxLayout;
    title->setSpacing(12);
    title->addWidget(label("Lớp tín chỉ cần chú ý", "sectionTitle"));
    title->addStretch();
    QPushButton* all = button("Xem tất cả", "viewAllButton");
    all->setIcon(QIcon(iconPixmap("chevron_right.svg", "#0756d8", 16)));
    all->setIconSize({16, 16});
    all->setLayoutDirection(Qt::RightToLeft);
    connect(all, &QPushButton::clicked, this, [this] { emit navigationRequested("credit_class"); });
    title->addWidget(all);
    left->addLayout(title);
    attention_ = new Table({"Mã LTC", "Mã MH", "Nhóm", "Đã đăng ký", "Tối thiểu", "Trạng thái"},
                           "Chưa có dữ liệu", "emptyTableLabel");
    attention_->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    attention_->fixedColumn(5, 88);
    attention_->horizontalHeaderItem(0)->setToolTip("Mã lớp tín chỉ");
    attention_->horizontalHeaderItem(1)->setToolTip("Mã môn học");
    attention_->setFocusPolicy(Qt::NoFocus);
    left->addWidget(attention_, 1);
    lower->addWidget(attention, 7);

    QFrame* quick = card("dashboardCard");
    quick->setMinimumWidth(228);
    QVBoxLayout* right = cardBody(quick, 8, 8, 8);
    QHBoxLayout* heading = new QHBoxLayout;
    heading->addWidget(label("Thao tác nhanh", "sectionTitle"));
    heading->addStretch();
    right->addLayout(heading);
    const char* actions[][3] = {
        {"open_credit_class", "plus.svg", "Mở lớp tín chỉ"},
        {"registration", "erp_calendar.svg", "Đăng ký học"},
        {"add_class", "erp_users.svg", "Thêm lớp hành chính"},
        {"score", "erp_pencil.svg", "Nhập điểm"},
        {"report", "erp_chart.svg", "Báo cáo điểm"}
    };
    const int count = sizeof(actions) / sizeof(actions[0]);
    for (int i = 0; i < count; ++i) {
        const char* const* item = actions[i];
        QPushButton* control = button(item[2], "quickActionButton");
        control->setIcon(QIcon(iconPixmap(item[1], "#0756d8", 20)));
        control->setIconSize({20, 20});
        connect(control, &QPushButton::clicked, this, [this, id = QString(item[0])] { emit navigationRequested(id); });
        right->addWidget(control);
    }
    right->addStretch();
    lower->addWidget(quick, 3);
    body->addLayout(lower, 1);
}

void DashboardPage::refresh() {
    if (!needsRefresh()) return;
    const int counts[] = {dsLop_.soLuongTraCuu, dsLop_.n,
                          soMonHoc_, dsLTC_.n};
    const QLocale locale(QLocale::Vietnamese, QLocale::Vietnam);
    for (int i = 0; i < 4; ++i) counters_[i]->setText(locale.toString(counts[i]));
    attention_->clearRows();
    int viTri = 0;
    while (const Loptinchi* lop = LayLopCanChuYTiepTheo(dsLTC_, viTri)) {
        const Loptinchi& item = *lop;
        int row = attention_->addRow({n(item.MALOPTC), q(item.MAMH), "Nhóm " + soNhom(item.NHOM),
                                      n(item.soDangKyHieuLuc), n(item.SOSVMIN)});
        attention_->setStatus(row, 5, "Đã hủy", false);
    }
    attention_->finishRows();
    markRefreshed();
}

ReportPage::ReportPage(const PhienBanDuLieu& versions, DS_LOP& dsLop, DS_LTC& dsLTC, treeMH& dsMonHoc,
    int& soMonHoc)
    : Page(versions, Subjects | ClassList | Students | CreditClasses | Registrations | Scores), dsLop_(dsLop),
      dsLTC_(dsLTC),
      dsMonHoc_(dsMonHoc),
      soMonHoc_(soMonHoc) {
    title_ = label({}, "pageTitle");
    title_->setWordWrap(true);
    body->addWidget(title_);
    classLabel_ = label({}, "rangeLabel");
    classLabel_->setWordWrap(true);
    body->addWidget(classLabel_);

    QFrame* filters = card("toolbar");
    QHBoxLayout* controls = new QHBoxLayout(filters);
    controls->setContentsMargins(6, 6, 6, 6);
    controls->setSpacing(8);
    classes_ = new QComboBox;
    classes_->setAccessibleName("Lớp hành chính");
    classes_->setMinimumWidth(180);
    classes_->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    controls->addWidget(label("Lớp hành chính", "filterLabel"));
    controls->addWidget(classes_, 1);
    average_ = button("Điểm trung bình khóa học", "secondaryButton");
    summary_ = button("Bảng điểm tổng kết", "secondaryButton");
    average_->setCheckable(true);
    summary_->setCheckable(true);
    controls->addWidget(average_);
    controls->addWidget(summary_);
    body->addWidget(filters);
    notice_ = new NotificationBanner;
    body->addWidget(notice_);
    table_ = new Table({}, "Chưa có dữ liệu");
    table_->setMinimumHeight(270);
    body->addWidget(table_, 1);
    count_ = label({}, "rangeLabel");
    body->addWidget(count_);
    connect(classes_, &QComboBox::currentIndexChanged, this, &ReportPage::clearReport);
    connect(average_, &QPushButton::clicked, this, [this] { showReport(false); });
    connect(summary_, &QPushButton::clicked, this, [this] { showReport(true); });
    refresh();
}

ReportPage::~ReportPage() {
    GiaiPhongBaoCaoDiem(report_);
}

void ReportPage::refresh() {
    if (!needsRefresh()) return;
    fillCombo(classes_, [this](QComboBox& box) {
        int viTri = 0;
        while (const Lop* lop = LayLopTiepTheo(dsLop_, viTri)) {
            box.addItem(q(lop->MALOP) + " – " + q(lop->TENLOP), q(lop->MALOP));
        }
    });
    notice_->hide();
    clearReport();
    average_->setEnabled(classes_->count() > 0);
    summary_->setEnabled(classes_->count() > 0);
    markRefreshed();
}

void ReportPage::clearReport() {
    loaded_ = false;
    average_->setChecked(false);
    summary_->setChecked(false);
    GiaiPhongBaoCaoDiem(report_);
    title_->setText("Báo cáo điểm theo lớp");
    classLabel_->hide();
    count_->setText("Hiển thị 0 sinh viên");
    table_->clearRows();
    table_->setHeaders({"STT", "MÃ SINH VIÊN", "HỌ", "TÊN", "ĐIỂM TB"});
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_->fixedColumn(0, 68);
    table_->fixedColumn(1, 165);
    table_->fixedColumn(4, 135);
    table_->finishRows();
}

void ReportPage::showReport(bool summary) {
    if (needsRefresh()) refresh();
    const QString code = classes_->currentData().toString();
    average_->setChecked(false);
    summary_->setChecked(false);
    if (code.isEmpty()) return;
    notice_->hide();
    if (!loaded_) {
        std::string error;
        LapBaoCaoDiem(dsLop_, dsLTC_, dsMonHoc_, soMonHoc_, code.toStdString(), error, report_);
        if (!error.empty()) { notice_->message(q(error)); return; }
        loaded_ = true;
    }
    average_->setChecked(!summary);
    summary_->setChecked(summary);
    const int columnCount = summary ? 3 + report_.soCot : 5;
    std::unique_ptr<QString[]> headers(new QString[columnCount]);
    headers[0] = "STT";
    headers[1] = "MÃ SINH VIÊN";
    if (summary) {
        title_->setText("Bảng điểm tổng kết");
        headers[2] = "HỌ TÊN";
        for (int i = 0; i < report_.soCot; ++i) headers[i + 3] = q(report_.cotDiem[i].maMon);
    } else {
        title_->setText("Bảng thống kê điểm trung bình khóa học");
        headers[2] = "HỌ";
        headers[3] = "TÊN";
        headers[4] = "ĐIỂM TB";
    }
    classLabel_->setText("Lớp " + code);
    classLabel_->show();
    count_->setText(QString("Hiển thị %1 sinh viên").arg(report_.soSinhVien));
    table_->clearRows();
    table_->setHeaders(headers.get(), columnCount);
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_->fixedColumn(0, 68);
    table_->fixedColumn(1, 165);
    if (summary) {
        if (columnCount > 7) table_->fixedColumn(2, 205);
        for (int col = 3; col < columnCount; ++col)
            table_->fixedColumn(col, qMax(96, table_->horizontalHeader()->sectionSizeHint(col)));
    } else table_->fixedColumn(4, 135);
    std::unique_ptr<QString[]> values(new QString[columnCount]);
    for (int row = 0; row < report_.soSinhVien; ++row) {
        const BaoCaoDiemLop::Dong& student = report_.sinhVien[row];
        const Sinhvien& sinhVien = student.node->sv;
        values[0] = n(row + 1);
        values[1] = q(sinhVien.MASV);
        if (summary) {
            values[2] = q(sinhVien.HO) + " " + q(sinhVien.TEN);
            for (int col = 0; col < report_.soCot; ++col) {
                values[col + 3] = grade(report_.cotDiem[col].diem[row]);
            }
            table_->addRow(values.get(), columnCount, {2});
        } else {
            values[2] = q(sinhVien.HO);
            values[3] = q(sinhVien.TEN);
            values[4] = grade(student.diemTrungBinh, 1);
            table_->addRow(values.get(), columnCount, {2, 3});
        }
    }
    table_->finishRows();
}

namespace {
Table* scoreTable(const QString& empty) {
    Table* table = new Table({"STT", "MÃ SINH VIÊN", "HỌ", "TÊN", "ĐIỂM"}, empty);
    table->setMinimumHeight(270);
    table->fixedColumn(0, 68);
    table->fixedColumn(1, 165);
    table->fixedColumn(4, 135);
    return table;
}
QString scoreHeading(const QString& year, int semester, const QString& subject, int group) {
    return QString("%1 • Học kỳ %2 • %3 • Nhóm %4").arg(year).arg(semester).arg(subject).arg(soNhom(group));
}
}

ScorePage::ScorePage(PhienBanDuLieu& versions, DS_LOP& dsLop, DS_LTC& dsLTC, treeMH& dsMonHoc,
    string& tenFileLopTinChi)
    : Page(versions, Subjects | ClassList | Students | CreditClasses | Registrations | Scores),
      dsLop_(dsLop),
      dsLTC_(dsLTC),
      dsMonHoc_(dsMonHoc),
      tenFileLopTinChi_(tenFileLopTinChi),
      phienBan_(versions) {
    QHBoxLayout* title = new QHBoxLayout;
    title->addWidget(label("Nhập điểm", "pageTitle"));
    title->addStretch();
    QPushButton* show = button("Hiển thị danh sách", "primaryButton");
    QPushButton* print = button("In bảng điểm", "secondaryButton");
    connect(show, &QPushButton::clicked, this, &ScorePage::loadSelected);
    connect(print, &QPushButton::clicked, this, &ScorePage::printScores);
    title->addWidget(show);
    title->addWidget(print);
    body->addLayout(title);

    QFrame* filters = card("toolbar");
    QHBoxLayout* row = new QHBoxLayout(filters);
    row->setContentsMargins(6, 6, 6, 6);
    row->setSpacing(8);
    const char* descriptions[] = {"Niên khóa", "Học kỳ", "Môn học", "Nhóm"};
    const int widths[] = {132, 114, 175, 128};
    QComboBox** combos[] = {&years_, &semesters_, &courses_, &groups_};
    for (int i = 0; i < 4; ++i) {
        QComboBox* combo = new QComboBox;
        *combos[i] = combo;
        combo->setMinimumWidth(widths[i]);
        combo->setAccessibleName(descriptions[i]);
        combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        row->addWidget(field(descriptions[i], combo), i == 2 ? 1 : 0);
        connect(combo, &QComboBox::currentIndexChanged, this, [this, i] {
            emptyNotice_->dismiss();
            populate(i + 1);
        });
    }
    body->addWidget(filters);
    notice_ = new NotificationBanner;
    body->addWidget(notice_);
    emptyNotice_ = new InlineNotice;
    body->addWidget(emptyNotice_);
    QFrame* view = card("listPanel");
    QVBoxLayout* layout = cardBody(view, 0, 0, 6);
    layout->addWidget(label("Danh sách sinh viên đã đăng ký", "sectionTitle"));
    classLabel_ = label("Chưa chọn lớp tín chỉ", "rangeLabel");
    classLabel_->setWordWrap(true);
    layout->addWidget(classLabel_);
    table_ = scoreTable("Không có dữ liệu");
    layout->addWidget(table_, 1);
    table_->setToolTip("Điểm hợp lệ từ 0 đến 10, tối đa một chữ số thập phân.");
    body->addWidget(view, 1);
    QHBoxLayout* footer = new QHBoxLayout;
    footer->setContentsMargins(12, 4, 12, 8);
    count_ = label("Hiển thị 0 sinh viên", "rangeLabel");
    footer->addWidget(count_);
    footer->addStretch();
    save_ = button("Lưu điểm", "successButton");
    save_->setEnabled(false);
    connect(save_, &QPushButton::clicked, this, &ScorePage::save);
    footer->addWidget(save_);
    mainColumn->addLayout(footer);
    refresh();
}

bool ScorePage::Filter::valid() const {
    return !year.isEmpty() && semester > 0 && !subject.isEmpty() && group > 0;
}
ScorePage::Filter ScorePage::filter() const {
    return {years_->currentData().toString(), semesters_->currentData().toInt(),
            courses_->currentData().toString(), groups_->currentData().toInt()};
}
void ScorePage::populate(int from) {
    if (from <= 0) {
        fillCombo(years_, [this](QComboBox& box) {
            int yearCount = 0;
            string* years = LayNienKhoa(dsLTC_, yearCount, true);
            for (int i = 0; i < yearCount; ++i) box.addItem(q(years[i]), q(years[i]));
            GiaiPhongMang(years, yearCount);
        });
    }
    const string year = years_->currentData().toString().toStdString();
    if (from <= 1) {
        fillCombo(semesters_, [](QComboBox& box) {
            for (int semester = 1; semester <= 3; ++semester)
                box.addItem("Học kỳ " + n(semester), semester);
        });
    }
    const int semester = semesters_->currentData().toInt();
    if (from <= 2) {
        fillCombo(courses_, [this, &year, semester](QComboBox& box) {
            int soMaMon = 0;
            string* dsMaMon = LayMaMonDangMo(dsLTC_, year, semester, soMaMon);
            for (int i = 0; i < soMaMon; ++i) {
                const string& maMon = dsMaMon[i];
                box.addItem(q(maMon) + " - " + q(LayTenMonHoc(dsMonHoc_, maMon)), q(maMon));
            }
            GiaiPhongMang(dsMaMon, soMaMon);
        });
    }
    if (from <= 3) {
        const string subject = courses_->currentData().toString().toStdString();
        fillCombo(groups_, [this, &year, semester, &subject](QComboBox& box) {
            int groupCount = 0;
            int* groups = LayNhomDangMo(dsLTC_, year, semester, subject, groupCount);
            for (int i = 0; i < groupCount; ++i) box.addItem("Nhóm " + soNhom(groups[i]), groups[i]);
            GiaiPhongMang(groups, groupCount);
        });
    }
}

void ScorePage::refresh() {
    if (CoDiemChuaLuu(dsLTC_.banNhap)) return;
    bool changed = needsRefresh();
    if (changed) populate(0);
    if (loaded_.valid() && (changed || dsLTC_.banNhap.maLopDangMo == 0)) load(loaded_, false);
    if (changed) markRefreshed();
}
void ScorePage::loadSelected() {
    emptyNotice_->dismiss();
    if (!confirmLeave()) return;
    load(filter(), true);
}
void ScorePage::load(Filter selection, bool notifyEmpty) {
    emptyNotice_->dismiss();
    for (int i = 0; i < table_->rowCount(); ++i) {
        if (QWidget* entry = table_->cellWidget(i, 4)) entry->removeEventFilter(this);
    }
    table_->clearRows();
    save_->setEnabled(false);

    std::string error;
    PTRDK node = nullptr;
    if (selection.valid()) {
        node = BatDauNhapDiem(dsLTC_, selection.year.toStdString(), selection.semester,
                             selection.subject.toStdString(), selection.group, error);
    }
    if (!selection.valid() || !error.empty()) {
        BoBanNhapDiem(dsLTC_.banNhap);
        selection = {};
        if (!error.empty()) notice_->message(q(error));
    }
    loaded_ = selection;
    int viTri;
    string maSV, ho, ten;
    float diem;
    while (LayDongNhapDiemTiepTheo(dsLop_, dsLTC_.banNhap, node,
                                   viTri, maSV, ho, ten, diem)) {
        int row = table_->addRow({n(viTri + 1), q(maSV), q(ho), q(ten)}, {2, 3});
        QLineEdit* entry = new QLineEdit;
        entry->setObjectName("scoreEditor");
        entry->setAlignment(Qt::AlignCenter);
        QDoubleValidator* validator = new QDoubleValidator(0., 10., 1, entry);
        validator->setNotation(QDoubleValidator::StandardNotation);
        QLocale locale = QLocale::c();
        locale.setNumberOptions(QLocale::RejectGroupSeparator);
        validator->setLocale(locale);
        entry->setValidator(validator);
        entry->setPlaceholderText("Chưa nhập");
        entry->setText(q(dsLTC_.banNhap.diemDangNhap[viTri]));
        entry->setProperty("scoreRow", viTri);
        entry->setProperty("scoreCommittedText", entry->text());
        entry->installEventFilter(this);
        connect(entry, &QLineEdit::textChanged, this, [this] {
            save_->setEnabled(true);
        });
        table_->setCellWidget(row, 4, entry);
    }
    table_->finishRows();
    int soLuong = dsLTC_.banNhap.soDong;
    count_->setText(QString("Hiển thị %1 sinh viên").arg(soLuong));
    classLabel_->setText(loaded_.valid()
        ? scoreHeading(loaded_.year, loaded_.semester, loaded_.subject, loaded_.group)
        : QString("Chưa chọn lớp tín chỉ"));
    if (notifyEmpty && soLuong == 0 && error.empty()) emptyNotice_->message("Không có dữ liệu");
}
void ScorePage::printScores() {
    emptyNotice_->dismiss();
    if (!confirmLeave()) return;
    Filter selection = filter();
    if (!selection.valid()) { emptyNotice_->message("Không có dữ liệu"); return; }
    std::string error;
    PTRDK node = BatDauBangDiemIn(dsLTC_, selection.year.toStdString(), selection.semester,
                                 selection.subject.toStdString(), selection.group, error);
    if (!error.empty()) {
        notice_->message(q(error));
        return;
    }
    QDialog report(this);
    report.setWindowTitle("Bảng điểm môn học");
    report.setObjectName("erpDialog");
    report.setStyleSheet(QString::fromUtf8(PageStyles::erp));
    report.resize(760, 500);
    QVBoxLayout* layout = new QVBoxLayout(&report);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(8);
    treeMH monHoc = TimMonHoc(dsMonHoc_, ChuanHoaMa(selection.subject.toStdString()));
    const QString name = monHoc != nullptr ? q(monHoc->mh.TENMH) : selection.subject;
    QLabel* title = label("Bảng điểm môn học – " + name, "dialogTitle");
    title->setTextFormat(Qt::PlainText);
    title->setWordWrap(true);
    layout->addWidget(title);
    layout->addWidget(label(scoreHeading(selection.year, selection.semester,
                                        selection.subject, selection.group), "rangeLabel"));
    Table* table = scoreTable("Chưa có sinh viên đăng ký");
    int stt = 1;
    string maSV, ho, ten;
    float diem;
    while (LayDongDiemInTiepTheo(dsLop_, node, maSV, ho, ten, diem)) {
        table->addRow({n(stt++), q(maSV), q(ho), q(ten),
                       diem == -1 ? QString("Chưa có điểm") : grade(diem)}, {2, 3});
    }
    table->finishRows();
    layout->addWidget(table, 1);
    QPushButton* close = button("Đóng", "primaryButton");
    connect(close, &QPushButton::clicked, &report, &QDialog::accept);
    layout->addWidget(close, 0, Qt::AlignRight);
    report.exec();
}
bool ScorePage::hasPendingScoreEdits() const {
    for (int i = 0; i < table_->rowCount(); ++i) {
        QLineEdit* entry = qobject_cast<QLineEdit*>(table_->cellWidget(i, 4));
        if (entry && entry->text() != entry->property("scoreCommittedText").toString()) return true;
    }
    return false;
}

bool ScorePage::commitScoreEditor(QLineEdit* entry) {
    if (dsLTC_.banNhap.bangDiem == nullptr) return true;

    QString text = entry->text();
    if (text == entry->property("scoreCommittedText").toString()) return true;
    if (!text.isEmpty() && !entry->hasAcceptableInput()) {
        notice_->message("Điểm phải từ 0 đến 10 và có tối đa một chữ số thập phân.");
        return false;
    }

    string loi;
    int viTri = entry->property("scoreRow").toInt();
    if (!SuaBanNhapDiem(dsLTC_.banNhap, viTri, text.toStdString(), loi)) {
        notice_->message(q(loi));
        return false;
    }
    entry->setProperty("scoreCommittedText", text);
    return true;
}

bool ScorePage::commitScoreEditors() {
    if (dsLTC_.banNhap.bangDiem == nullptr) return true;

    bool hopLe = true;
    for (int i = 0; i < table_->rowCount(); ++i) {
        QLineEdit* entry = qobject_cast<QLineEdit*>(table_->cellWidget(i, 4));
        if (entry && !commitScoreEditor(entry)) hopLe = false;
    }
    save_->setEnabled(!hopLe || CoDiemChuaLuu(dsLTC_.banNhap));
    return hopLe;
}

bool ScorePage::eventFilter(QObject* watched, QEvent* event) {
    QLineEdit* entry = qobject_cast<QLineEdit*>(watched);
    if (entry && dsLTC_.banNhap.bangDiem != nullptr) {
        bool enter = false;
        if (event->type() == QEvent::KeyPress) {
            int key = static_cast<QKeyEvent*>(event)->key();
            enter = key == Qt::Key_Return || key == Qt::Key_Enter;
        }
        if (event->type() == QEvent::FocusOut || enter) {
            commitScoreEditor(entry);
            save_->setEnabled(CoDiemChuaLuu(dsLTC_.banNhap) || hasPendingScoreEdits());
            if (enter) return true;
        }
    }
    return Page::eventFilter(watched, event);
}

bool ScorePage::save() {
    if (!commitScoreEditors()) return false;
    if (!CoDiemChuaLuu(dsLTC_.banNhap)) return true;
    std::string error;
    if (!LuuDiem(dsLTC_, tenFileLopTinChi_, phienBan_, error)) { notice_->message(q(error)); return false; }
    save_->setEnabled(false);
    markRefreshed();
    notice_->message("Đã lưu điểm thành công.", NoticeKind::Success);
    return true;
}
bool ScorePage::confirmLeave(bool closeDraft) {
    bool hopLe = commitScoreEditors();
    if (!hopLe || CoDiemChuaLuu(dsLTC_.banNhap)) {
        int result = confirm(this, "Điểm chưa lưu", "Bạn có muốn lưu điểm đã sửa?", false, "Lưu", "Không lưu", 2);
        if (result == QDialog::Accepted) {
            if (!save()) return false;
        } else if (result == 2) {
            if (!closeDraft) {
                BoBanNhapDiem(dsLTC_.banNhap);
                if (loaded_.valid()) load(loaded_, false);
            }
        } else {
            return false;
        }
    }
    if (closeDraft) BoBanNhapDiem(dsLTC_.banNhap);
    return true;
}

RegistrationPage::RegistrationPage(PhienBanDuLieu& versions, DS_LOP& dsLop, DS_LTC& dsLTC,
    treeMH& dsMonHoc, string& tenFileLopTinChi)
    : Page(versions, Subjects | ClassList | Students | CreditClasses | Registrations),
      dsLop_(dsLop),
      dsLTC_(dsLTC),
      dsMonHoc_(dsMonHoc),
      tenFileLopTinChi_(tenFileLopTinChi),
      phienBan_(versions) {
    body->addWidget(label("Đăng ký học", "pageTitle"));
    QFrame* filters = card("toolbar");
    QHBoxLayout* controls = new QHBoxLayout(filters);
    controls->setContentsMargins(6, 6, 6, 6);
    controls->setSpacing(8);
    studentInput_ = new QLineEdit;
    studentInput_->setObjectName("subjectSearchInput");
    studentInput_->setProperty("invalid", false);
    studentInput_->setPlaceholderText("Nhập mã sinh viên...");
    studentInput_->setMinimumWidth(140);
    studentInput_->addAction(QIcon(iconPixmap("search.svg", "#435570", 18)), QLineEdit::LeadingPosition);
    applyTextValidator(studentInput_);
    QPushButton* find = button("Tìm sinh viên", "primaryButton");
    controls->addWidget(studentInput_, 1);
    controls->addWidget(find);

    years_ = new QComboBox;
    years_->setAccessibleName("Niên khóa");
    years_->setMinimumWidth(152);
    semesters_ = new QComboBox;
    semesters_->setAccessibleName("Học kỳ");
    semesters_->setMinimumWidth(114);
    for (int i = 1; i <= 3; ++i) semesters_->addItem("Học kỳ " + n(i), i);
    controls->addWidget(years_);
    controls->addWidget(semesters_);
    QPushButton* show = button("Hiển thị lớp đang mở", "primaryButton");
    controls->addWidget(show);
    body->addWidget(filters);

    QFrame* student = card("studentInfoCard");
    QHBoxLayout* studentInfo = new QHBoxLayout(student);
    studentInfo->setContentsMargins(12, 6, 12, 6);
    studentInfo->setSpacing(10);
    studentInfo->addWidget(iconLabel("erp_users.svg", "#0756d8", 26));
    QVBoxLayout* studentLabels = new QVBoxLayout;
    studentLabels->setSpacing(0);
    studentName_ = label("Chưa chọn sinh viên", "studentName");
    studentCode_ = label("Mã SV: —");
    studentLabels->addWidget(studentName_);
    studentLabels->addWidget(studentCode_);
    studentInfo->addLayout(studentLabels, 2);
    classCode_ = label("Lớp: —");
    gender_ = label("Phái: —");
    phone_ = label("SĐT: —");
    for (QLabel* item : {classCode_, gender_, phone_}) studentInfo->addWidget(item, 1);
    body->addWidget(student);

    QHBoxLayout* tables = new QHBoxLayout;
    tables->setSpacing(8);
    QFrame* openCard = card();
    QVBoxLayout* availableLayout = cardBody(openCard, 10, 8, 6);
    QLabel* openTitle = label("Lớp tín chỉ đang mở", "sectionTitle");
    openTitle->setWordWrap(true);
    availableLayout->addWidget(openTitle);
    available_ = new Table({"Chọn", "Mã MH", "Tên môn học", "Nhóm", "Đã đăng ký", "Còn trống"},
                           "Không có lớp tín chỉ phù hợp");
    available_->setSelectionMode(QAbstractItemView::NoSelection);
    available_->setFocusPolicy(Qt::NoFocus);
    available_->setMinimumHeight(210);
    available_->fixedColumn(0, 55);
    available_->fixedColumn(1, 72);
    available_->fixedColumn(3, 78);
    available_->fixedColumn(4, 92);
    available_->fixedColumn(5, 83);
    availableLayout->addWidget(available_, 1);
    openCount_ = label("Hiển thị 0 lớp đang mở", "rangeLabel");
    availableLayout->addWidget(openCount_);
    tables->addWidget(openCard, 7);
    QFrame* registeredCard = card();
    QVBoxLayout* registeredLayout = cardBody(registeredCard, 10, 8, 6);
    QLabel* registeredTitle = label("Các lớp đã đăng ký trong học kỳ", "sectionTitle");
    registeredTitle->setWordWrap(true);
    registeredLayout->addWidget(registeredTitle);
    registered_ = new Table({"Mã MH", "Tên môn học", "Nhóm"}, "Chưa đăng ký lớp nào");
    registered_->setFocusPolicy(Qt::NoFocus);
    registered_->setMinimumHeight(200);
    registered_->fixedColumn(0, 75);
    registered_->fixedColumn(2, 82);
    registeredLayout->addWidget(registered_, 1);
    registeredCount_ = label("0 lớp đã đăng ký", "rangeLabel");
    registeredLayout->addWidget(registeredCount_);
    tables->addWidget(registeredCard, 4);
    body->addLayout(tables, 1);
    QLabel* hint = label("Không thể đăng ký hai lớp của cùng một môn trong một học kỳ.", "rangeLabel");
    hint->setWordWrap(true);
    body->addWidget(hint);

    notice_ = new NotificationBanner;
    body->addWidget(notice_);
    QHBoxLayout* actions = new QHBoxLayout;
    actions->addStretch();
    QPushButton* clear = button("Hủy chọn", "secondaryButton");
    QPushButton* submit = button("Xác nhận đăng ký", "primaryButton", "erp_calendar.svg");
    actions->addWidget(clear);
    actions->addWidget(submit);
    body->addLayout(actions);
    selections_ = new QButtonGroup(this);
    QTimer* reset = new QTimer(studentInput_);
    reset->setSingleShot(true);
    connect(reset, &QTimer::timeout, this, [this] { setInvalid(studentInput_, false); });
    connect(studentInput_, &QLineEdit::textChanged, this, [this, reset](const QString& text) {
        reset->stop();
        setInvalid(studentInput_, false);
        notice_->hide();
        if (!student_.isEmpty() && text.trimmed().compare(student_, Qt::CaseInsensitive) != 0) {
            clearStudent();
        }
    });
    connect(years_, &QComboBox::currentIndexChanged, this, &RegistrationPage::invalidateTerm);
    connect(semesters_, &QComboBox::currentIndexChanged, this, &RegistrationPage::invalidateTerm);
    connect(find, &QPushButton::clicked, this, &RegistrationPage::findStudent);
    connect(studentInput_, &QLineEdit::returnPressed, this, &RegistrationPage::findStudent);
    connect(show, &QPushButton::clicked, this, &RegistrationPage::loadTerm);
    connect(clear, &QPushButton::clicked, this, &RegistrationPage::clearSelection);
    connect(submit, &QPushButton::clicked, this, &RegistrationPage::registerStudent);
    connect(selections_, &QButtonGroup::idToggled, this, [this](int id, bool checked) {
        if (checked) { selectedClass_ = id; notice_->hide(); }
    });
    connect(find, &QPushButton::clicked, reset, [this, reset] {
        if (studentInput_->property("invalid").toBool()) reset->start(3000);
    });
    connect(studentInput_, &QLineEdit::returnPressed, reset, [this, reset] {
        if (studentInput_->property("invalid").toBool()) reset->start(3000);
    });
    refresh();
}
void RegistrationPage::refresh() {
    if (!needsRefresh()) return;
    const QVariant previousYear = years_->currentData();
    fillCombo(years_, [this](QComboBox& box) {
        int yearCount = 0;
        string* years = LayNienKhoa(dsLTC_, yearCount);
        for (int i = 0; i < yearCount; ++i) box.addItem(q(years[i]), q(years[i]));
        GiaiPhongMang(years, yearCount);
    });
    if (!student_.isEmpty()) {
        Sinhvien student;
        string classCode;
        if (TimThongTinSinhVien(dsLop_, student_.toStdString(), student, classCode)) {
            showStudent(student, classCode);
        } else {
            clearStudent();
        }
    }
    if (termLoaded_) {
        if (years_->currentData() == previousYear) fillTables();
        else invalidateTerm();
    }
    markRefreshed();
}
void RegistrationPage::findStudent() {
    notice_->hide();
    const QString input = studentInput_->text().trimmed();
    if (input.isEmpty()) {
        setInvalid(studentInput_, true);
        showNotice("Vui lòng nhập mã sinh viên");
        studentInput_->setFocus();
        return;
    }
    Sinhvien student;
    std::string classCode;
    if (!TimThongTinSinhVien(dsLop_, input.toStdString(), student, classCode)) {
        clearStudent();
        showNotice("Không tìm thấy sinh viên");
        return;
    }
    showStudent(student, classCode);
    fillTables();
}

void RegistrationPage::showStudent(const Sinhvien& student, const string& classCode) {
    student_ = q(student.MASV);
    studentInput_->setText(student_);
    studentName_->setText(q(student.HO) + " " + q(student.TEN));
    studentCode_->setText("Mã SV: " + student_);
    classCode_->setText("Lớp: " + q(classCode));
    gender_->setText("Phái: " + q(student.PHAI));
    phone_->setText("SĐT: " + q(student.SODT));
}
void RegistrationPage::loadTerm() {
    notice_->hide();
    if (studentInput_->text().trimmed().isEmpty()) {
        studentInput_->setFocus();
        showNotice("Vui lòng nhập mã sinh viên");
    } else if (student_.isEmpty()) showNotice("Vui lòng xác nhận sinh viên trước");
    else fillTables();
}
void RegistrationPage::clearStudent() {
    student_.clear();
    studentName_->setText("Chưa chọn sinh viên");
    studentCode_->setText("Mã SV: —");
    classCode_->setText("Lớp: —");
    gender_->setText("Phái: —");
    phone_->setText("SĐT: —");
    invalidateTerm();
}

void RegistrationPage::invalidateTerm() {
    termLoaded_ = false;
    notice_->hide();
    clearTables();
    updateTableCounts();
}

void RegistrationPage::clearTables() {
    selectedClass_ = 0;
    for (QAbstractButton* existing : selections_->buttons()) selections_->removeButton(existing);
    available_->clearRows();
    registered_->clearRows();
}

void RegistrationPage::fillTables() {
    clearTables();
    const string year = years_->currentData().toString().toStdString();
    const int semester = semesters_->currentData().toInt();
    string maSV = student_.toStdString();
    int viTriLop = 0;
    int viTriDangKy = BatDauDuyetLopDangKy(dsLTC_, maSV);
    bool daDangKy;
    while (const Loptinchi* lop = LayDongLopDangKyTiepTheo(
        dsLTC_, maSV, year, semester, viTriLop, viTriDangKy, daDangKy)) {
        const Loptinchi& item = *lop;
        const QString name = q(LayTenMonHoc(dsMonHoc_, item.MAMH));
        int row = available_->addRow({{}, q(item.MAMH), name, "Nhóm " + soNhom(item.NHOM), n(item.soDangKyHieuLuc),
                                      n(TinhSoChoTrong(item))}, {2});
        QWidget* container = new QWidget;
        QHBoxLayout* layout = new QHBoxLayout(container);
        layout->setContentsMargins(0, 0, 0, 0);
        available_->item(row, 2)->setToolTip(name);
        QRadioButton* radio = new QRadioButton;
        radio->setAccessibleName(QString("Chọn %1, nhóm %2").arg(name, soNhom(item.NHOM)));
        layout->addStretch();
        layout->addWidget(radio);
        layout->addStretch();
        selections_->addButton(radio, item.MALOPTC);
        available_->setCellWidget(row, 0, container);
        if (daDangKy) {
            const int registeredRow = registered_->addRow({q(item.MAMH), name, "Nhóm " + soNhom(item.NHOM)}, {1});
            registered_->item(registeredRow, 1)->setToolTip(name);
        }
    }
    termLoaded_ = true;
    updateTableCounts();
}

void RegistrationPage::updateTableCounts() {
    available_->finishRows();
    registered_->finishRows();
    openCount_->setText(QString("Hiển thị %1 lớp đang mở").arg(available_->rowCount()));
    registeredCount_->setText(QString("%1 lớp đã đăng ký").arg(registered_->rowCount()));
}
void RegistrationPage::clearSelection() {
    notice_->hide();
    selections_->setExclusive(false);
    for (QAbstractButton* control : selections_->buttons()) control->setChecked(false);
    selections_->setExclusive(true);
    selectedClass_ = 0;
}
void RegistrationPage::registerStudent() {
    notice_->hide();
    if (student_.isEmpty()) { showNotice("Vui lòng xác nhận sinh viên trước"); return; }
    if (!termLoaded_) { showNotice("Vui lòng hiển thị lớp đang mở trước"); return; }
    if (!selectedClass_) { showNotice("Vui lòng chọn lớp tín chỉ"); return; }
    Loptinchi* lop = TimLopTinChiTheoMa(dsLTC_, selectedClass_);
    if (lop == nullptr) {
        refresh();
        showNotice("Không tìm thấy lớp tín chỉ.");
        return;
    }
    QString tenMon = q(LayTenMonHoc(dsMonHoc_, lop->MAMH));
    if (confirm(this, "Xác nhận đăng ký", QString("Đăng ký môn %1 cho %2?")
                .arg(tenMon).arg(student_), false) != QDialog::Accepted) return;
    std::string error;
    if (!DangKyVaLuu(dsLTC_, dsLop_, tenFileLopTinChi_, phienBan_, selectedClass_, student_.toStdString(), error)) {
        refresh();
        showNotice(q(error));
        return;
    }
    fillTables();
    markRefreshed();
    showNotice("Đăng ký lớp tín chỉ thành công.", NoticeKind::Success);
}

void RegistrationPage::showNotice(const QString& text, NoticeKind kind) {
    notice_->setToolTip(text);
    notice_->message(text, kind, kind == NoticeKind::Success ? 3000 : 4000);
}
