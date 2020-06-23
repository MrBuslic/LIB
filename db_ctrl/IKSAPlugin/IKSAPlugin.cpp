#include "IKSAPlugin.h"
#include <QMessageBox>
#include <QApplication>
#include <qclipboard.h>
#include "instruments.h"
#include "rpc_loger.h"


void IKSAWidget::updateData()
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
		MsgFromIKSADB obj = qvariant_cast<MsgFromIKSADB>(q_obj);
		QString colour;
		if (obj.num_MKO == 0)
			colour = "LimeGreen";
		else
			colour = "Orange";
		if (!autofl)
		{
			st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(QString::number(++noauto_num_table))));	// № NUMBER = 0
		}
		else
			st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(QString::number(++auto_num_table))));
	

		qint64 tmp_long = obj.dt;
		QString tmp_time_str1 = QDateTime::fromMSecsSinceEpoch(tmp_long).toString("dd.MM.yyyy hh:mm:ss.zzz");
		QStandardItem* msk_item = new QStandardItem(tmp_time_str1);
		msk_item = new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(tmp_time_str1));
		msk_item->setData(tmp_long, 44);
		st_list.push_back(msk_item);	//MSK
		
		if ((!prev_dt_found) && (tmp_long >= prev_dt))
		{
			new_slider_value = i;
			prev_dt_found = true;
		}
		//if (tmp_long == prev_dt)
		//	new_slider_value = i;
		//st_list.push_back(new QStandardItem(QDateTime::fromTime_t(obj.bv * 4).toUTC().toString("hh:mm:ss")));	//БВ BV = 
		

	
		st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(obj.num_MKO)));	// Магистраль  МКО LINE_MKO = 

		//st_list.push_back(new QStandardItem(QString("%1").arg(obj.reserveBus)));	// Линия МКО 
		st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(obj.addr_O)));			// Адрес ADR 
		st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(obj.addr_P)));			// Подадрес PADR 
		//st_list.push_back(new QStandardItem(obj.descr));
		st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(obj.descr)));
		QStandardItem* new_sd_item;
		//new_sd_item = new QStandardItem(QString("<font color = \"%1\"><pre><b>%2</b></pre></font>").arg(colour).arg(obj.words));
		// убрала <pre></pre>, чтобы текст был красивый
		new_sd_item = new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(obj.words));

		//if ((obj.addr == 4) && ((obj.saddr == 28)||(obj.saddr == 29)))
		//	new_sd_item = new QStandardItem(QString("<font color = \"%1\"><pre><b>%2</b></pre></font>").arg(instr::get_aik_colour(8)).arg(obj.words));
			///////st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><pre><b>%2</b></pre></font>").arg(instr::get_aik_colour(8)).arg(obj.words)));
		//else
			//new_sd_item = new QStandardItem(QString("<font color = \"%1\"><pre><b>%2</b></pre></font>").arg(colour).arg(obj.words));
			///////st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><pre><b>%2</b></pre></font>").arg(instr::get_aik_colour(obj.addr)).arg(obj.words)));
//		st_list.push_back(new QStandardItem(obj.words));
		new_sd_item->setData(obj.words,44);
		st_list.push_back(new_sd_item); // CD = 9
		
		new_model->appendRow(st_list);
		i++;
		
	}
	emit updateTable();
}

IKSAWidget::IKSAWidget(const QString& title, QString ip, QWidget* parent)
	: MyDockWidget(title, ip, "IKSA", QStringList() << "№" << "MSK" << "МКО" << "Адрес отправителя" << "Адрес получателя"<<"Название/Сообщение" << "Текст", parent)
{
	WordItemDelegate* word_delegate = new WordItemDelegate;
	for (int i=0; i < 7; i++)
		mainTable->setItemDelegateForColumn(i, word_delegate);
	connect(cur_thr, &DBReaderThread::finishedRead, this, &IKSAWidget::updateData, Qt::DirectConnection);

	mainTable->setContextMenuPolicy(Qt::CustomContextMenu);
	connect(mainTable, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(slot_menu_mon(QPoint)));
}


void IKSAWidget::slot_menu_mon(QPoint pos)
{

	menu = new QMenu(this);
	synch_mon = new QAction(trUtf8("Синхронизация"), this);
	connect(synch_mon, SIGNAL(triggered()), this, SLOT(synchronization()));

	menu->addAction(synch_mon);

	menu->popup(mainTable->viewport()->mapToGlobal(pos));
}


