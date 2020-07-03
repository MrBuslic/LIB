#include "EFTSPlugin.h"
#include <QMessageBox>
#include <QApplication>
#include <qclipboard.h>
#include "instruments.h"
#include "rpc_loger.h"



void EFTSWidget::updateData()
{
	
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
		//if (!autofl)
		//{
		//	st_list.push_back(new QStandardItem(QString::number(++noauto_num_table)));	// № NUMBER = 0
		//}
		//else
		//{
		//	st_list.push_back(new QStandardItem(QString::number(++auto_num_table)));
		//}
		MsgFromEFTSDB obj = qvariant_cast<MsgFromEFTSDB>(q_obj);
		QString colour;
		QString num_Tract;
		num_Tract = (obj.num_Tract) ? "АТ" : "МТ";
		if (obj.num_Tract == true)
		{
			colour = "Darkviolet";
		}
		else 
		{
			if (obj.sender_O.startsWith("KA"))
				colour = "Mediumblue";
			else
				colour = "Green";
		}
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
		
		//st_list.push_back(new QStandardItem(QString("%1").arg(obj.num_Tract)));		// Тракт МТ/АТ
		//st_list.push_back(new QStandardItem(QString("%1").arg(obj.sender_O)));		// Отправитель
		//st_list.push_back(new QStandardItem(QString("%1").arg(obj.recipient_P)));	// Получатель
		//st_list.push_back(new QStandardItem(QString("%1").arg(obj.RNS)));			// РНС
		//st_list.push_back(new QStandardItem(QString("%1").arg(obj.kvit_rns)));		// Квитанция на РНС
		//st_list.push_back(new QStandardItem(QString("%1").arg(obj.virtual_chnl)));	// Виртуальный канал
		
		st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(num_Tract)));		// Тракт МТ/АТ
		st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(obj.sender_O)));		// Отправитель
		st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(obj.recipient_P)));	// Получатель
		st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(obj.RNS)));			// РНС

		QString kvit_rns;
		if ((obj.kvit_rns != 1) && (obj.kvit_rns != 0))
			kvit_rns = "—";
		else
			kvit_rns = QString("%1").arg(obj.kvit_rns);

		st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(kvit_rns)));		// Квитанция на РНС
		
		QString virtual_chnl;
		if ((obj.virtual_chnl != 1) && (obj.virtual_chnl != 0))
			virtual_chnl = "—";
		else
			virtual_chnl = QString("%1").arg(obj.virtual_chnl);
		st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(virtual_chnl)));	// Виртуальный канал

																					
		//Сообщение 
		
		st_list.push_back(new QStandardItem(QString("<font color = \"%1\"><pre><b>%2</b></pre></font>").arg(colour).arg(obj.arr_msg)));	

		// Текст
		QStandardItem* new_text_item;
		new_text_item = new QStandardItem(QString("<font color = \"%1\"><b>%2</b></font>").arg(colour).arg(obj.words));
		new_text_item->setData(obj.words, 44);
		st_list.push_back(new_text_item);
		
		new_model->appendRow(st_list);
		i++;
		
	}
	emit updateTable();
}

EFTSWidget::EFTSWidget(const QString& title, QString ip, QWidget* parent)
	: MyDockWidget(title, ip, "EFTS", QStringList() << "№" << "MSK" << "Тракт" << "Отправитель" << "Получатель" << "РНС" << "Квитианция на РНС" << "Виртуальный канал" << "Сообщение" << "Текст", parent)
{
	WordItemDelegate* word_delegate = new WordItemDelegate;
	for (int i = 0; i < 10; i ++)
		mainTable->setItemDelegateForColumn(i, word_delegate);

	connect(cur_thr, &DBReaderThread::finishedRead, this, &EFTSWidget::updateData, Qt::DirectConnection);

	mainTable->setContextMenuPolicy(Qt::CustomContextMenu);
	connect(mainTable, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(slot_menu_mon(QPoint)));
}


