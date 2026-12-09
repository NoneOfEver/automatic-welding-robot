#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QColorDialog>
#include <QInputDialog>
#include <QString>
#include <QByteArray>
MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
	ui->setupUi(this);
	ip_scan();
	g_handle = 0;
	ui->comboBox_IP->setEditable(true);
	ui->comboBox_IP->clear();
	ui->comboBox_IP->addItem("192.168.0.11");
	setWindowTitle("no link");
	m_nTimerId = -1;
//Axis Paramter init
	ui->lineEdit_Units->setText("1000");
	ui->lineEdit_Lspeed->setText("0");
	ui->lineEdit_Speed->setText("10");
	ui->lineEdit_Accel->setText("100");
	ui->lineEdit_Decel->setText("100");
	ui->lineEdit_Sramp->setText("20");
	ui->lineEdit_inchdis->setText("10");
//AxisStatue init
	ui->label_statue->setText("Idle : stop");
	ui->label_dpos->setText("Dpos : 0");
	ui->label_vspeed->setText("Vspeed : 0");

//Axis group add and init set
	AxisGroup = new QButtonGroup(this);
	AxisGroup->addButton(ui->radioButton_x,0);
	AxisGroup->addButton(ui->radioButton_y,1);
	AxisGroup->addButton(ui->radioButton_z,2);
	AxisGroup->addButton(ui->radioButton_r,3);
	ui->radioButton_x->setChecked(true);//set init checked
//Run Mode group add and init set
	RunModeGroup = new QButtonGroup(this);
	RunModeGroup->addButton(ui->radioButton_continue,0);
	RunModeGroup->addButton(ui->radioButton_inch,1);
	ui->radioButton_continue->setChecked(true);//set init checked

}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::ip_scan()
{

}
 void MainWindow::closeEvent(QCloseEvent *event)
 {
	 if(0 != g_handle)
	 {
		 ZMC_Close(g_handle);
		 g_handle = NULL;
		 setWindowTitle("no linK");
		 killTimer(m_nTimerId);
		 m_nTimerId=-1;
		 qDebug()<<"close";
	  }
}


void MainWindow::on_pushButton_OpenEth_clicked()
{
	//get ip from current list
	int32 iresult;
	int nIndex = 0;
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
		killTimer(m_nTimerId);
	}
	iresult = ZMC_OpenEth(tmp_buff,&g_handle);
	if(0 == iresult)
	{
		str_title = ("linked:");
		str_title += tmp_buff;
		setWindowTitle(str_title);
		m_nTimerId = startTimer(10);

		int idle;
		float fdpos;
		float fvspeed;
		QString str_tmp;
		ZAux_Direct_GetIfIdle(g_handle,AxisGroup->checkedId(),&idle);
		str_tmp = QString("Idle : %1").arg(idle?"stop":"run");
		ui->label_statue->setText(str_tmp);
		//dpos
		ZAux_Direct_GetDpos(g_handle,AxisGroup->checkedId(),&fdpos);
		str_tmp = QString("Dpos : %1").arg(fdpos);
		ui->label_dpos->setText(str_tmp);
		//vspeed
		ZAux_Direct_GetVpSpeed(g_handle,AxisGroup->checkedId(),&fvspeed);
		str_tmp = QString("Vspeed : %1").arg(fvspeed);
		ui->label_vspeed->setText(str_tmp);
	}
	else
	{
		setWindowTitle("no link!");
	}


}
void MainWindow::on_comboBox_IP_activated(int index)
{

}

