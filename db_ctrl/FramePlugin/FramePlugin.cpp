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


FrameWidget::FrameWidget(const QString& title, QString ip, QWidget* parent)
	: MyDockWidget(title, ip, "Frame", QStringList() << "№" << "MSK" << "БВ"
		<< "Метка" << "Папка" << "Номер\nИК" << "Режим" << "КФК\nЧБН" << "МД\nЦБК" << "Квитанции"
		<< "ККС" << "ДТК" << "КС" << "q10", parent)
{
	connect(cur_thr, &DBReaderThread::finishedRead, this, &FrameWidget::updateData, Qt::DirectConnection);
	QGridLayout * filter_hl = new QGridLayout();
	QPushButton *translateToQ10Button = new QPushButton("Преобразовать в q10", this);
	QPushButton *IKViewButton = new QPushButton("Просмотр данных ИК", this);
	translateToQ10Button->setFixedWidth(200);
	IKViewButton->setFixedWidth(200);
	connect(translateToQ10Button, &QPushButton::clicked, this, &FrameWidget::Q10View);
	connect(IKViewButton, &QPushButton::clicked, this, &FrameWidget::IKView);
	IKbutton_gb = new QGroupBox(custom_widget);

	
	filter_hl->addWidget(translateToQ10Button, 0, 0);
	filter_hl->addWidget(IKViewButton, 0, 1);
	IKbutton_gb->setLayout(filter_hl);
	QGridLayout * buttonIK_widg = new QGridLayout(custom_widget);
	buttonIK_widg->addWidget(IKbutton_gb);
}



