#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "zmotion.h"
#include "zmcaux.h"
#include <QDebug>
#include <QObject>
#include <QButtonGroup>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
	ui->setupUi(this);
	m_units = 1;
	m_lspeed = 0;
	m_speed = 100;
	m_creep = 10;
	m_acc = 3000;
	m_dec = 3000;
	m_datumin = 0;
	m_nAxis = 0;

	ui->radio_X->setChecked(true);
	bt = new QButtonGroup(this);
	bt->addButton(ui->radio_1,0);
	bt->addButton(ui->radio_2,1);
	bt->addButton(ui->radio_3,2);
	bt->addButton(ui->radio_4,3);
	bt->addButton(ui->radio_5,4);
	bt->addButton(ui->radio_6,5);
	ui->radio_1->setChecked(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_open_clicked()
{
	//get ip from current list
	int32 iresult;
   // char tmp_buff[16] = {0};
	char * tmp_buff = new char[16];
	QString str;
	QString str_title;
	//nIndex = ui->comboBox_IP->currentIndex();
	str = ui->comboBox_IP->currentText();
	qDebug()<<"current ip"<<str;
	QByteArray ba = str.toLatin1();
	tmp_buff = ba.data();
	qDebug()<<"current ip tmp_buff"<<tmp_buff;
	//delete[] tmp_buff;
	if(0 != g_handle)
	{
		ZMC_Close(g_handle);
	}
	iresult = ZMC_OpenEth(tmp_buff,&g_handle);
	if(0 == iresult)
	{
		str_title = ("linked:");
		str_title += tmp_buff;
		setWindowTitle(str_title);
	}

	else
	{
		setWindowTitle("no link!");
	}
	id1=startTimer(100);
}

void MainWindow::on_close_clicked()
{
	if(NULL != g_handle)
	{
		ZMC_Close(g_handle);
		g_handle = NULL;
		setWindowTitle("未链接");
	}
}




void MainWindow::on_Start_clicked()
{
// TODO: Add your control notification handler code here
	if(NULL == g_handle)
	{
		setWindowTitle("no link");
		return ;
	}

	Update_Para();//刷新参数

	int status = 0;
	ZAux_Direct_GetIfIdle(g_handle, m_nAxis,&status);           //判断当前轴状态

	if (status == 0) //已经在运动中
		return;
	//设定轴类型 7-   脉冲轴类型 +	编码器Z信号		不用EZ回零也可以设置为1

	ZAux_Direct_SetAtype(g_handle, m_nAxis, 7);

	//设定脉冲模式及逻辑方向（脉冲+方向）
	ZAux_Direct_SetInvertStep(g_handle, m_nAxis, 0);

	//设置脉冲当量	1表示以一个脉冲为单位 ，设置为1MM的脉冲个数，这度量单位为MM
	ZAux_Direct_SetUnits(g_handle, m_nAxis, m_units);

	//设定速度，加减速
	ZAux_Direct_SetLspeed(g_handle, m_nAxis, m_lspeed);
	ZAux_Direct_SetSpeed(g_handle, m_nAxis, m_speed);
	ZAux_Direct_SetAccel(g_handle, m_nAxis, m_acc);
	ZAux_Direct_SetDecel(g_handle, m_nAxis, m_dec);
	ZAux_Direct_SetCreep(g_handle, m_nAxis, m_creep);

	//设定对应轴的原点输入口信号
	ZAux_Direct_SetDatumIn(g_handle, m_nAxis, m_datumin);
	ZAux_Direct_SetInvertIn(g_handle, m_datumin, 1);	//ZMC系列认为OFF时碰到了原点信号（常闭） ，如果是常开传感器则需要反转输入口，ECI系列的不需要反转


	//回零
	if( m_datummode < 4)
	{
		ZAux_Direct_Single_Datum(g_handle, m_nAxis, m_datummode + 1);	//模式1-4
	}
	else
	{
		ZAux_Direct_Single_Datum(g_handle, m_nAxis, m_datummode + 4 ); //模式8，9
	}
}



void MainWindow::on_Stop_clicked()
{
	if(NULL == g_handle)
	{
		setWindowTitle("no link");
		return ;
	}
	ZAux_Direct_Single_Cancel(g_handle,m_nAxis,2);        //
}


void MainWindow::on_Clear_clicked()
{
	 if(NULL == g_handle)
	{
		 setWindowTitle("no link");
		return ;
	}
	// TODO: Add your control notification handler code here
	for (int i=0;i<4;i++)
	{
		ZAux_Direct_SetDpos(g_handle,i,0);        //设置零点
	}
}

void MainWindow::on_radio_X_clicked()
{
	m_nAxis = 0;
	m_datumin = 0;
	ui->iol_value->setText("0");
}


void MainWindow::on_radio_Y_clicked()
{
	m_nAxis = 1;
	m_datumin = 1;
	ui->iol_value->setText("1");
}


void MainWindow::on_radi_Z_clicked()
{
	m_nAxis = 2;
	m_datumin = 2;
	ui->iol_value->setText("2");
}

void MainWindow::on_radio_R_clicked()
{
	m_nAxis = 3;
	m_datumin = 3;
	ui->iol_value->setText("3");
}
void MainWindow::timerEvent(QTimerEvent *event)
{
    if(NULL == g_handle)
    {
         setWindowTitle("链接断开");
         return ;
    }

    if(event->timerId() == id1)
    {
        QString string;
        float position[4] = {0};
        int status[4] = {0};

        for (int i = 0;i< 4; i++)
        {
            ZAux_Direct_GetDpos( g_handle,i,&position[i]);          //获取当前轴位置
            ZAux_Direct_GetIfIdle(g_handle,i,&status[i]);           //判断当前轴状态
        }

        if (status[0] == -1)
        {
            string.sprintf("X  Stop  %.2f", position[0]);
            ui->label_x->setText(string);
        }else
        {
            string.sprintf("X  Sporting  %.2f", position[0] );
            ui->label_x->setText(string);
        }


        if (status[1] == -1)
        {
            string.sprintf("Y  Stop  %.2f", position[1] );
            ui->label_y->setText(string);
        }else
        {
            string.sprintf("Y  Sporting  %.2f", position[1] );
            ui->label_y->setText(string);
        }


        if (status[2] == -1)
        {
            string.sprintf("Z   Stop  %.2f", position[2] );
            ui->label_z->setText(string);
        }else
        {
            string.sprintf("Z  Sporting  %.2f", position[2] );
            ui->label_z->setText(string);
        }


        if (status[3] == -1)
        {
            string.sprintf("R  Stop  %.2f", position[3] );
            ui->label_r->setText(string);
        }else
        {
            string.sprintf("R  Sporting %.2f", position[3] );
            ui->label_r->setText(string);
        }

    }
}

void MainWindow::Update_Para()
{
     m_acc = (ui->accel_value->text()).toFloat();
     m_creep = (ui->craw_value->text()).toFloat();
     m_datumin = (ui->iol_value->text()).toFloat();
     m_dec = (ui->decel_value->text()).toFloat();
     m_lspeed = (ui->Lspeed_value->text()).toFloat();
     m_speed = (ui->Speed_value->text()).toFloat();
     m_units = (ui->units_value->text()).toFloat();
     m_datummode = bt->checkedId();
}
