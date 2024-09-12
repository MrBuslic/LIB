#include "MTPlugin.h"
#include <QMessageBox>
#include <QApplication>

#include <qclipboard.h>
#include "instruments.h"
#include "rpc_loger.h"

void MTWidget::updateData()
{
	showTable();
	bool prev_dt_found = false;
	if (dataVect.empty())
		progressLabel->setText("Запрос не выдал результатов");

	new_model = new QStandardItemModel(widg);
	new_model->setHorizontalHeaderLabels(headers_list);
	mainTable->hideColumn(14);
	int i = 0;
	foreach(const QVariant& q_obj, dataVect)
	{
		QList<QStandardItem*> st_list;
		if (!autofl)
		{
			st_list.push_back(new QStandardItem(QString::number(++noauto_num_table)));	// № NUMBER
		}
		else
			st_list.push_back(new QStandardItem(QString::number(++auto_num_table))); // № при автопрокрутке 
		MsgFromMTDB obj = qvariant_cast<MsgFromMTDB>(q_obj);
		qint64 tmp_long = obj.dt;
		QString tmp_time_str = QDateTime::fromMSecsSinceEpoch(tmp_long).toString("dd.MM.yyyy hh:mm:ss.zzz");
		QStandardItem* msk_item = new QStandardItem(tmp_time_str);
		msk_item->setData(tmp_long, 44);
		st_list.push_back(msk_item);	//MSK
		if (tmp_long == prev_dt)
			//new_slider_value = i;
			if ((!prev_dt_found) && (tmp_long >= prev_dt))
			{
				new_slider_value = i;
				prev_dt_found = true;
			}
		//st_list.push_back(new QStandardItem(QDateTime::fromTime_t(obj.bv * 4).toUTC().toString("hh:mm:ss")));	//БВ BV
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.channel)));	// Тип кадра TP_FRM
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.type)));	// номер радиоданных NUMBER_RAD
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.AO)));	// Число повторов NUMBER_REPEATS
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.AP)));	// Инверсия INVERSION
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.CNK)));	// Код преобразования MODIFICATION_CODE
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.CNN)));	// Режим MODE
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.PP)));	// Число ЛБ NUMBER_LB0
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.num_LBI))); // номер пакета NUMBER_PACKET
		//st_list.push_back(new QStandardItem(QString("%1").arg(obj.unk,2,16))); // УНК UNK
		QStandardItem* new_sd_item;
		new_sd_item = new QStandardItem(QString("%1").arg(obj.data_PK));
		QFont serifFont("Consolas", 10, QFont::Bold);
		serifFont.setCapitalization(QFont::AllUppercase);
		new_sd_item->setFont(serifFont);
		new_sd_item->setData(obj.data_PK, 44);
		st_list.push_back(new_sd_item); // CD = 9

		QStandardItem* new_sd_item_2;
		new_sd_item_2 = new QStandardItem(QString("%1").arg(obj.data_OK));
		//QFont serifFont("Consolas", 10, QFont::Bold);
		//serifFont.setCapitalization(QFont::AllUppercase);
		new_sd_item_2->setFont(serifFont);
		new_sd_item_2->setData(obj.data_OK, 44);
		st_list.push_back(new_sd_item_2); // CD = 9

		//st_list.push_back(new QStandardItem(QString("%1").arg(obj.data))); //данные DATA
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


MTWidget::MTWidget(const QString& title, QString ip, QWidget* parent)
	: MyDockWidget(title, ip, "MT", QStringList() << "№" << "MSK" << "Канал"
		<< "Тип" << "АО" << "АП" << "ЦНК" << "ЦНН" << "ПП" << "Число\nЛБИ"
		<< "Данные прямого канала" << "Данные обратного канала" , parent)
{
	connect(cur_thr, &DBReaderThread::finishedRead, this, &MTWidget::updateData, Qt::DirectConnection);
	
	
	mainTable->setContextMenuPolicy(Qt::CustomContextMenu);
	connect(mainTable, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(slot_menu_MT(QPoint)));
	//remote_AT_path = instr::GetIpFromSettings("AT_path");

}

void MTWidget::slot_menu_MT(QPoint pos)
{

	//menu = new QMenu(this);
	//synch_AT = new QAction(trUtf8("Синхронизация"), this);

	//translateToQ10Button = new QAction("Преобразовать в q10", this);
	//IKViewButton = new QAction("Просмотр данных ИК", this);

	//analysisButton = new QAction("Анализ МД",this);
	//connect(synch_AT, SIGNAL(triggered()), this, SLOT(synchronization()));
	//connect(translateToQ10Button, SIGNAL(triggered()), this, SLOT(Q10View()));
	//connect(IKViewButton, SIGNAL(triggered()), this, SLOT(IKView()));
//	connect(analysisButton, SIGNAL(triggered()), this, SLOT(info_dlg()));
	//menu->addAction(synch_AT);
	//menu->addAction(translateToQ10Button);
	//menu->addAction(IKViewButton);
	//menu->addAction(analysisButton);
	//menu->popup(mainTable->viewport()->mapToGlobal(pos));
}

void MTWidget::info_dlg()
{
	//int column = mainTable->selectionModel()->currentIndex().column();
	//int row = mainTable->selectionModel()->currentIndex().row();
	//if (column == MD_CBK)
	//{
	//	QModelIndex tmp_index = table_model->index(row, REGIM);
	//	QString mode = tmp_index.data().toString();
	//	QList<int> mode_params = ATParams().getParams().value(mode, QList<int>());
	//	QString err_str = pfi.setModeParams(mode, mode_params);
	//	tmp_index = table_model->index(row, PATH_FILE);
	//	QString file_name = tmp_index.data().toString();
	//	qDebug() << file_name;
	//	file_name.remove(0, 2);
	//	QString AT_path = QString("%1//%2").arg(remote_AT_path).arg(file_name);
	//	//QString AT_path = tmp_index.data().toString();
	//	QFile AT_file(AT_path);
	//	AT_file.open(QIODevice::ReadOnly);
	//	QByteArray ba = AT_file.readAll();
	//	AT_file.close();
	//	pfi.fetchInf(ba, false, false, "");
	//	ATInf* last_inf = pfi.getATInf();
	//	const ATInf::CBK_DATA_M cbk_arrays(last_inf->getCBKInf());	// +1 номеру массива (М0 + 1 = М1)

	//	info_dlg_md = new QDialog(this, Qt::WindowSystemMenuHint);
	//	QPushButton *okBut = new QPushButton(info_dlg_md);
	//	okBut->setFlat(true);
	//	QPixmap pix(":img/ok.png");
	//	okBut->setIcon(pix);
	//	okBut->setIconSize(QSize(30, 29));
	//	connect(okBut, &QPushButton::clicked, info_dlg_md, &QDialog::deleteLater);
	//	QVBoxLayout *v_lay = new QVBoxLayout(info_dlg_md);
	//	QTableView *MDTable = new QTableView(info_dlg_md);
	//	QStandardItemModel *MDTable_model = new QStandardItemModel(info_dlg_md);
	//	MDTable->setAlternatingRowColors(true); //теперь строки зеброй красит
	//	MDTable->setStyleSheet(instr::get_table_style());
	//	MDTable->horizontalHeader()->setStyleSheet("QHeaderView::section {background-color: rgb(204, 204, 204);};  ");
	//	
	//	//MyModel *MDTable_model = new MyModel(info_dlg_md);
	//	MDTable->setModel(MDTable_model);
	//	MDTable_model->setHorizontalHeaderLabels(QStringList() << "БВ" << "МД ЦБК");   //В ТАБЛИЦЕ ПОЯВЛ ЕЩЕ КОЛОН	

	//	QList<QStandardItem*> st_list;
	//	QMapIterator<int, ATInf::M_ARR_DATA> cbk_arrays_it(cbk_arrays);
	//	while (cbk_arrays_it.hasNext())
	//	{
	//		st_list.clear();
	//		cbk_arrays_it.next();
	//		st_list << new QStandardItem(QDateTime::fromTime_t(cbk_arrays_it.key() * 4).toUTC().toString(" hh:mm:ss "));
	//		QMapIterator<int, QMap<WORD, WORD>> m_arrays_it(cbk_arrays_it.value());
	//		while (m_arrays_it.hasNext())
	//		{
	//			m_arrays_it.next();
	//			st_list << new QStandardItem(QString("М%1").arg(m_arrays_it.key() + 1));
	//		}
	//		MDTable_model->appendRow(st_list);
	//	}

	//	MDTable->verticalHeader()->hide();
	//	MDTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
	//	MDTable->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
	//	MDTable->resizeColumnsToContents();
	//	MDTable->resizeRowsToContents();
	//	int iWidth = MDTable->verticalHeader()->sizeHint().width();
	//	for (int i = 0; i < MDTable_model->columnCount(); i++)
	//		iWidth += MDTable->horizontalHeader()->sectionSize(i);
	//	int iHeight = MDTable->horizontalHeader()->sizeHint().height();;
	//	for (int i = 0; i < MDTable_model->rowCount(); i++)
	//		iHeight += MDTable->verticalHeader()->sectionSize(i);
	//	MDTable->adjustSize();
	//	MDTable->horizontalHeader()->adjustSize();

	//	if (MDTable_model->rowCount() > 25)
	//	{
	//		MDTable->setMinimumHeight(780);
	//		iWidth += MDTable->verticalScrollBar()->sizeHint().width();
	//	}
	//	else
	//		MDTable->setMinimumHeight(iHeight + 2);	// +2 
	//	MDTable->setMinimumWidth(iWidth);

	//	v_lay->addWidget(MDTable);

	//	v_lay->addWidget(okBut, 0, Qt::AlignRight);

	//	info_dlg_md->setWindowTitle("Анализ МД ЦБК");
	//	connect(MDTable, SIGNAL(doubleClicked(const QModelIndex &)), this, SLOT(MDCBKClicked(const QModelIndex &)));


	//	info_dlg_md->show();
	//}

	}

