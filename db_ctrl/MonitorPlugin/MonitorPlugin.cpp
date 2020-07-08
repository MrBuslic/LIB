#include "MonitorPlugin.h"
#include <QMessageBox>
#include <QApplication>
#include <qclipboard.h>
#include "instruments.h"
#include "rpc_loger.h"
#include "OKs/OKReader.h"

static OKController ok_ctrl;

void MonitorWidget::updateData()
{
	//emit toLog(QString("пришли в модель для %1").arg(db_name));
	showTable();
	bool prev_dt_found = false;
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
			st_list.push_back(new QStandardItem(QString::number(++noauto_num_table)));	// № NUMBER = 0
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
		if ((!prev_dt_found) && (tmp_long >= prev_dt))
		{
			new_slider_value = i;
			prev_dt_found = true;
		}
		st_list.push_back(new QStandardItem(QDateTime::fromTime_t(obj.bv * 4).toUTC().toString("hh:mm:ss")));	//БВ BV = 2
		qint64 utc_long = obj.utc;
		QString tmp_timeUTC_str = QDateTime::fromMSecsSinceEpoch(utc_long).toString("dd.MM.yyyy hh:mm:ss");
		st_list.push_back(new QStandardItem(tmp_timeUTC_str));						//UTC

		QString f_string = (obj.receive == 0) ? "1" : (( (obj.saddr == 0 )||(obj.saddr == 31)) ? "4" : "2" );

		st_list.push_back(new QStandardItem(f_string));		// Формат FORMAT = 4
		QString lineMKO = (obj.reserveBus == false) ? "О" : "Р";
		st_list.push_back(new QStandardItem(QString("%1.%2").arg(obj.chan).arg(lineMKO)));	// Магистраль и линия МКО LINE_MKO = 5

		//st_list.push_back(new QStandardItem(QString("%1").arg(obj.reserveBus)));	// Линия МКО 
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.addr)));			// Адрес ADR = 6
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.saddr)));			// Подадрес PADR = 7
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.nWords)));		// Количество слов данных COUNT_CD = 8 
		QStandardItem* new_sd_item;
		if ((obj.addr == 4) && ((obj.saddr == 28)||(obj.saddr == 29)))
			new_sd_item = new QStandardItem(QString("<pre><font color = \"%1\" face = \"Consolas\" size = 4><b>%2</b></font></pre>").arg(instr::get_aik_colour(8)).arg(obj.words));
			///////st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><pre><b>%2</b></pre></font>").arg(instr::get_aik_colour(8)).arg(obj.words)));
		else
			new_sd_item = new QStandardItem(QString("<pre><font color = \"%1\" face = \"Consolas\" size = 4><b>%2</b></font></pre>").arg(instr::get_aik_colour(obj.addr)).arg(obj.words));
			///////st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><pre><b>%2</b></pre></font>").arg(instr::get_aik_colour(obj.addr)).arg(obj.words)));
//		st_list.push_back(new QStandardItem(obj.words));
		new_sd_item->setData(obj.words,44);
		st_list.push_back(new_sd_item); // CD = 9
		st_list.push_back(new QStandardItem(QString(" %1 ").arg(obj.cwd, 4, 16, QChar('0')).toUpper())); // KS = 10
		st_list.push_back(new QStandardItem(QString(" %1 ").arg(obj.swd, 4, 16, QChar('0')).toUpper())); // OS = 11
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
	mainTable->setContextMenuPolicy(Qt::CustomContextMenu);
	connect(mainTable, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(slot_menu_mon(QPoint)));
}


void MonitorWidget::slot_menu_mon(QPoint pos)
{

	menu = new QMenu(this);
	synch_mon = new QAction(trUtf8("Синхронизация"), this);
	
	open_ok_mon = new QAction(trUtf8("Просмотр ОК"), this);

	connect(synch_mon, SIGNAL(triggered()), this, SLOT(synchronization()));
	connect(open_ok_mon, SIGNAL(triggered()), this, SLOT(info_dlg()));
	menu->addAction(synch_mon);
	menu->addAction(open_ok_mon);
	menu->popup(mainTable->viewport()->mapToGlobal(pos));
}

void MonitorWidget::info_dlg()
{
	int row = mainTable->selectionModel()->currentIndex().row();
	int column = mainTable->selectionModel()->currentIndex().column();
	if (column == CD)
	{
		QModelIndex tmp_index = table_model->index(row, COUNT_CD);
		QString countSD = tmp_index.data().toString();
		if (countSD == "0")
			countSD = "32";
		tmp_index = table_model->index(row, PADR);
		QString padr = tmp_index.data().toString();
		tmp_index = table_model->index(row, ADR);
		QString adr = tmp_index.data().toString();
		tmp_index = table_model->index(row, column);
		/*QString SD = tmp_index.data().toString();
		SD.remove(0, 34);
		SD.chop(17);
		SD.simplified();*/
		QString SD = tmp_index.data(44).toString();
		emit OK_dlg_mon(adr, padr, SD, countSD, "OK");

	}
}

