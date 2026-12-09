#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "zmotion.h"
#include "zmcaux.h"
#include <QDebug>
#include <QColorDialog>
#include <QInputDialog>
#include <QString>
#include <QtCore>
#include <QByteArray>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
	g_handle = NULL;
	QTimer *timer = new QTimer(this);
	timer->start(100);
	//初始化控件
	ui->setupUi(this);
	ui->input0_label->setText("iput 0-0");
	ui->input1_label->setText("iput 1-0");
	ui->input2_label->setText("iput 2-0");
	ui->input3_label->setText("iput 3-0");

	//输出口设置相应信号
	connect(timer,SIGNAL(timeout()),this,SLOT(timerUpDate()));
	connect(ui->out0_checkBox,SIGNAL(clicked()),this,SLOT(io_out0()));
	connect(ui->out1_checkBox,SIGNAL(clicked()),this,SLOT(io_out1()));
	connect(ui->out2_checkBox,SIGNAL(clicked()),this,SLOT(io_out2()));
	connect(ui->out3_checkBox,SIGNAL(clicked()),this,SLOT(io_out3()));
	connect(ui->checkBox_all,SIGNAL(clicked()),this,SLOT(io_all_out()));

}

MainWindow::~MainWindow()
{
    delete ui;
}



void MainWindow::on_pushButton_clicked()
{
   //get ip from current list
   int32 iresult;
  // char tmp_buff[16] = {0};
   char * tmp_buff = new char[16];
   QString str;
   QString str_title;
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

	//配置轴0 特殊IO
   ZAux_Direct_SetDatumIn(g_handle,0,0);			//原点
   ZAux_Direct_SetAlmIn(g_handle,0,1);				//伺服报警
   ZAux_Direct_SetFwdIn(g_handle,0,2);				//正限位
   ZAux_Direct_SetRevIn(g_handle,0,3);				//负限位

   ZAux_Direct_SetInvertIn(g_handle,0,m_evenhome);												//IO口为常开还是常闭
   ZAux_Direct_SetInvertIn(g_handle,1,m_evenalm);
   ZAux_Direct_SetInvertIn(g_handle,2,m_evenfwd);
   ZAux_Direct_SetInvertIn(g_handle,3,m_evenrev);
}




void MainWindow::timerUpDate()//
{

   if(NULL == g_handle)
    {
        ZMC_Close(g_handle);
        return ;
    }
	else
	{
	uint32 iostatus[4] = {0};
	int i=0;
	for (i = 0;i< 4; i++)
	{
	   ZAux_Direct_GetIn(g_handle,i,&iostatus[i]);
	}

	QString str_tmp;
	str_tmp = QString("iput 0-%1").arg(iostatus[0]?"1":"0");
	ui->input0_label->setText(str_tmp);

	str_tmp = QString("iput 1-%1").arg(iostatus[1]?"1":"0");
	ui->input1_label->setText(str_tmp);

	str_tmp = QString("iput 2-%1").arg(iostatus[2]?"1":"0");
	ui->input2_label->setText(str_tmp);

	str_tmp = QString("iput 3-%1").arg(iostatus[3]?"1":"0");
	ui->input3_label->setText(str_tmp);

	int axisstatus = 0;
	ZAux_Direct_GetAxisStatus(g_handle,0,&axisstatus);		//读轴0轴状态，判断限位ALM
	QString str=NULL;
	if(axisstatus == 0 )   //正常
	{
	   str = "Axis 0 normal";
	}
	else
	{
	   str="";
	}

	if(axisstatus & (1<<22))   //ALM 报警
	{
	   str += "Servo alarm    ";
	}

	if(axisstatus & (1<<4))   //正向限位
	{

	   str += " Positive limit alarm    ";
	}

	if(axisstatus & (1<<5))   //负向限位
	{
	   str += " Negative limit alarm   ";
	}
		ui->AXISO_state->setText(str);
	}
}

void MainWindow::on_pushButton_2_clicked()
{
    if(0 != g_handle)
    {
        qDebug()<<"closed";
        ZMC_Close(g_handle);
        g_handle = NULL;

        setWindowTitle("no line");
     }
}


void MainWindow::io_out0()
{
	if(NULL == g_handle)
	 {
		qDebug()<<"先链接控制器";
		return ;
	 }
	bool radio_sel = ui->out0_checkBox->isChecked();

	if(radio_sel==true)
	{
		m_out0=true;
		ZAux_Direct_SetOp(g_handle,0,m_out0);
		ui->out0_checkBox->setText("OUT 0  opening");
	}

	if(radio_sel==false)
	{
		m_out0=false;
		ZAux_Direct_SetOp(g_handle,0,m_out0);
		ui->out0_checkBox->setText("OUT 0  closing");
	}
}