//void ATWidget::MDCBKClicked(const QModelIndex &index)
//{
//	ATInf* last_inf = pfi.getATInf();
//	const ATInf::CBK_DATA_M cbk_arrays(last_inf->getCBKInf());	// +1 номеру массива (М0 + 1 = М1)
//
//	if (index.column() == 0)
//		return;
//	QModelIndex tmp_index = index.model()->index(index.row(), 0);
//	QString ttt = tmp_index.data().toString();
//	ttt.remove(0, 1);
//	ttt.remove(ttt.size() - 1, 1);
//	QTime tmp_time = QTime::fromString(ttt, "hh:mm:ss");
//	int bv = QTime(0, 0, 0).secsTo(tmp_time) / 4;
//	//int bv = QDateTime(tmp_index.data().toDateTime()).toTime_t();
//
//	tmp_index = index.model()->index(index.row(), index.column());
//	QString MD_name = tmp_index.data().toString();
//	if (MD_name == "")
//		return;
//	int MD = MD_name.remove(0, 1).toInt(0, 10);
//	//QMapIterator<WORD, WORD>* sd_arrays_it_test;
//	QMapIterator<int, ATInf::M_ARR_DATA> cbk_arrays_it(cbk_arrays);
//	while (cbk_arrays_it.hasNext())
//	{
//		cbk_arrays_it.next();
//		if (cbk_arrays_it.key() == bv)
//		{
//			QMapIterator<int, QMap<WORD, WORD>> m_arrays_it(cbk_arrays_it.value());
//			while (m_arrays_it.hasNext())
//			{
//				m_arrays_it.next();
//				int t = m_arrays_it.key();
//				if (m_arrays_it.key() == MD - 1)
//				{
//					QMapIterator<WORD, WORD> sd_arrays_it(m_arrays_it.value());
//					if (MD_name == "4")
//					{
//						QString MDSD = "";
//						int i = 0;
//						while (sd_arrays_it.hasNext())
//						{
//							sd_arrays_it.next();
//							MDSD += QString(" %1").arg(QString::number(sd_arrays_it.value(), 16));
//							i++;
//						}
//						MDSD.remove(0, 1);
//						dlg_AT("0", "0", MDSD, QString::number(i), "4MDCBK");
//					}
//					else if (MD_name == "17")
//					{
//						QString MDSD = "";
//						int i = 0;
//						while (sd_arrays_it.hasNext())
//						{
//							sd_arrays_it.next();
//							MDSD += QString(" %1").arg(QString::number(sd_arrays_it.value(), 16));
//							i++;
//						}
//						MDSD.remove(0, 1);
//						dlg_AT("0", "0", MDSD, QString::number(i), "MDCBK");
//					}
//					else
//					{
//						QString MDSD = "";
//						int i = 0;
//						while (sd_arrays_it.hasNext())
//						{
//							sd_arrays_it.next();
//							MDSD += QString(" %1").arg(QString::number(sd_arrays_it.value(), 16));
//							i++;
//						}
//						MDSD.remove(0, 1);
//						Any_dlg(MDSD);
//					}
//					//sd_arrays_it_test = &sd_arrays_it; Any_dlg(QString SD, QString countSD)
//					// Разбор слов из массива
//					/*while (sd_arrays_it.hasNext())
//					{
//					sd_arrays_it.next();
//					QString str = QString("sd_arrays_it.key() = %1 + sd_arrays_it.value() = %2").arg(QString::number(sd_arrays_it.key())).arg(QString::number(sd_arrays_it.value()));
//					qDebug() << str;
//					}*/
//				}
//			}
//		}
//	}
//
//
//}



