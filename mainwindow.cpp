#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , stackedWidget(new QStackedWidget(this))
{
    ui->setupUi(this);
    _login_dlg = new LoginDialog();
    _register_dlg = new RegisterDialog();

    stackedWidget->addWidget(_login_dlg);
    stackedWidget->addWidget(_register_dlg);
    setCentralWidget(stackedWidget);
    _login_dlg->show();

    // 创建和注册消息连接
    connect(_login_dlg, &LoginDialog::switchRegister, this, &MainWindow::SlotSwitchReg);


    connect(_register_dlg, &RegisterDialog::switchlog, this, &MainWindow::SlotSwitchLog);
}

MainWindow::~MainWindow()
{
    delete ui;
    // if(_login_dlg){
    //     delete _login_dlg;
    //     _login_dlg = nullptr;
    // }

    // if(_register_dlg){
    //     delete _register_dlg;
    //     _register_dlg = nullptr;
    // }
    delete stackedWidget;
}

void MainWindow::SlotSwitchReg()
{
    // setCentralWidget(_register_dlg);
    // _login_dlg->hide();
    // _register_dlg->show();
    stackedWidget->setCurrentWidget(_register_dlg);
}

void MainWindow::SlotSwitchLog()
{
    //setCentralWidget(_login_dlg);
    // _register_dlg->hide();
    // _login_dlg->show();
    stackedWidget->setCurrentWidget(_login_dlg);
}