void EFTSWidget::slot_menu_mon(QPoint pos)
{

	menu = new QMenu(this);
	synch_mon = new QAction(trUtf8("Синхронизация"), this);
	connect(synch_mon, SIGNAL(triggered()), this, SLOT(synchronization()));

	menu->addAction(synch_mon);

	menu->popup(mainTable->viewport()->mapToGlobal(pos));
}


EFTSFilter::EFTSFilter(QWidget *parent) :MyFilterWidget(parent)
{
	settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "DB_settings.ini";
	QVBoxLayout *v_layout = new QVBoxLayout(this);
	//setFixedSize(100, 100);
	setMinimumWidth(160);
	MSKLabel = new QLabel("MSK", this);
	MSK1Edit = new QLineEdit(this);
	MSK1Edit->setMinimumHeight(25);
	MSK1Edit->setMaximumWidth(135);
	MSK1Edit->setInputMask("99.99.9999 99:99:99.999");

	MSK2Edit = new QLineEdit(this);
	MSK2Edit->setMaximumHeight(25);
	MSK2Edit->setMaximumWidth(135);
	MSK2Edit->setInputMask("99.99.9999 99:99:99.999");

	ADRLabel = new QLabel("Отправитель", this);
	ADREdit = new QLineEdit(this);
	//ADREdit->setMaximumHeight(25);
	//ADREdit->setMaximumWidth(100);
	//ADREdit->setValidator(new QIntValidator(0, 31));

	PADRLabel = new QLabel("Получатель", this);
	PADREdit = new QLineEdit(this);
	//PADREdit->setMaximumHeight(25);
	//PADREdit->setMaximumWidth(100);
	//PADREdit->setValidator(new QIntValidator(0, 31));

	TractGroupBox = new QGroupBox("Тракт", this);
	TractCheckBox1 = new QCheckBox("МТ", this);
	TractCheckBox1->setChecked(true);
	TractCheckBox2 = new QCheckBox("АТ", this);
	TractCheckBox2->setChecked(true);
	QHBoxLayout *MMKOLayout = new QHBoxLayout();
	MMKOLayout->addWidget(TractCheckBox1);
	MMKOLayout->addWidget(TractCheckBox2);
	TractGroupBox->setLayout(MMKOLayout);

	RNSLabel = new QLabel("РНС", this);
	RNSEdit = new QLineEdit(this);

	Kvit_RNSLabel = new QLabel("Квитанция на РНС", this);
	Kvit_RNSEdit = new QLineEdit(this);

	virt_chnl_Label = new QLabel("Виртуальный канал", this);
	virt_chnl_Edit = new QLineEdit(this);

	NameLabel = new QLabel("Сообщение", this);
	NameEdit = new QLineEdit(this);
	

	MsgLabel = new QLabel("Текст", this);
	MsgEdit = new QTextEdit(this);
	MsgEdit->setMaximumHeight(23);

	loadFilter_btn = new QPushButton("Загрузить фильтры", this);
	saveFilter_btn = new QPushButton("Сохранить фильтры ", this);
	cleanFilter_btn = new QPushButton("Очистить фильтры", this);
	h_filterMKOLayout = new QHBoxLayout();
	h_filtertwoline = new QHBoxLayout();
	h_filterthreeline = new QHBoxLayout();
	BD1GridLayout = new QGridLayout;
	BD2GridLayout = new QGridLayout;
	BD3GridLayout = new QGridLayout;
	BD4GridLayout = new QGridLayout;
	BD5GridLayout = new QGridLayout;
	BD6GridLayout = new QGridLayout;
	BD7GridLayout = new QGridLayout;
	BD8GridLayout = new QGridLayout;
	filter1GroupBox = new QGroupBox();
	filter2GroupBox = new QGroupBox();
	filter3GroupBox = new QGroupBox();
	filter4GroupBox = new QGroupBox();
	filter5GroupBox = new QGroupBox();
	filter6GroupBox = new QGroupBox();
	filter7GroupBox = new QGroupBox();

	BD1GridLayout->addWidget(MSKLabel, 0, 0, 1, 2, Qt::AlignHCenter);
	BD1GridLayout->addWidget(MSK1Edit, 1, 0);
	BD1GridLayout->addWidget(MSK2Edit, 1, 1);

	BD2GridLayout->addWidget(TractGroupBox, 0, 0, 2, 1, Qt::AlignCenter);
	//BD_MKOmini2GridLayout->addWidget(LMKOGroupBox, 0, 1, 2, 1, Qt::AlignCenter);
	BD2GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 6);

	BD3GridLayout->addWidget(ADRLabel, 0, 0, Qt::AlignHCenter);
	BD3GridLayout->addWidget(ADREdit, 1, 0);
	BD3GridLayout->addWidget(PADRLabel, 0, 1, Qt::AlignHCenter);
	BD3GridLayout->addWidget(PADREdit, 1, 1);
	//BD3GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 4);

	BD4GridLayout->addWidget(RNSLabel, 0, 0, Qt::AlignHCenter);
	BD4GridLayout->addWidget(RNSEdit, 1, 0);
	BD4GridLayout->addWidget(Kvit_RNSLabel, 2, 0, Qt::AlignHCenter);
	BD4GridLayout->addWidget(Kvit_RNSEdit, 3, 0);
	BD4GridLayout->addWidget(virt_chnl_Label, 4, 0, Qt::AlignHCenter);
	BD4GridLayout->addWidget(virt_chnl_Edit, 5, 0);
	BD4GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 4);

	//BD5GridLayout->addWidget(virt_chnl_Label, 0, 0, 1, 2, Qt::AlignHCenter);
	//BD5GridLayout->addWidget(virt_chnl_Edit, 1, 0);

	BD6GridLayout->addWidget(NameLabel, 0, 0, 1, 2, Qt::AlignHCenter);
	BD6GridLayout->addWidget(NameEdit, 1, 0, 1, 2);
	BD6GridLayout->addItem(new QSpacerItem(1, 1, QSizePolicy::Expanding, QSizePolicy::Expanding), 1, 1);

	BD7GridLayout->addWidget(MsgLabel, 0, 0, 1, 2, Qt::AlignHCenter);
	BD7GridLayout->addWidget(MsgEdit, 1, 0);

	filter1GroupBox->setLayout(BD1GridLayout);
	filter2GroupBox->setLayout(BD2GridLayout);
	filter3GroupBox->setLayout(BD3GridLayout);
	filter4GroupBox->setLayout(BD4GridLayout);
	//filter5GroupBox->setLayout(BD5GridLayout);
	filter6GroupBox->setLayout(BD6GridLayout);
	filter7GroupBox->setLayout(BD7GridLayout);

	h_filterMKOLayout->addWidget(filter1GroupBox);
	h_filterMKOLayout->addWidget(filter2GroupBox);
	//h_filterMKOLayout->addWidget(filter3MKOGroupBox);
	h_filterMKOLayout->addWidget(filter4GroupBox);
	//h_filterMKOLayout->addWidget(filter5MKOGroupBox);

	//h_filterMKOLayout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));

	h_filtertwoline->addWidget(filter3GroupBox);
	//h_filtertwoline->stretch(2);
	//h_filtertwoline->addWidget(filter5GroupBox);
	//h_filtertwoline->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
	h_filterthreeline->addWidget(filter6GroupBox);
	h_filterthreeline->addWidget(filter7GroupBox);

	BD8GridLayout->addWidget(filter1GroupBox, 0, 0);
	BD8GridLayout->addWidget(filter2GroupBox, 0, 1);
	BD8GridLayout->addWidget(filter3GroupBox, 1, 0, 1, 2);
	BD8GridLayout->addWidget(filter4GroupBox, 0, 2, 2, 1);


	QHBoxLayout *lay_buttons = new QHBoxLayout();
	lay_buttons->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
	
	lay_buttons->addWidget(saveFilter_btn);
	lay_buttons->addWidget(loadFilter_btn);
	lay_buttons->addWidget(cleanFilter_btn);


	v_layout->setMargin(11);
	v_layout->setSpacing(8);
	v_layout->addLayout(BD8GridLayout);
	//v_layout->addLayout(h_filtertwoline);
	v_layout->addLayout(h_filterthreeline);
	v_layout->addLayout(lay_buttons);


	connect(MsgEdit, &QTextEdit::textChanged, this, &EFTSFilter::MsgTextChange);
	connect(MSK1Edit, &QLineEdit::textChanged, this, &EFTSFilter::MSKTextCheck);
	connect(MSK2Edit, &QLineEdit::textChanged, this, &EFTSFilter::MSKTextCheck);
	connect(cleanFilter_btn, &QPushButton::clicked, this, &EFTSFilter::CleanFilters);
	connect(loadFilter_btn, &QPushButton::clicked, this, &EFTSFilter::LoadFilters);
	connect(saveFilter_btn, &QPushButton::clicked, this, &EFTSFilter::SaveFilters);
}

