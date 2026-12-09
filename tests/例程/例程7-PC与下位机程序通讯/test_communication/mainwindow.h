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
    float m_pos1 = 0.0f;
    float m_pos2 = 0.0f;
    float m_pos3 = 0.0f;
    float m_pos4 = 100.0f;
    float m_pos5 = 200.0f;
    float m_pos6 = 300.0f;
    float  m_data1 = 0.0f;
    float  m_vr0 = 0.0f;
    int id1;
     ZMC_HANDLE g_handle = NULL;
    ~MainWindow();
protected:
    //这是一个虚函数，从QEvent继承而来.
    void timerEvent(QTimerEvent*event);
private slots:
    void on_Open_clicked();

    void on_Close_clicked();

    void on_Test1_clicked();

    void on_Test2_clicked();

    void on_Test3_clicked();

    void on_Test4_clicked();


    void on_Changedata_clicked();

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
