#include "mainwindow.h"
#include <QMenuBar>
#include <QStatusBar>
#include <QString>


MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent){
    table = new QTableWidget(this);
    setCentralWidget(table); 

    auto *fileMenu = menuBar()->addMenu("&File");
    fileMenu->addAction("Exit", this, &QWidget::close);

    setWindowTitle("Password Manager");
    resize(800, 600);
}

MainWindow::retrieveData(){
    
}