void EFTSFilter::MsgTextChange()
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

void EFTSFilter::CleanFilters() {
	settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "clear_settings.ini";
	QSettings *settings = new QSettings(settings_dir_path, QSettings::IniFormat, this);
	settings->beginGroup("StandartSettigs");
	MSK1Edit->setText(settings->value("MSK1Edit", "").toString());
	MSK2Edit->setText(settings->value("MSK2Edit", "").toString());
	ADREdit->setText(settings->value("ADREdit", "").toString());
	PADREdit->setText(settings->value("PADREdit", "").toString());
	RNSEdit->setText(settings->value("RNSEdit", "").toString());
	Kvit_RNSEdit->setText(settings->value("Kvit_RNSEdit", "").toString());
	virt_chnl_Edit->setText(settings->value("virt_chnl_Edit", "").toString());
	NameEdit->setText(settings->value("NameEdit", "").toString());
	MsgEdit->setText(settings->value("MsgEdit", "").toString());
	settings->endGroup();
	settings->beginGroup("AllSettigs");
	TractCheckBox1->setChecked(settings->value("TractCheckBox1", true).toBool());
	TractCheckBox2->setChecked(settings->value("TractCheckBox2", true).toBool());
	//LMKOCheckBox1->setChecked(settings->value("LMKOCheckBox1", true).toBool());
	//LMKOCheckBox2->setChecked(settings->value("LMKOCheckBox2", true).toBool());
	settings->endGroup();
}
void EFTSFilter::LoadFilters() {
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
	RNSEdit->setText(settings->value("RNSEdit", "").toString());
	Kvit_RNSEdit->setText(settings->value("Kvit_RNSEdit", "").toString());
	virt_chnl_Edit->setText(settings->value("virt_chnl_Edit", "").toString());
	NameEdit->setText(settings->value("NameEdit", "").toString());
	MsgEdit->setText(settings->value("MsgEdit", "").toString());
	settings->endGroup();
	settings->beginGroup("AllSettigs");
	TractCheckBox1->setChecked(settings->value("TractCheckBox1", true).toBool());
	TractCheckBox2->setChecked(settings->value("TractCheckBox2", true).toBool());
	//LMKOCheckBox1->setChecked(settings->value("LMKOCheckBox1", true).toBool());
	//LMKOCheckBox2->setChecked(settings->value("LMKOCheckBox2", true).toBool());
	settings->endGroup();

}
void EFTSFilter::SaveFilters() {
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
	settings->setValue("RNSEdit", RNSEdit->text());
	settings->setValue("Kvit_RNSEdit", Kvit_RNSEdit->text());
	settings->setValue("virt_chnl_Edit", virt_chnl_Edit->text());
	settings->setValue("NameEdit", Kvit_RNSEdit->text());
	settings->setValue("MsgEdit", MsgEdit->toPlainText());
	settings->endGroup();
	settings->beginGroup("AllSettigs");

	settings->setValue("TractCheckBox1", TractCheckBox1->isChecked());
	settings->setValue("TractCheckBox2", TractCheckBox2->isChecked());
	//settings->setValue("LMKOCheckBox1", LMKOCheckBox1->isChecked());
	//settings->setValue("LMKOCheckBox2", LMKOCheckBox2->isChecked());
	settings->endGroup();

	settings->setValue("Forms/countForms", formValueList.size() - 1);
	settings->sync();
}