//QString IKSAWidget::checkOkState(OK ok, QString SD, QList<OK> okList, int &color, bool MDCBK, bool ifState)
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



IKSAFilter::IKSAFilter(QWidget *parent) :MyFilterWidget(parent)
{
	settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "DB_settings.ini";
	QVBoxLayout *v_layout = new QVBoxLayout(this);
	//setFixedSize(701, 195);
	setMinimumWidth(701);
	setMaximumSize(701, 195);
	MSKLabel = new QLabel("MSK", this);
	MSK1Edit = new QLineEdit(this);
	MSK1Edit->setMinimumHeight(25);
	MSK1Edit->setMaximumWidth(135);
	MSK1Edit->setInputMask("99.99.9999 99:99:99.999");

	MSK2Edit = new QLineEdit(this);
	MSK2Edit->setMaximumHeight(25);
	MSK2Edit->setMaximumWidth(135);
	MSK2Edit->setInputMask("99.99.9999 99:99:99.999");

	ADRLabel = new QLabel("Адрес отправителя", this);
	ADREdit = new QLineEdit(this);
	//ADREdit->setMaximumHeight(25);
	//ADREdit->setMaximumWidth(100);
	ADREdit->setValidator(new QIntValidator(0, 31));

	PADRLabel = new QLabel("Адрес получателя", this);
	PADREdit = new QLineEdit(this);
	//PADREdit->setMaximumHeight(25);
	//PADREdit->setMaximumWidth(100);
	PADREdit->setValidator(new QIntValidator(0, 31));

	MMKOGroupBox = new QGroupBox("Магистраль МКО", this);
	MMKOCheckBox1 = new QCheckBox("0", this);
	MMKOCheckBox1->setChecked(true);
	MMKOCheckBox2 = new QCheckBox("1", this);
	MMKOCheckBox2->setChecked(true);
	QHBoxLayout *MMKOLayout = new QHBoxLayout();
	MMKOLayout->addWidget(MMKOCheckBox1);
	MMKOLayout->addWidget(MMKOCheckBox2);
	MMKOGroupBox->setLayout(MMKOLayout);

	//LMKOGroupBox = new QGroupBox("Линия МКО", this);
	//LMKOCheckBox1 = new QCheckBox("О", this);
	//LMKOCheckBox1->setChecked(true);
	//LMKOCheckBox2 = new QCheckBox("Р", this);
	//LMKOCheckBox2->setChecked(true);
	//QHBoxLayout *LMKOLayout = new QHBoxLayout(this);
	//LMKOLayout->addWidget(LMKOCheckBox1);
	//LMKOLayout->addWidget(LMKOCheckBox2);
	//LMKOGroupBox->setLayout(LMKOLayout);

	NameLabel = new QLabel("Название/Сообщение", this);
	NameEdit = new QLineEdit(this);
	//NameEdit->setMaximumHeight(142);
	//NameEdit->setMinimumWidth(260);

	MsgLabel = new QLabel("Текст", this);
	MsgEdit = new QTextEdit(this);
	//MsgEdit->setMaximumHeight(20);
	//MsgEdit->setMinimumWidth(10);


	loadFilter_btn = new QPushButton("Загрузить фильтры", this);
	saveFilter_btn = new QPushButton("Сохранить фильтры ", this);
	cleanFilter_btn = new QPushButton("Очистить фильтры", this);
	h_filterMKOLayout = new QHBoxLayout();
	V_filterLayout = new QVBoxLayout();
	h_filterMSGLayout = new QHBoxLayout();
	BD_MKOmini1GridLayout = new QGridLayout;
	BD_MKOmini2GridLayout = new QGridLayout;
	BD_MKOmini3GridLayout = new QGridLayout;
	BD_MKOmini4GridLayout = new QGridLayout;
	BD_MKOmini5GridLayout = new QGridLayout;
	BD_MKOmini6GridLayout = new QGridLayout;
	BD_MKOmini7GridLayout = new QGridLayout;

	filter1MKOGroupBox = new QGroupBox();
	filter2MKOGroupBox = new QGroupBox();
	filter3MKOGroupBox = new QGroupBox();
	filter4MKOGroupBox = new QGroupBox();
	filter5MKOGroupBox = new QGroupBox();

	BD_MKOmini1GridLayout->addWidget(MSKLabel, 0, 0, 1, 2, Qt::AlignHCenter);
	BD_MKOmini1GridLayout->addWidget(MSK1Edit, 1, 0);
	BD_MKOmini1GridLayout->addWidget(MSK2Edit, 1, 1);

	BD_MKOmini2GridLayout->addWidget(MMKOGroupBox, 0, 0, 2, 1, Qt::AlignCenter);
	//BD_MKOmini2GridLayout->addWidget(LMKOGroupBox, 0, 1, 2, 1, Qt::AlignCenter);
	
	BD_MKOmini2GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 6);

	BD_MKOmini3GridLayout->addWidget(ADRLabel, 0, 0, Qt::AlignHCenter);
	BD_MKOmini3GridLayout->addWidget(ADREdit, 1, 0);
	BD_MKOmini3GridLayout->addWidget(PADRLabel, 0, 1, Qt::AlignHCenter);
	BD_MKOmini3GridLayout->addWidget(PADREdit, 1, 1);
	//BD_MKOmini3GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 4);

	BD_MKOmini4GridLayout->addWidget(NameLabel, 0, 0, 1, 2, Qt::AlignHCenter);
	BD_MKOmini4GridLayout->addWidget(NameEdit, 1, 0, 2, 2);
	//BD_MKOmini4GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 4);

	BD_MKOmini5GridLayout->addWidget(MsgLabel, 0, 0, 1, 2, Qt::AlignHCenter);
	BD_MKOmini5GridLayout->addWidget(MsgEdit, 1, 0, 2, 2);

	filter1MKOGroupBox->setLayout(BD_MKOmini1GridLayout);
	filter2MKOGroupBox->setLayout(BD_MKOmini2GridLayout);
	filter3MKOGroupBox->setLayout(BD_MKOmini3GridLayout);
	filter4MKOGroupBox->setLayout(BD_MKOmini4GridLayout);
	filter5MKOGroupBox->setLayout(BD_MKOmini5GridLayout);
	h_filterMKOLayout->addWidget(filter1MKOGroupBox);
	h_filterMKOLayout->addWidget(filter2MKOGroupBox);
	h_filterMKOLayout->addWidget(filter3MKOGroupBox);
	//h_filterMKOLayout->addWidget(filter4MKOGroupBox);
	h_filterMSGLayout->addWidget(filter4MKOGroupBox);
	h_filterMSGLayout->addWidget(filter5MKOGroupBox);

	//V_filterLayout->addWidget(filter4MKOGroupBox);

	h_filterMKOLayout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
	QHBoxLayout *lay_buttons = new QHBoxLayout();
	lay_buttons->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
	
	lay_buttons->addWidget(saveFilter_btn);
	lay_buttons->addWidget(loadFilter_btn);
	lay_buttons->addWidget(cleanFilter_btn);


	v_layout->setMargin(11);
	v_layout->setSpacing(8);
	v_layout->addLayout(h_filterMKOLayout);
	v_layout->addLayout(h_filterMSGLayout);
	v_layout->addLayout(lay_buttons);

	connect(MsgEdit, &QTextEdit::textChanged, this, &IKSAFilter::MsgTextChange);
	connect(MSK1Edit, &QLineEdit::textChanged, this, &IKSAFilter::MSKTextCheck);
	connect(MSK2Edit, &QLineEdit::textChanged, this, &IKSAFilter::MSKTextCheck);
	connect(cleanFilter_btn, &QPushButton::clicked, this, &IKSAFilter::CleanFilters);
	connect(loadFilter_btn, &QPushButton::clicked, this, &IKSAFilter::LoadFilters);
	connect(saveFilter_btn, &QPushButton::clicked, this, &IKSAFilter::SaveFilters);
}

