#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "ui/widgets/menu/menubar.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    /* Initialize members */

    /* Manage UI */
    uiInit();

    /* Manage connections */
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::uiInit()
{
    uiInitTitle();
    uiInitMenu();

    uiLoadIcons();
}

void MainWindow::uiInitTitle()
{
    const QString title = QString("v%1 - Qt %2 - %3").arg(
        qApp->applicationVersion(),
        qVersion(),
        qApp->applicationDisplayName()  // Application name must be at the end: Qt appends it otherwise
    );

    setWindowTitle(title);
}

void MainWindow::uiInitMenu()
{
    MenuBar *menu = new MenuBar(this);
    setMenuBar(menu);
}

void MainWindow::uiLoadIcons()
{
    //TODO: implement
#if 0
    const QIcon edit = QIcon::fromTheme("edit");

    ui->btn_permStatusRefresh->setIcon(QIcon::fromTheme("refresh"));
    ui->btn_permAsk->setIcon(edit);

    ui->btn_interfaceOptCacheEdit->setIcon(edit);
#endif
}
