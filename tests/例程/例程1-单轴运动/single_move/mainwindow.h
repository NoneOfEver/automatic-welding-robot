#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QComboBox>
#include "zmotion.h"
#include"zmcaux.h"
#include <QButtonGroup>
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    void ip_scan();
    ZMC_HANDLE g_handle;
    QButtonGroup *AxisGroup;//axis group
    QButtonGroup *RunModeGroup;//run mode group
    int m_nTimerId;
private slots:
    void on_pushButton_OpenEth_clicked();

    void on_comboBox_IP_activated(int index);

    void on_pushButton_Run_clicked();

    void on_pushButton_Stop_clicked();

    void on_pushButton_RePos_clicked();

    void timerEvent(QTimerEvent *event);

    void on_pushButton_CloseEth_clicked();

    void closeEvent(QCloseEvent *event);

    void on_scan_Button_clicked();

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
