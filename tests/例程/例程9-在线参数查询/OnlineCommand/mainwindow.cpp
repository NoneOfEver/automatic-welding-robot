#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "zmotion.h"

#include <QDebug>
#include <QObject>
#include <QButtonGroup>
#include <QMessageBox>
#include <QCoreApplication>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
	ui->setupUi(this);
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
}

void MainWindow::on_Close_clicked()
{
	if(NULL != g_handle)
	{
		ZAux_Close(g_handle);
		g_handle = NULL;
		setWindowTitle("未链接");
	}
}

void MainWindow::on_pushButton_clicked()
{

	QString tmp_set_buff;
	QString tmp_buff;
   // char tmp_command_buff[2048] = {0};
	char tmp_commandack_buff[20480] = {0};

	//无连接禁止命令输入
	if (NULL == g_handle)
	{

		tmp_buff.sprintf(">>%s\r\n","Connect First!");
		QByteArray ba;
		ba = tmp_buff.toLatin1();
		m_Showstr=ba.data();
	  //  m_Showstr += tmp_buff;
		ui->plainTextEdit->appendPlainText(m_Showstr);
		return;
	}
	//控件数据获取

	tmp_set_buff=ui->lineEdit->toPlainText().toLatin1();
	QString str=">>";
	str+=tmp_set_buff;
	ui->plainTextEdit->appendPlainText(str);

	bool b= QString(tmp_set_buff).isEmpty();

	if (b==true)//空命令不执行
	{
		return;
	}
	QByteArray ba = tmp_set_buff.toLatin1();
	char *tmp_command_buff=ba.data();
	char *str2="";
	ZAux_Execute(g_handle,tmp_command_buff,tmp_commandack_buff,20480);
  //  qDebug()<<"sss"<<tmp_commandack_buff;
	ui->plainTextEdit->appendPlainText(tmp_commandack_buff);

}

void MainWindow::on_pushButton_2_clicked()
{
    ui->plainTextEdit->clear();
}

