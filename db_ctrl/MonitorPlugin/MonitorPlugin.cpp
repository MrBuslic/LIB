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

MonitorFilter::MonitorFilter(QWidget *parent) :MyFilterWidget(parent)
{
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
	ADREdit->setMaximumHeight(25);
	ADREdit->setMaximumWidth(100);
	ADREdit->setValidator(new QIntValidator(0, 31));

	PADRLabel = new QLabel("Подадрес", this);
	PADREdit = new QLineEdit(this);
	PADREdit->setMaximumHeight(25);
	PADREdit->setMaximumWidth(100);
	PADREdit->setValidator(new QIntValidator(0, 31));

	CountSDLabel = new QLabel("Количество СД", this);
	CountSDEdit = new QLineEdit(this);
	CountSDEdit->setMaximumHeight(25);
	CountSDEdit->setMaximumWidth(135);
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
	KU_SPOBUEdit->setMaximumHeight(25);
	KU_SPOBUEdit->setMaximumWidth(135);

	KS_KPI2Label = new QLabel("КС КПИ2", this);
	KS_KPI2Edit = new QLineEdit(this);
	KS_KPI2Edit->setMaximumHeight(25);
	KS_KPI2Edit->setMaximumWidth(135);

	MD_CBKLabel = new QLabel("МД ЦБК", this);
	MD_CBKEdit = new QLineEdit(this);
	MD_CBKEdit->setMinimumHeight(25);
	MD_CBKEdit->setMaximumWidth(135);

	SDLabel = new QLabel("СД", this);
	SDEdit = new QTextEdit(this);
	//SDEdit->setMinimumHeight(90);
	SDEdit->setMaximumHeight(142);
	SDEdit->setMinimumWidth(460);

	metkaLabel = new QLabel("Метка", this);
	metkaEdit = new QLineEdit(this);
	metkaEdit->setMinimumHeight(25);
	metkaEdit->setMinimumWidth(206);



	/*okButton = new QPushButton(this);
	okButton->setFlat(true);
	QPixmap pix(":img/ok.png");
	okButton->setIcon(pix);
	okButton->setIconSize(QSize(30, 29));

	cancelButton = new QPushButton(this);
	cancelButton->setFlat(true);
	QPixmap pix2(":img/cancel.png");
	cancelButton->setIcon(pix2);
	cancelButton->setIconSize(QSize(30, 29));*/
	allFilters_btn = new QPushButton("Все фильтры", this);

	defaultFilter_btn = new QPushButton("Фильтры по умолчанию ", this);
	defaultFilter_btn->setVisible(false);
	h_filterMKOLayout = new QHBoxLayout();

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
	filter6MKOGroupBox = new QGroupBox();
	filter7MKOGroupBox = new QGroupBox();

	BD_MKOmini1GridLayout->addWidget(MSKLabel, 0, 0, 1, 2, Qt::AlignHCenter);
	BD_MKOmini1GridLayout->addWidget(MSK1Edit, 1, 0);
	BD_MKOmini1GridLayout->addWidget(MSK2Edit, 1, 1);
	BD_MKOmini1GridLayout->addWidget(BTLabel, 2, 0, 1, 2, Qt::AlignHCenter);
	BD_MKOmini1GridLayout->addWidget(BT1Edit, 3, 0);
	BD_MKOmini1GridLayout->addWidget(BT2Edit, 3, 1);
	BD_MKOmini1GridLayout->addWidget(UTCLabel, 4, 0, 1, 2, Qt::AlignHCenter);
	BD_MKOmini1GridLayout->addWidget(UTCEdit, 5, 0);
	BD_MKOmini1GridLayout->addWidget(UTCEdit2, 5, 1);
	BD_MKOmini1GridLayout->addWidget(diffBTLabel, 6, 0, 1, 2, Qt::AlignHCenter);
	BD_MKOmini1GridLayout->addWidget(diffBTEdit, 7, 0);
	BD_MKOmini1GridLayout->addWidget(diffBTEdit2, 7, 1);
	BD_MKOmini1GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 8, 0);

	BD_MKOmini2GridLayout->addWidget(MMKOGroupBox, 0, 0, 2, 1, Qt::AlignCenter);
	BD_MKOmini2GridLayout->addWidget(LMKOGroupBox, 0, 1, 2, 1, Qt::AlignCenter);
	BD_MKOmini2GridLayout->addWidget(FormatGroupBox, 0, 2, 4, 1, Qt::AlignLeft);
	BD_MKOmini2GridLayout->addWidget(CWLabel, 2, 0, Qt::AlignHCenter);
	BD_MKOmini2GridLayout->addWidget(CWEdit, 3, 0);
	BD_MKOmini2GridLayout->addWidget(AWLabel, 2, 1, Qt::AlignHCenter);
	BD_MKOmini2GridLayout->addWidget(AWEdit, 3, 1);
	BD_MKOmini2GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 6);

	BD_MKOmini3GridLayout->addWidget(ADRLabel, 0, 0, Qt::AlignHCenter);
	BD_MKOmini3GridLayout->addWidget(ADREdit, 1, 0);
	BD_MKOmini3GridLayout->addWidget(PADRLabel, 0, 1, Qt::AlignHCenter);
	BD_MKOmini3GridLayout->addWidget(PADREdit, 1, 1);
	BD_MKOmini3GridLayout->addWidget(CountSDLabel, 0, 2, Qt::AlignHCenter);
	BD_MKOmini3GridLayout->addWidget(CountSDEdit, 1, 2);
	BD_MKOmini3GridLayout->addWidget(SDLabel, 2, 0, 1, 3, Qt::AlignHCenter);
	BD_MKOmini3GridLayout->addWidget(SDEdit, 3, 0, 3, 3);
	BD_MKOmini3GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 4);

	BD_MKOmini4GridLayout->addWidget(OKLabel, 0, 0, Qt::AlignHCenter);
	BD_MKOmini4GridLayout->addWidget(OKEdit, 1, 0);
	BD_MKOmini3GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4,4);
	BD_MKOmini5GridLayout->addWidget(KU_SPOBULabel, 0, 0, Qt::AlignHCenter);
	BD_MKOmini5GridLayout->addWidget(KU_SPOBUEdit, 1, 0);
	BD_MKOmini5GridLayout->addWidget(KS_KPI2Label, 0, 1, Qt::AlignHCenter);
	BD_MKOmini5GridLayout->addWidget(KS_KPI2Edit, 1, 1);
	BD_MKOmini5GridLayout->addWidget(MD_CBKLabel, 0, 2, Qt::AlignHCenter);
	BD_MKOmini5GridLayout->addWidget(MD_CBKEdit, 1, 2);

	BD_MKOmini6GridLayout->addWidget(metkaLabel, 0, 0, Qt::AlignHCenter);
	BD_MKOmini6GridLayout->addWidget(metkaEdit, 1, 0);



	filter1MKOGroupBox->setLayout(BD_MKOmini1GridLayout);
	filter2MKOGroupBox->setLayout(BD_MKOmini2GridLayout);
	filter3MKOGroupBox->setLayout(BD_MKOmini3GridLayout);
	filter4MKOGroupBox->setLayout(BD_MKOmini4GridLayout);
	filter5MKOGroupBox->setLayout(BD_MKOmini5GridLayout);
	filter6MKOGroupBox->setLayout(BD_MKOmini6GridLayout);

	BD_MKOmini7GridLayout->addWidget(filter4MKOGroupBox, 0, 0);
	BD_MKOmini7GridLayout->addWidget(filter5MKOGroupBox, 1, 0);
	BD_MKOmini7GridLayout->addWidget(filter6MKOGroupBox, 2, 0);
	BD_MKOmini7GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 3, 1);

	filter7MKOGroupBox->setLayout(BD_MKOmini7GridLayout);

	h_filterMKOLayout->addWidget(filter1MKOGroupBox);
	h_filterMKOLayout->addWidget(filter2MKOGroupBox);
	h_filterMKOLayout->addWidget(filter3MKOGroupBox);
	h_filterMKOLayout->addWidget(filter7MKOGroupBox);

	h_filterMKOLayout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
	QHBoxLayout *lay_buttons = new QHBoxLayout();
	lay_buttons->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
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
	setDefaultFilters();
	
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

		if (!(ADREdit->text().isEmpty()))
			list[0].insert("addr", ADREdit->text());
		if (!(PADREdit->text().isEmpty()))
			list[0].insert("paddr", PADREdit->text());
		if (!(CountSDEdit->text().isEmpty()))
			list[0].insert("countSD", CountSDEdit->text());
		if (!(SDEdit->toPlainText().isEmpty()))
			list[0].insert("SD", SDEdit->toPlainText());//.replace(" ", "");
		if (!(OKEdit->text().isEmpty()))
			list[0].insert("OK", OKEdit->text());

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
	clearFilterWidget();
	filter_widg = new MonitorFilter(parent);
	return filter_widg;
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
