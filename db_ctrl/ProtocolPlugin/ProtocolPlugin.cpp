#include "ProtocolPlugin.h"
#include <QMessageBox>
#include <QApplication>
#include <qclipboard.h>
#include "instruments.h"
#include "rpc_loger.h"


void ProtocolWidget::updateData()
{
	emit toLog(QString("пришли в модель для %1").arg(db_name));
	showTable();
	if (dataVect.empty())
		progressLabel->setText("Запрос не выдал результатов");

	new_model = new QStandardItemModel(widg);
	new_model->setHorizontalHeaderLabels(headers_list);
	emit toLog(QString("заполняем для %1").arg(db_name));
	int i = 0;
	foreach(const QVariant& q_obj, dataVect)
	{
		QList<QStandardItem*> st_list;

		if (!autofl)
		{
			st_list.push_back(new QStandardItem(QString::number(++noauto_num_table)));	// №
		}
		else
			st_list.push_back(new QStandardItem(QString::number(++auto_num_table))); // № при автопрокрутке

		MsgFromProtocolDB obj = qvariant_cast<MsgFromProtocolDB>(q_obj);
		qint64 tmp_long = obj.dt;
		QString tmp_time_str = QDateTime::fromMSecsSinceEpoch(tmp_long).toString("dd.MM.yyyy hh:mm:ss.zzz");
		QStandardItem* msk_item = new QStandardItem(tmp_time_str);
		msk_item->setData(tmp_long, 44);
		st_list.push_back(msk_item);	//MSK
		if (tmp_long == prev_dt)
			new_slider_value = i;
		st_list.push_back(new QStandardItem(QDateTime::fromTime_t(obj.bv * 4).toUTC().toString("hh:mm:ss")));	//БВ
		st_list.push_back(new QStandardItem(QString("<b>%1</b>").arg(obj.msg))); //сообщение 
		new_model->appendRow(st_list);
		i++;
		//if (!interval)
		//{
		//	if (progress % 50 == 0)
		//	{
		//		progressBar->setValue(progress += 50);
		//		QApplication::processEvents();
		//	}
		//}
	}
	emit updateTable();
}


QWidget* ProtocolPlugin::getFilterWidget(QWidget *parent)
{
	return NULL;
}


MyDockWidget* ProtocolPlugin::getDockWidget(const QString& title, QString ip, QWidget* parent)
{
	clearDockWidget();
	dock_widg = new ProtocolWidget(title, ip, parent);
	return dock_widg;
}


void ProtocolPlugin::clearFilterWidget()
{
	if (filter_widg == NULL)
		delete filter_widg;
}

void ProtocolPlugin::clearDockWidget()
{
	if (dock_widg == NULL)
		delete dock_widg;
}



QList<QMap<QString, QVariant> > ProtocolPlugin::getQuery()
{
	return QList<QMap<QString, QVariant> >();
}