void MonitorWidget::OK_dlg_mon(QString adr, QString padr, QString SD, QString countSD, QString whoIs)
{
	info_dlg_ok = new QDialog(this, Qt::WindowSystemMenuHint);

	//dlg->setWindowTitle(QString("Результаты вычисления ОК по %1/%2/%3").arg(adr, padr, countSD));

	QPushButton *okBut = new QPushButton(info_dlg_ok);
	okBut->setFlat(true);
	QPixmap pix(":img/ok.png");
	okBut->setIcon(pix);
	okBut->setIconSize(QSize(30, 29));

	QTableView *OkTable = new QTableView(info_dlg_ok);
	QStandardItemModel *ok_table_model = new QStandardItemModel(info_dlg_ok);
	OkTable->setModel(ok_table_model);
	QStringList tmp;
	if (whoIs == "MDCBK")
	{
		ok_table_model->setHorizontalHeaderLabels(QStringList() << "№ сообщ/СД в МД ЦБК" << "СД(HEX)" << "Информация в слове данных" << "Информация в разряде"
			<< "Номер разряда" << "Состояние");
	}
	else
	{
		(whoIs == "4MDCBK") ? tmp << "№ сообщ/СД в МД ЦБК" << "СД(HEX)" : tmp << "А/ПА/№СД";
		ok_table_model->setHorizontalHeaderLabels(QStringList() << "№ сигнала" << tmp << "Номер разряда"
			<< "Функциональное назначение сигнала ОК" << "Сигнал состояния ОК");
	}

	OkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
	//OkTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

	OkTable->setAlternatingRowColors(true); //теперь строки зеброй красит
	OkTable->horizontalHeader()->setStyleSheet("QHeaderView::section {background-color: rgb(204, 204, 204);};  ");
	//OkTable->verticalHeader()->setStyleSheet("QHeaderView::section {background-color: rgb(204, 204, 204);};  ");
	OkTable->verticalHeader()->hide();
	OkTable->setStyleSheet(instr::get_table_style());

	QVBoxLayout *v_lay = new QVBoxLayout(info_dlg_ok);

	v_lay->addWidget(OkTable);
	v_lay->addWidget(okBut, 0, Qt::AlignRight);

	connect(okBut, &QPushButton::clicked, info_dlg_ok, &QDialog::deleteLater);

	QString fileName;
	if (whoIs == "MDCBK")
		//fileName = "../../appdata/Тестовый_массив_М17.xml";
		fileName = QApplication::applicationDirPath() + "/Тестовый_массив_М17.xml";
	else
		//fileName = "../../appdata/ВЕИР.461971.010ТБ13.xml";
		fileName = QApplication::applicationDirPath() + "/ВЕИР.461971.010ТБ13.xml";
	QFile file(fileName);
	if (!file.open(QFile::ReadOnly | QFile::Text))
	{
		QMessageBox::warning(this, tr("QXmlStream Operators"),
			tr("Cannot read file %1:\n%2.")
			.arg(fileName)
			.arg(file.errorString()));
		return;
	}

	XMLReader reader;
	auto ok_list = reader.read(&file, adr, padr, SD, countSD.toInt());
	QString device = "";
	int row_count = 0;
	foreach(OK ok, ok_list)
	{
		device = ok.device;
		QList<QStandardItem*> st_list;
		if (whoIs != "MDCBK")
			st_list.push_back(new QStandardItem(ok.ok_id));

		(whoIs == "4MDCBK" || whoIs == "MDCBK") ? st_list.push_back(new QStandardItem(ok.ok_cbkMsg + "/" + ok.ok_cbkWordNumStart)) : st_list.push_back(new QStandardItem(ok.ok_mkoAddr + "/" + ok.ok_mkoSAddr + "/" + ok.ok_mkoWord));
		if (whoIs != "OK")
		{
			int pos = (ok.ok_cbkMsg.toInt() - 1) * 32 + ok.ok_cbkWordNumStart.toInt()/*ok.ok_cbkWordNum.toInt()*/; // Позиция нужного слова
			SD.replace("\n", " ");
			QStringList myStringList = SD.split(' ');		// TODO баг сплита на во время переноса строки \n
			if (myStringList.size() < pos - 1)
				break;
			QString  curSD = myStringList.at(pos - 1);
			curSD = curSD.toUpper();
			while (curSD.size() < 4)
				curSD.prepend("0");
			curSD.prepend("0x");

			if (whoIs == "4MDCBK" || whoIs == "MDCBK")
				st_list.push_back(new QStandardItem(curSD));
		}
		if (whoIs == "MDCBK")
		{
			st_list.push_back(new QStandardItem(ok.ok_name));
			st_list.push_back(new QStandardItem(ok.ok_descr));
			st_list.push_back(ok.ok_mkoBitCount.toInt() == 1 ? new QStandardItem(ok.ok_mkoBitStart) : new QStandardItem(ok.ok_mkoBitStart + "-" + QString::number(ok.ok_mkoBitStart.toInt() + ok.ok_mkoBitCount.toInt() - 1)));
		}
		else
		{
			st_list.push_back(ok.ok_mkoBitCount.toInt() == 1 ? new QStandardItem(ok.ok_mkoBitStart) : new QStandardItem(ok.ok_mkoBitStart + "-" + QString::number(ok.ok_mkoBitStart.toInt() + ok.ok_mkoBitCount.toInt() - 1)));
			st_list.push_back(new QStandardItem(ok.ok_descr));
		}

		int color = 0;
		bool MDCBK = (whoIs == "4MDCBK" || whoIs == "MDCBK") ? true : false;
		st_list.push_back(new QStandardItem(checkOkState(ok, SD, ok_list, color, MDCBK)));
		ok_table_model->appendRow(st_list);

		if (color == 1)
		{
			QModelIndex ind;
			ind = ok_table_model->index(row_count, 4);
			((QStandardItemModel*)ind.model())->item(ind.row(), 4)->setData(QBrush(Qt::red),
				Qt::BackgroundRole);
			ok_table_model->item(ind.row(), 4)->setData(QBrush(Qt::red), Qt::BackgroundRole);
		}
		++row_count;
	}
	OkTable->resizeColumnsToContents();
	int iWidth = OkTable->verticalHeader()->sizeHint().width();
	for (int i = 0; i < ok_table_model->columnCount(); i++)
	{
		iWidth += OkTable->horizontalHeader()->sectionSize(i);
	}

	int iHeight = OkTable->horizontalHeader()->sizeHint().height();;
	for (int i = 0; i < ok_table_model->rowCount(); i++)
	{
		iHeight += OkTable->verticalHeader()->sectionSize(i);
	}

	OkTable->adjustSize();
	OkTable->horizontalHeader()->adjustSize();

	if (ok_table_model->rowCount() > 25)
	{
		OkTable->setMinimumHeight(780);
		//iWidth += OkTable->verticalScrollBar()->sizeHint().width();
	}
	else
		OkTable->setMinimumHeight(iHeight + 2);	// +2 


	info_dlg_ok->setWindowTitle(QString("Результаты вычисления ОК %1 по %2/%3/%4").arg(device, adr, padr, countSD));
	OkTable->setMinimumWidth(iWidth);

	info_dlg_ok->show();

}


