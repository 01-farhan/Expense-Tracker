#pragma once
#include <QString>

/**
 * @file theme.h
 * @brief Luxury cream marble + rose-gold theme.
 */

namespace Theme {

// ── Colour palette ────────────────────────────────────────────────────────────
inline constexpr const char* BG         = "#ede9e4";
inline constexpr const char* SURFACE    = "#e4e0db";
inline constexpr const char* CARD       = "#faf8f5";
inline constexpr const char* BORDER     = "#d6d0c8";
inline constexpr const char* BORDER2    = "#c8c2b8";
inline constexpr const char* GOLD       = "#b5845a";
inline constexpr const char* GOLD_DIM   = "#9a6a3e";
inline constexpr const char* GOLD_LIGHT = "#d4a87a";
inline constexpr const char* TEXT       = "#2a2420";
inline constexpr const char* MUTED      = "#8a7f76";
inline constexpr const char* GREEN      = "#5a9e7a";
inline constexpr const char* RED        = "#c0504a";
inline constexpr const char* BLUE       = "#5a7ab5";

inline const QStringList CAT_COLORS = {
    "#c4845a",   // food
    "#5a7ab5",   // travel
    "#9b7bc4",   // rent
    "#c45a8a",   // entertainment
    "#5a9e7a",   // health
    "#5aaec4",   // utilities
    "#c4a45a",   // education
    "#c47a5a",   // shopping
    "#8a8a9a",   // other
};

inline const QStringList CAT_ICONS = {
    "🍜","✈️","🏠","🎬","💊","⚡","📚","🛍️","📦"
};

inline QString stylesheet() {
    return R"(

QWidget {
    background: #ede9e4;
    color: #2a2420;
    font-family: "Georgia", "Segoe UI", serif;
    font-size: 12px;
}

QMainWindow { background: #ede9e4; }

QScrollArea > QWidget > QWidget,
QStackedWidget > QWidget {
    background: transparent;
}

QScrollBar:vertical {
    background: transparent; width: 5px; margin: 0;
}
QScrollBar::handle:vertical {
    background: #c8c2b8; border-radius: 3px; min-height: 24px;
}
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }

QLineEdit, QDateEdit, QDoubleSpinBox, QSpinBox {
    background: #faf8f5;
    border: 1px solid #d6d0c8;
    border-radius: 8px;
    padding: 7px 11px;
    color: #2a2420;
    selection-background-color: #d4a87a;
}
QLineEdit:focus, QDateEdit:focus, QDoubleSpinBox:focus {
    border: 1px solid #b5845a;
    background: #ffffff;
}

QComboBox {
    background: #faf8f5;
    border: 1px solid #d6d0c8;
    border-radius: 8px;
    padding: 7px 11px;
    color: #2a2420;
}
QComboBox:focus, QComboBox:hover { border-color: #b5845a; background: #ffffff; }
QComboBox::drop-down { border: none; width: 22px; }
QComboBox::down-arrow { image: none; border: none; }
QComboBox QAbstractItemView {
    background: #faf8f5;
    border: 1px solid #d6d0c8;
    selection-background-color: #ede9e4;
    color: #2a2420;
    outline: none;
}

QPushButton {
    background: #faf8f5;
    border: 1px solid #d6d0c8;
    border-radius: 8px;
    padding: 8px 16px;
    color: #2a2420;
}
QPushButton:hover { border-color: #b5845a; background: #f5f0ea; color: #9a6a3e; }
QPushButton:pressed { background: #ede9e4; }

QPushButton#btnGold {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:1,
                stop:0 #c4956a, stop:1 #9a6a3e);
    border: none;
    color: #faf8f5;
    font-weight: bold;
    padding: 9px 20px;
}
QPushButton#btnGold:hover {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:1,
                stop:0 #d4a87a, stop:1 #b5845a);
}
QPushButton#btnGold:pressed { background: #9a6a3e; }

QPushButton#btnDanger {
    background: transparent;
    border: 1px solid #e8d0ce;
    color: #c0504a;
    padding: 5px 12px;
}
QPushButton#btnDanger:hover {
    background: rgba(192,80,74,0.08);
    border-color: #c0504a;
}

QPushButton#navBtn {
    background: transparent;
    border: none;
    border-radius: 8px;
    text-align: left;
    padding: 10px 14px;
    color: #8a7f76;
    font-size: 12px;
}
QPushButton#navBtn:hover { background: #dedad4; color: #2a2420; }
QPushButton#navBtn[active="true"] {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
                stop:0 rgba(181,132,90,0.2), stop:1 rgba(181,132,90,0.05));
    color: #9a6a3e;
    border: 1px solid rgba(181,132,90,0.35);
}

QTableWidget {
    background: #faf8f5;
    gridline-color: #ede9e4;
    border: 1px solid #d6d0c8;
    border-radius: 10px;
    outline: none;
}
QTableWidget::item {
    padding: 8px 12px;
    border-bottom: 1px solid #ede9e4;
    background: transparent;
}
QTableWidget::item:selected { background: #f0ebe4; color: #2a2420; }
QHeaderView::section {
    background: #f0ebe4;
    color: #8a7f76;
    border: none;
    border-bottom: 1px solid #d6d0c8;
    padding: 8px 12px;
    font-size: 10px;
    letter-spacing: 1px;
}

QLabel#sectionTitle { font-size: 10px; color: #8a7f76; letter-spacing: 2px; }
QLabel#statValue    { font-size: 28px; color: #2a2420; font-family: Georgia, serif; }
QLabel#goldText     { color: #9a6a3e; }
QLabel#mutedText    { color: #8a7f76; font-size: 11px; }
QLabel#errorText    { color: #c0504a; font-size: 11px; }
QLabel#successText  { color: #5a9e7a; font-size: 11px; }

QFrame#card {
    background: #faf8f5;
    border: 1px solid #d6d0c8;
    border-radius: 12px;
}
QFrame#sidebar {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:1,
                stop:0 #dedad4, stop:1 #d8d4ce);
    border-right: 1px solid #c8c2b8;
}

QTabBar::tab { background: transparent; color: #8a7f76; padding: 8px 16px; border: none; }
QTabBar::tab:selected { color: #9a6a3e; border-bottom: 2px solid #b5845a; }

QSplitter::handle { background: #d6d0c8; }

QMessageBox        { background: #faf8f5; }
QMessageBox QLabel { color: #2a2420; }

QProgressBar {
    background: #e4e0db;
    border-radius: 3px;
    border: none;
}
QProgressBar::chunk {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
                stop:0 #c4956a, stop:1 #9a6a3e);
    border-radius: 3px;
}

QCalendarWidget                  { background: #faf8f5; color: #2a2420; }
QCalendarWidget QToolButton      { background: transparent; color: #2a2420; border: none; }
QCalendarWidget QAbstractItemView {
    background: #faf8f5;
    selection-background-color: #c4956a;
    color: #2a2420;
}

)";
}

} // namespace Theme