void IKSAFilter::CleanFilters() {
	settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "clear_settings.ini";
	QSettings *settings = new QSettings(settings_dir_path, QSettings::IniFormat, this);
	settings->beginGroup("StandartSettigs");
	MSK1Edit->setText(settings->value("MSK1Edit", "").toString());
	MSK2Edit->setText(settings->value("MSK2Edit", "").toString());
	ADREdit->setText(settings->value("ADREdit", "").toString());
	PADREdit->setText(settings->value("PADREdit", "").toString());
	NameEdit->setText(settings->value("NameEdit", "").toString());
	MsgEdit->setText(settings->value("MsgEdit", "").toString());
	settings->endGroup();
	settings->beginGroup("AllSettigs");
	MMKOCheckBox1->setChecked(settings->value("MMKOCheckBox1", true).toBool());
	MMKOCheckBox2->setChecked(settings->value("MMKOCheckBox2", true).toBool());
	//LMKOCheckBox1->setChecked(settings->value("LMKOCheckBox1", true).toBool());
	//LMKOCheckBox2->setChecked(settings->value("LMKOCheckBox2", true).toBool());
	settings->endGroup();
}
void IKSAFilter::LoadFilters() {
	settings_dir_path = QFileDialog::getOpenFileName(this, "Открыть набор фильтров",
		settings_dir_path, "DB_settings(*.ini)");
	if (settings_dir_path.isEmpty())
		settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "DB_settings.ini";
	QSettings *settings = new QSettings(settings_dir_path, QSettings::IniFormat, this);
	settings->beginGroup("StandartSettigs");
	MSK1Edit->setText(settings->value("MSK1Edit", "").toString());
	MSK2Edit->setText(settings->value("MSK2Edit", "").toString());
	ADREdit->setText(settings->value("ADREdit", "").toString());
	PADREdit->setText(settings->value("PADREdit", "").toString());
	NameEdit->setText(settings->value("NameEdit", "").toString());
	MsgEdit->setText(settings->value("MsgEdit", "").toString());
	settings->endGroup();
	settings->beginGroup("AllSettigs");
	MMKOCheckBox1->setChecked(settings->value("MMKOCheckBox1", true).toBool());
	MMKOCheckBox2->setChecked(settings->value("MMKOCheckBox2", true).toBool());
	//LMKOCheckBox1->setChecked(settings->value("LMKOCheckBox1", true).toBool());
	//LMKOCheckBox2->setChecked(settings->value("LMKOCheckBox2", true).toBool());
	settings->endGroup();

}
void IKSAFilter::SaveFilters() {
	settings_dir_path = QFileDialog::getSaveFileName(this, "Сохранить набор фильтров",
		settings_dir_path, "DB_settings(*.ini)");
	if (settings_dir_path.isEmpty())
		settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "DB_settings.ini";
	QSettings *settings = new QSettings(settings_dir_path, QSettings::IniFormat, this);
	settings->remove("");
	settings->beginGroup("StandartSettigs");
	settings->setValue("MSK1Edit", MSK1Edit->text());
	settings->setValue("MSK2Edit", MSK2Edit->text());

	settings->setValue("ADREdit", ADREdit->text());
	settings->setValue("PADREdit", PADREdit->text());
	settings->setValue("NameEdit",NameEdit->text());
	settings->setValue("MsgEdit", MsgEdit->toPlainText());
	settings->endGroup();
	settings->beginGroup("AllSettigs");

	settings->setValue("MMKOCheckBox1", MMKOCheckBox1->isChecked());
	settings->setValue("MMKOCheckBox2", MMKOCheckBox2->isChecked());
	//settings->setValue("LMKOCheckBox1", LMKOCheckBox1->isChecked());
	//settings->setValue("LMKOCheckBox2", LMKOCheckBox2->isChecked());
	settings->endGroup();

	settings->setValue("Forms/countForms", formValueList.size() - 1);
	settings->sync();
}


