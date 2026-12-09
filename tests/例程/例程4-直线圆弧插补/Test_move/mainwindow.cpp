#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "zmotion.h"
#include "zmcaux.h"
#include <QDebug>
#include <QObject>
#include <QButtonGroup>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
	ui->setupUi(this);
	bt = new QButtonGroup(this);
	bt->addButton(ui->radioButton,0);
	bt->addButton(ui->radioButton_2,1);
	bt->addButton(ui->radioButton_3,2);
	bt->addButton(ui->radioButton_4,3);
	ui->radioButton->setChecked(true);

	ui->lineEdit_Units->setText("100");
	ui->lineEdit_Accel->setText("1000");
	ui->lineEdit_Decel->setText("1000");

	ui->m_x1->setText("0");
	ui->m_x2->setText("0");
	ui->m_y1->setText("0");
	ui->m_y2->setText("0");
	ui->m_z1->setText("0");
	ui->m_z2->setText("0");
	ui->m_u1->setText("0");
	ui->m_u2->setText("0");
	abs=new QButtonGroup(this);
	abs->addButton(ui->m_abs,0);
	abs->addButton(ui->radioButton_5,1);

	ui->m_abs->setChecked(true);

	QTimer *timer = new QTimer();
	connect(timer,SIGNAL(timeout()),this,SLOT(time()));
	timer->start(100);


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
	//初始化轴参数
	for(int i=0 ;i<4;i++)
	{
		ZAux_Direct_SetAtype(g_handle,i,1);				//轴类型  脉冲轴
		ZAux_Direct_SetUnits(g_handle,i,1);				//脉冲当量 1 脉冲为单位
		ZAux_Direct_SetSpeed(g_handle,i,100);		    //速度	UNITS / S
		ZAux_Direct_SetAccel(g_handle,i,1000);          //加速度
		ZAux_Direct_SetDecel(g_handle,i,1000);			//减速度
	}
}

void MainWindow::on_close_clicked()
{
	if(0 != g_handle)
	{
		qDebug()<<"closed";
		ZMC_Close(g_handle);
		g_handle = NULL;

		setWindowTitle("no link!");
	 }
}

void MainWindow::on_start_clicked()
{
	if(NULL == g_handle)
	{
		setWindowTitle("no link!");
		return ;
	}

	QString str_tmp;

	str_tmp =ui->m_x1->text();
	m_xpos1=str_tmp.toFloat();

	str_tmp =ui->m_y1->text();
	m_ypos1=str_tmp.toFloat();

	str_tmp =ui->m_z1->text();
	m_zpos1=str_tmp.toFloat();

	str_tmp =ui->m_u1->text();
	m_upos1=str_tmp.toFloat();


	str_tmp =ui->m_x2->text();
	m_xpos2=str_tmp.toFloat();

	str_tmp =ui->m_y2->text();
	m_ypos2=str_tmp.toFloat();

	str_tmp =ui->m_z2->text();
	m_zpos2=str_tmp.toFloat();

	str_tmp =ui->m_u2->text();
	m_upos2=str_tmp.toFloat();

	int i = 0;
	int axislist[4] = {0,1,2,3};					//运动BASE轴列表
	float poslist[4] = {m_xpos1,m_ypos1,m_zpos1,m_upos1};							//运动列表
	float midlist[4] = {m_xpos2,m_ypos2,m_zpos2,m_upos2};							//圆弧中间点

	float endmove[4] = {0};			//用于相对绝对转换

	//选择参与运动的轴，第一个轴为主轴，插补参数全用主轴参数


   /* str_tmp =ui->Ypos->setText();
	m_ypos1=str_tmp.toFloat();

	str_tmp =ui->Zpos->setText();
	m_zpos1=str_tmp.toFloat();
*/

	ZAux_Direct_Base(g_handle,4,axislist);

	str_tmp = ui->lineEdit_Units->text();
	m_speed = str_tmp.toFloat();
	ZAux_Direct_SetSpeed(g_handle,axislist[0],m_speed);				//速度	UNITS / S

	str_tmp = ui->lineEdit_Accel ->text();
	m_acc = str_tmp.toFloat();
	ZAux_Direct_SetAccel(g_handle,axislist[0],m_acc);				//加速度

	str_tmp = ui->lineEdit_Decel->text();
	m_dec = str_tmp.toFloat();
	ZAux_Direct_SetDecel(g_handle,axislist[0],m_dec);				//减速度



	m_movemode=bt->checkedId();
	m_absmode=abs->checkedId();
	if(m_absmode == 0)		//绝对运动
	{
		switch(m_movemode)
		{
		case 0:
			qDebug()<<"sport atype:0";
				//XY直线插补
			ZAux_Direct_MoveAbs(g_handle,2,axislist,poslist);
			break;
		case 1:
				//XY 3点圆弧
			qDebug()<<"sport atype:1";
			ZAux_Direct_MoveCirc2Abs(g_handle,3,axislist,midlist[0],midlist[1],poslist[0],poslist[1]);
			break;
		case 2:
				//XYZU直线插补
			qDebug()<<"sport atype:2";
			ZAux_Direct_MoveAbs(g_handle,4,axislist,poslist);
			break;
		case 3:
				//XYZ空间圆弧插补U螺旋 没有绝对指令，需要用ENDMOVE_BUFF转相对
			for(i=0;i<4;i++)
			{
				ZAux_Direct_GetEndMoveBuffer(g_handle,i,&endmove[i]);	//计算相对位移
				poslist[i] = poslist[i] - endmove[i];
				midlist[i] = midlist[i] - endmove[i];
			}
			qDebug()<<"sport atype:3";
			ZAux_Direct_MSpherical(g_handle,3,axislist,poslist[0],poslist[1],poslist[2],midlist[0],midlist[1],midlist[2],0,poslist[3],0);
			break;
		default:
			break;
		}
	 }
	else			//相对
	{
		switch(m_movemode)
		{
		case 0:
			//XY直线插补
			qDebug()<<"sport atype:0";
			ZAux_Direct_Move(g_handle,2,axislist,poslist);
			break;
		case 1:
			//XY 3点圆弧
			qDebug()<<"sport atype:1";
			ZAux_Direct_MoveCirc2(g_handle,3,axislist,midlist[0],midlist[1],poslist[0],poslist[1]);
			break;
		case 2:
			//XYZU直线插补
			qDebug()<<"sport atype:2";
			ZAux_Direct_Move(g_handle,4,axislist,poslist);
			break;
		case 3:
			qDebug()<<"sport atype:3";
			//XYZ空间圆弧插补U螺旋 第5轴距离为0
			ZAux_Direct_MSpherical(g_handle,3,axislist,poslist[0],poslist[1],poslist[2],midlist[0],midlist[1],midlist[2],0,poslist[3],0);
			break;
		default:
			break;
		}
	}
}

