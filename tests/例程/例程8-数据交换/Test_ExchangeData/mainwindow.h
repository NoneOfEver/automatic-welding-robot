#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "zmotion.h"
#include "zmcaux.h"
#include <QComboBox>
#include <QObject>
#include <QTimer>
#include <QButtonGroup>
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget *parent = 0);
    int m_iRadioNum;

    ZMC_HANDLE g_handle =NULL;

    ~MainWindow();
    
private slots:
    void on_Open_clicked();

    void on_Close_clicked();



    void on_set_modbus_clicked();

    void on_get_modbus_clicked();

    void on_set_table_2_clicked();

    void on_get_table_2_clicked();

    void on_set_flash_clicked();



    void on_get_flash_clicked();

private:
    Ui::MainWindow *ui;

    QButtonGroup *bt;
};

#endif // MAINWINDOW_H
