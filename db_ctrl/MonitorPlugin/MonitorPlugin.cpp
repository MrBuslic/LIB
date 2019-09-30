#include "MonitorPlugin.h"
#include <QMessageBox>
#include <QApplication>
#include <qclipboard.h>
#include "instruments.h"
#include "rpc_loger.h"


void MonitorWidget::updateData()
{
	//emit toLog(QString("пришли в модель для %1").arg(db_name));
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
			st_list.push_back(new QStandardItem(QString::number(++auto_num_table)));
		MsgFromMonitorDB obj = qvariant_cast<MsgFromMonitorDB>(q_obj);
		qint64 tmp_long = obj.dt;
		QString tmp_time_str1 = QDateTime::fromMSecsSinceEpoch(tmp_long / 1000).toString("dd.MM.yyyy hh:mm:ss.zzz");
		tmp_time_str1 += QString(".%1").arg(tmp_long % 1000, 3, 10, QChar('0'));
		QStandardItem* msk_item = new QStandardItem(tmp_time_str1);
		msk_item->setData(tmp_long, 44);
		st_list.push_back(msk_item);	//MSK
		if (tmp_long == prev_dt)
			new_slider_value = i;
		st_list.push_back(new QStandardItem(QDateTime::fromTime_t(obj.bv * 4).toUTC().toString("hh:mm:ss")));	//БВ
		qint64 utc_long = obj.utc;
		QString tmp_timeUTC_str = QDateTime::fromMSecsSinceEpoch(utc_long).toString("dd.MM.yyyy hh:mm:ss");
		st_list.push_back(new QStandardItem(tmp_timeUTC_str));						//UTC

		QString f_string = (obj.receive == 0) ? "1" : (( (obj.saddr == 0 )||(obj.saddr == 31)) ? "4" : "2" );

		st_list.push_back(new QStandardItem(f_string));		// Формат
		QString lineMKO = (obj.reserveBus == false) ? "О" : "Р";
		st_list.push_back(new QStandardItem(QString("%1.%2").arg(obj.chan).arg(lineMKO)));	// Магистраль и линия МКО

		//st_list.push_back(new QStandardItem(QString("%1").arg(obj.reserveBus)));	// Линия МКО
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.addr)));			// Адрес
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.saddr)));			// Подадрес
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.nWords)));		// Количество слов данных

		if ((obj.addr == 4) && ((obj.saddr == 28)||(obj.saddr == 29)))
			st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><pre><b>%2</b></pre></font>").arg(instr::get_aik_colour(8)).arg(obj.words)));
		else
			st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><pre><b>%2</b></pre></font>").arg(instr::get_aik_colour(obj.addr)).arg(obj.words)));
//		st_list.push_back(new QStandardItem(obj.words));
		st_list.push_back(new QStandardItem(QString(" %1 ").arg(obj.cwd, 4, 16, QChar('0')).toUpper()));
		st_list.push_back(new QStandardItem(QString(" %1 ").arg(obj.swd, 4, 16, QChar('0')).toUpper()));
		new_model->appendRow(st_list);
		i++;
		//table_model->appendRow(st_list);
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

MonitorWidget::MonitorWidget(const QString& title, QString ip, QWidget* parent)
	: MyDockWidget(title, ip, "MKO", QStringList() << "№" << "MSK" << "БВ"
		<< "UTC" << "Формат" << "МКО" << "Адрес" << "Подадрес" << "Число\nСД"
		<< "СД" << "КС" << "ОС", parent)
{
	WordItemDelegate* word_delegate = new WordItemDelegate;
	mainTable->setItemDelegateForColumn(9, word_delegate);
	connect(cur_thr, &DBReaderThread::finishedRead, this, &MonitorWidget::updateData, Qt::DirectConnection);

	QGridLayout * filter_hl = new QGridLayout(custom_widget);

	QStringList ab_names;
	ab_names << "MKPA" << "МБК02/14Р732" << "АСН-Е" << "МБК04/ЛКА-05"
		 << "БЭЧ-Е" << "14Р733" << "МБК07" << "МК/РК" << "БУП ОНА"
		 << "БАО-В" << "БКОИ" << "БАУ" << "БАЛОИ" << "БАО ШПК" << "БАО УПК"
		 << "БАО ОС" << "БАО СГО" << "БУФАР" << "БУП ОНА1" << "БУП ОНА2"
		 << "АОС" << "БКиС" << "БСО" << "24" << "25" << "26" << "УКП";
	filter_gb = new QGroupBox();
	for (int i = 0; i < ab_names.count(); i++)
	{


		QCheckBox * tmp_check = new QCheckBox(QString("%1").arg(ab_names[i]));
		tmp_check->setStyleSheet(QString("color: %1").arg(instr::get_aik_colour(i+1)));
		//tmp_check->setFont(instr::mainFont());
		tmp_check->setChecked(true);
		filter_cb.push_back(tmp_check);
		connect(tmp_check, &QCheckBox::stateChanged, this, &MonitorWidget::cb_changed);

		filter_hl->addWidget(filter_cb[i], i / 9, i % 9);

		//filter_cb << new QCheckBox("2");
		//filter_cb << new QCheckBox("3");

	}
}

void MonitorWidget::cb_changed(int state)
{
	standartFindList.clear();
	QMap<QString, QVariant> tmp_query_map;
	QString tmp_query = "{\"$and\":[";
	bool all_checked = true;
	for (int i = 0; i < filter_cb.count(); i++)
	{

		if (!filter_cb[i]->isChecked())
		{
			all_checked = false;
			tmp_query += QString("{\"addr\":{\"$ne\" : %1}},").arg(i+1);
		}
	}
	tmp_query.chop(1);

	if (!all_checked)
	{
		tmp_query += "]}";

		if (!filter_cb[3]->isChecked() && filter_cb[7]->isChecked())
			tmp_query = QString("{\"$or\":[%1,{\"$and\":[{\"addr\":{\"$eq\" : 4}},{\"$or\":[{\"saddr\":{\"$eq\":28}},{\"saddr\":{\"$eq\":29}}]}]}]}").arg(tmp_query);

		if (filter_cb[3]->isChecked() && !filter_cb[7]->isChecked())
			tmp_query = QString("{\"$or\":[{%1},{\"$and\":[{\"addr\":{\"$eq\" : 4},{\"saddr\":{\"$eq\":28}},{\"saddr\":{\"$eq\":29}}}}]}").arg(tmp_query);

		tmp_query_map.insert("fullquery", tmp_query);
		standartFindList << tmp_query_map;
	}
	if (autofl)
		startIntervalSearch();
	else
		startSearch();
}



QWidget* MonitorPlugin::getFilterWidget(QWidget *parent)
{
	return NULL;
}


MyDockWidget* MonitorPlugin::getDockWidget(const QString& title, QString ip, QWidget* parent)
{
	clearDockWidget();
	dock_widg = new MonitorWidget(title, ip, parent);
	return dock_widg;
}


void MonitorPlugin::clearFilterWidget()
{
	if (filter_widg == NULL)
		delete filter_widg;
}

void MonitorPlugin::clearDockWidget()
{
	if (dock_widg == NULL)
		delete dock_widg;
}



QList<QMap<QString, QVariant> > MonitorPlugin::getQuery()
{
	return QList<QMap<QString, QVariant> >();
}