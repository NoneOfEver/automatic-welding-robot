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
	ui->m_speed->setText("100");
	ui->m_acc->setText("1000");
	ui->m_dec->setText("1000");
	ui->m_lspeed->setText("0");
	ui->m_startang->setText("15");
	ui->m_stopang->setText("60");
	ui->m_zsmooth->setText("5");
	ui->m_fullradius->setText("5");
	//初始化数值，赋值给变量
	QString str_tmp;
	str_tmp=ui->m_speed->text();
	m_speed=str_tmp.toFloat();
	str_tmp=ui->m_acc->text();
	m_acc=str_tmp.toFloat();
	str_tmp=ui->m_dec->text();
	m_dec=str_tmp.toFloat();
	str_tmp=ui->m_lspeed->text();
	m_lspeed=str_tmp.toFloat();
	str_tmp=ui->m_startang->text();
	m_startang=str_tmp.toFloat();
	str_tmp=ui->m_stopang->text();
	m_stopang=str_tmp.toFloat();
	str_tmp=ui->m_fullradius->text();
	m_fullradius=str_tmp.toFloat();
	str_tmp=ui->m_zsmooth->text();
	m_zsmooth=str_tmp.toFloat();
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
	id2=startTimer(50);
	//初始化轴参数
	for(int i=0 ;i<4;i++)
	{
			ZAux_Direct_SetAtype(g_handle,i,1);				//轴类型  脉冲轴
			ZAux_Direct_SetUnits(g_handle,i,1);				//脉冲当量 1 脉冲为单位
			ZAux_Direct_SetSpeed(g_handle,i,100);           //速度	UNITS / S
			ZAux_Direct_SetAccel(g_handle,i,1000);			//加速度
			ZAux_Direct_SetDecel(g_handle,i,1000);			//减速度
	}
	
}


void MainWindow::on_Close_clicked()
{
	if(0 != g_handle)
	{
		killTimer(id1);
		killTimer(id2);
		killTimer(id3);
		qDebug()<<"closed";
		ZMC_Close(g_handle);
		g_handle = NULL;
		setWindowTitle("no link");
	}

}


void MainWindow::on_Onstart_clicked()
{
	if(NULL == g_handle)
	{
		setWindowTitle("no link");
			return ;
	}
	Update_Para();
	int corner_mode = 0;

	//选择参与运动的轴，第一个轴为主轴，插补参数全用主轴参数
	ZAux_Direct_Base(g_handle,4,axislist);
	ZAux_Direct_SetSpeed(g_handle,axislist[0],m_speed);				//速度	UNITS / S
	ZAux_Direct_SetAccel(g_handle,axislist[0],m_acc);				//加速度
	ZAux_Direct_SetDecel(g_handle,axislist[0],m_dec);				//减速度UpdateData(true);//刷新参数

	if(m_mode1 == 1)
	{

		corner_mode = corner_mode + 2;
	}
	if(m_mode2 == 1)
	{
		corner_mode = corner_mode + 8;
	}
	if(m_mode3 == 1)
	{
		corner_mode = corner_mode + 32;
	}

	ZAux_Direct_SetMerge(g_handle,axislist[0],1);                           //连续插补开关
	ZAux_Direct_SetLspeed(g_handle,axislist[0],m_lspeed);                   //起始速度 ，拐角减速由 运动速度-起始速度 线性减速的
	ZAux_Direct_SetCornerMode(g_handle,axislist[0],corner_mode);            //拐角模式

	ZAux_Direct_SetDecelAngle(g_handle,axislist[0],m_startang*3.14/180);	//开始减速角度，转换为弧度

	ZAux_Direct_SetStopAngle(g_handle,axislist[0],m_stopang*3.14/180);
	ZAux_Direct_SetFullSpRadius(g_handle,axislist[0],m_fullradius);

	ZAux_Direct_SetZsmooth(g_handle,axislist[0],m_zsmooth);

	//SP指令中自动拐角模式中设置一个较大的startmovespeed与endmovespeed
	ZAux_Direct_SetStartMoveSpeed(g_handle,axislist[0], 10000);
	ZAux_Direct_SetEndMoveSpeed(g_handle, axislist[0], 10000);

	//调用运动  通过检查是否还有剩余缓冲来确定是否发运动
	ZAux_Direct_SetMovemark(g_handle,axislist[0],0);	//设置MARK = 0 ，来通过读取CURMARK实现判断当前执行到那里
	g_curseges = 0;

	id3=startTimer(100);
}

