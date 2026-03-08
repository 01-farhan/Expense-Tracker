#include <QApplication>
#include <QFont>
#include "mainwindow.h"
#include "theme.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    
    QApplication::setApplicationName("Expense Tracker");
    QApplication::setApplicationVersion("1.0");
    QApplication::setOrganizationName("ExpenseTracker");

    
    app.setStyleSheet(Theme::stylesheet());

    
    QFont font("Consolas", 10);
    font.setStyleHint(QFont::Monospace);

    app.setFont(font);

    
    QFont chartFont("Segoe UI", 9);
    app.setFont(chartFont);

    
    MainWindow window;
    window.show();

    return app.exec();
}