void MainWindow::io_out1()
{
	if(NULL == g_handle)
	{
		qDebug()<<"先链接控制器";
		return ;
	}
	bool radio_sel = ui->out1_checkBox->isChecked();

	if(radio_sel==true)
	{
		m_out1=true;
		ZAux_Direct_SetOp(g_handle,1,m_out1);
		ui->out1_checkBox->setText("OUT 1  opening");

	}

	if(radio_sel==false)
	{
		 m_out1=false;
		 ZAux_Direct_SetOp(g_handle,1,m_out1);
		 ui->out1_checkBox->setText("OUT 1  closing");

	}
}

void MainWindow::io_out2()
{
	if(NULL == g_handle)
	{
		qDebug()<<"先链接控制器";
		return ;
	}
	bool radio_sel = ui->out2_checkBox->isChecked();

	if(radio_sel==true)
	{
		m_out2=true;
		ZAux_Direct_SetOp(g_handle,2,m_out2);
		ui->out2_checkBox->setText("OUT 2  opening");
	}

	if(radio_sel==false)
	{
		m_out2=false;
		ZAux_Direct_SetOp(g_handle,2,m_out2);
		ui->out2_checkBox->setText("OUT 2  closing");
	}
}

void MainWindow::io_out3()
{
	if(NULL == g_handle)
	{
		qDebug()<<"先链接控制器";
		return ;
	}
	bool radio_sel = ui->out3_checkBox->isChecked();

	if(radio_sel==true)
	{
		m_out3=true;
		ZAux_Direct_SetOp(g_handle,3,m_out3);
		ui->out3_checkBox->setText("OUT 3  opening");

	}

	if(radio_sel==false)
	{
		m_out3=false;
		ZAux_Direct_SetOp(g_handle,3,m_out3);
		ui->out3_checkBox->setText("OUT 3  closing");
	}
}

void MainWindow::io_all_out()
{
	if(NULL == g_handle)
	 {
		qDebug()<<"先链接控制器";
		return ;
	 }
	bool radio_sel = ui->checkBox_all->isChecked();

	if(radio_sel==true)
	{
		
		uint8 iostate = 15;
		ZAux_Modbus_Set0x(g_handle,20000,4,&iostate);	//MODBUS_BIT(20000)映射到控制输出口 ，打开输出0-3 二进制15 1111
		ui->checkBox_all->setText("ALL opening");
		
	}

	if(radio_sel==false)
	{
		
	  uint8 iostate = 0;
	  ZAux_Modbus_Set0x(g_handle,20000,4,&iostate);// close
	  ui->checkBox_all->setText("ALL closing");
	}
}


void MainWindow::on_origin_checkBox_clicked()
{
    if(NULL == g_handle)
     {
          qDebug()<<"先链接控制器";
            return ;
     }
        if(ui->origin_checkBox->checkState())
    {
      m_evenhome=true;
      ZAux_Direct_SetInvertIn(g_handle,0,m_evenhome);
    }
    else
    {
       m_evenhome=false;
       ZAux_Direct_SetInvertIn(g_handle,0,m_evenhome);									//IO口为常开还是常闭
    }
}

void MainWindow::on_servo_alarm_checkBox_clicked()
{
    if(NULL == g_handle)
     {
          qDebug()<<"先链接控制器";
            return ;
     }
    if(ui->servo_alarm_checkBox->checkState())
    {
       m_evenalm=true;
       ZAux_Direct_SetInvertIn(g_handle,1,m_evenalm);									//IO口为常开还是常闭

    }
    else
    {
       m_evenalm=false;
       ZAux_Direct_SetInvertIn(g_handle,1,m_evenalm);									//IO口为常开还是常闭

    }
}

void MainWindow::on_posittive_checkBox_clicked()
{
    if(NULL == g_handle)
     {
          qDebug()<<"先链接控制器";
            return ;
     }
    if(ui->posittive_checkBox->checkState())
    {
       m_evenfwd=true;
       ZAux_Direct_SetInvertIn(g_handle,2,m_evenfwd);									//IO口为常开还是常闭

    }
    else
    {
       m_evenfwd=false;
       ZAux_Direct_SetInvertIn(g_handle,2,m_evenfwd);									//IO口为常开还是常闭

    }
}

void MainWindow::on_Negative_checkBox_clicked()
{
    if(NULL == g_handle)
     {
          qDebug()<<"先链接控制器";
            return ;
     }
    if(ui->Negative_checkBox->checkState())
    {
       m_evenrev=true;
       ZAux_Direct_SetInvertIn(g_handle,3,m_evenrev);									//IO口为常开还是常闭
    }
    else
    {
       m_evenrev=false;
       ZAux_Direct_SetInvertIn(g_handle,3,m_evenrev);									//IO口为常开还是常闭
    }
}