QString EFTSFilter::textFromList()
{
	QString formStr;
	formStr = "Фильтры: ";
	if (list.at(0).contains("MSK1"))
		formStr += "MSK1:" + list.at(0)["MSK1"].toString() + "; ";
	if (list.at(0).contains("MSK2"))
		formStr += "MSK2:" + list.at(0)["MSK2"].toString() + "; ";
	if (list.at(0).contains("addr"))
		formStr += "Отправитель:" + list.at(0)["addr"].toString() + "; ";
	if (list.at(0).contains("paddr"))
		formStr += "Получатель:" + list.at(0)["paddr"].toString() + "; ";
	if (list.at(0).contains("RNS"))
		formStr += "РНС:" + list.at(0)["RNS"].toString() + "; ";
	if (list.at(0).contains("Kvit_RNSEdit"))
		formStr += "Квитанция на РНС:" + list.at(0)["Kvit_RNSEdit"].toString() + "; ";
	if (list.at(0).contains("virt_chnl_Edit"))
		formStr += "Виртуальный канал:" + list.at(0)["virt_chnl_Edit"].toString() + "; ";
	if (list.at(0).contains("NameEdit"))
		formStr += "Сообщение:" + list.at(0)["NameEdit"].toString() + "; ";
	if (list.at(0).contains("MsgEdit"))
		formStr += "Текст:" + list.at(0)["MsgEdit"].toString() + "; ";
	if (list.at(0).contains("TractCheckBox1"))
		formStr += "Тракт:" + list.at(0)["TractCheckBox1"].toString() + "; ";
	if (list.at(0).contains("TractCheckBox2"))
		formStr += "Тракт:" + list.at(0)["TractCheckBox2"].toString() + "; ";
	
	return formStr;
}