QString MonitorWidget::checkOkState(OK ok, QString SD, QList<OK> okList, int &color, bool MDCBK, bool ifState)
{
	QString res = "";
	SD.replace("  ", " ");
	SD.replace("\n", " ");
	QStringList myStringList = SD.split(' ');		// TODO баг сплита на во время переноса строки \n
	QString curSD;
	if (MDCBK)
	{
		int pos = (ok.ok_cbkMsg.toInt() - 1) * 32 + ok.ok_cbkWordNumStart.toInt(); // Позиция нужного слова
		curSD = myStringList.at(pos - 1);
	}
	else
		curSD = myStringList.at(ok.ok_mkoWord.toInt() - 1);
	if (ok.ok_id == "2519")	// TODO проверить ифы
	{
		//int a;
		//a = a + 1; 
	}
	qDebug() << ok.ok_id;
	curSD.prepend("0x");
	if (ok.analiz_ok_id != "")
	{
		QString val_str = "";
		int val = 0;
		if (!ifState)
		{
			foreach(OK tmp_ok, okList)
			{
				if (tmp_ok.ok_id == ok.analiz_ok_id)		// TODO ПРОВЕРИТЬ АНАЛИЗ ОК ok id="2519"> и <analiz_ok id="1215">
				{
					val_str = checkOkState(tmp_ok, SD, okList, color, MDCBK, 1);
					val = val_str.toInt(0, 10);
					break;
				}
			}
		}
		//	if (val_str == "")
		//	return "Ошибка";

		for (int i = 0; i < ok.analiz_ok.size(); ++i)
		{
			if (ok.analiz_ok.at(i).value == val)
			{
				int iVal = curSD.toInt(0, 16);
				int mask = 65535;
				mask = mask >> (16 - ok.ok_mkoBitCount.toInt());
				mask = mask << ok.ok_mkoBitStart.toInt();

				int res_ok = iVal & mask;
				res_ok = res_ok >> ok.ok_mkoBitStart.toInt();

				for (int j = 0; j < ok.analiz_ok.at(i).state.size(); ++j)
				{
					if (ok.analiz_ok.at(i).state.at(j).value == QString::number(res_ok))
					{
						res = ok.analiz_ok.at(i).state.at(j).descr;
						if (ifState)
							res = ok.analiz_ok.at(i).state.at(j).value;
						break;
					}
				}
				if (res == "")
				{
					res = "Ошибка";
				}
			}
		}


	}
	if (!ok.okForm.available)	// Если не формула, то обычные стейты
	{

		int iVal = curSD.toInt(0, 16);
		int mask = 65535;
		mask = mask >> (16 - ok.ok_mkoBitCount.toInt());
		mask = mask << ok.ok_mkoBitStart.toInt();

		int res_ok = iVal & mask;
		res_ok = res_ok >> ok.ok_mkoBitStart.toInt();

		for (int i = 0; i < ok.okStateList.size(); ++i)
		{
			if (ok.okStateList.at(i).value.toInt(0, 10) == res_ok)
			{
				res = ok.okStateList.at(i).descr;
				if (ifState)
					res = ok.okStateList.at(i).value;
				break;
			}
			if (ok.okStateList.at(i).value == "")	// <state descr="Резерв"/>
			{
				res = ok.okStateList.at(i).descr;
				break;
			}
		}
		if (res == "")
		{
			res = "Ошибка";
		}
	}
	else
	{
		if (ok.okForm.form != "")
		{
			int iVal = curSD.toInt(0, 16);
			int mask = 65535;
			mask = mask >> (16 - ok.ok_mkoBitCount.toInt());
			mask = mask << ok.ok_mkoBitStart.toInt();

			int res_ok = iVal & mask;
			res_ok = res_ok >> ok.ok_mkoBitStart.toInt();

			if (ok.okForm.ogran_poluch_min != "" && ok.okForm.ogran_poluch_max != "")
				if (res_ok < ok.okForm.ogran_poluch_min.toInt(0, 10) || res_ok > ok.okForm.ogran_poluch_max.toInt(0, 10))
					return "Ошибка";

			for (int i = 0; i < ok.okForm.const_poluch_list.size(); ++i)
				if (ok.okForm.const_poluch_list.at(i).value.toInt(0, 10) == res_ok)
					return ok.okForm.const_poluch_list.at(i).descr;

			QString formula = ok.okForm.form;
			formula.replace(QString("полученное_значение"), QString(QString::number(res_ok)));
			formula.replace(QString(","), QString("."));

			QScriptEngine engine;
			res = QString::number(engine.evaluate(formula).toNumber());

			if (ok.okForm.ogran_res_min != "" && ok.okForm.ogran_res_max != "")
				if (res.toInt(0, 10) < ok.okForm.ogran_res_min.toInt(0, 10) || res.toInt(0, 10) > ok.okForm.ogran_res_max.toInt(0, 10))
				{
					color = 1;
					return res;
				}

			for (int i = 0; i < ok.okForm.const_res_list.size(); ++i)
				if (ok.okForm.const_res_list.at(i).value.toInt(0, 10) == res.toInt(0, 10))
					return ok.okForm.const_res_list.at(i).descr;

			if (ok.okForm.cc == "16")
			{
				res = QString("%1").arg(res.toInt(0, 10), 0, 16);
				res.prepend(QString("0x"));
			}
			res.append(QString(" %1").arg(ok.okForm.ci));
		}
	}
	return res;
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

MonitorFilter::MonitorFilter(QWidget *parent) :MyFilterWidget(parent)
{
	settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "DB_settings.ini";

	QVBoxLayout *v_layout = new QVBoxLayout(this);
	//setFixedSize(100, 100);
	setMinimumWidth(1600);
	MSKLabel = new QLabel("MSK", this);
	MSK1Edit = new QLineEdit(this);
	MSK1Edit->setMinimumHeight(25);
	MSK1Edit->setMaximumWidth(135);
	MSK1Edit->setInputMask("99.99.9999 99:99:99.999");

	MSK2Edit = new QLineEdit(this);
	MSK2Edit->setMaximumHeight(25);
	MSK2Edit->setMaximumWidth(135);
	MSK2Edit->setInputMask("99.99.9999 99:99:99.999");

	ADRLabel = new QLabel("Адрес", this);
	ADREdit = new QLineEdit(this);
	//ADREdit->setMaximumHeight(25);
	//ADREdit->setMaximumWidth(100);
	ADREdit->setValidator(new QIntValidator(0, 31));

	PADRLabel = new QLabel("Подадрес", this);
	PADREdit = new QLineEdit(this);
	//PADREdit->setMaximumHeight(25);
	//PADREdit->setMaximumWidth(100);
	PADREdit->setValidator(new QIntValidator(0, 31));

	CountSDLabel = new QLabel("Количество СД", this);
	CountSDEdit = new QLineEdit(this);
	//CountSDEdit->setMaximumHeight(25);
	//CountSDEdit->setMaximumWidth(100);
	CountSDEdit->setValidator(new QIntValidator(0, 32));

	OKLabel = new QLabel("№ ОК, Значение", this);
	OKEdit = new QLineEdit(this);
	OKEdit->setMaximumHeight(25);
	OKEdit->setMaximumWidth(100);

	BTLabel = new QLabel("БВ", this);
	BT1Edit = new QLineEdit(this);
	BT1Edit->setMaximumHeight(25);
	BT1Edit->setMaximumWidth(135);
	BT1Edit->setInputMask("99:99:99");

	BT2Edit = new QLineEdit(this);
	BT2Edit->setMaximumHeight(25);
	BT2Edit->setMaximumWidth(135);
	BT2Edit->setInputMask("99:99:99");

	UTCLabel = new QLabel("UTC", this);
	UTCEdit = new QLineEdit(this);
	UTCEdit->setMaximumHeight(25);
	UTCEdit->setMaximumWidth(135);
	UTCEdit->setInputMask("99.99.9999 99:99:99");

	UTCEdit2 = new QLineEdit(this);
	UTCEdit2->setMaximumHeight(25);
	UTCEdit2->setMaximumWidth(135);
	UTCEdit2->setInputMask("99.99.9999 99:99:99");

	diffBTLabel = new QLabel("Расхождение БВ", this);
	diffBTEdit = new QLineEdit(this);
	diffBTEdit->setMaximumHeight(25);
	diffBTEdit->setMaximumWidth(135);

	diffBTEdit2 = new QLineEdit(this);
	diffBTEdit2->setMaximumHeight(25);
	diffBTEdit2->setMaximumWidth(135);

	MMKOGroupBox = new QGroupBox("Магистраль МКО", this);
	MMKOCheckBox1 = new QCheckBox("0", this);
	MMKOCheckBox1->setChecked(true);
	MMKOCheckBox2 = new QCheckBox("1", this);
	MMKOCheckBox2->setChecked(true);
	QHBoxLayout *MMKOLayout = new QHBoxLayout();
	MMKOLayout->addWidget(MMKOCheckBox1);
	MMKOLayout->addWidget(MMKOCheckBox2);
	MMKOGroupBox->setLayout(MMKOLayout);

	LMKOGroupBox = new QGroupBox("Линия МКО", this);
	LMKOCheckBox1 = new QCheckBox("О", this);
	LMKOCheckBox1->setChecked(true);
	LMKOCheckBox2 = new QCheckBox("Р", this);
	LMKOCheckBox2->setChecked(true);
	QHBoxLayout *LMKOLayout = new QHBoxLayout(this);
	LMKOLayout->addWidget(LMKOCheckBox1);
	LMKOLayout->addWidget(LMKOCheckBox2);
	LMKOGroupBox->setLayout(LMKOLayout);

	FormatGroupBox = new QGroupBox("Формат", this);
	FormatCheckBox1 = new QCheckBox("1", this);
	FormatCheckBox1->setChecked(true);
	FormatCheckBox2 = new QCheckBox("2", this);
	FormatCheckBox2->setChecked(true);
	FormatCheckBox3 = new QCheckBox("4", this);
	FormatCheckBox3->setChecked(false);
	QVBoxLayout *FormatLayout = new QVBoxLayout(this);
	FormatLayout->addWidget(FormatCheckBox1);
	FormatLayout->addWidget(FormatCheckBox2);
	FormatLayout->addWidget(FormatCheckBox3);
	FormatGroupBox->setLayout(FormatLayout);

	CWLabel = new QLabel("КС", this);
	CWEdit = new QLineEdit(this);
	CWEdit->setMaximumHeight(25);
	CWEdit->setMaximumWidth(135);

	AWLabel = new QLabel("ОС", this);
	AWEdit = new QLineEdit(this);
	AWEdit->setMaximumHeight(25);
	AWEdit->setMaximumWidth(135);

	KU_SPOBULabel = new QLabel("КУ СПО-БУ", this);
	KU_SPOBUEdit = new QLineEdit(this);
	//KU_SPOBUEdit->setMaximumHeight(25);
	//KU_SPOBUEdit->setMaximumWidth(135);

	KS_KPI2Label = new QLabel("КС КПИ2", this);
	KS_KPI2Edit = new QLineEdit(this);
	//KS_KPI2Edit->setMaximumHeight(25);
	//KS_KPI2Edit->setMaximumWidth(135);

	MD_CBKLabel = new QLabel("МД ЦБК", this);
	MD_CBKEdit = new QLineEdit(this);
	//MD_CBKEdit->setMinimumHeight(25);
	//MD_CBKEdit->setMaximumWidth(135);

	SDLabel = new QLabel("СД", this);
	SDEdit = new QTextEdit(this);
	//SDEdit->setMinimumHeight(90);
	SDEdit->setMaximumHeight(142);
	SDEdit->setMinimumWidth(460);

	metkaLabel = new QLabel("Метка", this);
	metkaEdit = new QLineEdit(this);
	//metkaEdit->setMinimumHeight(25);
	//metkaEdit->setMinimumWidth(206);

	allFilters_btn = new QPushButton("Все фильтры", this);
	cleanFilter_btn = new QPushButton("Очистить фильтры", this);
	defaultFilter_btn = new QPushButton("Фильтры по умолчанию ", this);
	loadFilter_btn = new QPushButton("Загрузить фильтры", this);
	saveFilter_btn = new QPushButton("Сохранить фильтры ", this);
	defaultFilter_btn->setVisible(false);
	h_filterMKOLayout = new QHBoxLayout();

	DB_MKOmini1GridLayout = new QGridLayout;
	DB_MKOmini2GridLayout = new QGridLayout;
	DB_MKOmini3GridLayout = new QGridLayout;
	DB_MKOmini4GridLayout = new QGridLayout;
	DB_MKOmini5GridLayout = new QGridLayout;
	DB_MKOmini6GridLayout = new QGridLayout;
	DB_MKOmini7GridLayout = new QGridLayout;

	filter1MKOGroupBox = new QGroupBox();
	filter2MKOGroupBox = new QGroupBox();
	filter3MKOGroupBox = new QGroupBox();
	filter4MKOGroupBox = new QGroupBox();
	filter5MKOGroupBox = new QGroupBox();
	filter6MKOGroupBox = new QGroupBox();
	filter7MKOGroupBox = new QGroupBox();

	DB_MKOmini1GridLayout->addWidget(MSKLabel, 0, 0, 1, 2, Qt::AlignHCenter);
	DB_MKOmini1GridLayout->addWidget(MSK1Edit, 1, 0);
	DB_MKOmini1GridLayout->addWidget(MSK2Edit, 1, 1);
	DB_MKOmini1GridLayout->addWidget(BTLabel, 2, 0, 1, 2, Qt::AlignHCenter);
	DB_MKOmini1GridLayout->addWidget(BT1Edit, 3, 0);
	DB_MKOmini1GridLayout->addWidget(BT2Edit, 3, 1);
	DB_MKOmini1GridLayout->addWidget(UTCLabel, 4, 0, 1, 2, Qt::AlignHCenter);
	DB_MKOmini1GridLayout->addWidget(UTCEdit, 5, 0);
	DB_MKOmini1GridLayout->addWidget(UTCEdit2, 5, 1);
	DB_MKOmini1GridLayout->addWidget(diffBTLabel, 6, 0, 1, 2, Qt::AlignHCenter);
	DB_MKOmini1GridLayout->addWidget(diffBTEdit, 7, 0);
	DB_MKOmini1GridLayout->addWidget(diffBTEdit2, 7, 1);
	//DB_MKOmini1GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 8, 0);

	DB_MKOmini2GridLayout->addWidget(MMKOGroupBox, 0, 0, 2, 1, Qt::AlignCenter);
	DB_MKOmini2GridLayout->addWidget(LMKOGroupBox, 0, 1, 2, 1, Qt::AlignCenter);
	DB_MKOmini2GridLayout->addWidget(FormatGroupBox, 0, 2, 4, 1, Qt::AlignLeft);
	DB_MKOmini2GridLayout->addWidget(CWLabel, 2, 0, Qt::AlignHCenter);
	DB_MKOmini2GridLayout->addWidget(CWEdit, 3, 0);
	DB_MKOmini2GridLayout->addWidget(AWLabel, 2, 1, Qt::AlignHCenter);
	DB_MKOmini2GridLayout->addWidget(AWEdit, 3, 1);
	DB_MKOmini2GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 6);

	DB_MKOmini3GridLayout->addWidget(ADRLabel, 0, 0, Qt::AlignHCenter);
	DB_MKOmini3GridLayout->addWidget(ADREdit, 1, 0);
	DB_MKOmini3GridLayout->addWidget(PADRLabel, 0, 1, Qt::AlignHCenter);
	DB_MKOmini3GridLayout->addWidget(PADREdit, 1, 1);
	DB_MKOmini3GridLayout->addWidget(CountSDLabel, 0, 2, Qt::AlignHCenter);
	DB_MKOmini3GridLayout->addWidget(CountSDEdit, 1, 2);
	DB_MKOmini3GridLayout->addWidget(SDLabel, 2, 0, 1, 3, Qt::AlignHCenter);
	DB_MKOmini3GridLayout->addWidget(SDEdit, 3, 0, 3, 3);
	DB_MKOmini3GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 4);

	DB_MKOmini4GridLayout->addWidget(OKLabel, 0, 0, Qt::AlignHCenter);
	DB_MKOmini4GridLayout->addWidget(OKEdit, 1, 0);
	//DB_MKOmini4GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4,4);
	DB_MKOmini5GridLayout->addWidget(KU_SPOBULabel, 0, 0, Qt::AlignHCenter);
	DB_MKOmini5GridLayout->addWidget(KU_SPOBUEdit, 1, 0);
	DB_MKOmini5GridLayout->addWidget(KS_KPI2Label, 0, 1, Qt::AlignHCenter);
	DB_MKOmini5GridLayout->addWidget(KS_KPI2Edit, 1, 1);
	DB_MKOmini5GridLayout->addWidget(MD_CBKLabel, 0, 2, Qt::AlignHCenter);
	DB_MKOmini5GridLayout->addWidget(MD_CBKEdit, 1, 2);

	DB_MKOmini6GridLayout->addWidget(metkaLabel, 0, 0, Qt::AlignHCenter);
	DB_MKOmini6GridLayout->addWidget(metkaEdit, 1, 0);



	filter1MKOGroupBox->setLayout(DB_MKOmini1GridLayout);
	filter2MKOGroupBox->setLayout(DB_MKOmini2GridLayout);
	filter3MKOGroupBox->setLayout(DB_MKOmini3GridLayout);
	filter4MKOGroupBox->setLayout(DB_MKOmini4GridLayout);
	filter5MKOGroupBox->setLayout(DB_MKOmini5GridLayout);
	filter6MKOGroupBox->setLayout(DB_MKOmini6GridLayout);

	DB_MKOmini7GridLayout->addWidget(filter4MKOGroupBox, 0, 0);
	DB_MKOmini7GridLayout->addWidget(filter5MKOGroupBox, 1, 0);
	DB_MKOmini7GridLayout->addWidget(filter6MKOGroupBox, 2, 0);
	//BD_MKOmini7GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 3, 1);

	filter7MKOGroupBox->setLayout(DB_MKOmini7GridLayout);

	h_filterMKOLayout->addWidget(filter1MKOGroupBox);
	h_filterMKOLayout->addWidget(filter2MKOGroupBox);
	h_filterMKOLayout->addWidget(filter3MKOGroupBox);
	h_filterMKOLayout->addWidget(filter7MKOGroupBox);

	h_filterMKOLayout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
	QHBoxLayout *lay_buttons = new QHBoxLayout();
	lay_buttons->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
	lay_buttons->addWidget(saveFilter_btn);
	lay_buttons->addWidget(loadFilter_btn);
	lay_buttons->addWidget(cleanFilter_btn);
	lay_buttons->addWidget(allFilters_btn);
	lay_buttons->addWidget(defaultFilter_btn);
	//lay_buttons->addWidget(okButton);
	//lay_buttons->addWidget(cancelButton);

	v_layout->setMargin(11);
	v_layout->setSpacing(8);
	v_layout->addLayout(h_filterMKOLayout);
	v_layout->addLayout(lay_buttons);

	//connect(cancelButton, &QPushButton::clicked, this, &QPushButton::close);
	//connect(cancelButton, &QPushButton::clicked, this, &MonitorFilter::del);
	//connect(okButton, &QPushButton::clicked, this, &MonitorFilter::pushOkButton);
	connect(SDEdit, &QTextEdit::textChanged, this, &MonitorFilter::SDTextChange);

	connect(MSK1Edit, &QLineEdit::textChanged, this, &MonitorFilter::MSKTextCheck);
	connect(MSK2Edit, &QLineEdit::textChanged, this, &MonitorFilter::MSKTextCheck);
	connect(UTCEdit, &QLineEdit::textChanged, this, &MonitorFilter::MSKTextCheck);
	connect(UTCEdit2, &QLineEdit::textChanged, this, &MonitorFilter::MSKTextCheck);
	connect(BT1Edit, &QLineEdit::textChanged, this, &MonitorFilter::MSKTextCheck);
	connect(BT2Edit, &QLineEdit::textChanged, this, &MonitorFilter::MSKTextCheck);
	connect(allFilters_btn, &QPushButton::clicked, this, &MonitorFilter::setAllFilters);
	connect(defaultFilter_btn, &QPushButton::clicked, this, &MonitorFilter::setDefaultFilters);
	connect(cleanFilter_btn, &QPushButton::clicked, this, &MonitorFilter::CleanFilters);
	connect(loadFilter_btn, &QPushButton::clicked, this, &MonitorFilter::LoadFilters);
	connect(saveFilter_btn, &QPushButton::clicked, this, &MonitorFilter::SaveFilters);

	setDefaultFilters();
	
}

