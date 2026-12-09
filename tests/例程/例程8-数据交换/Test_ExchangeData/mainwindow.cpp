#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "zmotion.h"
#include "zmcaux.h"
#include <QDebug>
#include <qdebug.h>
#include <QObject>
#include <QButtonGroup>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
	//初始化控件 
	ui->setupUi(this);
	bt = new QButtonGroup(this);
	bt->addButton(ui->radioButton,0);
	bt->addButton(ui->radioButton_2,1);
	ui->radioButton->setChecked(true);
}

MainWindow::~MainWindow()
{
	delete ui;
}

void MainWindow::on_Open_clicked()
{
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



void MainWindow::on_set_modbus_clicked()
{

	uint32 iresult;
	uint16 tmp_val_16 = 0;
	QString tmp_err;
	QString str;
	uint16 addr1;

	m_iRadioNum=bt->checkedId();
	if (0 == m_iRadioNum)//0x 设置
	{
		//获取编辑框设置值
		BYTE tmp_ival=ui->set_0x->text().toInt();
		qDebug()<<tmp_ival;
		addr1=ui->addr_0x->text().toInt();
		qDebug()<<addr1;
		//将设置值写入到0X指定起始地址的连续地址中（最多8位）
	   ZAux_Modbus_Set0x(g_handle,addr1,8,&tmp_ival);

	}


	if (1 == m_iRadioNum)//4x 设置
	{
		BYTE tmp_str=ui->set_4x->text().toInt();
		tmp_val_16 = tmp_str;//atoi(tmp_str);
		addr1=ui->addr_4x->text().toShort();

		iresult = ZAux_Modbus_Set4x(g_handle,addr1,1,&tmp_val_16);
		//iresult = ZAux_Modbus_Set4x_Float(g_handle,(uint16)GetDlgItemInt(IDC_EDIT_4X_ADDR),10,tmp_array);
		if (ERR_OK != iresult )
		{
			tmp_err=tmp_err.sprintf("erro:%d",iresult);
			qDebug()<<tmp_err;
		}
	}
}

void MainWindow::on_get_modbus_clicked()
{
// TODO: Add your control notification handler code here
	uint32 iresult;
	uint8 tmp_ival = 0;
//	float tmp_fval = 0;
	uint16 tmp_val_16 = 0;
	QString tmp_err;
	QString str;
	m_iRadioNum=bt->checkedId();
	uint16 addr1;
	if (0 == m_iRadioNum)//0x 设置
	{
		addr1=ui->addr_0x->text().toInt();
		//将设置值写入到0X指定起始地址的连续地址中（最多8位）
		iresult = ZAux_Modbus_Get0x(g_handle,(uint16)addr1,8,&tmp_ival);
		qDebug()<<tmp_ival;
		str.sprintf("%d",tmp_ival);
		ui->get_0x->setText(str);
		if (ERR_OK != iresult )
		{
			tmp_err=tmp_err.sprintf("erro %d",iresult);
			qDebug()<<tmp_err;
			return;
		}
	}
	if (1 == m_iRadioNum)//4x 设置
	{

		QString tmp_str;
		addr1=ui->addr_4x->text().toShort();
//		iresult = ZAux_Modbus_Get4x_Float(g_handle,(uint16)GetDlgItemInt(IDC_EDIT_4X_ADDR),1,&tmp_fval);
		iresult = ZAux_Modbus_Get4x(g_handle,(uint16)addr1,1,&tmp_val_16);

		if (ERR_OK != iresult)
		{
			tmp_err.sprintf("erro %.d",iresult);
			setWindowTitle(tmp_err);
			return;
		}
//		tmp_str.Format("%.4f",tmp_fval);
		tmp_str.sprintf("%d",tmp_val_16);
		ui->get_4x->setText(tmp_str);
	}

}

void MainWindow::on_set_table_2_clicked()
{
// TODO: Add your control notification handler code here
	uint32 iresult;
	float tmp_fval = 0;
	QString tmp_err;
	QString tmp_str;
	int addr_table;
	BYTE ss=ui->set_table->text().toFloat();
	tmp_fval =ss;
	addr_table=ui->table_addr->text().toInt();
	iresult = ZAux_Direct_SetTable(g_handle,(int)addr_table,1,&tmp_fval);
	//iresult = ZAux_Modbus_Set4x_Float(g_handle,(uint16)GetDlgItemInt(IDC_EDIT_4X_ADDR),10,tmp_array);
	if (ERR_OK != iresult )
	{
		tmp_err=tmp_err.sprintf("error %d",iresult);
		qDebug()<<tmp_err;
	}

}

void MainWindow::on_get_table_2_clicked()
{
// TODO: Add your control notification handler code here
	uint32 iresult;
	float tmp_fval = 0;
	QString tmp_err;
	QString tmp_str;
	int addr_table;
	addr_table=ui->table_addr->text().toInt();
	iresult = ZAux_Direct_GetTable(g_handle,(int)addr_table,1,&tmp_fval);
	if (ERR_OK != iresult )
	{

		tmp_err=tmp_err.sprintf("error %d",iresult);
		qDebug()<<tmp_err;
		return;

	}
	tmp_str=tmp_str.sprintf("%.4f",tmp_fval);
	//
	ui->get_table->setText(tmp_str);
}

void MainWindow::on_set_flash_clicked()
{
// TODO: Add your control notification handler code here
	uint32 iresult;
	float tmp_fval[3] = {0};
	QString tmp_err;
	uint16 addr1;

	tmp_fval[0] = ui->set_flash_1->text().toFloat();
	tmp_fval[1] = ui->set_flash_2->text().toFloat();
	tmp_fval[2] = ui->set_flash_3->text().toFloat();
	addr1=ui->flash_addr->text().toShort();
	iresult = ZAux_FlashWritef(g_handle,(uint16)addr1,3,tmp_fval);
	//iresult = ZAux_Modbus_Set4x_Float(g_handle,(uint16)GetDlgItemInt(IDC_EDIT_4X_ADDR),10,tmp_array);
	if (ERR_OK != iresult )
	{
		tmp_err=tmp_err.sprintf("error %d",iresult);
		qDebug()<<tmp_err;
		return ;
	}
}
void MainWindow::on_get_flash_clicked()
{
	uint32 iresult;
	float tmp_fval[3] = {0};
	uint32 tmp_num = 0;
	QString tmp_err;
	QString tmp_str0,tmp_str1,tmp_str2;
	QString tmp_str;
	uint16 addr1;
	addr1=ui->flash_addr->text().toShort();

	iresult = ZAux_FlashReadf(g_handle,(uint16)addr1,3,tmp_fval,&tmp_num);
	if (ERR_OK != iresult )
	{
		tmp_err=tmp_err.sprintf("error %d",iresult);
		qDebug()<<tmp_err;
		return;
	}
	//把获取的数值 写入到控件
	tmp_str0=tmp_str0.sprintf("%.4f",tmp_fval[0]);
	tmp_str1=tmp_str1.sprintf("%.4f",tmp_fval[1]);
	tmp_str2=tmp_str2.sprintf("%.4f",tmp_fval[2]);
	ui->get_flash_1->setText(tmp_str0);
	ui->get_flash_2->setText(tmp_str1);
	ui->get_flash_3->setText(tmp_str2);
}