void EFTSFilter::MSKTextCheck(QString str)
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


QList<QMap<QString, QVariant> > EFTSFilter::getQueryStruct()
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
	if (!(RNSEdit->text().isEmpty()))
		list[0].insert("RNS", RNSEdit->text());
	if (!(Kvit_RNSEdit->text().isEmpty()))
		list[0].insert("Kvit_RNSEdit", Kvit_RNSEdit->text());
	if (!(virt_chnl_Edit->text().isEmpty()))
		list[0].insert("virt_chnl_Edit", virt_chnl_Edit->text());
	if (!(NameEdit->text().isEmpty()))
		list[0].insert("NameEdit", NameEdit->text());
	if (!(MsgEdit->toPlainText().isEmpty()))
		list[0].insert("MsgEdit", MsgEdit->toPlainText());
	if ((TractCheckBox1->isChecked()))
		list[0].insert("TractCheckBox1", TractCheckBox1->text());
	if ((TractCheckBox2->isChecked()))
		list[0].insert("TractCheckBox2", TractCheckBox2->text());
	return list;
}

MyFilterWidget* EFTSPlugin::getFilterWidget(QWidget *parent)
{

	return new EFTSFilter(parent);;
}


void EFTSFilter::setDefaultFilters()
{
	MSK1Edit->show();
	MSK2Edit->show();
	MSKLabel->show();

	ADREdit->show();
	PADREdit->show();
	ADRLabel->show();
	PADRLabel->show();

	TractGroupBox->show();
	TractCheckBox1->show();
	TractCheckBox2->show();
	//LMKOGroupBox->show();
	//LMKOCheckBox1->show();
	//LMKOCheckBox2->show();

}


void EFTSFilter::setAllFilters()
{
}


MyDockWidget* EFTSPlugin::getDockWidget(const QString& title, QString ip, QWidget* parent)
{
	clearDockWidget(title);
	dock_widg = new EFTSWidget(title, ip, parent);
	return dock_widg;
}


void EFTSPlugin::clearFilterWidget()
{
	if (filter_widg == NULL)
		delete filter_widg;
}

void EFTSPlugin::clearDockWidget(const QString& title)
{
	if (dock_widg == NULL)
		delete dock_widg;
}