void MonitorFilter::CleanFilters() {
	//settings_dir_path = QFileDialog::getOpenFileName(this, "Открыть набор фильтров",
	//	settings_dir_path, "clear_settings(*.ini)");
	//if (settings_dir_path.isEmpty())
		settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "clear_settings.ini";
	QSettings *settings = new QSettings(settings_dir_path, QSettings::IniFormat, this);
	settings->beginGroup("StandartSettigs");
	MSK1Edit->setText(settings->value("MSK1Edit", "").toString());
	MSK2Edit->setText(settings->value("MSK2Edit", "").toString());
	BT1Edit->setText(settings->value("BT1Edit", "").toString());
	BT2Edit->setText(settings->value("BT2Edit", "").toString());
	ADREdit->setText(settings->value("ADREdit", "").toString());
	PADREdit->setText(settings->value("PADREdit", "").toString());
	CountSDEdit->setText(settings->value("CountSDEdit", "").toString());
	OKEdit->setText(settings->value("OKEdit", "").toString());
	SDEdit->setText(settings->value("SDEdit", "").toString());
	settings->endGroup();
	settings->beginGroup("AllSettigs");
	UTCEdit->setText(settings->value("UTCEdit", "").toString());
	UTCEdit2->setText(settings->value("UTCEdit2", "").toString());
	diffBTEdit->setText(settings->value("diffBTEdit", "").toString());
	diffBTEdit2->setText(settings->value("diffBTEdit2", "").toString());
	CWEdit->setText(settings->value("CWEdit", "").toString());
	AWEdit->setText(settings->value("AWEdit", "").toString());
	KU_SPOBUEdit->setText(settings->value("KU_SPOBUEdit", "").toString());
	KS_KPI2Edit->setText(settings->value("KS_KPI2Edit", "").toString());
	metkaEdit->setText(settings->value("metkaEdit", "").toString());
	MD_CBKEdit->setText(settings->value("MD_CBKEdit", "").toString());

	MMKOCheckBox1->setChecked(settings->value("FormatCheckBox1", true).toBool());
	MMKOCheckBox2->setChecked(settings->value("MMKOCheckBox2", true).toBool());
	LMKOCheckBox1->setChecked(settings->value("LMKOCheckBox1", true).toBool());
	LMKOCheckBox2->setChecked(settings->value("LMKOCheckBox2", true).toBool());
	FormatCheckBox1->setChecked(settings->value("FormatCheckBox1", true).toBool());
	FormatCheckBox2->setChecked(settings->value("FormatCheckBox2", true).toBool());
	FormatCheckBox3->setChecked(settings->value("FormatCheckBox3", true).toBool());
	settings->endGroup();

}