FrameFilter::FrameFilter(QWidget *parent) :MyFilterWidget(parent)
{
	QVBoxLayout *v_layout = new QVBoxLayout(this);

	MSKLabel = new QLabel("MSK", this);
	MSK1Edit = new QLineEdit(this);
	MSK1Edit->setMinimumHeight(25);
	MSK1Edit->setMaximumWidth(135);
	MSK1Edit->setInputMask("99.99.9999 99:99:99.999");

	MSK2Edit = new QLineEdit(this);
	MSK2Edit->setMaximumHeight(25);
	MSK2Edit->setMaximumWidth(135);
	MSK2Edit->setInputMask("99.99.9999 99:99:99.999");

	BTLabel = new QLabel("БВ", this);
	BT1Edit = new QLineEdit(this);
	BT1Edit->setMaximumHeight(25);
	BT1Edit->setMaximumWidth(135);
	BT1Edit->setInputMask("99:99:99");

	BT2Edit = new QLineEdit(this);
	BT2Edit->setMaximumHeight(25);
	BT2Edit->setMaximumWidth(135);
	BT2Edit->setInputMask("99:99:99");

	nomerIKLabel = new QLabel("Номер ИК", this);
	nStartFrameEdit = new QLineEdit(this);
	nStartFrameEdit->setMinimumHeight(25);
	nStartFrameEdit->setMaximumWidth(135);

	nEndFrameEdit = new QLineEdit(this);
	nEndFrameEdit->setMinimumHeight(25);
	nEndFrameEdit->setMaximumWidth(135);

	modeGroupBox = new QGroupBox("Формат ИК", this);

	FormatIK15 = new QPushButton("ИК-15", this);
	FormatIK15->setStyleSheet("background-color: rgb(149, 188, 242);");
	FormatIK8 = new QPushButton("ИК-8", this);
	FormatIK8->setStyleSheet("background-color: rgb(149, 188, 242);");
	FormatIKWTF8 = new QPushButton("ВТФ-8", this);
	FormatIKWTF8->setStyleSheet("background-color: rgb(149, 188, 242);");

	modeLayout = new QHBoxLayout();

	//filePathLabel = new QLabel("Путь", this);
	//filePathEdit = new QLineEdit(this);
	//filePathEdit->setMinimumHeight(25);
	//filePathEdit->setMinimumWidth(500);
	////informationEdit->setMaximumWidth(100);

	MD_CBK_Label = new QLabel("МД ЦБК", this);
	MD_CBK_ComboBox = new QComboBox(this);
	MD_CBK_ComboBox->setMinimumHeight(25);
	MD_CBK_ComboBox->setMaximumWidth(60);
	QStringList MD_CBK_list;
	MD_CBK_list << "Все";
	for (int i = 1; i <= 40; ++i)
	{
		MD_CBK_list << QString("М%1").arg(QString::number(i));
	}
	MD_CBK_ComboBox->addItems(MD_CBK_list);

	DTK_Label = new QLabel("ДТК", this);
	DTK_ComboBox = new QComboBox(this);
	DTK_ComboBox->setMinimumHeight(25);
	DTK_ComboBox->setMaximumWidth(90);
	QStringList DTK_list;
	DTK_list << "Все" << "НОРМА" << "НЕНОРМА";
	DTK_ComboBox->addItems(DTK_list);

	Kvitancii_Label = new QLabel("Квитанции", this);
	Kvitancii_ComboBox = new QComboBox(this);
	Kvitancii_ComboBox->setMinimumHeight(25);
	Kvitancii_ComboBox->setMaximumWidth(100);
	QStringList Kvitancii_list;
	Kvitancii_list << "Все" << "ДА КПИ" << "НЕТ КПИ" << "ДА СЧЗК" << "НЕТ СЧЗК";
	Kvitancii_ComboBox->addItems(Kvitancii_list);

	KFKlabel = new QLabel("КФК", this);
	KFKEdit1 = new QLineEdit(this);
	KFKEdit1->setMinimumHeight(25);
	KFKEdit1->setMaximumWidth(135);
	KFKEdit2 = new QLineEdit(this);
	KFKEdit2->setMinimumHeight(25);
	KFKEdit2->setMaximumWidth(135);
	mdLayout = new QGridLayout();

	connect(FormatIK15, &QPushButton::clicked, this, &FrameFilter::setFormatIKButton);
	connect(FormatIK8, &QPushButton::clicked, this, &FrameFilter::setFormatIKButton);
	connect(FormatIKWTF8, &QPushButton::clicked, this, &FrameFilter::setFormatIKButton);

	//translateToQ10Button = new QPushButton("Преобразовать в q10",this);
	//translateToQ10Button->setFlat(true);
	//QPixmap pix4(":img/TranslateToQ10.png");
	//translateToQ10Button->setIcon(pix4);
	//translateToQ10Button->setIconSize(pix4.size());
	//translateToQ10Button->hide();

	//IKViewButton = new QPushButton("Просмотр данных ИК", this);
	//IKViewButton->setFlat(true);


	//findButton = new QPushButton("Поиск", this);
	//findButton->setShortcut(Qt::Key_F5);
	//findButton->setFlat(true);
	//QPixmap pix2(":img/Find.png");
	//findButton->setIcon(pix2);
	//findButton->setIconSize(QSize(124, 141));


	//h_layout->addWidget(stackWidget);
	//h_layout->addSpacing(550);
	//h_layout->addWidget(findButton);
	h_filterIKLayout = new QHBoxLayout(this);
	BD_IKmini1GridLayout = new QGridLayout;
	BD_IKmini2GridLayout = new QGridLayout;
	filter1IkGroupBox = new QGroupBox();
	filter2IkGroupBox = new QGroupBox();
	//h_layout->addLayout(v2_layout);

	//BD_IK_button->setEnabled(false);
	//BD_AIK_button->setEnabled(true);
	//BD_TM_MCA_button->setEnabled(true);
	//BD_MKO_button->setEnabled(true);
	//table_model->set_db("IK");
	//table_model->set_db("Frame");
	/*if (cur_thr)
	{
		disconnect(cur_thr, &DBReaderThread::finishedRead, this, &DBView::showData);
		disconnect(cur_thr, &DBReaderThread::error, this, &DBView::error);
		disconnect(cur_thr, &DBReaderThread::changeProgressMsg, this, &DBView::changeProgressLabel);
	}

	cur_thr = thr_map["Frame"];

	connect(cur_thr, &DBReaderThread::finishedRead, this, &DBView::showData);
	connect(cur_thr, &DBReaderThread::error, this, &DBView::error);
	connect(cur_thr, &DBReaderThread::changeProgressMsg, this, &DBView::changeProgressLabel);*/

	//uncheckedMenuDB();
	//settingsMenuIK->menuAction()->setVisible(true);
	this->setMaximumHeight(1000);
	//BD_IK_button->setStyleSheet("background-color: rgb(149, 188, 242)");

	//   stackWidget->setCurrentWidget(this); переключатель виджетов, гнадо ли?

	/*table_model->clear();
	createTableHeaders();*/

	/*translateToQ10Button->show();
	IKViewButton->show();*/

	if (h_filterIKLayout->count() != 0)
		h_filterIKLayout->removeItem(h_filterIKLayout->takeAt(3));	// Удаляю SpaceItem, что бы лайаут не уезжал

	BD_IKmini1GridLayout->addWidget(MSKLabel, 0, 0, 1, 2, Qt::AlignHCenter);
	BD_IKmini1GridLayout->addWidget(MSK1Edit, 1, 0);
	BD_IKmini1GridLayout->addWidget(MSK2Edit, 1, 1);
	BD_IKmini1GridLayout->addWidget(BTLabel, 2, 0, 1, 2, Qt::AlignHCenter);
	BD_IKmini1GridLayout->addWidget(BT1Edit, 3, 0);
	BD_IKmini1GridLayout->addWidget(BT2Edit, 3, 1);
	BD_IKmini1GridLayout->addWidget(nomerIKLabel, 4, 0, 1, 2, Qt::AlignHCenter);
	BD_IKmini1GridLayout->addWidget(nStartFrameEdit, 5, 0);
	BD_IKmini1GridLayout->addWidget(nEndFrameEdit, 5, 1);

	BD_IKmini1GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 6);


	modeLayout->addWidget(FormatIK15);
	modeLayout->addWidget(FormatIK8);
	modeLayout->addWidget(FormatIKWTF8);
	modeGroupBox->setLayout(modeLayout);
	BD_IKmini2GridLayout->addWidget(modeGroupBox, 0, 0, 1, 2, Qt::AlignCenter);

	//BD_IKmini1GridLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Expanding), 4, 6);
	mdLayout->addWidget(MD_CBK_Label, 0, 0, Qt::AlignCenter);
	mdLayout->addWidget(DTK_Label, 0, 1, Qt::AlignCenter);
	mdLayout->addWidget(Kvitancii_Label, 0, 2, Qt::AlignCenter);
	mdLayout->addWidget(MD_CBK_ComboBox, 1, 0);
	mdLayout->addWidget(DTK_ComboBox, 1, 1);
	mdLayout->addWidget(Kvitancii_ComboBox, 1, 2);
	BD_IKmini2GridLayout->addLayout(mdLayout, 1, 0, 1, 2, Qt::AlignCenter);

	BD_IKmini2GridLayout->addWidget(KFKlabel, 2, 0, 1, 2, Qt::AlignCenter);
	BD_IKmini2GridLayout->addWidget(KFKEdit1, 3, 0);
    BD_IKmini2GridLayout->addWidget(KFKEdit2, 3, 1);



	filter1IkGroupBox->setLayout(BD_IKmini1GridLayout);
	filter2IkGroupBox->setLayout(BD_IKmini2GridLayout);

	h_filterIKLayout->addWidget(filter1IkGroupBox);
	h_filterIKLayout->addWidget(filter2IkGroupBox);

	//h_filterIKLayout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
	v_layout->setMargin(11);
	v_layout->setSpacing(8);
	v_layout->addLayout(h_filterIKLayout);
	//v_layout->addLayout(BD_IKmini2GridLayout);
	

	// connect(findButton, &QPushButton::clicked, &MyDockWidget::startSearch); //подключение к обновлен таблицы
	 connect(MSK1Edit, &QLineEdit::textChanged, this, &FrameFilter::MSKTextCheck);
	 connect(MSK2Edit, &QLineEdit::textChanged, this, &FrameFilter::MSKTextCheck);
	 connect(BT1Edit, &QLineEdit::textChanged, this, &FrameFilter::MSKTextCheck);
	 connect(BT2Edit, &QLineEdit::textChanged, this, &FrameFilter::MSKTextCheck);
	 // connect(IKViewButton, &QPushButton::clicked, this, &FrameFilter::IKView);
	// connect(translateToQ10Button, &QPushButton::clicked, this, &FrameFilter::Q10View);
	//mainTable->resizeColumnsToContents();

}
Image::Image() : Qim(100, 100, QImage::Format_RGB32) {}


