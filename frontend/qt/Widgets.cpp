#include "Widgets.h"
#include "PageStyles.h"

#include <QSvgRenderer>
#include <QSvgWidget>
#include <algorithm>

QVBoxLayout* column(QWidget* parent, int horizontal, int vertical, int spacing) {
    auto* layout = new QVBoxLayout(parent);
    layout->setContentsMargins(horizontal, vertical, horizontal, vertical);
    layout->setSpacing(spacing);
    return layout;
}

QHBoxLayout* toolbar(QWidget* parent, int spacing) {
    auto* layout = new QHBoxLayout(parent);
    layout->setContentsMargins(6, 6, 6, 6);
    layout->setSpacing(spacing);
    return layout;
}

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

QString soNhom(int nhom) {
    return QString::number(nhom).rightJustified(2, '0');
}

SidebarNavButton::SidebarNavButton(const QString& text) : QPushButton(text) {
    setCheckable(true);
    setFixedHeight(46);
    setCursor(Qt::PointingHandCursor);
    setAttribute(Qt::WA_Hover);
    setStyleSheet("font-family: \"Segoe UI\"; font-size: 16px; font-weight: 600; background: transparent; "
                  "border: none; padding: 0; min-height: 46px; max-height: 46px;");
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
        painter.fillRect(rect(), QColor(isDown() ? "#0847a7" : "#0756db"));
    } else if (underMouse()) {
        painter.fillRect(rect(), QColor("#163660"));
    }
    const int size = iconSize().width();
    icon().paint(&painter, 16, (height() - size) / 2, size, size);
    QFont type("Segoe UI");
    type.setPixelSize(16);
    type.setWeight(selected ? QFont::Bold : QFont::DemiBold);
    painter.setFont(type);
    painter.setPen(QColor("#f8fbff"));
    painter.drawText(QRectF(55, 0, width() - 59, height()), Qt::AlignLeft | Qt::AlignVCenter, text());
    if (hasFocus() && keyboardFocus_) {
        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(QColor("#c4e8ff"), 1, Qt::DotLine));
        painter.drawRect(bounds.adjusted(3, 3, -3, -3));
    }
}

Table::Table(std::initializer_list<QString> headers, const QString& empty)
    : QTableWidget(0, static_cast<int>(headers.size())), empty_(label(empty, "emptyTableLabel")) {
    setHeaders(headers);
    verticalHeader()->hide();
    verticalHeader()->setDefaultSectionSize(33);
    horizontalHeader()->setFixedHeight(38);
    horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    setWordWrap(false);
    setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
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
    return row;
}
void Table::setStatus(int row, int column, const QString& text, bool active) {
    QTableWidgetItem* status = item(row, column);
    if (!status) {
        status = new QTableWidgetItem;
        status->setFlags(status->flags() & ~Qt::ItemIsEditable);
        setItem(row, column, status);
    }
    status->setText(text);
    status->setTextAlignment(Qt::AlignCenter);
    status->setForeground(QColor(active ? "#078232" : "#db2437"));
    QFont emphasis = font();
    emphasis.setBold(true);
    status->setFont(emphasis);
}

void Table::finishRows() { empty_->setVisible(rowCount() == 0); empty_->raise(); }
void Table::fixedColumn(int column, int width) {
    horizontalHeader()->setSectionResizeMode(column, QHeaderView::Fixed);
    setColumnWidth(column, width);
}

namespace {
class NoticeText : public QLabel {
protected:
    void paintEvent(QPaintEvent* event) override {
        if (wordWrap() || fontMetrics().horizontalAdvance(text()) <= contentsRect().width()) {
            QLabel::paintEvent(event);
            return;
        }
        QPainter painter(this);
        painter.setPen(palette().color(QPalette::WindowText));
        painter.drawText(contentsRect(), Qt::AlignLeft | Qt::AlignVCenter,
                         fontMetrics().elidedText(text(), Qt::ElideRight, contentsRect().width()));
    }
};
}