void MonitorFilter::SaveFilters() {
	settings_dir_path = QFileDialog::getSaveFileName(this, "Сохранить набор фильтров",
		settings_dir_path, "DB_settings(*.ini)");
	if (settings_dir_path.isEmpty())
		settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "DB_settings.ini";
	QSettings *settings = new QSettings(settings_dir_path, QSettings::IniFormat, this);
	settings->remove("");
	settings->beginGroup("StandartSettigs");
	settings->setValue("MSK1Edit", MSK1Edit->text());
	settings->setValue("MSK2Edit", MSK2Edit->text());
	settings->setValue("BT1Edit", BT1Edit->text());
	settings->setValue("BT2Edit", BT2Edit->text());
	settings->setValue("ADREdit", ADREdit->text());
	settings->setValue("PADREdit", PADREdit->text());
	settings->setValue("CountSDEdit", CountSDEdit->text());
	settings->setValue("OKEdit", OKEdit->text());
	settings->setValue("SDEdit", SDEdit->toPlainText());
	settings->setValue("CWEdit", CWEdit->text());
	settings->setValue("AWEdit", AWEdit->text());
	settings->endGroup();
	settings->beginGroup("AllSettigs");
	settings->setValue("UTCEdit", UTCEdit->text());
	settings->setValue("UTCEdit2", UTCEdit2->text());
	settings->setValue("diffBTEdit", diffBTEdit->text());
	settings->setValue("diffBTEdit2", diffBTEdit2->text());
	settings->setValue("KU_SPOBUEdit", KU_SPOBUEdit->text());
	settings->setValue("KS_KPI2Edit", KS_KPI2Edit->text());
	settings->setValue("metkaEdit", metkaEdit->text());
	settings->setValue("MD_CBKEdit", MD_CBKEdit->text());

	settings->setValue("MMKOCheckBox1", MMKOCheckBox1->isChecked());
	settings->setValue("MMKOCheckBox2", MMKOCheckBox2->isChecked());
	settings->setValue("LMKOCheckBox1", LMKOCheckBox1->isChecked());
	settings->setValue("LMKOCheckBox2", LMKOCheckBox2->isChecked());
	settings->setValue("FormatCheckBox1", FormatCheckBox1->isChecked());
	settings->setValue("FormatCheckBox2", FormatCheckBox2->isChecked());
	settings->setValue("FormatCheckBox3", FormatCheckBox3->isChecked());
	settings->endGroup();

	settings->setValue("Forms/countForms", formValueList.size() - 1);

	/*for (int i = 0; i < formValueList.size(); i++)
	{
		settings->beginGroup(QString("multyFilter%1").arg(i));
		settings->setValue("MSK1", formValueList.at(i)["MSK1"]);
		settings->setValue("MSK2", formValueList.at(i)["MSK2"]);
		settings->setValue("BT1", formValueList.at(i)["BT1"]);
		settings->setValue("BT2", formValueList.at(i)["BT2"]);
		settings->setValue("addr", formValueList.at(i)["addr"]);
		settings->setValue("paddr", formValueList.at(i)["paddr"]);
		settings->setValue("countSD", formValueList.at(i)["countSD"]);
		settings->setValue("OK", formValueList.at(i)["OK"]);
		settings->setValue("SD", formValueList.at(i)["SD"]);
		settings->setValue("CW", formValueList.at(i)["CW"]);
		settings->setValue("AW", formValueList.at(i)["AW"]);

		settings->setValue("UTC1", formValueList.at(i)["UTC1"]);
		settings->setValue("UTC2", formValueList.at(i)["UTC2"]);
		settings->setValue("diffBT1", formValueList.at(i)["diffBT1"]);
		settings->setValue("diffBT2", formValueList.at(i)["diffBT2"]);
		settings->setValue("KU_SPOBU", formValueList.at(i)["KU_SPOBU"]);
		settings->setValue("KS_KPI2", formValueList.at(i)["KS_KPI2"]);
		settings->setValue("MMKO1", formValueList.at(i)["MMKO1"]);
		settings->setValue("MMKO2", formValueList.at(i)["MMKO2"]);
		settings->setValue("LMKO1", formValueList.at(i)["LMKO1"]);
		settings->setValue("LMKO2", formValueList.at(i)["LMKO2"]);
		settings->setValue("format1", formValueList.at(i)["format1"]);
		settings->setValue("format2", formValueList.at(i)["format2"]);
		settings->setValue("format3", formValueList.at(i)["format3"]);
		settings->endGroup();
	}*/
	settings->sync();
}
void MonitorFilter::LoadFilters() {
	settings_dir_path = QFileDialog::getOpenFileName(this, "Открыть набор фильтров",
		settings_dir_path, "DB_settings(*.ini)");
	if (settings_dir_path.isEmpty())
		settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "DB_settings.ini";
	QSettings *settings = new QSettings(settings_dir_path, QSettings::IniFormat, this);
	settings->beginGroup("StandartSettigs");
	MSK1Edit->setText(settings->value("MSK1Edit", "").toString());
	MSK2Edit->setText(settings->value("MSK2Edit", "").toString());
	BT1Edit->setText(settings->value("BT1Edit", "").toString());
	BT2Edit->setText(settings->value("BT2Edit", "").toString());
	ADREdit->setText(settings->value("ADREdit", "").toString());
	PADREdit->setText(settings->value("PADREdit", "").toString());
	CountSDEdit->setText(settings->value("CountSDEdit", "").toString());
	OKEdit->setText(settings->value("OKEdit", "").toString());
	SDEdit->setText(settings->value("SDEdit", "").toString());
	settings->endGroup();
	settings->beginGroup("AllSettigs");
	UTCEdit->setText(settings->value("UTCEdit", "").toString());
	UTCEdit2->setText(settings->value("UTCEdit2", "").toString());
	diffBTEdit->setText(settings->value("diffBTEdit", "").toString());
	diffBTEdit2->setText(settings->value("diffBTEdit2", "").toString());
	CWEdit->setText(settings->value("CWEdit", "").toString());
	AWEdit->setText(settings->value("AWEdit", "").toString());
	KU_SPOBUEdit->setText(settings->value("KU_SPOBUEdit", "").toString());
	KS_KPI2Edit->setText(settings->value("KS_KPI2Edit", "").toString());
	metkaEdit->setText(settings->value("metkaEdit", "").toString());
	MD_CBKEdit->setText(settings->value("MD_CBKEdit", "").toString());

	MMKOCheckBox1->setChecked(settings->value("FormatCheckBox1", true).toBool());
	MMKOCheckBox2->setChecked(settings->value("MMKOCheckBox2", true).toBool());
	LMKOCheckBox1->setChecked(settings->value("LMKOCheckBox1", true).toBool());
	LMKOCheckBox2->setChecked(settings->value("LMKOCheckBox2", true).toBool());
	FormatCheckBox1->setChecked(settings->value("FormatCheckBox1", true).toBool());
	FormatCheckBox2->setChecked(settings->value("FormatCheckBox2", true).toBool());
	FormatCheckBox3->setChecked(settings->value("FormatCheckBox3", true).toBool());
	settings->endGroup();
}

