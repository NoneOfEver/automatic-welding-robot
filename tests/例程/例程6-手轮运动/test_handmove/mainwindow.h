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
    int m_atype = 0;
    int m_naxis = 0;
    float m_radio = 1.0f;
    QButtonGroup *AxisGroup;//axis group
    int    cur_linkaxis = -1 ;						//当前被链接的轴
    int    link_state = 0 ;
    QString Xpos1;
    QString Ypos1;
    QString Zpos1;
    QString Epos1;
    QString number;
    QString Linkstate;
    float showpos[4] ={0};
    ZMC_HANDLE g_handle = NULL;
    ~MainWindow();
protected:

private slots:
    void on_Open_clicked();

    void on_Close_clicked();

    void on_Start_clicked();

    void on_pushButton_2_clicked();

    void on_Clear_clicked();

    void on_RadioX_clicked();


    void on_RadioZ_clicked();

    void on_RadioY_clicked();

    void on_radioButton_4_clicked();

    void on_radioButton_5_clicked();

    void on_lineEdit_editingFinished();
    void function();



private:
    QTimer* timer;
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