void MTWidget::dlg_MT(QString adr, QString padr, QString SD, QString countSD, QString whoIs)
{
	//info_dlg_md = new QDialog(this, Qt::WindowSystemMenuHint);

	////dlg->setWindowTitle(QString("Результаты вычисления ОК по %1/%2/%3").arg(adr, padr, countSD));

	//QPushButton *okBut = new QPushButton(info_dlg_md);
	//okBut->setFlat(true);
	//QPixmap pix(":img/ok.png");
	//okBut->setIcon(pix);
	//okBut->setIconSize(QSize(30, 29));

	//QTableView *OkTable = new QTableView(info_dlg_md);
	//QStandardItemModel *ok_table_model = new QStandardItemModel(info_dlg_md);
	//OkTable->setModel(ok_table_model);
	//QStringList tmp;
	//if (whoIs == "MDCBK")
	//{
	//	ok_table_model->setHorizontalHeaderLabels(QStringList() << "№ сообщ/СД в МД ЦБК" << "СД(HEX)" << "Информация в слове данных" << "Информация в разряде"
	//		<< "Номер разряда" << "Состояние");
	//}
	//else
	//{
	//	(whoIs == "4MDCBK") ? tmp << "№ сообщ/СД в МД ЦБК" << "СД(HEX)" : tmp << "А/ПА/№СД";
	//	ok_table_model->setHorizontalHeaderLabels(QStringList() << "№ сигнала" << tmp << "Номер разряда"
	//		<< "Функциональное назначение сигнала ОК" << "Сигнал состояния ОК");
	//}

	//OkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
	////OkTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

	//OkTable->setAlternatingRowColors(true); //теперь строки зеброй красит
	//OkTable->horizontalHeader()->setStyleSheet("QHeaderView::section {background-color: rgb(204, 204, 204);};  ");
	////OkTable->verticalHeader()->setStyleSheet("QHeaderView::section {background-color: rgb(204, 204, 204);};  ");
	//OkTable->verticalHeader()->hide();
	//OkTable->setStyleSheet(instr::get_table_style());

	//QVBoxLayout *v_lay = new QVBoxLayout(info_dlg_md);

	//v_lay->addWidget(OkTable);
	//v_lay->addWidget(okBut, 0, Qt::AlignRight);

	//connect(okBut, &QPushButton::clicked, info_dlg_md, &QDialog::deleteLater);

	//QString fileName;
	//if (whoIs == "MDCBK")
	//	//fileName = "../../appdata/Тестовый_массив_М17.xml";
	//	fileName = QApplication::applicationDirPath() + "/Тестовый_массив_М17.xml";
	//else
	//	//fileName = "../../appdata/ВЕИР.461971.010ТБ13.xml";
	//	fileName = QApplication::applicationDirPath() + "/ВЕИР.461971.010ТБ13.xml";
	//QFile file(fileName);
	//if (!file.open(QFile::ReadOnly | QFile::Text))
	//{
	//	QMessageBox::warning(this, tr("QXmlStream Operators"),
	//		tr("Cannot read file %1:\n%2.")
	//		.arg(fileName)
	//		.arg(file.errorString()));
	//	return;
	//}

	//XMLReader reader;
	//auto ok_list = reader.read(&file, adr, padr, SD, countSD.toInt());
	//QString device = "";
	//int row_count = 0;
	//foreach(OK ok, ok_list)
	//{
	//	device = ok.device;
	//	QList<QStandardItem*> st_list;
	//	if (whoIs != "MDCBK")
	//		st_list.push_back(new QStandardItem(ok.ok_id));

	//	(whoIs == "4MDCBK" || whoIs == "MDCBK") ? st_list.push_back(new QStandardItem(ok.ok_cbkMsg + "/" + ok.ok_cbkWordNumStart)) : st_list.push_back(new QStandardItem(ok.ok_mkoAddr + "/" + ok.ok_mkoSAddr + "/" + ok.ok_mkoWord));
	//	if (whoIs != "OK")
	//	{
	//		int pos = (ok.ok_cbkMsg.toInt() - 1) * 32 + ok.ok_cbkWordNumStart.toInt()/*ok.ok_cbkWordNum.toInt()*/; // Позиция нужного слова
	//		SD.replace("\n", " ");
	//		QStringList myStringList = SD.split(' ');		// TODO баг сплита на во время переноса строки \n
	//		if (myStringList.size() < pos - 1)
	//			break;
	//		QString  curSD = myStringList.at(pos - 1);
	//		curSD = curSD.toUpper();
	//		while (curSD.size() < 4)
	//			curSD.prepend("0");
	//		curSD.prepend("0x");

	//		if (whoIs == "4MDCBK" || whoIs == "MDCBK")
	//			st_list.push_back(new QStandardItem(curSD));
	//	}
	//	if (whoIs == "MDCBK")
	//	{
	//		st_list.push_back(new QStandardItem(ok.ok_name));
	//		st_list.push_back(new QStandardItem(ok.ok_descr));
	//		st_list.push_back(ok.ok_mkoBitCount.toInt() == 1 ? new QStandardItem(ok.ok_mkoBitStart) : new QStandardItem(ok.ok_mkoBitStart + "-" + QString::number(ok.ok_mkoBitStart.toInt() + ok.ok_mkoBitCount.toInt() - 1)));
	//	}
	//	else
	//	{
	//		st_list.push_back(ok.ok_mkoBitCount.toInt() == 1 ? new QStandardItem(ok.ok_mkoBitStart) : new QStandardItem(ok.ok_mkoBitStart + "-" + QString::number(ok.ok_mkoBitStart.toInt() + ok.ok_mkoBitCount.toInt() - 1)));
	//		st_list.push_back(new QStandardItem(ok.ok_descr));
	//	}

	//	int color = 0;
	//	bool MDCBK = (whoIs == "4MDCBK" || whoIs == "MDCBK") ? true : false;
	//	st_list.push_back(new QStandardItem(checkOkState(ok, SD, ok_list, color, MDCBK)));
	//	ok_table_model->appendRow(st_list);

	//	if (color == 1)
	//	{
	//		QModelIndex ind;
	//		ind = ok_table_model->index(row_count, 4);
	//		((QStandardItemModel*)ind.model())->item(ind.row(), 4)->setData(QBrush(Qt::red),
	//			Qt::BackgroundRole);
	//		ok_table_model->item(ind.row(), 4)->setData(QBrush(Qt::red), Qt::BackgroundRole);
	//	}
	//	++row_count;
	//}
	//OkTable->resizeColumnsToContents();
	//int iWidth = OkTable->verticalHeader()->sizeHint().width();
	//for (int i = 0; i < ok_table_model->columnCount(); i++)
	//{
	//	iWidth += OkTable->horizontalHeader()->sectionSize(i);
	//}

	//int iHeight = OkTable->horizontalHeader()->sizeHint().height();;
	//for (int i = 0; i < ok_table_model->rowCount(); i++)
	//{
	//	iHeight += OkTable->verticalHeader()->sectionSize(i);
	//}

	//OkTable->adjustSize();
	//OkTable->horizontalHeader()->adjustSize();

	//if (ok_table_model->rowCount() > 25)
	//{
	//	OkTable->setMinimumHeight(780);
	//	//iWidth += OkTable->verticalScrollBar()->sizeHint().width();
	//}
	//else
	//	OkTable->setMinimumHeight(iHeight + 2);	// +2 


	//info_dlg_md->setWindowTitle(QString("Результаты вычисления ОК %1 по %2/%3/%4").arg(device, adr, padr, countSD));
	//OkTable->setMinimumWidth(iWidth);

	//info_dlg_md->show();

}

