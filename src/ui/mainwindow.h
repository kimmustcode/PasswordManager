#ifndef MAINWINDOW_H 
#define MAINWINDOW_H 

#include <QMainWindow>
#include <QTextEdit>
#include <QTableWidget>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private: 
    retrieveData();
    QTableWidget *table;
};


#endif 