void MainWindow::on_pushButton_5_clicked()
{
	if(NULL == g_handle)
	{
		setWindowTitle("no link");
		return ;
	}
	for (int i=0;i<4;i++)
	{
		ZAux_Direct_SetDpos(g_handle,i,0);        //设置零点
	}
}
void MainWindow::timerEvent(QTimerEvent *event)
{
	if(NULL == g_handle)
	{
		setWindowTitle("no link");
		 return ;
	}

	if(event->timerId() ==this->id1)
	{
			QString Xpos1;
			QString Ypos1;
			QString Zpos1;
			QString Upos1;
			QString Curspeed;
			float showpos[4] ={0};
			float curspeed =0;

			ZAux_Direct_GetDpos( g_handle,0,&showpos[0]);          //获取当前轴位置
			ZAux_Direct_GetDpos( g_handle,1,&showpos[1]);          //获取当前轴位置
			ZAux_Direct_GetDpos( g_handle,2,&showpos[2]);          //获取当前轴位置
			ZAux_Direct_GetDpos( g_handle,3,&showpos[3]);          //获取当前轴位置
			ZAux_Direct_GetVpSpeed( g_handle,0,&curspeed);          //获取当前轴位置

			Xpos1=Xpos1.sprintf("X:%.2f",showpos[0]);
			Ypos1=Ypos1.sprintf("Y:%.2f",showpos[1]);
			Zpos1=Zpos1.sprintf("Z:%.2f",showpos[2]);
			Upos1=Upos1.sprintf("U:%.2f",showpos[3]);
			Curspeed=Curspeed.sprintf("%.2f",curspeed);
			ui->Xpos->setText(Xpos1);
			ui->Ypos->setText(Ypos1);
			ui->Zpos->setText(Zpos1);
			ui->Upos->setText(Upos1);
			ui->Curspeed->setText(Curspeed);

	}
	if(event->timerId() == this->id2)
	{
			  int status = 0;
			  int rembuff = 0;
			  int curmark = 0;

			  //判断主轴状态（即BASE的第一个轴）
			  ZAux_Direct_GetIfIdle(g_handle,0,&status);

			  if (status == -1)
			  {
				  ui->motion_state->setText("stopping" );

			  }
			  else
			  {
				  ui->motion_state->setText("running" );
			  }

			  QString str="";

			  //判断存放直线的剩余缓冲 ，ZAux_Direct_GetRemain_Buffer判断的空间圆弧的缓冲，也是占缓冲最大的运动
			  ZAux_Direct_GetRemain_LineBuffer(g_handle,0,&rembuff);
			  str=str.sprintf("%d",rembuff);
			  
			  ui->rem_buff->setText(str);
			  //判断当前运动到第几条运动，
			  ZAux_Direct_GetMoveCurmark(g_handle,0,&curmark);

			  str=str.sprintf("%d",curmark);
			  ui->current_mark->setText(str);
	}

   if(event->timerId() == this->id3)
   {

		   int iresult = 0;
		   int iremain = 2;
		   for (int i = 0  ; i < 5; i++)		//每次定时器中断填入几个运动缓冲，可修改
		   {
				   if(g_curseges >= LEGS_MAX)	//是否填完
				   {
					   killTimer(id3);
					   return;
				   }
				   iresult = ZAux_Direct_GetRemain_LineBuffer(g_handle, 0, &iremain);		//不同类型插补函数不同、直线插补缓冲判断用ZAux_Direct_GetRemain_LineBuffer
				   if(iremain > 0)
				   {
					   //加入一段,每段可以有自己的ForceSpeed
					   iresult = ZAux_Direct_SetForceSpeed(g_handle, 0, destdis[g_curseges][4]);
					   iresult = ZAux_Direct_MoveAbsSp(g_handle, 4,axislist,destdis[g_curseges]);

					   if(ERR_OK != iresult)
					   {
						   qDebug()<<"call function return error";
					   }
					   g_curseges++;
				   }

		   }
   }
}


void MainWindow::on_checkBox_clicked(bool checked)
{
	if(ui->checkBox->checkState())
	{
	   m_mode1=1;
	}
	else
	{
	   m_mode1=0;
	}
}

void MainWindow::on_checkBox_2_clicked(bool checked)
{
	if(ui->checkBox_2->checkState())
	{
	   m_mode2=1;
	}
	else
	{
	   m_mode2=0;
	}
}

void MainWindow::on_checkBox_3_clicked(bool checked)
{
	if(ui->checkBox_3->checkState())
	{
	   m_mode2=1;
	}
	else
	{
	   m_mode2=0;
	}
}

void MainWindow::on_stop_clicked()
{
	if(NULL == g_handle)
	{
		setWindowTitle("no link");
		return ;
	}

	killTimer(id3);
	qDebug()<<id3;
	ZAux_Direct_Single_Cancel(g_handle,0,2);        //停止主轴 BASE的一个轴
}

void MainWindow::on_comboBox_IP_activated(const QString &arg1)
{

}

void MainWindow::Update_Para()
{
     m_acc = (ui->m_acc->text()).toFloat();
     m_dec = (ui->m_dec->text()).toFloat();
     m_speed = (ui->m_speed->text()).toFloat();
     m_lspeed = (ui->m_lspeed->text()).toFloat();
     m_startang = (ui->m_startang->text()).toFloat();
     m_stopang = (ui->m_stopang->text()).toFloat();
     m_zsmooth = (ui->m_zsmooth->text()).toFloat();
     m_fullradius = (ui->m_fullradius->text()).toFloat();
}
