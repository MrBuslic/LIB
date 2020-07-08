#include "TMPlugin.h"
#include <QMessageBox>
#include <QApplication>
#include <qclipboard.h>
#include "instruments.h"
#include "rpc_loger.h"


void TMWidget::updateData()
{
	emit toLog(QString("пришли в модель для %1").arg(db_name));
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
			st_list.push_back(new QStandardItem(QString::number(++noauto_num_table)));	// №
		}
		else
			st_list.push_back(new QStandardItem(QString::number(++auto_num_table))); // № при автопрокрутке

		MsgFromTMDB obj = qvariant_cast<MsgFromTMDB>(q_obj);
		qint64 tmp_long = obj.dt;
		QString tmp_time_str = QDateTime::fromMSecsSinceEpoch(tmp_long).toString("dd.MM.yyyy hh:mm:ss.zzz");
		QStandardItem* msk_item = new QStandardItem(tmp_time_str);
		msk_item->setData(tmp_long, 44);
		st_list.push_back(msk_item);	//MSK
		if ((!prev_dt_found) && (tmp_long >= prev_dt))
		{
			new_slider_value = i;
			prev_dt_found = true;
		}
	
		st_list.push_back(new QStandardItem(QString("%1").arg(obj.tm_code)));  //код сигнала
		st_list.push_back(new QStandardItem(instr::variantToString(obj.value))); // значение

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



void TMWidget::slot_menu_prot(QPoint pos)
{

	menu = new QMenu(this);
	synch_prot = new QAction(trUtf8("Синхронизация"), this);
	connect(synch_prot, SIGNAL(triggered()), this, SLOT(synchronization()));
	
	menu->addAction(synch_prot);
	menu->popup(mainTable->viewport()->mapToGlobal(pos));
}



