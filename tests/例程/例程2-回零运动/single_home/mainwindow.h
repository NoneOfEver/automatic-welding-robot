#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "zmotion.h"
#include "zmcaux.h"
#include <QComboBox>
#include <QObject>
#include <QButtonGroup>
#include <QTimerEvent>
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget *parent = 0);

    float m_acc = 0.0f;
    float m_creep = 0.0f;
    int m_datumin = -1;
    float m_dec = 0.0f;
    float m_lspeed = 0.0f;
    int m_nAxis = 0;
    float m_speed = 0.0f;
    float m_units = 0.0f;
    int m_datummode = 0;
    ZMC_HANDLE g_handle;
    int id1=0;
    ~MainWindow();
protected:
    //这是一个虚函数，从QEvent继承而来.
    void timerEvent(QTimerEvent*event);
private slots:
    void on_open_clicked();

    void on_close_clicked();

    void on_Start_clicked();

    void on_Stop_clicked();

    void on_Clear_clicked();

    void on_radio_X_clicked();

    void on_radio_Y_clicked();

    void on_radi_Z_clicked();

    void on_radio_R_clicked();



private:
    Ui::MainWindow *ui;
    QButtonGroup *bt;

    void Update_Para();

};

#endif // MAINWINDOW_H
