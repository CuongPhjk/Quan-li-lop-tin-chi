#pragma once

namespace PageStyles {
inline constexpr const char* erp = R"qss(
    QWidget#subjectPage, QWidget#subjectRight, QWidget#subjectContent,
    QWidget#dashboardPage, QWidget#dashboardRight, QWidget#dashboardContent {
        background: #edf2f7; color: #12223a; font-family: "Segoe UI";
    }
    QScrollArea#subjectScroll, QScrollArea#dashboardScroll { background: transparent; border: none; }
    QScrollArea#subjectScroll > QWidget > QWidget,
    QScrollArea#dashboardScroll > QWidget > QWidget { background: #edf2f7; }
    QFrame#subjectSidebar, QFrame#dashboardSidebar { background: #081b45; border: none; }
    QLabel#brandWordmark { color: #f01932; font-size: 30px; font-weight: 800; }
    QLabel#brandSubtitle { color: #f8fbff; font-size: 16px; font-weight: 700; }
    QFrame#topbar { background: white; border: none; border-bottom: 1px solid #b7c4d3; }
    QLabel#topbarTitle { color: #101e3c; font-size: 22px; font-weight: 700; }
    QLabel#pageTitle { color: #0d1a32; font-size: 27px; font-weight: 700; }
    QLabel#sectionTitle { color: #101e36; font-size: 17px; font-weight: 700; }
    QDialog#erpDialog { background: #f8fafc; font-family: "Segoe UI"; }
    QDialog#erpDialog QLabel#dialogTitle { color: #0d1a32; font-size: 21px; font-weight: 700; }
    QDialog#erpDialog QLabel#dialogMessage { color: #25384f; font-size: 15px; }
    QLabel#filterLabel { color: #25384f; font-size: 13px; font-weight: 600; }
    QLabel#rangeLabel, QLabel#dashboardTerm { color: #17283f; font-size: 14px; }
    QLabel#noticeMessage, QLabel#fieldError, QLabel#dialogStatus {
        font-family: "Segoe UI"; font-size: 14px; font-weight: 600;
    }
    QPushButton#noticeClose {
        background: transparent; border: none; border-radius: 3px; padding: 0;
        font-family: "Segoe UI"; font-size: 18px; font-weight: 600;
    }
    QPushButton#noticeClose:hover { background: rgba(0,0,0,0.06); }
    QLabel#emptyTableLabel { color: #596c84; font-size: 15px; background: white; }
    QFrame#subjectCard, QFrame#dashboardCard, QFrame#statCard {
        background: white; border: 1px solid #d7e0e9; border-radius: 4px;
    }
    QFrame#toolbar { background: #f8fafc; border: 1px solid #d7e0e9; border-radius: 3px; }
    QFrame#listPanel { background: transparent; border: none; }
    QFrame#studentInfoCard { background: #f5f9ff; border: 1px solid #ccd9e8; border-radius: 4px; }
    QLabel#studentName { color: #101e36; font-size: 16px; font-weight: 700; }
    QLabel#statValue { color: #101e36; font-size: 26px; font-weight: 700; }
    QLabel#statCaption { color: #405773; font-size: 14px; font-weight: 600; }
    QLineEdit, QComboBox {
        background: white; color: #152437; border: 1px solid #bdc9d7;
        border-radius: 4px; min-height: 26px; padding: 3px 8px;
        font-size: 15px; font-weight: 500;
    }
    QComboBox { padding-right: 15px; }
    QComboBox::drop-down { subcontrol-origin: padding; subcontrol-position: top right; width: 26px; border: none; }
    QComboBox::down-arrow { image: url(":/ptit/icons/erp_chevron.svg"); width: 15px; height: 15px; }
    QLineEdit:focus, QComboBox:focus { border: 1px solid #0756db; }
    QLineEdit[invalid="true"] { border: 1px solid #ef233c; background: #fff5f5; }
    QPushButton#primaryButton, QPushButton#successButton {
        color: white; background: #0756d8; border: 1px solid #0756d8;
        border-radius: 4px; min-height: 26px; padding: 4px 14px; font-size: 15px; font-weight: 600;
    }
    QPushButton#primaryButton:hover, QPushButton#successButton:hover { background: #064cc4; }
    QPushButton#primaryButton:pressed, QPushButton#successButton:pressed { background: #063b99; }
    QPushButton#primaryButton:disabled, QPushButton#successButton:disabled {
        background: #9badc6; border-color: #9badc6;
    }
    QPushButton#undoButton {
        color: #0754d4; background: white; border: 1px solid #a8c2e4;
        border-radius: 4px; min-height: 24px; padding: 3px 12px; font-size: 15px; font-weight: 600;
    }
    QPushButton#undoButton:hover { background: #e5efff; }
    QPushButton#undoButton:pressed { background: #cfe1ff; }
    QPushButton#undoButton:disabled { color: #75869b; background: #f8fafc; border-color: #d7e0e9; }
    QPushButton#secondaryButton, QPushButton#quickActionButton {
        color: #0754d4; background: white; border: 1px solid #a8c2e4;
        border-radius: 4px; min-height: 26px; padding: 4px 14px; font-size: 15px; font-weight: 600;
    }
    QPushButton#secondaryButton:hover, QPushButton#quickActionButton:hover { background: #e5efff; }
    QPushButton#secondaryButton:pressed, QPushButton#quickActionButton:pressed { background: #cfe1ff; }
    QPushButton#dangerButton {
        color: white; background: #b91c28; border: 1px solid #b91c28;
        border-radius: 4px; min-height: 26px; padding: 4px 14px; font-size: 15px; font-weight: 600;
    }
    QPushButton#dangerButton:hover { background: #991b24; }
    QPushButton#dangerButton:pressed { background: #7f1d24; }
    QDialog#erpDialog QPushButton { min-width: 76px; }
    QPushButton#primaryButton:focus, QPushButton#successButton:focus,
    QPushButton#dangerButton:focus { border-color: #101e36; }
    QPushButton#secondaryButton:focus { border-color: #0756db; }
    QRadioButton::indicator:checked { border-color: #0756d8; background: #0756d8; }
    QRadioButton::indicator:checked:hover { border-color: #064cc4; background: #064cc4; }
    QPushButton#secondaryButton:checked {
        color: white; background: #0756d8; border-color: #0756d8;
    }
    QPushButton#secondaryButton:checked:hover { background: #064cc4; }
    QPushButton#quickActionButton { text-align: left; }
    QPushButton#viewAllButton { color: #0754d4; background: transparent; border: none; padding: 4px; font-size: 14px; }
    QPushButton#viewAllButton:hover { color: #063b99; }
    QTableWidget {
        background: white; alternate-background-color: #f0f3f7; color: #101a2b;
        border: 1px solid #bdcbd9; border-radius: 0px; font-size: 15px; font-weight: 500;
        gridline-color: #d6dfe8; selection-background-color: #cce2fb; selection-color: #152237;
    }
    QTableWidget::item { padding: 2px 5px; }
    QTableWidget::item:selected { background: #cce2fb; color: #152237; }
    QHeaderView::section {
        background: #526e8c; color: white; font-weight: 700; font-size: 15px;
        padding: 5px 8px; border: none; border-right: 1px solid #7790a7;
        border-bottom: 1px solid #9badbf;
    }
    QPushButton#tableActionButton { background: transparent; border: none; padding: 2px; border-radius: 3px; }
    QPushButton#tableActionButton:hover { background: #dbe9fc; }
    QPushButton#tableActionButton:pressed { background: #bcd7fb; }
    QPushButton#pageButton {
        min-width: 29px; min-height: 25px; padding: 2px; color: #213d62;
        background: white; border: 1px solid #c5d1df; border-radius: 4px;
    }
    QPushButton#pageButton:checked { color: white; background: #0756d8; border-color: #0756d8; }
    QPushButton#pageButton:hover:!checked:enabled { background: #e5efff; }
    QPushButton#pageButton:disabled { color: #9aabbc; background: #f8fafc; }
    QLineEdit#scoreEditor {
        min-height: 18px; margin: 2px 10px; padding: 2px 8px;
        color: #102344; background: white; border: 1px solid #9fb7d1; border-radius: 4px;
        font-size: 14px; font-weight: 600;
    }
    QLineEdit#scoreEditor:focus { border: 1px solid #0756db; background: #f5faff; }
)qss";

