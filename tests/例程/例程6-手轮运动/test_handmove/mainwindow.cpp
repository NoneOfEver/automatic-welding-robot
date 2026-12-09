#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "zmotion.h"
#include "zmcaux.h"
#include <QDebug>
#include <QObject>
#include <QButtonGroup>
#include <QMessageBox>
#include  <QTimer>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{

	ui->setupUi(this);
	ui->lineEdit->setText("1");
	//Axis group add and init set
	AxisGroup = new QButtonGroup(this);
	AxisGroup->addButton(ui->RadioX,0);
	AxisGroup->addButton(ui->RadioY,1);
	AxisGroup->addButton(ui->RadioZ,2);
	ui->RadioX->setChecked(true);//set init checked

	AxisGroup = new QButtonGroup(this);
	AxisGroup->addButton(ui->radioButton_4,0);
	AxisGroup->addButton(ui->radioButton_5,1);
	ui->radioButton_4->setChecked(true);//set init checked

	timer = new QTimer(this);
	connect(timer, SIGNAL(timeout()), this, SLOT(function()));
	timer->start(40);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_Open_clicked()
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
		ZAux_Close(g_handle);
	}
	iresult = ZAux_OpenEth(tmp_buff,&g_handle);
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
	//初始化轴参数
	for(int i=0 ;i<4;i++)
	{
		
		ZAux_Direct_SetAtype(g_handle,i,1);				//轴类型  脉冲轴
		ZAux_Direct_SetUnits(g_handle,i,1);				//脉冲当量 1 脉冲为单位
		ZAux_Direct_SetSpeed(g_handle,i,100);				//速度	UNITS / S
		ZAux_Direct_SetAccel(g_handle,i,1000);				//加速度
		ZAux_Direct_SetDecel(g_handle,i,1000);				//减速度
	}
}

void MainWindow::on_Close_clicked()
{

	if(NULL != g_handle)
	{
		ZAux_Close(g_handle);
		g_handle = NULL;
		setWindowTitle("no link!");
	}
}

void MainWindow::on_Start_clicked()
{
	if(NULL == g_handle)
	{
		setWindowTitle("no link!");
		return ;
	}


	if(m_atype == 0)
	{
		ZAux_Direct_SetAtype(g_handle,3,6);				//轴类型 脉冲方向式编码器
		ZAux_Direct_SetUnits(g_handle,3,1);				//脉冲当量 1 脉冲为单位
	}
	else
	{
		ZAux_Direct_SetAtype(g_handle,3,3);				//轴类型 正交编码器
		ZAux_Direct_SetUnits(g_handle,3,1);				//脉冲当量 1 脉冲为单位
	}
	cur_linkaxis = m_naxis;
	ZAux_Direct_Connect(g_handle,m_radio,3,cur_linkaxis);


}

void MainWindow::on_pushButton_2_clicked()
{

	if(NULL == g_handle)
	{
		setWindowTitle("no link!");
		return ;
	}
	ZAux_Direct_Single_Cancel(g_handle,m_naxis,2);        //停止主轴 BASE的一个轴

}


void MainWindow::on_Clear_clicked()
{
	if(NULL == g_handle)
	{
	   setWindowTitle("no link!");
		return ;
	}
	for (int i=0;i<3;i++)
	{
		ZAux_Direct_SetDpos(g_handle,i,0);        //设置零点
	}
		ZAux_Direct_SetMpos(g_handle,3,0);        //清除编码器坐标
}

void MainWindow::on_RadioX_clicked()
{
	if( NULL == g_handle)
	return ;
	m_naxis = 0;
	if(cur_linkaxis != m_naxis && cur_linkaxis != -1)
	ZAux_Direct_Single_Cancel(g_handle,cur_linkaxis,2);        //停止
	link_state = 0;
}


void MainWindow::on_RadioY_clicked()
{
	if( NULL == g_handle)
	return ;
	m_naxis = 1;
	if(cur_linkaxis != m_naxis && cur_linkaxis != -1)
	ZAux_Direct_Single_Cancel(g_handle,cur_linkaxis,2);        //停止
	link_state = 0;
}

void MainWindow::on_RadioZ_clicked()
{
	if( NULL == g_handle)
	return ;
	 m_naxis = 2;
	if(cur_linkaxis != m_naxis && cur_linkaxis != -1)
	ZAux_Direct_Single_Cancel(g_handle,cur_linkaxis,2);        //停止
	link_state = 0;
}

void MainWindow::on_radioButton_4_clicked()
{
	if( NULL == g_handle)
	return ;
	m_atype=0;
}

void MainWindow::on_radioButton_5_clicked()
{
	if( NULL == g_handle)
	return ;
	m_atype=1;
}

void MainWindow::on_lineEdit_editingFinished()
{
	QString str_tmp;
	str_tmp=ui->lineEdit->text();
	m_radio=str_tmp.toFloat();
}
void MainWindow::function()
{
	if(NULL == g_handle)
	{
		 setWindowTitle("no link!");
		 return ;
	}

	ZAux_Direct_GetDpos( g_handle,0,&showpos[0]);          //获取当前轴位置
	ZAux_Direct_GetDpos( g_handle,1,&showpos[1]);          //获取当前轴位置
	ZAux_Direct_GetDpos( g_handle,2,&showpos[2]);          //获取当前轴位置
	ZAux_Direct_GetMpos( g_handle,3,&showpos[3]);          //获取当前轴位置

	Xpos1=Xpos1.sprintf("X:%.2f",showpos[0]);
	Ypos1=Ypos1.sprintf("Y:%.2f",showpos[1]);
	Zpos1=Zpos1.sprintf("Z:%.2f",showpos[2]);
	Epos1=Epos1.sprintf("Encoder :%.2f",showpos[3]);
	number.sprintf("%d",cur_linkaxis);

	if(link_state == 0)
	{
		Linkstate.sprintf("Handwheel Link Status:no link");

	}
	else
	{
		Linkstate.sprintf("Handwheel Link Status:Linked");
	}

	ui->Xpos->setText(Xpos1);
	ui->Ypos->setText(Ypos1);
	ui->Zpos->setText(Zpos1);
	ui->Epos->setText(Epos1);
	ui->label_8->setText(number);
	ui->Linkstate->setText(Linkstate);

}