QString MonitorFilter::textFromList()
{
	QString formStr;
	formStr = "Фильтры: ";
	if (list.at(0).contains("MSK1"))
		formStr += "MSK1:" + list.at(0)["MSK1"].toString() + "; ";
	if (list.at(0).contains("MSK2"))
		formStr += "MSK2:" + list.at(0)["MSK2"].toString() + "; ";
	if (list.at(0).contains("BT1"))
		formStr += "БВ1:" + list.at(0)["BT1"].toString() + "; ";
	if (list.at(0).contains("BT2"))
		formStr += "БВ2:" + list.at(0)["BT2"].toString() + "; ";
	if (list.at(0).contains("UTC1"))
		formStr += "UTC1:" + list.at(0)["UTC1"].toString() + "; ";
	if (list.at(0).contains("UTC2"))
		formStr += "UTC2:" + list.at(0)["UTC2"].toString() + "; ";
	if (list.at(0).contains("diffBT1"))
		formStr += "Расхождение1:" + list.at(0)["diffBT1"].toString() + "; ";
	if (list.at(0).contains("diffBT2"))
		formStr += "Расхождение2:" + list.at(0)["diffBT2"].toString() + "; ";
	if (list.at(0).contains("addr"))
		formStr += "Адрес:" + list.at(0)["addr"].toString() + "; ";
	if (list.at(0).contains("paddr"))
		formStr += "Подадрес:" + list.at(0)["paddr"].toString() + "; ";
	if (list.at(0).contains("countSD"))
		formStr += "Количество СД:" + list.at(0)["countSD"].toString() + "; ";
	if (list.at(0).contains("OK"))
		formStr += "№ОК:" + list.at(0)["OK"].toString() + "; ";
	if (list.at(0).contains("SD"))
		formStr += "СД:" + list.at(0)["SD"].toString() + "; ";
	if (list.at(0).contains("CW"))
		formStr += "КС:" + list.at(0)["CW"].toString() + "; ";
	if (list.at(0).contains("AW"))
		formStr += "ОС:" + list.at(0)["AW"].toString() + "; ";
	if (list.at(0).contains("KU_SPOBU"))
		formStr += "КУ СПО-БУ:" + list.at(0)["KU_SPOBU"].toString() + "; ";
	if (list.at(0).contains("KS_KPI2"))
		formStr += "КС КПИ2:" + list.at(0)["KS_KPI2"].toString() + "; ";

	return formStr;
}