inline constexpr const char* editor_form = R"qss(
    QWidget#subjectDialog { background: white; color: #12223a; font-family: "Segoe UI"; }
    QScrollArea, QWidget#editorFields { background: white; border: none; }
    QFrame#editorHeading { background: #f8fafc; border-bottom: 1px solid #d7e0e9; }
    QFrame#editorFooter { background: #f8fafc; border-top: 1px solid #d7e0e9; }
    QLabel#dialogTitle { color: #0d1a32; font-size: 21px; font-weight: 700; }
    QLabel#editorFieldLabel { color: #25384f; font-size: 14px; font-weight: 600; }
    QLabel#editorHint { color: #596c84; font-size: 13px; }
    QPushButton#panelCloseButton {
        border: none; border-radius: 4px; background: transparent; color: #25384f;
        padding: 0; min-width: 0; min-height: 0; font-size: 24px;
    }
    QPushButton#panelCloseButton:hover { background: #e5efff; }
    QPushButton#panelCloseButton:pressed { background: #cfe1ff; }
    QPushButton#primaryButton, QPushButton#secondaryButton { min-width: 68px; }
    QLineEdit, QComboBox, QSpinBox {
        background: white; color: #152437; border: 1px solid #bdc9d7;
        border-radius: 4px; min-height: 26px; padding: 3px 8px;
        font-size: 14px; font-weight: 500;
    }
    QComboBox, QSpinBox { padding-right: 28px; }
    QLineEdit:read-only, QComboBox:disabled, QSpinBox:disabled {
        background: #edf2f7; color: #51637a;
    }
    QLineEdit:focus, QComboBox:focus, QSpinBox:focus { border: 1px solid #0756db; }
    QLineEdit[invalid="true"], QComboBox[invalid="true"], QSpinBox[invalid="true"] {
        border: 1px solid #dc2626; background: #fff5f5;
    }
    QLabel#fieldError { color: #b91c1c; }
    QLabel#dialogStatus {
        padding: 7px; border-radius: 4px;
    }
    QLabel#dialogStatus[status="success"] {
        color: #166534; background: #ecfdf3; border: 1px solid #bbebcb;
    }
    QLabel#dialogStatus[status="error"] {
        color: #b91c1c; background: #fff5f5; border: 1px solid #fecaca;
    }
)qss";
}