//QString ATWidget::checkOkState(OK ok, QString SD, QList<OK> okList, int &color, bool MDCBK, bool ifState)
//{
//	QString res = "";
//	SD.replace("  ", " ");
//	SD.replace("\n", " ");
//	QStringList myStringList = SD.split(' ');		// TODO баг сплита на во время переноса строки \n
//	QString curSD;
//	if (MDCBK)
//	{
//		int pos = (ok.ok_cbkMsg.toInt() - 1) * 32 + ok.ok_cbkWordNumStart.toInt(); // Позиция нужного слова
//		curSD = myStringList.at(pos - 1);
//	}
//	else
//		curSD = myStringList.at(ok.ok_mkoWord.toInt() - 1);
//	if (ok.ok_id == "2519")	// TODO проверить ифы
//	{
//		//int a;
//		//a = a + 1; 
//	}
//	qDebug() << ok.ok_id;
//	curSD.prepend("0x");
//	if (ok.analiz_ok_id != "")
//	{
//		QString val_str = "";
//		int val = 0;
//		if (!ifState)
//		{
//			foreach(OK tmp_ok, okList)
//			{
//				if (tmp_ok.ok_id == ok.analiz_ok_id)		// TODO ПРОВЕРИТЬ АНАЛИЗ ОК ok id="2519"> и <analiz_ok id="1215">
//				{
//					val_str = checkOkState(tmp_ok, SD, okList, color, MDCBK, 1);
//					val = val_str.toInt(0, 10);
//					break;
//				}
//			}
//		}
//		//	if (val_str == "")
//		//	return "Ошибка";
//
//		for (int i = 0; i < ok.analiz_ok.size(); ++i)
//		{
//			if (ok.analiz_ok.at(i).value == val)
//			{
//				int iVal = curSD.toInt(0, 16);
//				int mask = 65535;
//				mask = mask >> (16 - ok.ok_mkoBitCount.toInt());
//				mask = mask << ok.ok_mkoBitStart.toInt();
//
//				int res_ok = iVal & mask;
//				res_ok = res_ok >> ok.ok_mkoBitStart.toInt();
//
//				for (int j = 0; j < ok.analiz_ok.at(i).state.size(); ++j)
//				{
//					if (ok.analiz_ok.at(i).state.at(j).value == QString::number(res_ok))
//					{
//						res = ok.analiz_ok.at(i).state.at(j).descr;
//						if (ifState)
//							res = ok.analiz_ok.at(i).state.at(j).value;
//						break;
//					}
//				}
//				if (res == "")
//				{
//					res = "Ошибка";
//				}
//			}
//		}
//
//
//	}
//	if (!ok.okForm.available)	// Если не формула, то обычные стейты
//	{
//
//		int iVal = curSD.toInt(0, 16);
//		int mask = 65535;
//		mask = mask >> (16 - ok.ok_mkoBitCount.toInt());
//		mask = mask << ok.ok_mkoBitStart.toInt();
//
//		int res_ok = iVal & mask;
//		res_ok = res_ok >> ok.ok_mkoBitStart.toInt();
//
//		for (int i = 0; i < ok.okStateList.size(); ++i)
//		{
//			if (ok.okStateList.at(i).value.toInt(0, 10) == res_ok)
//			{
//				res = ok.okStateList.at(i).descr;
//				if (ifState)
//					res = ok.okStateList.at(i).value;
//				break;
//			}
//			if (ok.okStateList.at(i).value == "")	// <state descr="Резерв"/>
//			{
//				res = ok.okStateList.at(i).descr;
//				break;
//			}
//		}
//		if (res == "")
//		{
//			res = "Ошибка";
//		}
//	}
//	else
//	{
//		if (ok.okForm.form != "")
//		{
//			int iVal = curSD.toInt(0, 16);
//			int mask = 65535;
//			mask = mask >> (16 - ok.ok_mkoBitCount.toInt());
//			mask = mask << ok.ok_mkoBitStart.toInt();
//
//			int res_ok = iVal & mask;
//			res_ok = res_ok >> ok.ok_mkoBitStart.toInt();
//
//			if (ok.okForm.ogran_poluch_min != "" && ok.okForm.ogran_poluch_max != "")
//				if (res_ok < ok.okForm.ogran_poluch_min.toInt(0, 10) || res_ok > ok.okForm.ogran_poluch_max.toInt(0, 10))
//					return "Ошибка";
//
//			for (int i = 0; i < ok.okForm.const_poluch_list.size(); ++i)
//				if (ok.okForm.const_poluch_list.at(i).value.toInt(0, 10) == res_ok)
//					return ok.okForm.const_poluch_list.at(i).descr;
//
//			QString formula = ok.okForm.form;
//			formula.replace(QString("полученное_значение"), QString(QString::number(res_ok)));
//			formula.replace(QString(","), QString("."));
//
//			QScriptEngine engine;
//			res = QString::number(engine.evaluate(formula).toNumber());
//
//			if (ok.okForm.ogran_res_min != "" && ok.okForm.ogran_res_max != "")
//				if (res.toInt(0, 10) < ok.okForm.ogran_res_min.toInt(0, 10) || res.toInt(0, 10) > ok.okForm.ogran_res_max.toInt(0, 10))
//				{
//					color = 1;
//					return res;
//				}
//
//			for (int i = 0; i < ok.okForm.const_res_list.size(); ++i)
//				if (ok.okForm.const_res_list.at(i).value.toInt(0, 10) == res.toInt(0, 10))
//					return ok.okForm.const_res_list.at(i).descr;
//
//			if (ok.okForm.cc == "16")
//			{
//				res = QString("%1").arg(res.toInt(0, 10), 0, 16);
//				res.prepend(QString("0x"));
//			}
//			res.append(QString(" %1").arg(ok.okForm.ci));
//		}
//	}
//	return res;
//}



void MTWidget::Any_dlg(QString SD)
{
	//info_dlg_md = new QDialog(this, Qt::WindowSystemMenuHint);

	//QPushButton *okBut = new QPushButton(info_dlg_md);
	//okBut->setFlat(true);
	//QPixmap pix(":img/ok.png");
	//okBut->setIcon(pix);
	//okBut->setIconSize(QSize(30, 29));

	//QTableView *OkTable = new QTableView(info_dlg_md);
	//QStandardItemModel *ok_table_model = new QStandardItemModel(info_dlg_md);
	//OkTable->setModel(ok_table_model);
	//ok_table_model->setHorizontalHeaderLabels(QStringList() << "СД в МД ЦБК" << "СД(HEX)");

	//OkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
	////OkTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

	//OkTable->setAlternatingRowColors(true); //теперь строки зеброй красит
	//OkTable->horizontalHeader()->setStyleSheet("QHeaderView::section {background-color: rgb(204, 204, 204);};  ");
	////OkTable->verticalHeader()->setStyleSheet("QHeaderView::section {background-color: rgb(204, 204, 204);};  ");
	//OkTable->verticalHeader()->hide();
	//OkTable->setStyleSheet(instr::get_table_style());

	//QVBoxLayout *v_lay = new QVBoxLayout(info_dlg_md);

	//v_lay->addWidget(OkTable);
	//v_lay->addWidget(okBut, 0, Qt::AlignRight);

	//connect(okBut, &QPushButton::clicked, info_dlg_md, &QDialog::deleteLater);


	//SD.replace("\n", " ");
	//QStringList myStringList = SD.split(' ');		// TODO баг сплита на во время переноса строки \n

	//QList<QStandardItem*> st_list;
	//int i = 0;
	//for (QString curSD : myStringList)
	//{
	//	st_list.clear();
	//	++i;
	//	curSD = curSD.toUpper();
	//	while (curSD.size() < 4)
	//		curSD.prepend("0");
	//	curSD.prepend("0x");
	//	st_list.push_back(new QStandardItem(QString("%1").arg(QString::number(i))));
	//	st_list.push_back(new QStandardItem(curSD));
	//	ok_table_model->appendRow(st_list);
	//}





	//OkTable->resizeColumnsToContents();
	//int iWidth = OkTable->verticalHeader()->sizeHint().width();
	//for (int i = 0; i < ok_table_model->columnCount(); i++)
	//{
	//	iWidth += OkTable->horizontalHeader()->sectionSize(i);
	//}

	//int iHeight = OkTable->horizontalHeader()->sizeHint().height();;
	//for (int i = 0; i < ok_table_model->rowCount(); i++)
	//{
	//	iHeight += OkTable->verticalHeader()->sectionSize(i);
	//}

	//OkTable->adjustSize();
	//OkTable->horizontalHeader()->adjustSize();

	//if (ok_table_model->rowCount() > 25)
	//{
	//	OkTable->setMinimumHeight(780);
	//	//iWidth += OkTable->verticalScrollBar()->sizeHint().width();
	//}
	//else
	//	OkTable->setMinimumHeight(iHeight + 2);	// +2 


	//info_dlg_md->setWindowTitle(QString("Результаты вычисления "));
	//OkTable->setMinimumWidth(iWidth);

	//info_dlg_md->show();
}

