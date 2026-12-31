#pragma once

#include <QtWidgets>
#include <initializer_list>
#include "KhaiBao.h"

namespace UiText {
inline QString q(const std::string& text) { return QString::fromStdString(text); }
inline QString n(int value) { return QString::number(value); }
}

QVBoxLayout* column(QWidget* parent, int horizontal, int vertical, int spacing);
QHBoxLayout* toolbar(QWidget* parent, int spacing = 8);
QPixmap iconPixmap(const QString& file, const QString& tint = "#ffffff", int size = 28);
QLabel* iconLabel(const QString& file, const QString& tint, int size);
QPushButton* button(const QString& text, const char* name, const QString& icon = {},
                    const QString& tint = "#ffffff");
QLabel* label(const QString& text, const char* name = "");
QWidget* field(const QString& caption, QWidget* widget);
QFrame* card(const char* name = "subjectCard");
void setInvalid(QWidget* widget, bool invalid);
void applyTextValidator(QLineEdit* input);
QString soNhom(int nhom);

class SidebarNavButton : public QPushButton {
public:
    explicit SidebarNavButton(const QString& text);
protected:
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void focusInEvent(QFocusEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
private:
    bool keyboardFocus_ = false;
};

class Table : public QTableWidget {
public:
    explicit Table(std::initializer_list<QString> headers, const QString& empty = "Không có dữ liệu");
    void clearRows();
    void setHeaders(const QString headers[], int count);
    void setHeaders(std::initializer_list<QString> headers);
    int addRow(const QString values[], int count, std::initializer_list<int> left = {});
    int addRow(std::initializer_list<QString> values, std::initializer_list<int> left = {});
    void finishRows();
    void fixedColumn(int column, int width);
    void setStatus(int row, int column, const QString& text, bool active);
protected:
    void resizeEvent(QResizeEvent* event) override;
private:
    QLabel* empty_;
};

enum class NoticeKind { Success, Error, Warning, Info };
class NotificationBanner : public QFrame {
    Q_OBJECT
public:
    NotificationBanner();
    explicit NotificationBanner(QHBoxLayout* row);
    void message(const QString& text, NoticeKind kind = NoticeKind::Error, int duration = 3000);
private:
    QLabel* icon_;
    QLabel* message_;
    QTimer timer_;
};

int confirm(QWidget* parent, const QString& title, const QString& message,
            bool destructive, const QString& confirmText = "Xác nhận", const QString& cancelText = "Hủy",
            int cancelResult = QDialog::Rejected, QWidget* content = nullptr);

class EditorPanel : public QWidget {
public:
    explicit EditorPanel(QScrollArea* content);
    void open(QWidget* form);
    void closePanel(bool immediate = false);
protected:
    void resizeEvent(QResizeEvent* event) override;
    void hideEvent(QHideEvent* event) override;
private:
    void position();
    void discard();
    QScrollArea* content_;
    QFrame* panel_;
    QVBoxLayout* panelLayout_;
    QWidget* form_ = nullptr;
    QVariantAnimation animation_;
    double progress_ = 0;
    bool closing_ = false;
};

class Page : public QWidget {
    Q_OBJECT
public:
    enum DataPart : unsigned {
        Subjects = 1, Students = 2, CreditClasses = 4, Registrations = 8, Scores = 16, ClassList = 32
    };
    Page(const PhienBanDuLieu& versions, unsigned dependencies, bool dashboard = false);
    virtual void refresh() = 0;
    void select(const QString& id);
signals:
    void navigationRequested(const QString& id);
protected:
    bool needsRefresh() const;
    bool needsRefresh(unsigned dependencies) const;
    void markRefreshed();
    QVBoxLayout* body;
    QVBoxLayout* mainColumn;
    QHBoxLayout* topBar;
    EditorPanel* editor = nullptr;
private:
    const PhienBanDuLieu& versions_;
    unsigned dependencies_;
    PhienBanDuLieu displayedVersions_{};
    bool hasDisplayedData_ = false;
};

class InlineNotice : public QWidget {
public:
    InlineNotice();
    void message(const QString& message);
    void dismiss();
    QSize sizeHint() const override { return {280, 40}; }
protected:
    void resizeEvent(QResizeEvent* event) override;
    void hideEvent(QHideEvent* event) override;
private:
    void position();
    QFrame* banner_;
    QLabel* message_;
    QVariantAnimation animation_;
    QTimer timer_;
    double progress_ = 0;
};
