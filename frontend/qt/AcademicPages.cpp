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
QWidget* info(const QString& text) {
    QFrame* result = card("infoBanner");
    QHBoxLayout* row = new QHBoxLayout(result);
    row->setContentsMargins(12, 7, 12, 7);
    row->addWidget(iconLabel("info.svg", "#278df0", 24));
    QLabel* detail = label(text);
    detail->setWordWrap(true);
    row->addWidget(detail, 1);
    return result;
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
    body->addWidget(label("Học kỳ 1 · Niên khóa 2026–2027", "dashboardTerm"));
    QHBoxLayout* stats = new QHBoxLayout;
    stats->setSpacing(13);
    const char* definitions[][4] = {
        {"student.svg", "Sinh viên", "#087cf0", "#d9f2ff"},
        {"building.svg", "Lớp niên chế", "#047857", "#d8f8ec"},
        {"subject.svg", "Môn học", "#d20a2e", "#ffe0e6"},
        {"class.svg", "Lớp tín chỉ", "#ed7b00", "#ffecd6"}
    };
    for (int i = 0; i < 4; ++i) {
        const char* const* item = definitions[i];
        QFrame* widget = card("statCard");
        widget->setMinimumHeight(100);
        QHBoxLayout* row = new QHBoxLayout(widget);
        row->setContentsMargins(16, 12, 16, 12);
        row->setSpacing(10);
        QFrame* circle = new QFrame;
        circle->setFixedSize(64, 64);
        circle->setStyleSheet(QString("background: %1; border: none; border-radius: 32px;").arg(item[3]));
        QVBoxLayout* circleLayout = new QVBoxLayout(circle);
        circleLayout->setContentsMargins(14, 14, 14, 14);
        circleLayout->addWidget(iconLabel(item[0], item[2], 36));
        QVBoxLayout* captions = new QVBoxLayout;
        captions->setSpacing(0);
        counters_[i] = label("0", "statValue");
        counters_[i]->setStyleSheet(QString("color: %1;").arg(item[2]));
        captions->addWidget(counters_[i]);
        captions->addWidget(label(item[1], "statCaption"));
        row->addWidget(circle);
        row->addLayout(captions, 1);
        stats->addWidget(widget, 1);
    }
    body->addLayout(stats);
    QHBoxLayout* lower = new QHBoxLayout;
    lower->setSpacing(10);
    QFrame* attention = card("dashboardCard");
    attention->setMinimumHeight(430);
    QVBoxLayout* left = cardBody(attention, 15, 14, 9);
    QHBoxLayout* title = new QHBoxLayout;
    title->setSpacing(12);
    title->addWidget(iconLabel("warning.svg", "#f59e0b", 32));
    title->addWidget(label("Lớp tín chỉ cần chú ý", "sectionTitle"));
    title->addStretch();
    QPushButton* all = button("Xem tất cả", "viewAllButton");
    all->setIcon(QIcon(iconPixmap("chevron_right.svg", "#087cf0", 16)));
    all->setIconSize({16, 16});
    all->setLayoutDirection(Qt::RightToLeft);
    connect(all, &QPushButton::clicked, this, [this] { emit navigationRequested("credit_class"); });
    title->addWidget(all);
    left->addLayout(title);
    attention_ = new Table({"Mã LTC", "Mã MH", "Nhóm", "Đã đăng ký", "Tối thiểu", "Trạng thái"},
                           "Chưa có dữ liệu", "emptyTableLabel");
    attention_->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    attention_->fixedColumn(5, 84);
    attention_->horizontalHeaderItem(0)->setToolTip("Mã lớp tín chỉ");
    attention_->horizontalHeaderItem(1)->setToolTip("Mã môn học");
    attention_->setFocusPolicy(Qt::NoFocus);
    left->addWidget(attention_, 1);
    lower->addWidget(attention, 7);

    QFrame* quick = card("dashboardCard");
    quick->setMinimumWidth(280);
    QVBoxLayout* right = cardBody(quick, 15, 14, 10);
    QHBoxLayout* heading = new QHBoxLayout;
    heading->addWidget(iconLabel("fast.svg", "#d5cc27", 31));
    heading->addWidget(label("Thao tác nhanh", "sectionTitle"));
    heading->addStretch();
    right->addLayout(heading);
    const char* actions[][5] = {
        {"open_credit_class", "plus.svg", "Mở lớp tín chỉ", "green", "#059669"},
        {"registration", "file_text.svg", "Đăng ký học", "blue", "#087cf0"},
        {"add_class", "class.svg", "Thêm lớp hành chính", "green", "#059669"},
        {"score", "score.svg", "Nhập điểm", "blue", "#087cf0"},
        {"report", "file_text.svg", "Báo cáo điểm", "blue", "#087cf0"}
    };
    const int count = sizeof(actions) / sizeof(actions[0]);
    for (int i = 0; i < count; ++i) {
        const char* const* item = actions[i];
        QPushButton* control = button(item[2], "quickActionButton");
        control->setProperty("theme", QString(item[3]));
        control->setIcon(QIcon(iconPixmap(item[1], item[4], 34)));
        control->setIconSize({34, 34});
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
    MangKetQua<Loptinchi*> rows;
    LayLopCanChuY(dsLTC_, rows);
    for (int i = 0; i < rows.size(); ++i) {
        const Loptinchi& item = *rows[i];
        int row = attention_->addRow({n(item.MALOPTC), q(item.MAMH), n(item.NHOM), n(item.soDangKyHieuLuc), n(item.SOSVMIN)});
        attention_->setCellWidget(row, 5, badge("Đã hủy", "red", 62));
    }
    GiaiPhongMangKetQua(rows);
    attention_->finishRows();
    markRefreshed();
}

ReportPage::ReportPage(const PhienBanDuLieu& versions, DS_LOP& dsLop, DS_LTC& dsLTC, treeMH& dsMonHoc,
    int& soMonHoc)
    : Page(versions, Subjects | ClassList | Students | CreditClasses | Registrations | Scores), dsLop_(dsLop),
      dsLTC_(dsLTC),
      dsMonHoc_(dsMonHoc),
      soMonHoc_(soMonHoc) {
    QFrame* filters = card();
    QHBoxLayout* controls = new QHBoxLayout(filters);
    controls->setContentsMargins(12, 10, 12, 10);
    controls->setSpacing(10);
    classes_ = new QComboBox;
    classes_->setMinimumWidth(215);
    classes_->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    controls->addWidget(field("Lớp hành chính", classes_), 1);
    average_ = button("Điểm trung bình khóa học", "primaryButton");
    summary_ = button("Bảng điểm tổng kết", "primaryButton");
    controls->addWidget(average_, 0, Qt::AlignBottom);
    controls->addWidget(summary_, 0, Qt::AlignBottom);
    body->addWidget(filters);
    notice_ = new NotificationBanner;
    body->addWidget(notice_);
    QFrame* view = card();
    QVBoxLayout* layout = cardBody(view);
    QHBoxLayout* heading = new QHBoxLayout;
    title_ = label({}, "sectionTitle");
    title_->setWordWrap(true);
    classLabel_ = label({}, "rangeLabel");
    heading->addWidget(title_, 1);
    heading->addWidget(classLabel_);
    layout->addLayout(heading);
    table_ = new Table({}, "Chưa có dữ liệu");
    table_->setMinimumHeight(360);
    layout->addWidget(table_, 1);
    count_ = label({}, "rangeLabel");
    layout->addWidget(count_);
    body->addWidget(view, 1);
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
    MangKetQua<Lop> rows;
    LocLop(dsLop_, rows);
    fillCombo(classes_, [&rows](QComboBox& box) {
        for (int i = 0; i < rows.size(); ++i) {
            const Lop& row = rows[i];
            box.addItem(q(row.MALOP) + " – " + q(row.TENLOP), q(row.MALOP));
        }
    });
    notice_->hide();
    clearReport();
    average_->setEnabled(!rows.empty());
    summary_->setEnabled(!rows.empty());
    GiaiPhongMangKetQua(rows);
    markRefreshed();
}

void ReportPage::clearReport() {
    loaded_ = false;
    GiaiPhongBaoCaoDiem(report_);
    title_->setText("Báo cáo điểm theo lớp");
    classLabel_->clear();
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
    const QString code = classes_->currentData().toString();
    if (code.isEmpty()) return;
    notice_->hide();
    if (!loaded_) {
        std::string error;
        LapBaoCaoDiem(dsLop_, dsLTC_, dsMonHoc_, soMonHoc_, code.toStdString(), error, report_);
        if (!error.empty()) { notice_->message(q(error)); return; }
        loaded_ = true;
    }
    const int columnCount = summary ? 3 + report_.cotDiem.size() : 5;
    std::unique_ptr<QString[]> headers(new QString[columnCount]);
    headers[0] = "STT";
    headers[1] = "MÃ SINH VIÊN";
    if (summary) {
        title_->setText("Bảng điểm tổng kết");
        headers[2] = "HỌ TÊN";
        for (int i = 0; i < report_.cotDiem.size(); ++i) headers[i + 3] = q(report_.cotDiem[i].maMon);
    } else {
        title_->setText("Bảng thống kê điểm trung bình khóa học");
        headers[2] = "HỌ";
        headers[3] = "TÊN";
        headers[4] = "ĐIỂM TB";
    }
    classLabel_->setText("Lớp " + code);
    count_->setText(QString("Hiển thị %1 sinh viên").arg(report_.sinhVien.size()));
    table_->clearRows();
    table_->setHeaders(headers.get(), columnCount);
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_->fixedColumn(0, 68);
    table_->fixedColumn(1, 165);
    if (summary) {
        if (columnCount > 7) table_->fixedColumn(2, 240);
        for (int col = 3; col < columnCount; ++col) table_->fixedColumn(col, 110);
    } else table_->fixedColumn(4, 135);
    std::unique_ptr<QString[]> values(new QString[columnCount]);
    for (int row = 0; row < report_.sinhVien.size(); ++row) {
        const BaoCaoDiemLop::Dong& student = report_.sinhVien[row];
        values[0] = n(row + 1);
        values[1] = q(student.maSV);
        if (summary) {
            values[2] = q(student.ho) + " " + q(student.ten);
            for (int col = 0; col < report_.cotDiem.size(); ++col) {
                values[col + 3] = grade(report_.cotDiem[col].diem[row]);
            }
            table_->addRow(values.get(), columnCount, {2});
        } else {
            values[2] = q(student.ho);
            values[3] = q(student.ten);
            values[4] = grade(student.diemTrungBinh, 1);
            table_->addRow(values.get(), columnCount, {2, 3});
        }
    }
    table_->finishRows();
}

namespace {
Table* scoreTable(const QString& empty) {
    Table* table = new Table({"STT", "MÃ SINH VIÊN", "HỌ", "TÊN", "ĐIỂM"}, empty);
    table->setMinimumHeight(360);
    table->fixedColumn(0, 68);
    table->fixedColumn(1, 165);
    table->fixedColumn(4, 135);
    return table;
}
QString scoreHeading(const QString& year, int semester, const QString& subject, int group) {
    return QString("%1 • Học kỳ %2 • %3 • Nhóm %4").arg(year).arg(semester).arg(subject).arg(group);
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
    setStyleSheet(styleSheet() + QString::fromUtf8(PageStyles::score));
    QFrame* filters = card();
    QVBoxLayout* controls = cardBody(filters);
    QHBoxLayout* row = new QHBoxLayout;
    row->setSpacing(10);
    const char* descriptions[] = {"Niên khóa", "Học kỳ", "Môn học", "Nhóm"};
    const int widths[] = {145, 100, 175, 85};
    QComboBox** combos[] = {&years_, &semesters_, &courses_, &groups_};
    for (int i = 0; i < 4; ++i) {
        QComboBox* combo = new QComboBox;
        *combos[i] = combo;
        combo->setMinimumWidth(widths[i]);
        row->addWidget(field(descriptions[i], combo), i == 2 ? 1 : 0);
        connect(combo, &QComboBox::currentIndexChanged, this, [this, i] {
            emptyNotice_->dismiss();
            populate(i + 1);
        });
    }
    controls->addLayout(row);
    QHBoxLayout* actions = new QHBoxLayout;
    actions->addStretch();
    QPushButton* show = button("Hiển thị danh sách", "primaryButton");
    QPushButton* print = button("In bảng điểm", "primaryButton");
    connect(show, &QPushButton::clicked, this, &ScorePage::loadSelected);
    connect(print, &QPushButton::clicked, this, &ScorePage::printScores);
    actions->addWidget(show);
    actions->addWidget(print);
    controls->addLayout(actions);
    body->addWidget(filters);
    notice_ = new NotificationBanner;
    body->addWidget(notice_);
    emptyNotice_ = new InlineNotice;
    body->addWidget(emptyNotice_);
    QFrame* view = card();
    QVBoxLayout* layout = cardBody(view);
    QHBoxLayout* heading = new QHBoxLayout;
    heading->addWidget(label("Danh sách sinh viên đã đăng ký", "sectionTitle"));
    heading->addStretch();
    classLabel_ = label("Chưa chọn lớp tín chỉ", "rangeLabel");
    heading->addWidget(classLabel_);
    layout->addLayout(heading);
    table_ = scoreTable("Không có dữ liệu");
    layout->addWidget(table_, 1);
    layout->addWidget(info("Điểm hợp lệ từ 0 đến 10. Danh sách chỉ gồm các sinh viên có đăng ký còn hiệu lực."));
    body->addWidget(view, 1);
    QHBoxLayout* footer = new QHBoxLayout;
    footer->setContentsMargins(26, 6, 26, 12);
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
            MangKetQua<string> years;
            LayNienKhoa(dsLTC_, years, true);
            for (int i = 0; i < years.size(); ++i) box.addItem(q(years[i]), q(years[i]));
            GiaiPhongMangKetQua(years);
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
            MangKetQua<Monhoc> courses;
            LayMonHocDangMo(dsLTC_, dsMonHoc_, year, semester, courses);
            for (int i = 0; i < courses.size(); ++i) {
                const Monhoc& course = courses[i];
                box.addItem(q(course.MAMH) + " - " + q(course.TENMH), q(course.MAMH));
            }
            GiaiPhongMangKetQua(courses);
        });
    }
    if (from <= 3) {
        const string subject = courses_->currentData().toString().toStdString();
        fillCombo(groups_, [this, &year, semester, &subject](QComboBox& box) {
            MangKetQua<int> groups;
            LayNhomDangMo(dsLTC_, year, semester, subject, groups);
            for (int i = 0; i < groups.size(); ++i) box.addItem("Nhóm " + n(groups[i]), groups[i]);
            GiaiPhongMangKetQua(groups);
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
    std::string error;
    int soLuong = 0;
    const PTRDK* rows = nullptr;
    if (selection.valid()) {
        rows = TaiBangDiem(dsLTC_, selection.year.toStdString(), selection.semester,
                          selection.subject.toStdString(), selection.group, soLuong, error);
    }
    if (!selection.valid() || !error.empty()) {
        BoBanNhapDiem(dsLTC_.banNhap);
        selection = {};
        if (!error.empty()) notice_->message(q(error));
    }
    loaded_ = selection;
    table_->clearRows();
    save_->setEnabled(false);
    for (int i = 0; i < soLuong; ++i) {
        const DangKy& item = rows[i]->dk;
        std::string ho, ten;
        LayHoTenBangDiem(dsLop_, item.MASV, ho, ten);
        int row = table_->addRow({n(i + 1), q(item.MASV), q(ho), q(ten)}, {2, 3});
        QLineEdit* entry = new QLineEdit;
        entry->setObjectName("scoreEditor");
        entry->setAlignment(Qt::AlignCenter);
        QDoubleValidator* validator = new QDoubleValidator(0., 10., 1, entry);
        validator->setNotation(QDoubleValidator::StandardNotation);
        validator->setLocale(QLocale::c());
        entry->setValidator(validator);
        entry->setMaxLength(5);
        entry->setPlaceholderText("Chưa nhập");
        if (item.DIEM >= 0) entry->setText(grade(item.DIEM));
        connect(entry, &QLineEdit::textChanged, this, [this, i](const QString& text) {
            std::string error;
            if (!SuaBanNhapDiem(dsLTC_.banNhap, i, text.toStdString(), error)) { notice_->message(q(error)); return; }
            save_->setEnabled(CoDiemChuaLuu(dsLTC_.banNhap));
        });
        table_->setCellWidget(row, 4, entry);
    }
    table_->finishRows();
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
    int soLuong;
    const PTRDK* rows = LayBangDiemIn(dsLTC_, selection.year.toStdString(), selection.semester,
                                    selection.subject.toStdString(), selection.group, soLuong, error);
    if (!error.empty()) {
        notice_->message(q(error));
        return;
    }
    QDialog report(this);
    report.setWindowTitle("Bảng điểm môn học");
    report.resize(720, 500);
    QVBoxLayout* layout = new QVBoxLayout(&report);
    treeMH monHoc = TimMonHoc(dsMonHoc_, ChuanHoaMa(selection.subject.toStdString()));
    const QString name = monHoc != nullptr ? q(monHoc->mh.TENMH) : selection.subject;
    QLabel* title = label("Bảng điểm môn học – " + name, "sectionTitle");
    title->setTextFormat(Qt::PlainText);
    title->setWordWrap(true);
    layout->addWidget(title);
    layout->addWidget(label(scoreHeading(selection.year, selection.semester, selection.subject, selection.group)));
    Table* table = scoreTable("Chưa có điểm đã thi");
    for (int i = 0; i < soLuong; ++i) {
        const DangKy& item = rows[i]->dk;
        std::string ho, ten;
        LayHoTenBangDiem(dsLop_, item.MASV, ho, ten);
        table->addRow({n(i + 1), q(item.MASV), q(ho), q(ten), grade(item.DIEM)}, {2, 3});
    }
    table->finishRows();
    layout->addWidget(table, 1);
    QPushButton* close = button("Đóng", "primaryButton");
    connect(close, &QPushButton::clicked, &report, &QDialog::accept);
    layout->addWidget(close, 0, Qt::AlignRight);
    report.exec();
}
bool ScorePage::save() {
    if (!CoDiemChuaLuu(dsLTC_.banNhap)) return true;
    std::string error;
    if (!LuuDiem(dsLTC_, tenFileLopTinChi_, phienBan_, error)) { notice_->message(q(error)); return false; }
    save_->setEnabled(false);
    markRefreshed();
    notice_->message("Đã lưu điểm thành công.", NoticeKind::Success);
    return true;
}
bool ScorePage::confirmLeave(bool closeDraft) {
    if (CoDiemChuaLuu(dsLTC_.banNhap)) {
        int result = confirm(this, "Điểm chưa lưu", "Bạn có muốn lưu điểm đã sửa?", "Lưu", "Không lưu", 2);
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
    setStyleSheet(styleSheet() + QString::fromUtf8(PageStyles::registration));
    body->setContentsMargins(10, 8, 10, 10);
    body->setSpacing(8);
    QHBoxLayout* controls = new QHBoxLayout;
    controls->setSpacing(8);
    QFrame* studentCard = card();
    QVBoxLayout* studentLayout = cardBody(studentCard, 12, 10, 6);
    studentLayout->addWidget(label("1. Xác nhận sinh viên", "sectionTitle"));
    QHBoxLayout* search = new QHBoxLayout;
    studentInput_ = new QLineEdit;
    studentInput_->setObjectName("subjectSearchInput");
    studentInput_->setProperty("invalid", false);
    studentInput_->setPlaceholderText("Nhập mã sinh viên...");
    applyTextValidator(studentInput_);
    QPushButton* find = button("Tìm sinh viên", "primaryButton", "search.svg");
    search->addWidget(studentInput_, 1);
    search->addWidget(find);
    studentLayout->addLayout(search);
    controls->addWidget(studentCard, 3);
    QFrame* termCard = card();
    QVBoxLayout* termLayout = cardBody(termCard, 12, 10, 6);
    termLayout->addWidget(label("2. Chọn học kỳ", "sectionTitle"));
    QHBoxLayout* picks = new QHBoxLayout;
    years_ = new QComboBox;
    years_->setMinimumWidth(165);
    semesters_ = new QComboBox;
    semesters_->setMinimumWidth(120);
    for (int i = 1; i <= 3; ++i) semesters_->addItem("Học kỳ " + n(i), i);
    for (const QPair<const char*, QComboBox*>& pair : {qMakePair("Niên khóa", years_), qMakePair("Học kỳ", semesters_)}) {
        QVBoxLayout* column = new QVBoxLayout;
        column->addWidget(label(pair.first, "filterLabel"));
        column->addWidget(pair.second);
        picks->addLayout(column);
    }
    QPushButton* show = button("Hiển thị lớp đang mở", "primaryButton", "search.svg");
    show->setIconSize({16, 16});
    picks->addWidget(show, 0, Qt::AlignBottom);
    termLayout->addLayout(picks);
    controls->addWidget(termCard, 2);
    body->addLayout(controls);

    QFrame* student = card("studentInfoCard");
    QHBoxLayout* studentInfo = new QHBoxLayout(student);
    studentInfo->setContentsMargins(12, 6, 12, 6);
    studentInfo->setSpacing(10);
    studentInfo->addWidget(iconLabel("student.svg", "#087cf0", 34));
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
    QLabel* openTitle = label("3. Chọn lớp tín chỉ để đăng ký", "sectionTitle");
    openTitle->setWordWrap(true);
    availableLayout->addWidget(openTitle);
    available_ = new Table({"Chọn", "Mã MH", "Tên môn học", "Nhóm", "Đã đăng ký", "Còn trống"},
                           "Không có lớp tín chỉ phù hợp");
    available_->setSelectionMode(QAbstractItemView::NoSelection);
    available_->setFocusPolicy(Qt::NoFocus);
    available_->setMinimumHeight(245);
    available_->fixedColumn(0, 48);
    available_->fixedColumn(1, 75);
    available_->fixedColumn(3, 52);
    available_->fixedColumn(4, 86);
    available_->fixedColumn(5, 78);
    availableLayout->addWidget(available_, 1);
    openCount_ = label("Hiển thị 0 lớp đang mở", "rangeLabel");
    availableLayout->addWidget(openCount_);
    tables->addWidget(openCard, 3);
    QFrame* registeredCard = card();
    QVBoxLayout* registeredLayout = cardBody(registeredCard, 10, 8, 6);
    QLabel* registeredTitle = label("Các lớp đăng ký còn hiệu lực", "sectionTitle");
    registeredTitle->setWordWrap(true);
    registeredLayout->addWidget(registeredTitle);
    registered_ = new Table({"Mã MH", "Tên môn học", "Nhóm"}, "Không có lớp đăng ký còn hiệu lực");
    registered_->setAlternatingRowColors(false);
    registered_->setFocusPolicy(Qt::NoFocus);
    registered_->setMinimumHeight(200);
    registered_->fixedColumn(0, 75);
    registered_->fixedColumn(2, 52);
    registeredLayout->addWidget(registered_, 1);
    registeredCount_ = label("0 lớp đăng ký còn hiệu lực", "rangeLabel");
    registeredLayout->addWidget(registeredCount_);
    tables->addWidget(registeredCard, 2);
    body->addLayout(tables, 1);
    QFrame* note = card("infoBanner");
    QHBoxLayout* noteLayout = new QHBoxLayout(note);
    noteLayout->setContentsMargins(10, 7, 10, 7);
    noteLayout->addWidget(iconLabel("info.svg", "#278df0", 22));
    QLabel* hint = label("Không thể đăng ký hai lớp của cùng một môn trong một học kỳ.");
    hint->setWordWrap(true);
    noteLayout->addWidget(hint, 1);
    body->addWidget(note);

    QHBoxLayout* actions = new QHBoxLayout;
    notice_ = new NotificationBanner;
    notice_->setFixedSize(320, 46);
    QSizePolicy policy = notice_->sizePolicy();
    policy.setRetainSizeWhenHidden(true);
    notice_->setSizePolicy(policy);
    actions->addWidget(notice_);
    actions->addStretch();
    QPushButton* clear = button("Hủy chọn", "registrationClearButton");
    QPushButton* submit = button("Xác nhận đăng ký", "successButton", "registration.svg");
    clear->setFixedSize(200, 46);
    submit->setFixedSize(200, 46);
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
        MangKetQua<string> years;
        LayNienKhoa(dsLTC_, years);
        for (int i = 0; i < years.size(); ++i) box.addItem(q(years[i]), q(years[i]));
        GiaiPhongMangKetQua(years);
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
    MangKetQua<Loptinchi*> openClasses, registeredClasses;
    LayLopDangKy(dsLTC_, student_.toStdString(), year, semester, openClasses, registeredClasses);
    for (int i = 0; i < openClasses.size(); ++i) {
        const Loptinchi& item = *openClasses[i];
        const QString name = q(LayTenMonHoc(dsMonHoc_, item.MAMH));
        int row = available_->addRow({{}, q(item.MAMH), name, n(item.NHOM), n(item.soDangKyHieuLuc),
                                      n(TinhSoChoTrong(item))}, {2});
        QWidget* container = new QWidget;
        QHBoxLayout* layout = new QHBoxLayout(container);
        layout->setContentsMargins(0, 0, 0, 0);
        QRadioButton* radio = new QRadioButton;
        layout->addStretch();
        layout->addWidget(radio);
        layout->addStretch();
        selections_->addButton(radio, item.MALOPTC);
        available_->setCellWidget(row, 0, container);
    }
    for (int i = 0; i < registeredClasses.size(); ++i) {
        const Loptinchi& item = *registeredClasses[i];
        const QString name = q(LayTenMonHoc(dsMonHoc_, item.MAMH));
        registered_->addRow({q(item.MAMH), name, n(item.NHOM)}, {1});
    }
    GiaiPhongMangKetQua(openClasses);
    GiaiPhongMangKetQua(registeredClasses);
    termLoaded_ = true;
    updateTableCounts();
}

void RegistrationPage::updateTableCounts() {
    available_->finishRows();
    registered_->finishRows();
    openCount_->setText(QString("Hiển thị %1 lớp đang mở").arg(available_->rowCount()));
    registeredCount_->setText(QString("%1 lớp đăng ký còn hiệu lực").arg(registered_->rowCount()));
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
    if (confirm(this, "Xác nhận đăng ký", QString("Đăng ký lớp tín chỉ %1 cho %2?")
                .arg(selectedClass_).arg(student_)) != QDialog::Accepted) return;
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
