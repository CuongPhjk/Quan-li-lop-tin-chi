#include "Widgets.h"
#include "PageStyles.h"
#include <array>

#include <QSvgRenderer>
#include <QSvgWidget>
#include <algorithm>

QPixmap iconPixmap(const QString& file, const QString& tint, int size) {
    QFile resource(":/ptit/icons/" + file);
    if (!resource.open(QIODevice::ReadOnly)) return {};
    QByteArray data = resource.readAll();
    data.replace("currentColor", tint.toUtf8());
    QPixmap pixels(size * 2, size * 2);
    pixels.fill(Qt::transparent);
    QPainter painter(&pixels);
    QSvgRenderer renderer(data);
    renderer.render(&painter);
    painter.end();
    pixels.setDevicePixelRatio(2);
    return pixels;
}

QLabel* label(const QString& text, const char* name) {
    QLabel* result = new QLabel(text);
    result->setObjectName(QString::fromLatin1(name));
    return result;
}

QLabel* iconLabel(const QString& file, const QString& tint, int size) {
    QLabel* result = label({});
    result->setFixedSize(size, size);
    result->setPixmap(iconPixmap(file, tint, size));
    result->setAlignment(Qt::AlignCenter);
    result->setStyleSheet("background: transparent; border: none;");
    return result;
}

QPushButton* button(const QString& text, const char* name, const QString& icon,
                    const QString& tint) {
    QPushButton* result = new QPushButton(text);
    result->setObjectName(QString::fromLatin1(name));
    result->setCursor(Qt::PointingHandCursor);
    if (!icon.isEmpty()) {
        result->setIcon(QIcon(iconPixmap(icon, tint, 20)));
        result->setIconSize({20, 20});
    }
    return result;
}

QWidget* field(const QString& caption, QWidget* widget) {
    QWidget* result = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(result);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(5);
    layout->addWidget(label(caption, "filterLabel"));
    layout->addWidget(widget);
    return result;
}

QFrame* card(const char* name) {
    QFrame* result = new QFrame;
    result->setObjectName(QString::fromLatin1(name));
    return result;
}

QWidget* badge(const QString& text, const QString& tone, int minimum, bool credit) {
    const QHash<QString, std::array<QString, 3>> colors{
        {"green", {"#dcfce7", "#15803d", "#86efac"}},
        {"yellow", {"#fef3c7", "#b45309", "#fcd34d"}},
        {"red", {"#fee2e2", "#dc2626", "#fca5a5"}},
        {"blue", {"#dbeafe", "#1d4ed8", "#93c5fd"}}
    };
    std::array<QString, 3> palette = colors.value(tone, colors["blue"]);
    QWidget* widget = new QWidget;
    QHBoxLayout* row = new QHBoxLayout(widget);
    row->setContentsMargins(4, credit ? 3 : 2, 4, credit ? 3 : 2);
    QLabel* value = label(text);
    value->setAlignment(Qt::AlignCenter);
    value->setMinimumWidth(minimum);
    value->setFixedHeight(26);
    value->setStyleSheet(QString("QLabel { color: %2; background: %1; border: 1px solid %3;"
                                 "border-radius: 12px; padding: 1px %4px; font-size: 12px;"
                                 "font-weight: 600; }").arg(palette[0], palette[1], palette[2]).arg(credit ? 10 : 8));
    row->addStretch();
    row->addWidget(value);
    row->addStretch();
    return widget;
}

void setInvalid(QWidget* widget, bool invalid) {
    widget->setProperty("invalid", invalid);
    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
    widget->update();
}

namespace {
class TextInputValidator : public QValidator {
public:
    using QValidator::QValidator;
    State validate(QString& value, int&) const override {
        if (value.isEmpty()) return Intermediate;
        return value.startsWith(' ') || value.contains("  ") ? Invalid : Acceptable;
    }
};
}
void applyTextValidator(QLineEdit* input) {
    input->setValidator(new TextInputValidator(input));
}

CampusBackground::CampusBackground(bool header)
    : header_(header), image_(header ? ":/ptit/images/background1.png" : ":/ptit/images/background_bar.png") {}

