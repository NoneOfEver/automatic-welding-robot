#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QMainWindow>
#include "zmotion.h"
#include "zmcaux.h"
#include <QComboBox>
#include <QObject>
#include <QButtonGroup>
#include <QTimerEvent>
#include <QWidget>
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget *parent = 0);

     ZMC_HANDLE g_handle = NULL;
    ~MainWindow();
    
private slots:
    void on_Open_clicked();

    void on_Close_clicked();

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();



private:
    Ui::MainWindow *ui;
    char *m_Showstr;
};

#endif // MAINWINDOW_H
