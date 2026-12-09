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
    ~MainWindow();
    int m_absmode = 0;
    int m_movemode = 0;
    float m_showu = 0.0f;
    float m_upos1 = 0.0f;
    float m_upos2 = 0.0f;
    float m_showx = 0.0f;
    float m_xpos1 = 0.0f;
    float m_xpos2 = 0.0f;
    float m_showy = 0.0f;
    float m_ypos1 = 0.0f;
    float m_ypos2 = 0.0f;
    float m_showz = 0.0f;
    float m_zpos1 = 0.0f;
    float m_zpos2 = 0.0f;
    float m_acc = 1000.0f;
    float m_dec = 1000.0f;
    float m_speed = 100.0f;
    ZMC_HANDLE g_handle;


private slots:

    void time();
    void on_start_clicked();

    void on_Clear_clicked();

    void on_Stop_clicked();


    void on_open_clicked();

    void on_close_clicked();



private:
    Ui::MainWindow *ui;
    QTimer *timer;
    QButtonGroup *bt;
    QButtonGroup *abs;

};

#endif // MAINWINDOW_H