void CampusBackground::paintEvent(QPaintEvent* event) {
    QFrame::paintEvent(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.fillRect(rect(), QColor(header_ ? "#f3f9fd" : "#123f68"));
    if (!image_.isNull() && width() && height()) {
        const double scale = qMax(double(width()) / image_.width(), double(height()) / image_.height());
        const double w = width() / scale, h = height() / scale;
        painter.drawPixmap(QRectF(rect()), image_, {(image_.width() - w) / 2,
            (image_.height() - h) * (header_ ? .42 : .5), w, h});
    }
    if (header_) {
        QLinearGradient fade(0, 0, width(), 0);
        fade.setColorAt(0, QColor(243, 249, 253, 250));
        fade.setColorAt(.35, QColor(243, 249, 253, 230));
        fade.setColorAt(.7, QColor(243, 249, 253, 65));
        fade.setColorAt(1, QColor(243, 249, 253, 30));
        painter.fillRect(rect(), fade);
    }
}

SidebarNavButton::SidebarNavButton(const QString& text) : QPushButton(text) {
    setCheckable(true);
    setFixedHeight(48);
    setCursor(Qt::PointingHandCursor);
    setAttribute(Qt::WA_Hover);
    setStyleSheet("font-family: \"Segoe UI\"; font-size: 14px; background: transparent; "
                  "border: none; padding: 0; min-height: 48px; max-height: 48px;");
}
void SidebarNavButton::enterEvent(QEnterEvent* event) { QPushButton::enterEvent(event); update(); }
void SidebarNavButton::leaveEvent(QEvent* event) { QPushButton::leaveEvent(event); update(); }
void SidebarNavButton::focusInEvent(QFocusEvent* event) {
    Qt::FocusReason reason = event->reason();
    keyboardFocus_ = reason == Qt::TabFocusReason || reason == Qt::BacktabFocusReason
                     || reason == Qt::ShortcutFocusReason;
    QPushButton::focusInEvent(event);
    update();
}
void SidebarNavButton::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    QRectF bounds = QRectF(rect()).adjusted(1, 1, -1, -1);
    const bool selected = isChecked();
    if (selected || isDown()) {
        QLinearGradient fill(0, 0, width(), height());
        fill.setColorAt(0, QColor(isDown() ? "#087acf" : "#159dff"));
        fill.setColorAt(1, QColor("#086bd8"));
        painter.setBrush(fill);
        painter.setPen(QPen(QColor("#42afff"), 1));
        painter.drawRoundedRect(bounds, 7, 7);
    } else if (underMouse()) {
        painter.setBrush(QColor(29, 133, 236, 95));
        painter.setPen(QPen(QColor(110, 192, 255, 90), 1));
        painter.drawRoundedRect(bounds, 7, 7);
    }
    if (selected) {
        painter.setPen(Qt::NoPen);
        for (QPoint glow : {QPoint(9, 30), QPoint(6, 65), QPoint(3, 255)}) {
            painter.setBrush(QColor(185, 239, 255, glow.y()));
            painter.drawRoundedRect(QRectF(3, 10, glow.x(), height() - 20), 1.5, 1.5);
        }
        painter.setPen(QPen(QColor("#e8f7ff"), 1.7, Qt::SolidLine, Qt::RoundCap));
        double x = width() - 18, y = height() / 2.;
        painter.drawLine(QPointF(x - 3, y - 4), QPointF(x + 1, y));
        painter.drawLine(QPointF(x + 1, y), QPointF(x - 3, y + 4));
    }
    icon().paint(&painter, 14, (height() - 25) / 2, 25, 25);
    QFont type = font();
    type.setBold(selected);
    painter.setFont(type);
    painter.setPen(QColor(selected ? "#ffffff" : "#dcecff"));
    painter.drawText(QRectF(53, 0, width() - 80, height()), Qt::AlignLeft | Qt::AlignVCenter, text());
    if (hasFocus() && keyboardFocus_) {
        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(QColor("#c4e8ff"), 1, Qt::DotLine));
        painter.drawRoundedRect(bounds.adjusted(3, 3, -3, -3), 5, 5);
    }
}