NotificationBanner::NotificationBanner(QHBoxLayout* row) : NotificationBanner() {
    // Giữ chỗ trong hàng khi ẩn, không để độ dài thông báo làm dịch các nút.
    auto* space = new QWidget;
    space->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    space->setFixedHeight(36);
    auto* layout = new QHBoxLayout(space);
    layout->setContentsMargins(0, 0, 0, 0);
    message_->setWordWrap(false);
    message_->setMinimumWidth(1);
    layout->addWidget(this, 0, Qt::AlignCenter);
    row->addWidget(space, 1);
}

NotificationBanner::NotificationBanner() {
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(7, 4, 3, 4);
    layout->setSpacing(4);
    icon_ = label({});
    icon_->setFixedSize(18, 18);
    icon_->setAlignment(Qt::AlignCenter);
    message_ = new NoticeText;
    message_->setObjectName("noticeMessage");
    message_->setTextFormat(Qt::PlainText);
    message_->setWordWrap(true);
    layout->addWidget(icon_);
    layout->addWidget(message_, 1);
    QPushButton* close = button("×", "noticeClose");
    close->setAccessibleName("Đóng thông báo");
    close->setFixedSize(22, 22);
    connect(close, &QPushButton::clicked, this, &QWidget::hide);
    layout->addWidget(close);
    timer_.setSingleShot(true);
    connect(&timer_, &QTimer::timeout, this, &QWidget::hide);
    hide();
}
void NotificationBanner::message(const QString& text, NoticeKind kind, int duration) {
    const QString colors[][5] = {
        {"", "#ecfdf5", "#a7f3d0", "#059669", "#047857"},
        {"prohibited.svg", "#fef2f2", "#fecaca", "#dc2626", "#b91c1c"},
        {"warning.svg", "#fffbeb", "#fde68a", "#d97706", "#92400e"},
        {"info.svg", "#eff6ff", "#bfdbfe", "#2563eb", "#1d4ed8"}
    };
    const QString* color = colors[static_cast<int>(kind)];
    setStyleSheet(QString("NotificationBanner { background: %1; border: 1px solid %2; border-radius: 5px; }"
                          "QLabel#noticeMessage, QPushButton#noticeClose { color: %3; }")
                  .arg(color[1], color[2], color[4]));
    if (kind == NoticeKind::Success) icon_->setText("✓");
    else icon_->setPixmap(iconPixmap(color[0], color[3], 18));
    setToolTip(text);
    message_->setText(text);
    show();
    timer_.start(duration);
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
    block->setFixedHeight(84);
    QHBoxLayout* row = new QHBoxLayout(block);
    row->setContentsMargins(14, 6, 10, 9);
    row->setSpacing(10);
    QLabel* logo = label("PTIT", "brandWordmark");
    row->addWidget(logo);
    QFrame* separator = new QFrame;
    separator->setFixedSize(1, 28);
    separator->setStyleSheet("background: #7185a5; border: none;");
    row->addWidget(separator);
    row->addWidget(label("QUẢN LÝ\nTÍN CHỈ", "brandSubtitle"), 1);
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
    QFrame* sidebar = card(dashboard ? "dashboardSidebar" : "subjectSidebar");
    sidebar->setFixedWidth(198);
    QVBoxLayout* navigation = new QVBoxLayout(sidebar);
    navigation->setContentsMargins(0, 0, 0, 0);
    navigation->setSpacing(0);
    navigation->addWidget(brand());
    const char* entries[][3] = {
        {"dashboard", "home.svg", "Trang chủ"},
        {"student", "erp_users.svg", "Lớp & Sinh viên"},
        {"subject", "erp_book.svg", "Môn học"},
        {"credit_class", "erp_graduation.svg", "Lớp tín chỉ"},
        {"registration", "erp_calendar.svg", "Đăng ký học"},
        {"score", "erp_pencil.svg", "Nhập điểm"},
        {"report", "erp_chart.svg", "Báo cáo"}
    };
    for (const auto& entry : entries) {
        QString id = entry[0];
        SidebarNavButton* nav = new SidebarNavButton(entry[2]);
        nav->setObjectName(dashboard ? "sidebarNavButton" : "subjectNavButton");
        nav->setProperty("pageId", id);
        nav->setIcon(QIcon(iconPixmap(entry[1], "#f8fbff", 24)));
        nav->setIconSize({24, 24});
        connect(nav, &QPushButton::clicked, this, [this, id] { select(id); emit navigationRequested(id); });
        navigation->addWidget(nav);
    }
    navigation->addStretch();
    root->addWidget(sidebar);
    QWidget* right = new QWidget;
    right->setObjectName(dashboard ? "dashboardRight" : "subjectRight");
    mainColumn = new QVBoxLayout(right);
    mainColumn->setContentsMargins(0, 0, 0, 0);
    mainColumn->setSpacing(0);
    QFrame* top = card("topbar");
    top->setFixedHeight(50);
    topBar = new QHBoxLayout(top);
    topBar->setContentsMargins(16, 8, 16, 8);
    topBar->addWidget(label("PTIT - HỆ THỐNG QUẢN LÝ ĐÀO TẠO", "topbarTitle"));
    topBar->addStretch();
    mainColumn->addWidget(top);
    QScrollArea* scroll = new QScrollArea;
    scroll->setObjectName(dashboard ? "dashboardScroll" : "subjectScroll");
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    QWidget* content = new QWidget;
    content->setObjectName(dashboard ? "dashboardContent" : "subjectContent");
    body = new QVBoxLayout(content);
    body->setContentsMargins(12, 10, 12, 8);
    body->setSpacing(8);
    scroll->setWidget(content);
    if (dashboard) mainColumn->addWidget(scroll, 1);
    else { editor = new EditorPanel(scroll); mainColumn->addWidget(editor, 1); }
    root->addWidget(right, 1);
    setStyleSheet(QString::fromUtf8(PageStyles::erp));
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
            bool destructive, const QString& confirmText, const QString& cancelText,
            int cancelResult, QWidget* content) {
    QDialog dialog(parent);
    dialog.setWindowTitle(title);
    dialog.setObjectName("erpDialog");
    dialog.setStyleSheet(QString::fromUtf8(PageStyles::erp));
    if (content) dialog.resize(720, 420);
    else dialog.setFixedWidth(450);

    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(12);
    layout->addWidget(label(title, "dialogTitle"));
    QLabel* text = label(message, "dialogMessage");
    text->setTextFormat(Qt::PlainText);
    text->setWordWrap(true);
    layout->addWidget(text);
    if (content) layout->addWidget(content, 1);

    QHBoxLayout* actions = new QHBoxLayout;
    actions->addStretch();
    QPushButton* accept = button(confirmText, destructive ? "dangerButton" : "primaryButton");
    if (!cancelText.isEmpty()) {
        QPushButton* cancel = button(cancelText, "secondaryButton");
        QObject::connect(cancel, &QPushButton::clicked, &dialog, [&dialog, cancelResult] { dialog.done(cancelResult); });
        actions->addWidget(cancel);
        cancel->setDefault(destructive);
        if (destructive) cancel->setFocus();
    }
    QObject::connect(accept, &QPushButton::clicked, &dialog, &QDialog::accept);
    actions->addWidget(accept);
    layout->addLayout(actions);
    if (!destructive) accept->setDefault(true);
    if (!content) dialog.setFixedHeight(layout->totalHeightForWidth(dialog.width()));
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
    message_->setObjectName("noticeMessage");
    message_->setTextFormat(Qt::PlainText);
    row->addWidget(message_);
    banner_->setStyleSheet("QFrame#inlineNotice { background: #fff1f2; border: 1px solid #fecdd3; border-radius: 6px; }"
                          "QFrame#inlineNotice QLabel { color: #b91c1c; background: transparent; border: none; }");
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