MTFilter::MTFilter(QWidget *parent) :MyFilterWidget(parent)
{
//	//settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "DB_settings.ini";
QVBoxLayout *v_layout = new QVBoxLayout(this);
//
//	//MSKLabel = new QLabel("MSK", this);
//	//MSK1Edit = new QLineEdit(this);
//	//MSK1Edit->setMinimumHeight(25);
//	//MSK1Edit->setMaximumWidth(135);
//	//MSK1Edit->setInputMask("99.99.9999 99:99:99.999");
//
//	//MSK2Edit = new QLineEdit(this);
//	//MSK2Edit->setMaximumHeight(25);
//	//MSK2Edit->setMaximumWidth(135);
//	//MSK2Edit->setInputMask("99.99.9999 99:99:99.999");
//
//	//BTLabel = new QLabel("БВ", this);
//	//BT1Edit = new QLineEdit(this);
//	//BT1Edit->setMaximumHeight(25);
//	//BT1Edit->setMaximumWidth(135);
//	//BT1Edit->setInputMask("99:99:99");
//
//	//BT2Edit = new QLineEdit(this);
//	//BT2Edit->setMaximumHeight(25);
//	//BT2Edit->setMaximumWidth(135);
//	//BT2Edit->setInputMask("99:99:99");
//
//	//nomerIKLabel = new QLabel("Номер ИК", this);
//	//nStartATEdit = new QLineEdit(this);
//	//nStartATEdit->setMinimumHeight(25);
//	//nStartATEdit->setMaximumWidth(135);
//
//	//nEndATEdit = new QLineEdit(this);
//	//nEndATEdit->setMinimumHeight(25);
//	//nEndATEdit->setMaximumWidth(135);
//
//	//modeGroupBox = new QGroupBox("Формат ИК", this);
//
//	//FormatIK15 = new QPushButton("ИК-15", this);
//	//FormatIK15->setStyleSheet("background-color: rgb(149, 188, 242);");
//	//FormatIK8 = new QPushButton("ИК-8", this);
//	//FormatIK8->setStyleSheet("background-color: rgb(149, 188, 242);");
//	//FormatIKWTF8 = new QPushButton("ВТФ-8", this);
//	//FormatIKWTF8->setStyleSheet("background-color: rgb(149, 188, 242);");
//
//	//modeLayout = new QHBoxLayout();
//
//	////filePathLabel = new QLabel("Путь", this);
//	////filePathEdit = new QLineEdit(this);
//	////filePathEdit->setMinimumHeight(25);
//	////filePathEdit->setMinimumWidth(500);
//	//////informationEdit->setMaximumWidth(100);
//
//	//MD_CBK_Label = new QLabel("МД ЦБК", this);
//	//MD_CBK_ComboBox = new QComboBox(this);
//	//MD_CBK_ComboBox->setMinimumHeight(25);
//	//MD_CBK_ComboBox->setMaximumWidth(60);
//	//QStringList MD_CBK_list;
//	//MD_CBK_list << "Все";
//	//for (int i = 1; i <= 40; ++i)
//	//{
//	//	MD_CBK_list << QString("М%1").arg(QString::number(i));
//	//}
//	//MD_CBK_ComboBox->addItems(MD_CBK_list);
//
//	//DTK_Label = new QLabel("ДТК", this);
//	//DTK_ComboBox = new QComboBox(this);
//	//DTK_ComboBox->setMinimumHeight(25);
//	//DTK_ComboBox->setMaximumWidth(90);
//	//QStringList DTK_list;
//	//DTK_list << "Все" << "НОРМА" << "НЕНОРМА";
//	//DTK_ComboBox->addItems(DTK_list);
//
//	//Kvitancii_Label = new QLabel("Квитанции", this);
//	//Kvitancii_ComboBox = new QComboBox(this);
//	//Kvitancii_ComboBox->setMinimumHeight(25);
//	//Kvitancii_ComboBox->setMaximumWidth(100);
//	//QStringList Kvitancii_list;
//	//Kvitancii_list << "Все" << "ДА КПИ" << "НЕТ КПИ" << "ДА СЧЗК" << "НЕТ СЧЗК";
//	//Kvitancii_ComboBox->addItems(Kvitancii_list);
//
//	//KFKlabel = new QLabel("КФК", this);
//	//KFKEdit1 = new QLineEdit(this);
//	//KFKEdit1->setMinimumHeight(25);
//	//KFKEdit1->setMaximumWidth(135);
//	//KFKEdit2 = new QLineEdit(this);
//	//KFKEdit2->setMinimumHeight(25);
//	//KFKEdit2->setMaximumWidth(135);
//	//mdLayout = new QGridLayout();
//
//	//connect(FormatIK15, &QPushButton::clicked, this, &ATFilter::setFormatIKButton);
//	//connect(FormatIK8, &QPushButton::clicked, this, &ATFilter::setFormatIKButton);
//	//connect(FormatIKWTF8, &QPushButton::clicked, this, &ATFilter::setFormatIKButton);
//	//
//	//loadFilter_btn = new QPushButton("Загрузить фильтры", this);
//	//saveFilter_btn = new QPushButton("Сохранить фильтры ", this);
//	//cleanFilter_btn = new QPushButton("Очистить фильтры", this);
//
//	////translateToQ10Button = new QPushButton("Преобразовать в q10",this);
//	////translateToQ10Button->setFlat(true);
//	////QPixmap pix4(":img/TranslateToQ10.png");
//	////translateToQ10Button->setIcon(pix4);
//	////translateToQ10Button->setIconSize(pix4.size());
//	////translateToQ10Button->hide();
//
//	////IKViewButton = new QPushButton("Просмотр данных ИК", this);
//	////IKViewButton->setFlat(true);
//
//
//	////findButton = new QPushButton("Поиск", this);
//	////findButton->setShortcut(Qt::Key_F5);
//	////findButton->setFlat(true);
//	////QPixmap pix2(":img/Find.png");
//	////findButton->setIcon(pix2);
//	////findButton->setIconSize(QSize(124, 141));
//
//
//	////h_layout->addWidget(stackWidget);
//	////h_layout->addSpacing(550);
//	////h_layout->addWidget(findButton);
//	//h_filterIKLayout = new QHBoxLayout(this);
//	//DB_IKmini1GridLayout = new QGridLayout;
//	//DB_IKmini2GridLayout = new QGridLayout;
//	//filter1IkGroupBox = new QGroupBox();
//	//filter2IkGroupBox = new QGroupBox();
//	////h_layout->addLayout(v2_layout);
//
//	////BD_IK_button->setEnabled(false);
//	////BD_AIK_button->setEnabled(true);
//	////BD_TM_MCA_button->setEnabled(true);
//	////BD_MKO_button->setEnabled(true);
//	////table_model->set_db("IK");
//	////table_model->set_db("AT");
//	///*if (cur_thr)
//	//{
//	//	disconnect(cur_thr, &DBReaderThread::finishedRead, this, &DBView::showData);
//	//	disconnect(cur_thr, &DBReaderThread::error, this, &DBView::error);
//	//	disconnect(cur_thr, &DBReaderThread::changeProgressMsg, this, &DBView::changeProgressLabel);
//	//}
//
//	//cur_thr = thr_map["AT"];
//
//	//connect(cur_thr, &DBReaderThread::finishedRead, this, &DBView::showData);
//	//connect(cur_thr, &DBReaderThread::error, this, &DBView::error);
//	//connect(cur_thr, &DBReaderThread::changeProgressMsg, this, &DBView::changeProgressLabel);*/
//
//	////uncheckedMenuDB();
//	////settingsMenuIK->menuAction()->setVisible(true);
//	//this->setMaximumHeight(1000);
//	////BD_IK_button->setStyleSheet("background-color: rgb(149, 188, 242)");
//
//	////   stackWidget->setCurrentWidget(this); переключатель виджетов, гнадо ли?
//
//	///*table_model->clear();
//	//createTableHeaders();*/
//
//	///*translateToQ10Button->show();
//	//IKViewButton->show();*/
//
//	//if (h_filterIKLayout->count() != 0)
//	//	h_filterIKLayout->removeItem(h_filterIKLayout->takeAt(3));	// Удаляю SpaceItem, что бы лайаут не уезжал
//
//	//DB_IKmini1GridLayout->addWidget(MSKLabel, 0, 0, 1, 2, Qt::AlignHCenter);
//	//DB_IKmini1GridLayout->addWidget(MSK1Edit, 1, 0);
//	//DB_IKmini1GridLayout->addWidget(MSK2Edit, 1, 1);
//	//DB_IKmini1GridLayout->addWidget(BTLabel, 2, 0, 1, 2, Qt::AlignHCenter);
//	//DB_IKmini1GridLayout->addWidget(BT1Edit, 3, 0);
//	//DB_IKmini1GridLayout->addWidget(BT2Edit, 3, 1);
//	//DB_IKmini1GridLayout->addWidget(nomerIKLabel, 4, 0, 1, 2, Qt::AlignHCenter);
//	//DB_IKmini1GridLayout->addWidget(nStartATEdit, 5, 0);
//	//DB_IKmini1GridLayout->addWidget(nEndATEdit, 5, 1);
//
//	//DB_IKmini1GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 6);
//
//
//	//modeLayout->addWidget(FormatIK15);
//	//modeLayout->addWidget(FormatIK8);
//	//modeLayout->addWidget(FormatIKWTF8);
//	//modeGroupBox->setLayout(modeLayout);
//	//DB_IKmini2GridLayout->addWidget(modeGroupBox, 0, 0, 1, 2, Qt::AlignCenter);
//
//	////BD_IKmini1GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 6);
//	//mdLayout->addWidget(MD_CBK_Label, 0, 0, Qt::AlignCenter);
//	//mdLayout->addWidget(DTK_Label, 0, 1, Qt::AlignCenter);
//	//mdLayout->addWidget(Kvitancii_Label, 0, 2, Qt::AlignCenter);
//	//mdLayout->addWidget(MD_CBK_ComboBox, 1, 0);
//	//mdLayout->addWidget(DTK_ComboBox, 1, 1);
//	//mdLayout->addWidget(Kvitancii_ComboBox, 1, 2);
//	//DB_IKmini2GridLayout->addLayout(mdLayout, 1, 0, 1, 2, Qt::AlignCenter);
//
//	//DB_IKmini2GridLayout->addWidget(KFKlabel, 2, 0, 1, 2, Qt::AlignCenter);
//	//DB_IKmini2GridLayout->addWidget(KFKEdit1, 3, 0);
//	//DB_IKmini2GridLayout->addWidget(KFKEdit2, 3, 1);
//
//
//
//	//filter1IkGroupBox->setLayout(DB_IKmini1GridLayout);
//	//filter2IkGroupBox->setLayout(DB_IKmini2GridLayout);
//
//	//h_filterIKLayout->addWidget(filter1IkGroupBox);
//	//h_filterIKLayout->addWidget(filter2IkGroupBox);
//	//QHBoxLayout *lay_buttons = new QHBoxLayout();
//	//lay_buttons->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
//
//	//lay_buttons->addWidget(saveFilter_btn);
//	//lay_buttons->addWidget(loadFilter_btn);
//	//lay_buttons->addWidget(cleanFilter_btn);
//	////h_filterIKLayout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
v_layout->setMargin(11);
v_layout->setSpacing(8);
//v_layout->addLayout(h_filterIKLayout);
//v_layout->addLayout(lay_buttons);
//	//
//
//	//// connect(findButton, &QPushButton::clicked, &MyDockWidget::startSearch); //подключение к обновлен таблицы
//	// connect(MSK1Edit, &QLineEdit::textChanged, this, &ATFilter::MSKTextCheck);
//	// connect(MSK2Edit, &QLineEdit::textChanged, this, &ATFilter::MSKTextCheck);
//	// connect(BT1Edit, &QLineEdit::textChanged, this, &ATFilter::MSKTextCheck);
//	// connect(BT2Edit, &QLineEdit::textChanged, this, &ATFilter::MSKTextCheck);
//	// connect(cleanFilter_btn, &QPushButton::clicked, this, &ATFilter::CleanFilters);
//	// connect(loadFilter_btn, &QPushButton::clicked, this, &ATFilter::LoadFilters);
//	// connect(saveFilter_btn, &QPushButton::clicked, this, &ATFilter::SaveFilters);
//	// // connect(IKViewButton, &QPushButton::clicked, this, &ATFilter::IKView);
//	//// connect(translateToQ10Button, &QPushButton::clicked, this, &ATFilter::Q10View);
//	////mainTable->resizeColumnsToContents();
//
}
//Image::Image() : Qim(100, 100, QImage::Format_RGB32) {}