Table::Table(std::initializer_list<QString> headers, const QString& empty, const char* emptyName)
    : QTableWidget(0, static_cast<int>(headers.size())), empty_(label(empty, emptyName)) {
    setHeaders(headers);
    verticalHeader()->hide();
    verticalHeader()->setDefaultSectionSize(38);
    horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    setEditTriggers(NoEditTriggers);
    setSelectionBehavior(SelectRows);
    setSelectionMode(SingleSelection);
    setAlternatingRowColors(true);
    empty_->setParent(viewport());
    empty_->setAlignment(Qt::AlignCenter);
    empty_->setAttribute(Qt::WA_TransparentForMouseEvents);
    finishRows();
}
void Table::resizeEvent(QResizeEvent* event) {
    QTableWidget::resizeEvent(event);
    empty_->setGeometry(viewport()->rect());
    if (pageCapacity_) fitPageRows(pageCapacity_, preferredHeight_);
}
void Table::clearRows() { setRowCount(0); }
void Table::setHeaders(const QString headers[], int count) {
    setColumnCount(count);
    for (int i = 0; i < count; ++i) {
        if (QTableWidgetItem* item = horizontalHeaderItem(i)) item->setText(headers[i]);
        else setHorizontalHeaderItem(i, new QTableWidgetItem(headers[i]));
    }
}
void Table::setHeaders(std::initializer_list<QString> headers) {
    setHeaders(headers.begin(), static_cast<int>(headers.size()));
}
int Table::addRow(std::initializer_list<QString> values, std::initializer_list<int> left) {
    return addRow(values.begin(), static_cast<int>(values.size()), left);
}
int Table::addRow(const QString values[], int count, std::initializer_list<int> left) {
    int row = rowCount();
    insertRow(row);
    for (int i = 0; i < qMin(count, columnCount()); ++i) {
        QTableWidgetItem* item = new QTableWidgetItem(values[i]);
        const bool alignLeft = std::find(left.begin(), left.end(), i) != left.end();
        item->setTextAlignment(Qt::AlignVCenter | (alignLeft ? Qt::AlignLeft : Qt::AlignHCenter));
        item->setFlags(item->flags() & ~Qt::ItemIsEditable);
        setItem(row, i, item);
    }
    setRowHeight(row, 38);
    return row;
}
void Table::finishRows() { empty_->setVisible(rowCount() == 0); empty_->raise(); }
void Table::fixedColumn(int column, int width) {
    horizontalHeader()->setSectionResizeMode(column, QHeaderView::Fixed);
    setColumnWidth(column, width);
}

NotificationBanner::NotificationBanner(bool dismissible, int duration) : duration_(duration) {
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(14, 10, 14, 10);
    layout->setSpacing(10);
    icon_ = label({});
    message_ = label({});
    message_->setWordWrap(true);
    layout->addWidget(icon_);
    layout->addWidget(message_, 1);
    if (dismissible) {
        QPushButton* close = button("✕", "");
        close->setStyleSheet("QPushButton { border: none; background: transparent; color: #94a3b8;"
                            "font-size: 12px; font-weight: bold; padding: 2px 6px; border-radius: 4px; }"
                            "QPushButton:hover { background: rgba(0,0,0,0.06); color: #475569; }");
        connect(close, &QPushButton::clicked, this, &QWidget::hide);
        layout->addWidget(close);
    }
    timer_.setSingleShot(true);
    connect(&timer_, &QTimer::timeout, this, &QWidget::hide);
    hide();
}
void NotificationBanner::message(const QString& text, NoticeKind kind, int duration) {
    const QString colors[][5] = {
        {"✓", "#ecfdf5", "#a7f3d0", "#059669", "#047857"},
        {"✕", "#fef2f2", "#fecaca", "#dc2626", "#b91c1c"},
        {"⚠", "#fffbeb", "#fde68a", "#d97706", "#b45309"},
        {"ℹ", "#eff6ff", "#bfdbfe", "#2563eb", "#1d4ed8"}
    };
    const QString* color = colors[static_cast<int>(kind)];
    setStyleSheet(QString("NotificationBanner { background-color: %1; border: 1px solid %2; border-radius: 8px; }")
                  .arg(color[1], color[2]));
    icon_->setText(color[0]);
    icon_->setStyleSheet("color: " + color[3] + "; font-size: 16px; font-weight: bold; background: transparent;");
    message_->setText(text);
    message_->setStyleSheet("color: " + color[4] + "; font-size: 13px; background: transparent;");
    show();
    const int timeout = duration < 0 ? duration_ : duration;
    if (timeout > 0) timer_.start(timeout);
}