void MainWindow::on_pushButton_Run_clicked()
{
	if(0 == g_handle)
	{
		qDebug()<<"not link control!!";
		return;
	}
	qDebug()<<"link control ok!!";

	int32 axis_num;
	QString str_tmp;
	float float_tmp;
	int isidle = 0;
	//get axis num
	axis_num = AxisGroup->checkedId();
	qDebug()<<"axis_num"<<axis_num;

	ZAux_Direct_GetIfIdle(g_handle,axis_num,&isidle);
	if(!isidle)
	{
		qDebug()<<"not stop";
		return;
	}
	//set units
	str_tmp = ui->lineEdit_Units->text();
	float_tmp = str_tmp.toFloat();
	ZAux_Direct_SetUnits(g_handle, axis_num, float_tmp);
	//set speed
	str_tmp = ui->lineEdit_Speed->text();
	float_tmp = str_tmp.toFloat();
	ZAux_Direct_SetSpeed(g_handle,axis_num,float_tmp);
	//set accel
	str_tmp = ui->lineEdit_Accel->text();
	float_tmp = str_tmp.toFloat();
	ZAux_Direct_SetAccel(g_handle,axis_num,float_tmp);
	//set decel
	str_tmp = ui->lineEdit_Decel->text();
	float_tmp = str_tmp.toFloat();
	ZAux_Direct_SetDecel(g_handle,axis_num,float_tmp);
	//set sramp
	str_tmp = ui->lineEdit_Sramp->text();
	float_tmp = str_tmp.toFloat();
	ZAux_Direct_SetSramp(g_handle,axis_num,float_tmp);

	//single run
	if(1 == RunModeGroup->checkedId())//inch
	{
		//get inch distance
		str_tmp = ui->lineEdit_inchdis->text();
		float_tmp = str_tmp.toFloat();
		ZAux_Direct_Single_Move(g_handle,axis_num,ui->checkBox_dir->checkState()?-float_tmp:float_tmp);
	}
	else if(0 == RunModeGroup->checkedId())//continue
	{

		ZAux_Direct_Single_Vmove(g_handle,axis_num,ui->checkBox_dir->checkState()?-1:1);
        }
}

void MainWindow::on_pushButton_Stop_clicked()
{
	if(0 == g_handle)
	{
		qDebug()<<"not link control!!";
		return;
	}
	int isidle = 0;
	ZAux_Direct_GetIfIdle(g_handle,AxisGroup->checkedId(),&isidle);
	if(isidle) return;
	ZAux_Direct_Single_Cancel(g_handle,AxisGroup->checkedId(),2);
}

void MainWindow::on_pushButton_RePos_clicked()
{
	if(0 == g_handle)
	{
		qDebug()<<"not link control!!";
		return;
	}
	int isidle = 0;
	ZAux_Direct_GetIfIdle(g_handle,AxisGroup->checkedId(),&isidle);
	if(!isidle) return;
	ZAux_Direct_SetDpos(g_handle,AxisGroup->checkedId(),0);
}
void MainWindow::timerEvent(QTimerEvent *event)
{

    if(m_nTimerId == event->timerId())
    {
       // qDebug()<<"timer out!!!"<<m_nTimerId;
        int idle;
        float fdpos;
        float fvspeed;
        QString str_tmp;
        ZAux_Direct_GetIfIdle(g_handle,AxisGroup->checkedId(),&idle);
        str_tmp = QString("Idle : %1").arg(idle?"stop":"run");
        ui->label_statue->setText(str_tmp);
        //dpos
        ZAux_Direct_GetDpos(g_handle,AxisGroup->checkedId(),&fdpos);
        str_tmp = QString("Dpos : %1").arg(fdpos);
        ui->label_dpos->setText(str_tmp);
        //vspeed
        ZAux_Direct_GetVpSpeed(g_handle,AxisGroup->checkedId(),&fvspeed);
        str_tmp = QString("Vspeed : %1").arg(fvspeed);
        ui->label_vspeed->setText(str_tmp);
    }



}

void MainWindow::on_pushButton_CloseEth_clicked()
{ 
   if(0 != g_handle)
   {
	   ZMC_Close(g_handle);
	   g_handle = NULL;
	   setWindowTitle("no line");
	   killTimer(m_nTimerId);
	   m_nTimerId=-1;
	}
}