//void ATFilter::CleanFilters() {
//	//settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "clear_settings.ini";
//	//QSettings *settings = new QSettings(settings_dir_path, QSettings::IniFormat, this);
//	//settings->beginGroup("StandartSettigs");
//	//MSK1Edit->setText(settings->value("MSK1Edit", "").toString());
//	//MSK2Edit->setText(settings->value("MSK2Edit", "").toString());
//	//BT1Edit->setText(settings->value("BT1Edit", "").toString());
//	//BT2Edit->setText(settings->value("BT2Edit", "").toString());
//	//settings->endGroup();
//	//settings->beginGroup("AllSettigs");
//	//nStartATEdit->setText(settings->value("nStartATEdit", "").toString());
//	//nEndATEdit->setText(settings->value("nEndATEdit", "").toString());
//	//KFKEdit1->setText(settings->value("KFKEdit1", "").toString());
//	//KFKEdit2->setText(settings->value("KFKEdit2", "").toString());
//	//Kvitancii_ComboBox->setCurrentText(settings->value("Kvitancii_ComboBox", "Все").toString());
//	//DTK_ComboBox->setCurrentText(settings->value("DTK_ComboBox", "Все").toString());
//	//MD_CBK_ComboBox->setCurrentText(settings->value("MD_CBK_ComboBox", "Все").toString());
//	////Kvitancii_ComboBox->setCurrentText(Kvitancii_ComboBox(0).toS);
//	////MD_CBK_ComboBox->setCurrentText("Все");
//	////DTK_ComboBox->setCurrentText("Все");
//	////Kvitancii_ComboBox->setCurrentText("Все");
//	//FormatIK15->setStyleSheet(settings->value("FormatIK15", "").toString());
//	//FormatIK8->setStyleSheet(settings->value("FormatIK8", "").toString());
//	//FormatIKWTF8->setStyleSheet(settings->value("FormatIKWTF8", "").toString());
//	////FormatIK15->setStyleSheet("background - color: rgb(149, 188, 242);");
//	////FormatIK8->setStyleSheet("background - color: rgb(149, 188, 242);");
//	////FormatIKWTF8->setStyleSheet("background - color: rgb(149, 188, 242);");
//	//settings->endGroup();
//}
//void ATFilter::LoadFilters() {
//	//settings_dir_path = QFileDialog::getOpenFileName(this, "Открыть набор фильтров",
//	//	settings_dir_path, "DB_settings(*.ini)");
//	//if (settings_dir_path.isEmpty())
//	//	settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "DB_settings.ini";
//	//QSettings *settings = new QSettings(settings_dir_path, QSettings::IniFormat, this);
//	//settings->beginGroup("StandartSettigs");
//	//MSK1Edit->setText(settings->value("MSK1Edit", "").toString());
//	//MSK2Edit->setText(settings->value("MSK2Edit", "").toString());
//	//BT1Edit->setText(settings->value("BT1Edit", "").toString());
//	//BT2Edit->setText(settings->value("BT2Edit", "").toString());
//	//settings->endGroup();
//	//settings->beginGroup("AllSettigs");
//	//nStartATEdit->setText(settings->value("nStartATEdit", "").toString());
//	//nEndATEdit->setText(settings->value("nEndATEdit", "").toString());
//	//KFKEdit1->setText(settings->value("KFKEdit1", "").toString());
//	//KFKEdit2->setText(settings->value("KFKEdit2", "").toString());
//	//Kvitancii_ComboBox->setCurrentText(settings->value("Kvitancii_ComboBox", "").toString());
//	//DTK_ComboBox->setCurrentText(settings->value("DTK_ComboBox", "").toString());
//	//MD_CBK_ComboBox->setCurrentText(settings->value("MD_CBK_ComboBox", "").toString());
//	//FormatIK15->setStyleSheet(settings->value("FormatIK15", "").toString());
//	//FormatIK8->setStyleSheet(settings->value("FormatIK8", "").toString());
//	//FormatIKWTF8->setStyleSheet(settings->value("FormatIKWTF8", "").toString());
//	//settings->endGroup();
//
//}
//void ATFilter::SaveFilters() {
//	//settings_dir_path = QFileDialog::getSaveFileName(this, "Сохранить набор фильтров",
//	//	settings_dir_path, "DB_settings(*.ini)");
//	//if (settings_dir_path.isEmpty())
//	//	settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "DB_settings.ini";
//	//QSettings *settings = new QSettings(settings_dir_path, QSettings::IniFormat, this);
//	//settings->remove("");
//	//settings->beginGroup("StandartSettigs");
//	//settings->setValue("MSK1Edit", MSK1Edit->text());
//	//settings->setValue("MSK2Edit", MSK2Edit->text());
//	//settings->setValue("BT1Edit", BT1Edit->text());
//	//settings->setValue("BT2Edit", BT2Edit->text());
//	//settings->endGroup();
//	//settings->beginGroup("AllSettigs");
//	//settings->setValue("nStartATEdit", nStartATEdit->text());
//	//settings->setValue("nEndATEdit", nEndATEdit->text());
//	//settings->setValue("KFKEdit1", KFKEdit1->text());
//	//settings->setValue("KFKEdit2", KFKEdit2->text());
//	//settings->setValue("Kvitancii_ComboBox", Kvitancii_ComboBox->currentText());
//	//settings->setValue("DTK_ComboBox", DTK_ComboBox->currentText());
//	//settings->setValue("MD_CBK_ComboBox", MD_CBK_ComboBox->currentText());
//	//settings->setValue("FormatIK15", FormatIK15->styleSheet());
//	//settings->setValue("FormatIK8", FormatIK8->styleSheet());
//	//settings->setValue("FormatIKWTF8", FormatIKWTF8->styleSheet());
//	//settings->endGroup();
//	//settings->sync();
//}