void MainWindow::on_Stop_clicked()//
{
	if(NULL == g_handle)
		{
		   setWindowTitle("no link!");
			return ;
		}
	ZAux_Direct_Single_Cancel(g_handle,0,2);        //停止主轴 BASE的一个轴
}


void MainWindow::on_Clear_clicked()//
{

	if(NULL == g_handle)
	{
	 qDebug()<<("no link!");
		return ;
	}
	for (int i=0;i<4;i++)
	{
		ZAux_Direct_SetDpos(g_handle,i,0);        //DPOS清零
	}
}

void MainWindow::time()
{

	if(NULL == g_handle)
	{
		ui->motion_state->setText("Motion state: stopping" );
		return ;
	}

	QString Xpos1;
	QString Ypos1;
	QString Zpos1;
	QString Upos1;
	ZAux_Direct_GetDpos( g_handle,0,&m_showx);          //获取当前轴位置
	ZAux_Direct_GetDpos( g_handle,1,&m_showy);          //获取当前轴位置
	ZAux_Direct_GetDpos( g_handle,2,&m_showz);          //获取当前轴位置
	ZAux_Direct_GetDpos( g_handle,3,&m_showu);          //获取当前轴位置

	Xpos1=Xpos1.sprintf("%.2f",m_showx);
	Ypos1=Ypos1.sprintf("%.2f",m_showy);
	Zpos1=Zpos1.sprintf("%.2f",m_showz);
	Upos1=Upos1.sprintf("%.2f",m_showu);

	ui->Xpos->setText(Xpos1);
	ui->Ypos->setText(Ypos1);
	ui->Zpos->setText(Zpos1);
	ui->Upos->setText(Upos1);

 /*   QString str;
	str = QString("%1").arg(m_xpos1);
	ui->m_x1->setText(str);
	  str = QString("%1").arg(m_xpos2);
	ui->m_x2->setText(str);
	  str = QString("%1").arg(m_ypos1);
	ui->m_y1->setText(str);
	  str = QString("%1").arg(m_ypos2);
	ui->m_y2->setText(str);
	  str = QString("%1").arg(m_zpos1);
	ui->m_z1->setText(str);
	  str = QString("%1").arg(m_zpos2);
	ui->m_z2->setText(str);
	  str = QString("%1").arg(m_upos1);
	ui->m_u1->setText(str);
	  str = QString("%1").arg(m_upos2);
	ui->m_u2->setText(str);*/

	if(0!= g_handle)
	{
		int status = 0;
		ZAux_Direct_GetIfIdle(g_handle,0,&status);           //判断主轴状态（即BASE的第一个轴）
		if (status == -1)
		{
			ui->motion_state->setText("Motion state: stopping" );
		}
		else
		{
			ui->motion_state->setText("Motion state: in motion" );
		}
	}
}