void FrameWidget::IKView()
{
	QModelIndexList selectedIndexes = mainTable->selectionModel()->selectedIndexes();
	//QString file_name = QString("%1//%2").arg(remote_frame_path).arg(table_model->index(selectedIndexes[0].row(), 14).data().toString());
	QString file_name = table_model->index(selectedIndexes[0].row(), 14).data().toString();
	QString mode = table_model->index(selectedIndexes[0].row(), 6).data().toString();

	QFile file(file_name);
	if (!file.open(QIODevice::ReadOnly))
	{
		return;
	}

	if (((file.size() == 0x2500) && (mode != "ВТФ"))
		|| ((file.size() == 0x72A700) && (mode != "ПИ15"))
		|| ((file.size() == 0x0EE8) && (mode != "ПИ8")))
	{
		return;
	}


	QList<int> mode_params = FrameParams().getParams().value(mode, QList<int>());
	int str_count = mode_params[0];
	int byte_in_str = mode_params[1];

	QDataStream ik_stream(&file);

	QList<QList< unsigned char> > tmp_data;
	unsigned char tmp;
	tmp_data.reserve(str_count);

	for (int i = 0; i < str_count; i++)
	{
		QList< unsigned char> tmp_string;
		tmp_string.reserve(byte_in_str);
		for (int j = 0; j < byte_in_str; j++)
		{
			ik_stream >> tmp;
			tmp_string << tmp;
		}
		tmp_data << tmp_string;
	}



	dlg = new QDialog(this, Qt::WindowSystemMenuHint);
	QPushButton *okBut = new QPushButton(dlg);
	okBut->setFlat(true);
	QPixmap pix(":img/ok.png");
	okBut->setIcon(pix);
	okBut->setIconSize(QSize(30, 29));
	connect(okBut, &QPushButton::clicked, dlg, &QDialog::deleteLater);
	QVBoxLayout *v_lay = new QVBoxLayout(dlg);
	Image* ik_widg = new Image;
	ik_widg->form_image(tmp_data);
	v_lay->addWidget(ik_widg);

	v_lay->addWidget(okBut, 0, Qt::AlignRight);
	dlg->setMaximumHeight(1024);
	dlg->setWindowTitle("Просмотр данных ИК");

	dlg->show();
}