//void ATWidget::IKView()
//{
//	QModelIndexList selectedIndexes = mainTable->selectionModel()->selectedIndexes();
//	QString file_name = QString("%1//%2").arg(remote_AT_path).arg(table_model->index(selectedIndexes[0].row(), 14).data().toString().remove(0,2));
//	//QString file_name = table_model->index(selectedIndexes[0].row(), 14).data().toString();
//	QString mode = table_model->index(selectedIndexes[0].row(), 6).data().toString();
//
//	QFile file(file_name);
//	if (!file.open(QIODevice::ReadOnly))
//	{
//		return;
//	}
//
//	if (((file.size() == 0x2500) && (mode != "ВТФ"))
//		|| ((file.size() == 0x72A700) && (mode != "ПИ15"))
//		|| ((file.size() == 0x0EE8) && (mode != "ПИ8")))
//	{
//		return;
//	}
//
//
//	QList<int> mode_params = ATParams().getParams().value(mode, QList<int>());
//	int str_count = mode_params[0];
//	int byte_in_str = mode_params[1];
//
//	QDataStream ik_stream(&file);
//
//	QList<QList< unsigned char> > tmp_data;
//	unsigned char tmp;
//	tmp_data.reserve(str_count);
//
//	for (int i = 0; i < str_count; i++)
//	{
//		QList< unsigned char> tmp_string;
//		tmp_string.reserve(byte_in_str);
//		for (int j = 0; j < byte_in_str; j++)
//		{
//			ik_stream >> tmp;
//			tmp_string << tmp;
//		}
//		tmp_data << tmp_string;
//	}
//
//
//
//	dlg = new QDialog(this, Qt::WindowSystemMenuHint);
//	QPushButton *okBut = new QPushButton(dlg);
//	okBut->setFlat(true);
//	QPixmap pix(":img/ok.png");
//	okBut->setIcon(pix);
//	okBut->setIconSize(QSize(30, 29));
//	connect(okBut, &QPushButton::clicked, dlg, &QDialog::deleteLater);
//	QVBoxLayout *v_lay = new QVBoxLayout(dlg);
//	Image* ik_widg = new Image;
//	ik_widg->form_image(tmp_data);
//	v_lay->addWidget(ik_widg);
//
//	v_lay->addWidget(okBut, 0, Qt::AlignRight);
//	dlg->setMaximumHeight(1024);
//	dlg->setWindowTitle("Просмотр данных ИК");
//
//	dlg->show();
//}

void Image::form_image(QList<QList<unsigned char> >& data)
{

	//int str_count = data.count();
	//int byte_in_str = data[0].count();

	//if (str_count > 1000)
	//{
	//	int pix_map = str_count / 1000;
	//	int new_str_count = str_count / pix_map;
	//	if (str_count % pix_map)
	//		new_str_count++;

	//	int new_byte_in_str = byte_in_str / pix_map;
	//	if (byte_in_str % pix_map)
	//		new_byte_in_str++;


	//	Qim = QImage(new_byte_in_str, new_str_count, QImage::Format_RGB32);


	//	rows = new_str_count;
	//	cols = new_byte_in_str;

	//	int tmp_sum = 0;
	//	int tmp_count = 0;
	//	for (int i = 0; i < new_str_count; i++)
	//	{
	//		for (int j = 0; j < new_byte_in_str; j++)
	//		{
	//			tmp_sum = 0;
	//			tmp_count = 0;
	//			for (int k = 0; k < pix_map; k++)
	//			{
	//				for (int l = 0; l < pix_map; l++)
	//				{
	//					int tmp_i = i*pix_map + k;
	//					int tmp_j = j*pix_map + l;
	//					if ((tmp_i < str_count) && (tmp_j < byte_in_str))
	//					{
	//						tmp_sum += data[tmp_i][tmp_j];
	//						tmp_count++;
	//					}
	//				}
	//			}

	//			Qim.setPixel(j, i, qRgb(tmp_sum / tmp_count, tmp_sum / tmp_count, tmp_sum / tmp_count));
	//		}
	//	}

	//}
	//else
	//{
	//	Qim = QImage(byte_in_str, str_count, QImage::Format_RGB32);

	//	rows = str_count;
	//	cols = byte_in_str;

	//	for (int i = 0; i < str_count; i++)
	//	{
	//		for (int j = 0; j < byte_in_str; j++)
	//		{
	//			unsigned char tmp_char = data[i][j];
	//			Qim.setPixel(j, i, qRgb(tmp_char, tmp_char, tmp_char));
	//		}
	//	}
	//}

	//Qim = Qim.scaled(1900, 1000, Qt::IgnoreAspectRatio, Qt::FastTransformation);

	//setFixedSize(1900, 1000);
}

