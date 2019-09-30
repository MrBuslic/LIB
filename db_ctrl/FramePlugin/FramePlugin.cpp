#include "FramePlugin.h"
#include <QMessageBox>
#include <QApplication>
#include <qclipboard.h>
#include "instruments.h"
#include "rpc_loger.h"

void FrameWidget::updateData()
{
	showTable();
	if (dataVect.empty())
		progressLabel->setText("Запрос не выдал результатов");

	new_model = new QStandardItemModel(widg);
	new_model->setHorizontalHeaderLabels(headers_list);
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
		MsgFromFrameDB obj = qvariant_cast<MsgFromFrameDB>(q_obj);
		qint64 tmp_long = obj.dt;
		QString tmp_time_str = QDateTime::fromMSecsSinceEpoch(tmp_long).toString("dd.MM.yyyy hh:mm:ss.zzz");
		QStandardItem* msk_item = new QStandardItem(tmp_time_str);
		msk_item->setData(tmp_long, 44);
		st_list.push_back(msk_item);	//MSK
		if (tmp_long == prev_dt)
			new_slider_value = i;
		st_list.push_back(new QStandardItem(QDateTime::fromTime_t(obj.bv * 4).toUTC().toString("hh:mm:ss")));	//БВ
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.label)));	// Метка
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.folder)));	// Папка
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.frame_num)));	// Номер ИК
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.mode)));	// Режим
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.kfk)));	// КФК

		st_list.push_back(new QStandardItem(QString("%1").arg(obj.arrays)));	// МД ИК
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.kvit_string())));	// Квитанции
		QString kks = (obj.kks) ? "НОРМА" : "НЕ НОРМА";
		st_list.push_back(new QStandardItem(QString("%1").arg(kks)));	// ККС
		QString dtk = (obj.dtk) ? "НОРМА" : "НЕ НОРМА";
		st_list.push_back(new QStandardItem(QString("%1").arg(dtk)));	// ДТК
		QString ks = (obj.kks) ? "НОРМА" : "НЕ НОРМА";
		if (obj.mode == "ВТФ")
			st_list.push_back(new QStandardItem("-"));	// КС
		else
			st_list.push_back(new QStandardItem(QString("%1").arg(ks)));	// КС
		QString q10 = (obj.q10_exist) ? "ЕСТЬ" : "НЕТ";
		st_list.push_back(new QStandardItem(QString("%1").arg(q10)));	// q10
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


QWidget* FramePlugin::getFilterWidget(QWidget *parent)
{
	return NULL;
}


MyDockWidget* FramePlugin::getDockWidget(const QString& title, QString ip, QWidget* parent)
{
	clearDockWidget();
	dock_widg = new FrameWidget(title, ip, parent);
	return dock_widg;
}


void FramePlugin::clearFilterWidget()
{
	if (filter_widg == NULL)
		delete filter_widg;
}

void FramePlugin::clearDockWidget()
{
	if (dock_widg == NULL)
		delete dock_widg;
}



QList<QMap<QString, QVariant> > FramePlugin::getQuery()
{
	return QList<QMap<QString, QVariant> >();
}