void Image::form_image(QList<QList<unsigned char> >& data)
{

	int str_count = data.count();
	int byte_in_str = data[0].count();

	if (str_count > 1000)
	{
		int pix_map = str_count / 1000;
		int new_str_count = str_count / pix_map;
		if (str_count % pix_map)
			new_str_count++;

		int new_byte_in_str = byte_in_str / pix_map;
		if (byte_in_str % pix_map)
			new_byte_in_str++;


		Qim = QImage(new_byte_in_str, new_str_count, QImage::Format_RGB32);


		rows = new_str_count;
		cols = new_byte_in_str;

		int tmp_sum = 0;
		int tmp_count = 0;
		for (int i = 0; i < new_str_count; i++)
		{
			for (int j = 0; j < new_byte_in_str; j++)
			{
				tmp_sum = 0;
				tmp_count = 0;
				for (int k = 0; k < pix_map; k++)
				{
					for (int l = 0; l < pix_map; l++)
					{
						int tmp_i = i*pix_map + k;
						int tmp_j = j*pix_map + l;
						if ((tmp_i < str_count) && (tmp_j < byte_in_str))
						{
							tmp_sum += data[tmp_i][tmp_j];
							tmp_count++;
						}
					}
				}

				Qim.setPixel(j, i, qRgb(tmp_sum / tmp_count, tmp_sum / tmp_count, tmp_sum / tmp_count));
			}
		}

	}
	else
	{
		Qim = QImage(byte_in_str, str_count, QImage::Format_RGB32);

		rows = str_count;
		cols = byte_in_str;

		for (int i = 0; i < str_count; i++)
		{
			for (int j = 0; j < byte_in_str; j++)
			{
				unsigned char tmp_char = data[i][j];
				Qim.setPixel(j, i, qRgb(tmp_char, tmp_char, tmp_char));
			}
		}
	}

	Qim = Qim.scaled(1900, 1000, Qt::IgnoreAspectRatio, Qt::FastTransformation);

	setFixedSize(1900, 1000);
}

