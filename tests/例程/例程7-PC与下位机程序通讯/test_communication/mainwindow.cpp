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
	//init
	ui->setupUi(this);
	ui->lineEdit->setText("0");
	ui->lineEdit_2->setText("0");
	ui->lineEdit_3->setText("0");
	ui->lineEdit_4->setText("100");
	ui->lineEdit_5->setText("200");
	ui->lineEdit_6->setText("300");
	ui->lineEdit_7->setText("0");
	ui->lineEdit_8->setText("0");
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
	id1=startTimer(100);
}

void MainWindow::on_Close_clicked()
{
	if(NULL != g_handle)
	{
		ZAux_Close(g_handle);
		g_handle = NULL;
		setWindowTitle("no link");
	}

}


void MainWindow::timerEvent(QTimerEvent *event)
{

    if(NULL == g_handle)
    {
         setWindowTitle("no link");
         return ;
    }

    if(event->timerId() == id1)
    {
        QString Xpos1;
        QString Ypos1;
        QString Zpos1;
        QString strdata1;
        QString strdata2;
        float showpos[3] ={0};
        float data[2] ={0};

        ZAux_Direct_GetDpos( g_handle,0,&showpos[0]);          //获取当前轴位置
        ZAux_Direct_GetDpos( g_handle,1,&showpos[1]);          //获取当前轴位置
        ZAux_Direct_GetDpos( g_handle,2,&showpos[2]);          //获取当前轴位置
        ZAux_Direct_GetVariablef( g_handle,"data1",&data[0]);  //获取当前轴位置

        ZAux_Direct_GetVrf(g_handle,0,1,&data[1]);

        Xpos1=Xpos1.sprintf("X:%.2f",showpos[0]);
        Ypos1=Ypos1.sprintf("Y:%.2f",showpos[1]);
        Zpos1=Zpos1.sprintf("Z:%.2f",showpos[2]);

        strdata1=strdata1.sprintf("DATA1: %.2f",data[0]);
        strdata2=strdata2.sprintf("VR(0):%.2f",data[1]);

        ui->Xpos->setText(Xpos1);
        ui->Ypos->setText(Ypos1);
        ui->Zpos->setText(Zpos1);

        ui->data->setText(strdata1);
        ui->vr->setText(strdata2);
    }
}


void MainWindow::on_Test1_clicked()
{
	if(NULL == g_handle)
	{
	   setWindowTitle("no link");
		return ;

	}
	uint32 result;
	update();//刷新参数
	QString str_tmp;
	str_tmp=ui->lineEdit->text();
	m_pos1=str_tmp.toFloat();
	str_tmp=ui->lineEdit_2->text();
	m_pos2=str_tmp.toFloat();
	str_tmp=ui->lineEdit_3->text();
	m_pos3=str_tmp.toFloat();

	float array[4] ;
	array[0] =  m_pos1;
	array[1] =  m_pos2;
	array[2] =  m_pos3;

	ZAux_Modbus_Set4x_Float(g_handle,10,3,&array[0]);		//发送数据

	int cmd = 1;
	ZAux_Modbus_Set4x_Long(g_handle,0,1,&cmd);		//发送命令
}

void MainWindow::on_Test2_clicked()
{
    if(NULL == g_handle)
        {
           setWindowTitle("no link");
            return ;
        }

	QString str_tmp;
	str_tmp=ui->lineEdit_4->text();
	m_pos4=str_tmp.toFloat();
	str_tmp=ui->lineEdit_5->text();
	m_pos5=str_tmp.toFloat();
	str_tmp=ui->lineEdit_6->text();
	m_pos6=str_tmp.toFloat();
	float array[3]={0} ;
	array[0] =  m_pos4;
	array[1] =  m_pos5;
	array[2] =  m_pos6;

	uint32 result= ZAux_Modbus_Set4x_Float(g_handle,20,3,&array[0]);		//发送数据
	qDebug()<<result;
	int cmd = 2;
	ZAux_Modbus_Set4x_Long(g_handle,0,1,&cmd);		//发送命令
}

void MainWindow::on_Test3_clicked()
{
	 if(NULL == g_handle)
	{
		setWindowTitle("no link");
		return ;
	}
	md = 3;
	int c
	ZAux_Modbus_Set4x_Long(g_handle,0,1,&cmd);		//发送命令
}




void MainWindow::on_Test4_clicked()
{
         if(NULL == g_handle)
        {
            setWindowTitle("no link");
            return ;
        }

        int cmd = 4;
        ZAux_Modbus_Set4x_Long(g_handle,0,1,&cmd);		//发送命令
}



void MainWindow::on_Changedata_clicked()
{
        if(NULL == g_handle)
        {
            setWindowTitle("no link");
            return ;
        }

        QString str_tmp;
        str_tmp=ui->lineEdit_7->text();
        m_data1=str_tmp.toFloat();
        str_tmp=ui->lineEdit_8->text();
        m_vr0=str_tmp.toFloat();

        QString strdata1;
        strdata1=strdata1.sprintf("data1 = %.2f",m_data1);
        QByteArray ba = strdata1.toLocal8Bit();
        char *s=ba.data();

        //字符串命令方式，将命令按BASIC命令格式发送下去。可以操作全局变量或者全局函数，或者参数
        ZAux_DirectCommand(g_handle,s,NULL,0);
        ZAux_Direct_SetVrf(g_handle,0,1,&m_vr0);		//设置VR

}