EditorPanel::EditorPanel(QScrollArea* content)
    : content_(content), panel_(new QFrame(this)), panelLayout_(new QVBoxLayout(panel_)) {
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    content_->setParent(this);
    panel_->setObjectName("editorPanel");
    panel_->setStyleSheet("QFrame#editorPanel { background: white; border-left: 1px solid #d8e2ef; }");
    panelLayout_->setContentsMargins(1, 0, 0, 0);
    panel_->hide();
    animation_.setDuration(230);
    animation_.setEasingCurve(QEasingCurve::InOutCubic);
    connect(&animation_, &QVariantAnimation::valueChanged, this, [this](const QVariant& value) {
        progress_ = value.toDouble();
        position();
    });
    connect(&animation_, &QVariantAnimation::finished, this, [this] {
        if (closing_) { panel_->hide(); discard(); }
    });
}
void EditorPanel::open(QWidget* form) {
    animation_.stop();
    discard();
    form_ = form;
    panelLayout_->addWidget(form_);
    closing_ = false;
    panel_->show();
    panel_->raise();
    form_->show();
    animation_.setStartValue(progress_);
    animation_.setEndValue(1.);
    animation_.start();
    form_->setFocus();
}
void EditorPanel::closePanel(bool immediate) {
    animation_.stop();
    closing_ = true;
    if (immediate) {
        progress_ = 0;
        position();
        panel_->hide();
        discard();
    } else {
        animation_.setStartValue(progress_);
        animation_.setEndValue(0.);
        animation_.start();
    }
}
void EditorPanel::discard() {
    if (!form_) return;
    panelLayout_->removeWidget(form_);
    form_->hide();
    form_->deleteLater();
    form_ = nullptr;
}
void EditorPanel::position() {
    int panelWidth = qMin(390, width());
    int revealed = qRound(panelWidth * progress_);
    int minimum = qMax(820, content_->widget()->minimumSizeHint().width());
    bool overlay = width() < minimum + panelWidth;
    content_->setGeometry(0, 0, width() - (overlay ? 0 : revealed), height());
    panel_->setGeometry(width() - revealed, 0, panelWidth, height());
}
void EditorPanel::resizeEvent(QResizeEvent* event) { QWidget::resizeEvent(event); position(); }
void EditorPanel::hideEvent(QHideEvent* event) { closePanel(true); QWidget::hideEvent(event); }