void Image::paintEvent(QPaintEvent *)
{
	QPainter painter(this);
	painter.save();
	painter.drawImage(QRect(0, 0, 1900, 1000), Qim);
	painter.restore();
}


QList<QMap<QString, QVariant> > FrameFilter::getQueryStruct()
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
	if (!(nStartFrameEdit->text().isEmpty()))
		list[0].insert("startFrame", nStartFrameEdit->text());
	if (!(nEndFrameEdit->text().isEmpty()))
		list[0].insert("endFrame", nEndFrameEdit->text());


	list[0].insert("pi15", (FormatIK15->styleSheet() != ""));
	list[0].insert("pi8", (FormatIK8->styleSheet() != ""));
	list[0].insert("vtf", (FormatIKWTF8->styleSheet() != ""));

	if (MD_CBK_ComboBox->currentText() != "Все")
		list[0].insert("mdcbk", MD_CBK_ComboBox->currentText());
	return list;
}

void FrameFilter::setFormatIKButton()
{
	QObject *obj = QObject::sender();


	if (obj == FormatIK15)
	{
		if (FormatIK15->styleSheet() == "")
			FormatIK15->setStyleSheet("background-color: rgb(149, 188, 242);");
		else
			FormatIK15->setStyleSheet("");
	}
	if (obj == FormatIK8)
	{
		if (FormatIK8->styleSheet() == "")
			FormatIK8->setStyleSheet("background-color: rgb(149, 188, 242);");
		else
			FormatIK8->setStyleSheet("");
	}
	if (obj == FormatIKWTF8)
	{
		if (FormatIKWTF8->styleSheet() == "")
			FormatIKWTF8->setStyleSheet("background-color: rgb(149, 188, 242);");
		else
			FormatIKWTF8->setStyleSheet("");
	}


}


void FrameWidget::Q10View()
{
	QModelIndexList selectedIndexes = mainTable->selectionModel()->selectedIndexes();
	//QString file_name = QString("%1//%2").arg(remote_frame_path).arg(table_model->index(selectedIndexes[0].row(), 14).data().toString());
	QString file_name = QString("\"%1\"").arg(table_model->index(selectedIndexes[0].row(), 14).data().toString());

	QProcess::startDetached("film_viewer " + file_name);

}


void FrameFilter::MSKTextCheck(QString str)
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

void FrameFilter::setDefaultFilters()
{

}


void FrameFilter::setAllFilters()
{
}

QString FrameFilter::textFromList()
{
	QString formStr;
	QString formatIK;
	formStr = "Фильтры: ";
	formatIK = "Формат: ";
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
	if (list.at(0).contains("startFrame"))
		formStr += "Номер ИК1:" + list.at(0)["startFrame"].toString() + "; ";
	if (list.at(0).contains("endFrame"))
		formStr += "Номер ИК2:" + list.at(0)["endFrame"].toString() + "; ";
	if ((list.at(0).contains("pi15")) && (list.at(0)["pi15"].toString() == "true"))
		formatIK += "ПИ15; ";
	if ((list.at(0).contains("pi8")) && (list.at(0)["pi8"].toString() == "true"))
		formatIK += "ПИ8; ";
	if ((list.at(0).contains("vtf")) && (list.at(0)["vtf"].toString() == "true"))
		formatIK += "ВТФ; ";
	if (formatIK != "Формат: ")
	    formStr += formatIK;
	if (list.at(0).contains("mdcbk"))
		formStr += "МД ЦБК:" + list.at(0)["mdcbk"].toString() + "; ";
	/*if (list.at(0).contains("countSD"))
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
		formStr += "КС КПИ2:" + list.at(0)["KS_KPI2"].toString() + "; ";*/

	return formStr;
}



MyFilterWidget* FramePlugin::getFilterWidget(QWidget *parent)
{
	
	clearFilterWidget();
	filter_widg = new FrameFilter(parent);
	return filter_widg;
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