void IKSAFilter::MsgTextChange()
{
	QString text = MsgEdit->toPlainText();
	QStringList list = text.split(" ");
	for (QString str : list)
	{
		if (!QRegExp("^[0-9A-Fa-f]{2}$").exactMatch(str) && !QRegExp("^[!][0-9A-Fa-f]{2}$").exactMatch(str)
			&& !QRegExp("^[x]{2}$").exactMatch(str) && !QRegExp("^[0-9A-Fa-f]{2}[m][0-9A-Fa-f]{2}$").exactMatch(str))
		{
			MsgEdit->setStyleSheet("QTextEdit { background: rgb(255, 128, 128);}");
			return;
		}
	}
	MsgEdit->setStyleSheet("");
}

QString IKSAFilter::textFromList()
{
	QString formStr;
	formStr = "Фильтры: ";
	if (list.at(0).contains("MSK1"))
		formStr += "MSK1:" + list.at(0)["MSK1"].toString() + "; ";
	if (list.at(0).contains("MSK2"))
		formStr += "MSK2:" + list.at(0)["MSK2"].toString() + "; ";
	if (list.at(0).contains("addr"))
		formStr += "Адрес отправителя:" + list.at(0)["addr"].toString() + "; ";
	if (list.at(0).contains("paddr"))
		formStr += "Адрес получателя:" + list.at(0)["paddr"].toString() + "; ";
	if (list.at(0).contains("NameEdit"))
		formStr += "Сообщение:" + list.at(0)["NameEdit"].toString() + "; ";
	if (list.at(0).contains("MsgEdit"))
		formStr += "Текст:" + list.at(0)["MsgEdit"].toString() + "; ";
	if (list.at(0).contains("MMKOCheckBox1"))
		formStr += "MKO:" + list.at(0)["MMKOCheckBox1"].toString() + "; ";
	if (list.at(0).contains("MMKOCheckBox2"))
		formStr += "MKO:" + list.at(0)["MMKOCheckBox2"].toString() + "; ";
	

	return formStr;
}