TMFilter::TMFilter(QWidget *parent) :MyFilterWidget(parent)
{
	settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "DB_settings.ini";
	QVBoxLayout *v_layout = new QVBoxLayout(this);
	//setFixedSize(100, 100);
	setMinimumWidth(400);
	MSKLabel = new QLabel("MSK", this);
	MSK1Edit = new QLineEdit(this);
	MSK1Edit->setMinimumHeight(25);
	MSK1Edit->setMaximumWidth(135);
	MSK1Edit->setInputMask("99.99.9999 99:99:99.999");

	MSK2Edit = new QLineEdit(this);
	MSK2Edit->setMaximumHeight(25);
	MSK2Edit->setMaximumWidth(135);
	MSK2Edit->setInputMask("99.99.9999 99:99:99.999");

	/*BTLabel = new QLabel("БВ", this);
	BT1Edit = new QLineEdit(this);
	BT1Edit->setMaximumHeight(25);
	BT1Edit->setMaximumWidth(135);
	BT1Edit->setInputMask("99:99:99");

	BT2Edit = new QLineEdit(this);
	BT2Edit->setMaximumHeight(25);
	BT2Edit->setMaximumWidth(135);
	BT2Edit->setInputMask("99:99:99");*/

	code_Label = new QLabel("Код сигнала", this);
	code_Edit = new QLineEdit(this);
	code_Edit->setMaximumHeight(25);
	code_Edit->setMaximumWidth(155);

	code_Edit_2 = new QLineEdit(this);
	code_Edit_2->setMaximumHeight(25);
	code_Edit_2->setMaximumWidth(155);

	loadFilter_btn = new QPushButton("Загрузить фильтры", this);
	saveFilter_btn = new QPushButton("Сохранить фильтры ", this);
	cleanFilter_btn = new QPushButton("Очистить фильтры", this);

	text_gridLayout = new QGridLayout;
	text_gridLayout->addWidget(code_Label, 0, 0, 1, 2, Qt::AlignHCenter);
	text_gridLayout->addWidget(code_Edit, 1, 0);
	text_gridLayout->addWidget(code_Edit_2, 1, 1);
	text_gridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding),1,1);
	BD_ProtocolGridLayout = new QGridLayout;
	filterProtocolGroupBox = new QGroupBox();
	h_filterProtocolLayout = new QHBoxLayout(this);
	h2_filterProtocolLayout = new QHBoxLayout(this);
	BD_ProtocolGridLayout->addWidget(MSKLabel,0,0,1,2,Qt::AlignHCenter);
	BD_ProtocolGridLayout->addWidget(MSK1Edit, 1, 0);
	BD_ProtocolGridLayout->addWidget(MSK2Edit, 1, 1);
	//BD_ProtocolGridLayout->addWidget(BTLabel, 2, 0, 1, 2, Qt::AlignHCenter);
	//BD_ProtocolGridLayout->addWidget(BT1Edit, 3, 0);
	//BD_ProtocolGridLayout->addWidget(BT2Edit, 3, 1);
	BD_ProtocolGridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 4);
	All_GridLayout = new QGridLayout;
	All_GridLayout->addLayout(BD_ProtocolGridLayout,0,0,1,2,Qt::AlignCenter);


	filterProtocolGroupBox->setLayout(All_GridLayout);
	filter_textProtocolGroupBox = new QGroupBox();
	filter_textProtocolGroupBox->setLayout(text_gridLayout);
	h_filterProtocolLayout->addWidget(filterProtocolGroupBox);
	h_filterProtocolLayout->addWidget(filter_textProtocolGroupBox);
	//h_filterProtocolLayout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
	QHBoxLayout *lay_buttons = new QHBoxLayout();
	lay_buttons->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
	lay_buttons->addWidget(saveFilter_btn);
	lay_buttons->addWidget(loadFilter_btn);
	lay_buttons->addWidget(cleanFilter_btn);


	v_layout->setMargin(1);
	v_layout->setSpacing(1);
	v_layout->addLayout(h_filterProtocolLayout);
	v_layout->addLayout(lay_buttons);

	connect(MSK1Edit, &QLineEdit::textChanged, this, &TMFilter::MSKTextCheck);
	connect(MSK2Edit, &QLineEdit::textChanged, this, &TMFilter::MSKTextCheck);
	connect(cleanFilter_btn, &QPushButton::clicked, this, &TMFilter::CleanFilters);
	connect(loadFilter_btn, &QPushButton::clicked, this, &TMFilter::LoadFilters);
	connect(saveFilter_btn, &QPushButton::clicked, this, &TMFilter::SaveFilters);


}