QStringList MonitorFilter::menuFromList() 
{
	QStringList menu_list;
	menu_list << "Синхронизация" << "Просмотр ОК";
	return menu_list;
}

/*QAction MonitorFilter::menuForm()
{
	
}*/


void MonitorFilter::SDTextChange()
{
	QString text = SDEdit->toPlainText();
	QStringList list = text.split(" ");
	for (QString str : list)
	{
		if (!QRegExp("^[0-9A-Fa-f]{4}$").exactMatch(str) && !QRegExp("^[!][0-9A-Fa-f]{4}$").exactMatch(str)
			&& !QRegExp("^[x]{4}$").exactMatch(str) && !QRegExp("^[0-9A-Fa-f]{4}[m][0-9A-Fa-f]{4}$").exactMatch(str))
		{
			SDEdit->setStyleSheet("QTextEdit { background: rgb(255, 128, 128);}");
			return;
		}
	}
	SDEdit->setStyleSheet("");
}

void MonitorFilter::MSKTextCheck(QString str)
{
	QObject *obj = QObject::sender();
	QLineEdit *ld = qobject_cast<QLineEdit *>(obj);
	if (str == ".. ::." || str == "::")
	{
		ld->setStyleSheet("");
		return;
	}

	if (obj == MSK1Edit || obj == MSK2Edit || obj == UTCEdit || obj == UTCEdit2)
	{
		if (QDateTime::fromString(ld->text(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch() == 0)
		{
			ld->setStyleSheet("QLineEdit { background: rgb(255, 128, 128);}");
		}
		else
			ld->setStyleSheet("");
	}
	if (obj == BT1Edit || obj == BT2Edit)
	{
		if (QDateTime::fromString(ld->text(), "hh:mm:ss").toMSecsSinceEpoch() == 0)
		{
			ld->setStyleSheet("QLineEdit { background: rgb(255, 128, 128);}");
		}
		else
			ld->setStyleSheet("");
	}
}

void MonitorFilter::setDefaultFilters()
{
	//filter_widg->setMaximumHeight(240);
	filter_bool = true;
	defaultFilter_btn->setVisible(false);
	allFilters_btn->setVisible(true);
	MSK1Edit->show();
	MSK2Edit->show();
	ADREdit->show();
	PADREdit->show();
	CountSDEdit->show();
	SDEdit->show();
	BT1Edit->show();
	BT2Edit->show();
	OKEdit->show();
	MSKLabel->show();
	ADRLabel->show();
	PADRLabel->show();
	BTLabel->show();
	OKLabel->show();
	SDLabel->show();

	CountSDLabel->hide();
	CountSDEdit->hide();
	CWLabel->hide();
	AWLabel->hide();
	KU_SPOBULabel->hide();
	KS_KPI2Label->hide();
	MD_CBKLabel->hide();
	UTCLabel->hide();
	diffBTLabel->hide();
	CWEdit->hide();
	AWEdit->hide();
	KU_SPOBUEdit->hide();
	KS_KPI2Edit->hide();
	MD_CBKEdit->hide();
	UTCEdit->hide();
	UTCEdit2->hide();
	diffBTEdit->hide();
	diffBTEdit2->hide();
	MMKOGroupBox->hide();
	LMKOGroupBox->hide();
	FormatGroupBox->hide();
	MMKOCheckBox1->hide();
	MMKOCheckBox2->hide();
	LMKOCheckBox1->hide();
	LMKOCheckBox2->hide();
	FormatCheckBox1->hide();
	FormatCheckBox2->hide();
	FormatCheckBox3->hide();
	allFilters = false;
	filter2MKOGroupBox->hide();
	filter5MKOGroupBox->hide();
}


void MonitorFilter::setAllFilters()
{

	filter_bool = false;
	defaultFilter_btn->setVisible(true);
	allFilters_btn->setVisible(false);
	setMaximumHeight(250);
	MSK1Edit->show();
	MSK2Edit->show();
	ADREdit->show();
	PADREdit->show();
	SDEdit->show();
	BT1Edit->show();
	BT2Edit->show();
	OKEdit->show();
	MSKLabel->show();
	ADRLabel->show();
	PADRLabel->show();
	CountSDLabel->show();
	SDLabel->show();
	BTLabel->show();
	OKLabel->show();

	CountSDEdit->show();
	CWLabel->show();
	AWLabel->show();
	KU_SPOBULabel->show();
	KS_KPI2Label->show();
	MD_CBKLabel->show();
	UTCLabel->show();
	diffBTLabel->show();
	CWEdit->show();
	AWEdit->show();
	KU_SPOBUEdit->show();
	KS_KPI2Edit->show();
	MD_CBKEdit->show();
	UTCEdit->show();
	UTCEdit2->show();
	diffBTEdit->show();
	diffBTEdit2->show();
	MMKOGroupBox->show();
	LMKOGroupBox->show();
	FormatGroupBox->show();
	MMKOCheckBox1->show();
	MMKOCheckBox2->show();
	LMKOCheckBox1->show();
	LMKOCheckBox2->show();
	FormatCheckBox1->show();
	FormatCheckBox2->show();
	FormatCheckBox3->show();
	allFilters = true;
	filter2MKOGroupBox->show();
	filter5MKOGroupBox->show();
}
QList<QMap<QString, QVariant> > MonitorFilter::getQueryStruct()
{
	list.clear();
	QMap<QString, QVariant> tmp_query;
	list.append(tmp_query);
	if (MSK1Edit->text() != ".. ::.")
		list[0].insert("MSK1", MSK1Edit->text());
	if (MSK2Edit->text() != ".. ::.")
		list[0].insert("MSK2", MSK2Edit->text());
	if (BT1Edit->text() != "::")
		list[0].insert("BT1", BT1Edit->text());
	if (BT2Edit->text() != "::")
		list[0].insert("BT2", BT2Edit->text());

	//if (stackWidget->currentWidget() == widgStandartFind || stackWidget->currentWidget() == widgMultyFind)
	//{
		if (UTCEdit->text() != ".. ::")
			list[0].insert("UTC1", UTCEdit->text());
		if (UTCEdit2->text() != ".. ::")
			list[0].insert("UTC1", UTCEdit2->text());

		if (!(OKEdit->text().isEmpty()))
		{
			QString ok_str = OKEdit->text();
			QStringList ok_str_list = ok_str.split(":");
			const OKDesc* tmp_ok = ok_ctrl.getDescByNom(ok_str_list[0].toInt());
			ADREdit->setText(QString::number(tmp_ok->get<0>()));
			PADREdit->setText(QString::number(tmp_ok->get<1>()));
			if (ok_str_list.count() > 1)
			{
				int word_num = tmp_ok->get<2>();
				OKDATA tmp_okdata = tmp_ok->get<3>();

				quint16 mask_word = 0;
				for (int i = tmp_okdata.bits.first; i <= tmp_okdata.bits.second; i++)
					mask_word += (1 << i);

				quint16 et_word = ok_str_list[1].toInt() << tmp_okdata.bits.first;

				QString sd_str;
				for (int i = 0; i < word_num-1; i++)
				{
					sd_str += "xxxx ";
				}
				sd_str += QString("%1m%2").arg(et_word, 4, 16, QChar('0')).arg(mask_word, 4, 16, QChar('0'));
				SDEdit->setText(sd_str);
			}
			else
				SDEdit->setText("");

		}
		if (!(ADREdit->text().isEmpty()))
			list[0].insert("addr", ADREdit->text());
		if (!(PADREdit->text().isEmpty()))
			list[0].insert("paddr", PADREdit->text());
		if (!(CountSDEdit->text().isEmpty()))
			list[0].insert("countSD", CountSDEdit->text());
		if (!(SDEdit->toPlainText().isEmpty()))
			list[0].insert("SD", SDEdit->toPlainText());//.replace(" ", "");


		if (allFilters)
		{
			if (!CWEdit->text().isEmpty())
			{
				//bool ok = false;
				//int a = CWEdit->toPlainText().toUInt(&ok, 16);
				list[0].insert("CW", CWEdit->text());
			}

			if (!AWEdit->text().isEmpty())
			{
				//bool ok = false;
				//int a = AWEdit->toPlainText().toUInt(&ok, 16);
				list[0].insert("AW", AWEdit->text());
			}
			if (!KU_SPOBUEdit->text().isEmpty())
			{
				list[0].insert("KU_SPOBU", KU_SPOBUEdit->text());
			}
			if (!KS_KPI2Edit->text().isEmpty())
			{
				list[0].insert("KS_KPI2", KS_KPI2Edit->text());
			}

			list[0].insert("MMKO1", MMKOCheckBox1->isChecked());
			list[0].insert("MMKO2", MMKOCheckBox2->isChecked());
			list[0].insert("LMKO1", LMKOCheckBox1->isChecked());
			list[0].insert("LMKO2", LMKOCheckBox2->isChecked());
			list[0].insert("format1", FormatCheckBox1->isChecked());
			list[0].insert("format2", FormatCheckBox2->isChecked());
			list[0].insert("format3", FormatCheckBox3->isChecked());
	}
	return list;
}

MyFilterWidget* MonitorPlugin::getFilterWidget(QWidget *parent)
{
	return new MonitorFilter(parent);
}

MyDockWidget* MonitorPlugin::getDockWidget(const QString& title, QString ip, QWidget* parent)
{
	clearDockWidget(title);
	dock_widg = new MonitorWidget(title, ip, parent);
	return dock_widg;
}


void MonitorPlugin::clearFilterWidget()
{
	if (filter_widg == NULL)
		delete filter_widg;
}

void MonitorPlugin::clearDockWidget(const QString& title)
{
	if (dock_widg == NULL)
		delete dock_widg;
}
