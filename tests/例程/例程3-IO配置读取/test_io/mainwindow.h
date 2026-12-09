#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "zmotion.h"
#include "zmcaux.h"
#include <QComboBox>
#include <QObject>
#include <QButtonGroup>
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget *parent = 0);
    bool m_out0 = false;
    bool m_out1 = false;
    bool m_out2 = false;
    bool m_out3 = false;
    bool m_outall = false;
    bool m_evenhome = false;
    bool  m_evenalm = false;
    bool m_evenfwd = false;
    bool m_evenrev = false;
    ZMC_HANDLE g_handle;
    ~MainWindow();
private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();



    void timerUpDate();
    void  io_out0();
    void  io_out1();
    void  io_out2();
    void  io_out3();
    void io_all_out();

    void on_origin_checkBox_clicked();

    void on_servo_alarm_checkBox_clicked();

    void on_posittive_checkBox_clicked();

    void on_Negative_checkBox_clicked();

private:
    Ui::MainWindow *ui;
    QTimer *timer;

};

#endif // MAINWINDOW_H