//QStringList IKSAFilter::menuFromList() 
//{
//	QStringList menu_list;
//	menu_list << "Синхронизация" << "Просмотр ОК";
//	return menu_list;
//}

/*QAction MonitorFilter::menuForm()
{
	
}*/



void IKSAFilter::MSKTextCheck(QString str)
{
	QObject *obj = QObject::sender();
	QLineEdit *ld = qobject_cast<QLineEdit *>(obj);
	if (str == ".. ::." || str == "::")
	{
		ld->setStyleSheet("");
		return;
	}

	if (obj == MSK1Edit || obj == MSK2Edit)
	{
		if (QDateTime::fromString(ld->text(), "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch() == 0)
		{
			ld->setStyleSheet("QLineEdit { background: rgb(255, 128, 128);}");
		}
		else
			ld->setStyleSheet("");
	}
}


QList<QMap<QString, QVariant> > IKSAFilter::getQueryStruct()
{
	list.clear();
	QMap<QString, QVariant> tmp_query;
	list.append(tmp_query);
	if (MSK1Edit->text() != ".. ::.")
		list[0].insert("MSK1", MSK1Edit->text());
	if (MSK2Edit->text() != ".. ::.")
		list[0].insert("MSK2", MSK2Edit->text());
	if (!(ADREdit->text().isEmpty()))
		list[0].insert("addr", ADREdit->text());
	if (!(PADREdit->text().isEmpty()))
		list[0].insert("paddr", PADREdit->text());
	if (!(NameEdit->text().isEmpty()))
		list[0].insert("NameEdit", NameEdit->text());
	if (!(MsgEdit->toPlainText().isEmpty()))
		list[0].insert("MsgEdit", MsgEdit->toPlainText());
	if ((MMKOCheckBox1->isChecked()))
		list[0].insert("MMKOCheckBox1", MMKOCheckBox1->text());
	if ((MMKOCheckBox2->isChecked()))
		list[0].insert("MMKOCheckBox2", MMKOCheckBox2->text());
	return list;
}

MyFilterWidget* IKSAPlugin::getFilterWidget(QWidget *parent)
{

	return  new IKSAFilter(parent);;
}


void IKSAFilter::setDefaultFilters()
{
	MSK1Edit->show();
	MSK2Edit->show();
	MSKLabel->show();

	ADREdit->show();
	PADREdit->show();
	ADRLabel->show();
	PADRLabel->show();

	MMKOGroupBox->show();
	LMKOGroupBox->show();
	MMKOCheckBox1->show();
	MMKOCheckBox2->show();
	//LMKOCheckBox1->show();
	//LMKOCheckBox2->show();

}


void IKSAFilter::setAllFilters()
{
}


MyDockWidget* IKSAPlugin::getDockWidget(const QString& title, QString ip, QWidget* parent)
{
	clearDockWidget(title);
	dock_widg = new IKSAWidget(title, ip, parent);
	return dock_widg;
}


void IKSAPlugin::clearFilterWidget()
{
	if (filter_widg == NULL)
		delete filter_widg;
}

void IKSAPlugin::clearDockWidget(const QString& title)
{
	if (dock_widg == NULL)
		delete dock_widg;
}