void Image::paintEvent(QPaintEvent *)
{
	/*QPainter painter(this);
	painter.save();
	painter.drawImage(QRect(0, 0, 1900, 1000), Qim);
	painter.restore();*/
}


QList<QMap<QString, QVariant> > MTFilter::getQueryStruct()
{
	list.clear();
	//QMap<QString, QVariant> tmp_query;
	//list.append(tmp_query);
	//if (MSK1Edit->text() != ".. ::.")
	//	list[0].insert("MSK1", MSK1Edit->text());
	//if (MSK2Edit->text() != ".. ::.")
	//	list[0].insert("MSK2", MSK2Edit->text());
	//if (BT1Edit->text() != "::")
	//	list[0].insert("BT1", BT1Edit->text());
	//if (BT2Edit->text() != "::")
	//	list[0].insert("BT2", BT2Edit->text());
	//if (!(nStartATEdit->text().isEmpty()))
	//	list[0].insert("startAT", nStartATEdit->text());
	//if (!(nEndATEdit->text().isEmpty()))
	//	list[0].insert("endAT", nEndATEdit->text());


	//list[0].insert("pi15", (FormatIK15->styleSheet() != ""));
	//list[0].insert("pi8", (FormatIK8->styleSheet() != ""));
	//list[0].insert("vtf", (FormatIKWTF8->styleSheet() != ""));

	//if (MD_CBK_ComboBox->currentText() != "Все")
	//	list[0].insert("mdcbk", MD_CBK_ComboBox->currentText());
	return list;
}

//void ATFilter::setFormatIKButton()
//{
//	QObject *obj = QObject::sender();
//
//
//	if (obj == FormatIK15)
//	{
//		if (FormatIK15->styleSheet() == "")
//			FormatIK15->setStyleSheet("background-color: rgb(149, 188, 242);");
//		else
//			FormatIK15->setStyleSheet("");
//	}
//	if (obj == FormatIK8)
//	{
//		if (FormatIK8->styleSheet() == "")
//			FormatIK8->setStyleSheet("background-color: rgb(149, 188, 242);");
//		else
//			FormatIK8->setStyleSheet("");
//	}
//	if (obj == FormatIKWTF8)
//	{
//		if (FormatIKWTF8->styleSheet() == "")
//			FormatIKWTF8->setStyleSheet("background-color: rgb(149, 188, 242);");
//		else
//			FormatIKWTF8->setStyleSheet("");
//	}
//
//
//}


//void ATWidget::Q10View()
//{
//	QModelIndexList selectedIndexes = mainTable->selectionModel()->selectedIndexes();
//	QString file_name = QString("%1//%2").arg(remote_AT_path).arg(table_model->index(selectedIndexes[0].row(), 14).data().toString().remove(0,2));
//	//QString file_name = QString("\"%1\"").arg(table_model->index(selectedIndexes[0].row(), 14).data().toString());
//
//	QProcess::startDetached(QString("film_viewer \"%1\"").arg(file_name));
//
//}


//void ATFilter::MSKTextCheck(QString str)
//{
//	QObject *obj = QObject::sender();
//	QLineEdit *ld = qobject_cast<QLineEdit *>(obj);
//	if (str == ".. ::." || str == "::")
//	{
//		ld->setStyleSheet("");
//		return;
//	}
//
//	if (obj == MSK1Edit || obj == MSK2Edit)
//	{
//		if (QDateTime::fromString(ld->text(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch() == 0)
//		{
//			ld->setStyleSheet("QLineEdit { background: rgb(255, 128, 128);}");
//		}
//		else
//			ld->setStyleSheet("");
//	}
//	if (obj == BT1Edit || obj == BT2Edit)
//	{
//		if (QDateTime::fromString(ld->text(), "hh:mm:ss").toMSecsSinceEpoch() == 0)
//		{
//			ld->setStyleSheet("QLineEdit { background: rgb(255, 128, 128);}");
//		}
//		else
//			ld->setStyleSheet("");
//	}
//}

void MTFilter::setDefaultFilters()
{

}


void MTFilter::setAllFilters()
{
}

QString MTFilter::textFromList()
{
	QString formStr = "";
	//QString formatIK;
	//formStr = "Фильтры: ";
	//formatIK = "Формат: ";
	//if (list.at(0).contains("MSK1"))
	//	formStr += "MSK1:" + list.at(0)["MSK1"].toString() + "; ";
	//if (list.at(0).contains("MSK2"))
	//	formStr += "MSK2:" + list.at(0)["MSK2"].toString() + "; ";
	//if (list.at(0).contains("BT1"))
	//	formStr += "БВ1:" + list.at(0)["BT1"].toString() + "; ";
	//if (list.at(0).contains("BT2"))
	//	formStr += "БВ2:" + list.at(0)["BT2"].toString() + "; ";
	//if (list.at(0).contains("UTC1"))
	//	formStr += "UTC1:" + list.at(0)["UTC1"].toString() + "; ";
	//if (list.at(0).contains("UTC2"))
	//	formStr += "UTC2:" + list.at(0)["UTC2"].toString() + "; ";
	//if (list.at(0).contains("startAT"))
	//	formStr += "Номер ИК1:" + list.at(0)["startAT"].toString() + "; ";
	//if (list.at(0).contains("endAT"))
	//	formStr += "Номер ИК2:" + list.at(0)["endAT"].toString() + "; ";
	//if ((list.at(0).contains("pi15")) && (list.at(0)["pi15"].toString() == "true"))
	//	formatIK += "ПИ15; ";
	//if ((list.at(0).contains("pi8")) && (list.at(0)["pi8"].toString() == "true"))
	//	formatIK += "ПИ8; ";
	//if ((list.at(0).contains("vtf")) && (list.at(0)["vtf"].toString() == "true"))
	//	formatIK += "ВТФ; ";
	//if (formatIK != "Формат: ")
	//    formStr += formatIK;
	//if (list.at(0).contains("mdcbk"))
	//	formStr += "МД ЦБК:" + list.at(0)["mdcbk"].toString() + "; ";
	///*if (list.at(0).contains("countSD"))
	//	formStr += "Количество СД:" + list.at(0)["countSD"].toString() + "; ";
	//if (list.at(0).contains("OK"))
	//	formStr += "№ОК:" + list.at(0)["OK"].toString() + "; ";
	//if (list.at(0).contains("SD"))
	//	formStr += "СД:" + list.at(0)["SD"].toString() + "; ";
	//if (list.at(0).contains("CW"))
	//	formStr += "КС:" + list.at(0)["CW"].toString() + "; ";
	//if (list.at(0).contains("AW"))
	//	formStr += "ОС:" + list.at(0)["AW"].toString() + "; ";
	//if (list.at(0).contains("KU_SPOBU"))
	//	formStr += "КУ СПО-БУ:" + list.at(0)["KU_SPOBU"].toString() + "; ";
	//if (list.at(0).contains("KS_KPI2"))
	//	formStr += "КС КПИ2:" + list.at(0)["KS_KPI2"].toString() + "; ";*/

	return formStr;
}



MyFilterWidget* MTPlugin::getFilterWidget(QWidget *parent)
{
	return new MTFilter(parent);;
}


MyDockWidget* MTPlugin::getDockWidget(const QString& title, QString ip, QWidget* parent)
{
	clearDockWidget(title);
	dock_widg = new MTWidget(title, ip, parent);
	return dock_widg;
}


void MTPlugin::clearFilterWidget()
{
	if (filter_widg == NULL)
		delete filter_widg;
}

void MTPlugin::clearDockWidget(const QString& title)
{
	if (dock_widg == NULL)
		delete dock_widg;
}