void TMFilter::CleanFilters() {
	settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "clear_settings.ini";
	QSettings *settings = new QSettings(settings_dir_path, QSettings::IniFormat, this);
	settings->beginGroup("StandartSettigs");
	MSK1Edit->setText(settings->value("MSK1Edit", "").toString());
	MSK2Edit->setText(settings->value("MSK2Edit", "").toString());
	settings->endGroup();
	settings->beginGroup("AllSettigs");
	code_Edit->setText(settings->value("code_Edit", "").toString());
	code_Edit_2->setText(settings->value("code_Edit_2", "").toString());
	settings->endGroup();
}
void TMFilter::LoadFilters() {
	settings_dir_path = QFileDialog::getOpenFileName(this, "Открыть набор фильтров",
		settings_dir_path, "DB_settings(*.ini)");
	if (settings_dir_path.isEmpty())
		settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "DB_settings.ini";
	QSettings *settings = new QSettings(settings_dir_path, QSettings::IniFormat, this);
	settings->beginGroup("StandartSettigs");
	MSK1Edit->setText(settings->value("MSK1Edit", "").toString());
	MSK2Edit->setText(settings->value("MSK2Edit", "").toString());
	settings->endGroup();
	settings->beginGroup("AllSettigs");
	code_Edit->setText(settings->value("code_Edit", "").toString());
	code_Edit_2->setText(settings->value("code_Edit_2", "").toString());
	settings->endGroup();
}
void TMFilter::SaveFilters() {
	settings_dir_path = QFileDialog::getSaveFileName(this, "Сохранить набор фильтров",
		settings_dir_path, "DB_settings(*.ini)");
	if (settings_dir_path.isEmpty())
		settings_dir_path = QCoreApplication::applicationDirPath() + "/" + "DB_settings.ini";
	QSettings *settings = new QSettings(settings_dir_path, QSettings::IniFormat, this);
	settings->remove("");
	settings->beginGroup("StandartSettigs");
	settings->setValue("MSK1Edit", MSK1Edit->text());
	settings->setValue("MSK2Edit", MSK2Edit->text());
	settings->endGroup();
	settings->beginGroup("AllSettigs");
	settings->setValue("code_Edit", MSK1Edit->text());
	settings->setValue("code_Edit_2", MSK2Edit->text());
	settings->endGroup();
	//settings->setValue("Forms/countForms", formValueList.size() - 1);
	settings->sync();
}
QList<QMap<QString, QVariant> > TMFilter::getQueryStruct()
{
	list.clear();
	QMap<QString, QVariant> tmp_query;
	list.append(tmp_query);
	if (MSK1Edit->text() != ".. ::.")
		list[0].insert("MSK1", MSK1Edit->text());
	if (MSK2Edit->text() != ".. ::.")
		list[0].insert("MSK2", MSK2Edit->text());
	if (!(code_Edit->text().isEmpty()))
		list[0].insert("signalTM1", code_Edit->text());
	if (!(code_Edit->text().isEmpty()))
		list[0].insert("signalTM2", code_Edit_2->text());
	/*if (!(ADREdit->text().isEmpty()))
		list[0].insert("addr", ADREdit->text());
	
	if (!(MSGEdit->toPlainText().isEmpty()))
		list[0].insert("MSG", MSGEdit->toPlainText());*/

	return list;
}

QString TMFilter::textFromList()
{
	QString formStr;
	formStr = "Фильтры: ";
	if (list.at(0).contains("MSK1"))
		formStr += "MSK1:" + list.at(0)["MSK1"].toString() + "; ";
	if (list.at(0).contains("MSK2"))
		formStr += "MSK2:" + list.at(0)["MSK2"].toString() + "; ";
	if (list.at(0).contains("signalTM1"))
		formStr += "signalTM1:" + list.at(0)["signalTM1"].toString() + "; ";
	if (list.at(0).contains("signalTM2"))
		formStr += "signalTM2:" + list.at(0)["signalTM2"].toString() + "; ";
	/*if (list.at(0).contains("BT1"))
		formStr += "БВ1:" + list.at(0)["BT1"].toString() + "; ";
	if (list.at(0).contains("BT2"))
		formStr += "БВ2:" + list.at(0)["BT2"].toString() + "; ";*/
	return formStr;
}




void TMFilter::MSKTextCheck(QString str)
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


void TMFilter::setDefaultFilters()
{
	MSK1Edit->show();
	MSK2Edit->show();	
	MSKLabel->show();

	code_Edit->show();
	code_Label->show();
}


void TMFilter::setAllFilters()
{
}
MyFilterWidget* TMPlugin::getFilterWidget(QWidget *parent)
{
	return new TMFilter(parent);;
}


MyDockWidget* TMPlugin::getDockWidget(const QString& title, QString ip, QWidget* parent)
{
	clearDockWidget(title);

	QStringList db_list = title.split(" ");

	TMWidget* dock_widg = new TMWidget(db_list[1], title, ip, parent);
	dock_widgets.insert(title, dock_widg);
	return dock_widg;
}


void TMPlugin::clearFilterWidget()
{
	if (filter_widg == NULL)
		delete filter_widg;
}

void TMPlugin::clearDockWidget(const QString& title)
{
	QMap<QString, TMWidget*>::iterator itr = dock_widgets.find(title);
	if (itr != dock_widgets.end())
		delete *itr;
}


TMPlugin::~TMPlugin()
{
	clearFilterWidget();
	foreach(const auto& pl, dock_widgets.keys())
		clearDockWidget(pl);
}