namespace {
QWidget* brand() {
    QWidget* block = new QWidget;
    block->setFixedHeight(170);
    QVBoxLayout* layout = new QVBoxLayout(block);
    layout->setContentsMargins(14, 8, 8, 6);
    layout->setSpacing(4);
    QLabel* logo = label({});
    logo->setFixedSize(58, 74);
    QPixmap pixmap(":/ptit/images/ptit_logo.png");
    if (!pixmap.isNull()) {
        int w = pixmap.width(), h = pixmap.height();
        pixmap = pixmap.copy(qRound(w*.312), qRound(h*.235), qRound(w*.372), qRound(h*.468));
        pixmap.setMask(pixmap.createMaskFromColor(Qt::white, Qt::MaskInColor));
        logo->setPixmap(pixmap.scaled(58, 74, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    layout->addWidget(logo, 0, Qt::AlignLeft);
    QLabel* title = label("QUẢN LÝ TÍN CHỈ\nVÀ SINH VIÊN", "brandSubtitle");
    title->setStyleSheet("color: #e0f1ff; background: transparent; border: none; font-family: \"Segoe UI\";"
                         "font-size: 13px; font-weight: 700;");
    layout->addWidget(title);
    QLabel* english = label("Posts and Telecommunications\nInstitute of Technology", "brandEnglish");
    english->setStyleSheet("color: #7eb9df; background: transparent; border: none; font-family: \"Segoe UI\";"
                           "font-size: 9px; font-weight: 400;");
    layout->addWidget(english);
    layout->addStretch();
    QFrame* separator = new QFrame;
    separator->setFixedHeight(1);
    separator->setStyleSheet("background: rgba(157, 210, 255, 100); border: none;");
    layout->addWidget(separator);
    return block;
}
}

Page::Page(const PhienBanDuLieu& versions, unsigned dependencies, bool dashboard)
    : versions_(versions), dependencies_(dependencies) {
    setObjectName(dashboard ? "dashboardPage" : "subjectPage");
    setMinimumSize(1050, 680);
    QHBoxLayout* root = new QHBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);
    CampusBackground* sidebar = new CampusBackground;
    sidebar->setObjectName(dashboard ? "dashboardSidebar" : "subjectSidebar");
    sidebar->setFixedWidth(210);
    QVBoxLayout* navigation = new QVBoxLayout(sidebar);
    navigation->setContentsMargins(10, 8, 10, 16);
    navigation->setSpacing(7);
    navigation->addWidget(brand());
    const char* entries[][3] = {
        {"dashboard", "home.svg", "Trang chủ"}, {"student", "class.svg", "Lớp & Sinh viên"},
        {"subject", "subject.svg", "Môn học"}, {"credit_class", "credit_class.svg", "Lớp tín chỉ"},
        {"registration", "registration.svg", "Đăng ký học"}, {"score", "score.svg", "Nhập điểm"},
        {"report", "file_text.svg", "Báo cáo"}
    };
    const int count = sizeof(entries) / sizeof(entries[0]);
    for (int i = 0; i < count; ++i) {
        const char* const* entry = entries[i];
        QString id = entry[0];
        SidebarNavButton* nav = new SidebarNavButton(entry[2]);
        nav->setObjectName(dashboard ? "sidebarNavButton" : "subjectNavButton");
        nav->setProperty("pageId", id);
        nav->setIcon(QIcon(iconPixmap(entry[1], "#ffffff", 25)));
        nav->setIconSize({25, 25});
        connect(nav, &QPushButton::clicked, this, [this, id] { select(id); emit navigationRequested(id); });
        navigation->addWidget(nav);
    }
    navigation->addStretch();
    if (dashboard) {
        QFrame* line = new QFrame;
        line->setFixedHeight(1);
        line->setStyleSheet("background: #6690b1; border: none;");
        navigation->addWidget(line);
    }
    root->addWidget(sidebar);
    QWidget* right = new QWidget;
    right->setObjectName(dashboard ? "dashboardRight" : "subjectRight");
    QVBoxLayout* layout = new QVBoxLayout(right);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    CampusBackground* top = new CampusBackground(true);
    top->setObjectName("topbar");
    top->setFixedHeight(56);
    QHBoxLayout* bar = new QHBoxLayout(top);
    bar->setContentsMargins(16, 8, 16, 8);
    bar->addWidget(label("PTIT - HỆ THỐNG QUẢN LÝ ĐÀO TẠO", "topbarTitle"));
    bar->addStretch();
    top->setStyleSheet("QFrame#topbar { background: transparent; border: none; }"
                      "QLabel#topbarTitle { background: transparent; color: #12345b; font-size: 21px; font-weight: 700; }");
    layout->addWidget(top);
    QScrollArea* scroll = new QScrollArea;
    scroll->setObjectName(dashboard ? "dashboardScroll" : "subjectScroll");
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    QWidget* content = new QWidget;
    content->setObjectName(dashboard ? "dashboardContent" : "subjectContent");
    body = new QVBoxLayout(content);
    body->setContentsMargins(14, 12, 14, 14);
    body->setSpacing(dashboard ? 15 : 10);
    scroll->setWidget(content);
    if (dashboard) layout->addWidget(scroll, 1);
    else { editor = new EditorPanel(scroll); layout->addWidget(editor, 1); }
    root->addWidget(right, 1);
    setStyleSheet(QString::fromUtf8(dashboard ? PageStyles::dashboard : PageStyles::subject));
}
bool Page::needsRefresh() const {
    return needsRefresh(dependencies_);
}

bool Page::needsRefresh(unsigned dependencies) const {
    return !hasDisplayedData_
        || ((dependencies & Subjects) && versions_.monHoc != displayedVersions_.monHoc)
        || ((dependencies & ClassList) && versions_.danhSachLop != displayedVersions_.danhSachLop)
        || ((dependencies & Students) && versions_.lopSinhVien != displayedVersions_.lopSinhVien)
        || ((dependencies & CreditClasses) && versions_.lopTinChi != displayedVersions_.lopTinChi)
        || ((dependencies & Registrations) && versions_.dangKy != displayedVersions_.dangKy)
        || ((dependencies & Scores) && versions_.diem != displayedVersions_.diem);
}

void Page::markRefreshed() {
    displayedVersions_ = versions_;
    hasDisplayedData_ = true;
}

void Page::select(const QString& id) {
    for (QPushButton* btn : findChildren<QPushButton*>()) {
        if (btn->property("pageId").isValid()) btn->setChecked(btn->property("pageId").toString() == id);
    }
}

int confirm(QWidget* parent, const QString& title, const QString& message,
            const QString& confirmText, const QString& cancelText, int cancelResult, QWidget* content) {
    QDialog dialog(parent);
    dialog.setWindowTitle(title);
    dialog.setObjectName("confirmDialog");
    dialog.setModal(true);
    if (content) dialog.resize(680, 440);
    else dialog.setFixedSize(420, 210);
    dialog.setStyleSheet(QString::fromUtf8(PageStyles::confirm_dialog));
    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(30, 25, 30, 25);
    layout->setSpacing(20);
    QLabel* icon = label("⚠", "confirmIcon");
    icon->setAlignment(Qt::AlignCenter);
    layout->addWidget(icon);
    QLabel* text = label(message, "confirmMessage");
    text->setWordWrap(true);
    text->setAlignment(Qt::AlignCenter);
    layout->addWidget(text);
    if (content) layout->addWidget(content, 1);
    else layout->addStretch();
    QHBoxLayout* actions = new QHBoxLayout;
    actions->addStretch();
    QPushButton* cancel = button(cancelText, "cancelButton");
    QPushButton* accept = button(confirmText, "confirmButton");
    QObject::connect(cancel, &QPushButton::clicked, &dialog, [&dialog, cancelResult] { dialog.done(cancelResult); });
    QObject::connect(accept, &QPushButton::clicked, &dialog, &QDialog::accept);
    actions->addWidget(cancel);
    actions->addWidget(accept);
    layout->addLayout(actions);
    return dialog.exec();
}

InlineNotice::InlineNotice() : banner_(new QFrame(this)), message_(label({})) {
    setFixedHeight(40);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    banner_->setObjectName("inlineNotice");
    QHBoxLayout* row = new QHBoxLayout(banner_);
    row->setContentsMargins(10, 6, 12, 6);
    row->setSpacing(8);
    QSvgWidget* icon = new QSvgWidget(":/ptit/icons/prohibited.svg");
    icon->setFixedSize(20, 20);
    row->addWidget(icon);
    message_->setTextFormat(Qt::PlainText);
    row->addWidget(message_);
    banner_->setStyleSheet("QFrame#inlineNotice { background: #fff1f2; border: 1px solid #fecdd3; border-radius: 6px; }"
                          "QFrame#inlineNotice QLabel { color: #dc2626; font-size: 13px; background: transparent; border: none; }");
    banner_->hide();
    animation_.setDuration(220);
    animation_.setEasingCurve(QEasingCurve::OutCubic);
    connect(&animation_, &QVariantAnimation::valueChanged, this, [this](const QVariant& value) {
        progress_ = value.toDouble();
        position();
    });
    timer_.setTimerType(Qt::PreciseTimer);
    timer_.setSingleShot(true);
    connect(&timer_, &QTimer::timeout, this, &InlineNotice::dismiss);
    hide();
}
void InlineNotice::message(const QString& message) {
    dismiss();
    message_->setText(message);
    banner_->setAccessibleName(message);
    show();
    position();
    banner_->show();
    animation_.setStartValue(0.);
    animation_.setEndValue(1.);
    animation_.start();
    timer_.start(2000);
}
void InlineNotice::dismiss() {
    timer_.stop();
    animation_.stop();
    banner_->hide();
    progress_ = 0;
    if (!isHidden()) hide();
}
void InlineNotice::position() {
    const int bannerWidth = qMin(width(), banner_->sizeHint().width());
    banner_->setGeometry(width() - qRound(bannerWidth * progress_), 2, bannerWidth, height() - 4);
}
void InlineNotice::resizeEvent(QResizeEvent* event) { QWidget::resizeEvent(event); position(); }
void InlineNotice::hideEvent(QHideEvent* event) {
    timer_.stop();
    animation_.stop();
    banner_->hide();
    progress_ = 0;
    QWidget::hideEvent(event);
}

void Table::fitPageRows(int capacity, int preferredHeight) {
    pageCapacity_ = capacity;
    preferredHeight_ = preferredHeight;
    int minimum = capacity * 32 + horizontalHeader()->height() + 2 * frameWidth();
    if (horizontalScrollBar()->isVisible()) minimum += horizontalScrollBar()->height();
    if (minimumHeight() != minimum) setMinimumHeight(minimum);
    const int rowHeight = qBound(32, viewport()->height() / capacity, preferredHeight);
    for (int row = 0; row < rowCount(); ++row) if (this->rowHeight(row) != rowHeight) setRowHeight(row, rowHeight);
}

void toast(QWidget* parent, const QString& text, NoticeKind kind) {
    const QString styles[][7] = {
        {"✓", "#ecfdf5", "#a7f3d0", "#059669", "#065f46", "#047857", "Thành công"},
        {"✕", "#fef2f2", "#fecaca", "#dc2626", "#991b1b", "#b91c1c", "Lỗi"},
        {"⚠", "#fffbeb", "#fde68a", "#d97706", "#92400e", "#b45309", "Cảnh báo"},
        {"ℹ", "#eff6ff", "#bfdbfe", "#2563eb", "#1e40af", "#1d4ed8", "Thông báo"}
    };
    const int durations[] = {3000, 4000, 3500, 3000};
    const int index = static_cast<int>(kind);
    const QString* style = styles[index];
    QFrame* frame = new QFrame(parent);
    frame->setWindowFlags(Qt::SubWindow | Qt::FramelessWindowHint);
    frame->setAttribute(Qt::WA_TranslucentBackground);
    frame->setFixedWidth(340);
    frame->setObjectName("toastFrame");
    frame->setStyleSheet(QString(
        "QFrame#toastFrame { background-color: %1; border: 1px solid %2; border-radius: 10px; }"
        "QLabel#toastIcon { color: %3; font-size: 18px; font-weight: bold; background: transparent; }"
        "QLabel#toastTitle { color: %4; font-size: 13px; font-weight: 700; background: transparent; }"
        "QLabel#toastMessage { color: %5; font-size: 12px; background: transparent; }"
        "QPushButton#toastClose { border: none; background: transparent; color: #94a3b8;"
        "font-size: 13px; font-weight: bold; padding: 2px 6px; }"
        "QPushButton#toastClose:hover { background: rgba(0,0,0,0.06); color: #475569; border-radius: 8px; }")
        .arg(style[1], style[2], style[3], style[4], style[5]));
    QHBoxLayout* row = new QHBoxLayout(frame);
    row->setContentsMargins(14, 12, 14, 12);
    row->setSpacing(10);
    QLabel* icon = label(style[0], "toastIcon");
    icon->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    row->addWidget(icon);
    QVBoxLayout* column = new QVBoxLayout;
    column->setSpacing(3);
    column->addWidget(label(style[6], "toastTitle"));
    QLabel* message = label(text, "toastMessage");
    message->setWordWrap(true);
    column->addWidget(message);
    row->addLayout(column, 1);
    QPushButton* close = button("✕", "toastClose");
    row->addWidget(close, 0, Qt::AlignTop);
    QGraphicsOpacityEffect* opacity = new QGraphicsOpacityEffect(frame);
    opacity->setOpacity(0);
    frame->setGraphicsEffect(opacity);
    QPropertyAnimation* fade = new QPropertyAnimation(opacity, "opacity", frame);
    fade->setDuration(250);
    fade->setStartValue(0.);
    fade->setEndValue(1.);
    fade->setEasingCurve(QEasingCurve::OutCubic);
    QTimer* life = new QTimer(frame);
    life->setSingleShot(true);
    QObject::connect(fade, &QPropertyAnimation::finished, life, [life, duration = durations[index]] { life->start(duration); });
    auto dismiss = [frame, opacity, life, fade] {
        if (frame->property("closing").toBool()) return;
        frame->setProperty("closing", true);
        life->stop();
        fade->stop();
        QPropertyAnimation* out = new QPropertyAnimation(opacity, "opacity", frame);
        out->setDuration(200);
        out->setStartValue(opacity->opacity());
        out->setEndValue(0.);
        out->setEasingCurve(QEasingCurve::InCubic);
        QObject::connect(out, &QPropertyAnimation::finished, frame, &QObject::deleteLater);
        out->start();
    };
    QObject::connect(close, &QPushButton::clicked, frame, dismiss);
    QObject::connect(life, &QTimer::timeout, frame, dismiss);
    int y = 20;
    for (QFrame* existing : parent->findChildren<QFrame*>("toastFrame", Qt::FindDirectChildrenOnly))
        if (existing->isVisible()) y += existing->height() + 10;
    frame->move(parent->width() - frame->width() - 20, y);
    frame->show();
    fade->start();
}

