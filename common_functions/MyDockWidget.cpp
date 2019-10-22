#include "MyDockWidget.h"
#include <QBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QApplication>
#include <qclipboard.h>
#include "instruments.h"
//#include "rpc_loger.h"

MyDockWidget::MyDockWidget(const QString& title, QString ip, QString _db_name, const QStringList& _headers_list, QWidget *parent)
	: QDockWidget(title, parent), table_model(0), db_name(_db_name), headers_list(_headers_list), new_model(0), DB_ip(ip), prev_dt(0), new_slider_value(0), filter_dialog(NULL)
{
	widg = new QWidget(this);
	//connect(this, &MyDockWidget::toLog, &SRPCSignalClass::Instance(), &RPCSignalClass::rpc_toLog, Qt::DirectConnection);

	emit toLog("Создание виджетов");
	QVBoxLayout* v_layout = new QVBoxLayout(widg);
	//фильтр сюда
	mainTable = new QTableView(widg);
	table_model = new QStandardItemModel(widg);
	mainTable->setAlternatingRowColors(true); //теперь строки зеброй красит
	mainTable->setStyleSheet(instr::get_table_style());
	mainTable->horizontalHeader()->setStyleSheet("QHeaderView::section {background-color: rgb(204, 204, 204);};  ");
	mainTable->setModel(table_model);
	mainTable->setFont(instr::mainFont());
	mainTable->setEditTriggers(QAbstractItemView::NoEditTriggers); //не кликабельно
	mainTable->setAutoScroll(false);
	mainTable->setContextMenuPolicy(Qt::CustomContextMenu);
	
	createTableHeaders();
	mainTable->setSelectionBehavior(QAbstractItemView::SelectRows); // line
	vbar = new QScrollBar(widg);
	QHBoxLayout* tool_bar_lay = new QHBoxLayout(this);
	custom_widget = new QWidget();
	tool_bar_lay->addWidget(custom_widget);
	


	clear_btn = new QPushButton("Очистка");
	clear_btn->setFixedWidth(70);
	tool_bar_lay->addWidget(clear_btn);
	connect(clear_btn, &QPushButton::clicked, this, &MyDockWidget::clear_btn_clicked);
	
	filter_btn = new QPushButton("Показать фильтры");
	filter_btn->setFixedWidth(130);
	tool_bar_lay->addWidget(filter_btn);

	connect(filter_btn, &QPushButton::clicked, this, &MyDockWidget::filter_btn_clicked);

	v_layout->addLayout(tool_bar_lay);

	filter_lbl = new QLabel(widg);
	filter_lbl->setMaximumHeight(25);
	//filter_lbl->setMaximumWidth(250);
	filter_lbl->setStyleSheet("QLabel {"
                             "border-style: solid;"
                             "border-width: 1px;"
		"border-color: #ccc; " 
							 "}");
	filter_lbl->hide();
	v_layout->addWidget(filter_lbl);

	QHBoxLayout *h_layout2 = new QHBoxLayout(this);
	h_layout2->addWidget(mainTable);
	h_layout2->addWidget(vbar);
	v_layout->setMargin(11);
	v_layout->setSpacing(8);

	v_layout->addLayout(h_layout2);

	progressBar = new QProgressBar(widg);
	progressBar->setMinimum(0);
	progressBar->setMaximum(230);
	progressBar->setValue(0);
	progressLabel = new QLabel("Начало работы", widg);
	progressLabel->setMinimumWidth(250);
	QFont font = progressLabel->font();
	font.setPointSize(12);
	progressLabel->setFont(font);
	QHBoxLayout *progressbarLayout = new QHBoxLayout(this);
	progressbarLayout->addWidget(progressLabel);
	progressbarLayout->addWidget(progressBar);
	v_layout->addLayout(progressbarLayout);
	setWidget(widg);

	//	query_str.clear();
	ignor = false;
	firstInterval = true;
	//	settings_dir_path = QCoreApplication::applicationDirPath() + "/" + db_name + "DB_settings.ini";
	cur_thr = new DBReaderThread(db_name, DB_ip);
	//DB_ip = instr::GetIpFromSettings(db_name + "_bd");
	//ip_map.insert("Протокол", instr::GetIpFromSettings("protocol_bd"));
	//cur_thr->connectWithCollection(collName, ip_map["Протокол"]);
	connect(this, &MyDockWidget::updateTable, this, &MyDockWidget::showData, Qt::BlockingQueuedConnection);
	connect(cur_thr, &DBReaderThread::error, this, &MyDockWidget::error);
	connect(cur_thr, &DBReaderThread::changeProgressMsg, this, &MyDockWidget::changeProgressLabel);
	connect(cur_thr, &DBReaderThread::synchronizeFinished, this, &MyDockWidget::synchron_finished);

	connect(vbar, &QScrollBar::valueChanged, this, &MyDockWidget::slideVBarIsMoved);
	connect(vbar, &QScrollBar::sliderPressed, this, &MyDockWidget::slideVBarPressed);
	connect(vbar, &QScrollBar::sliderReleased, this, &MyDockWidget::slideVBarReleased);

	connect(mainTable->verticalScrollBar(), &QScrollBar::valueChanged, this, &MyDockWidget::slideBarIsMoved);
	connect(mainTable, SIGNAL(doubleClicked(const QModelIndex)), this, SLOT(synchronization(const QModelIndex &)));
	connect(mainTable, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(slot_menu(QPoint)));

	blockUp = 200;
	numRecordsUp = 200;
	countStrings = 200;
	cur_thr->start();
	cur_thr->waitForConnection();
	auto_num_table = 0;
	num_msg = 0;
	interval = false;
	standartFindList << QMap<QString, QVariant>();
	//	startIntervalSearch();
	emit toLog("автопрокрутка включена");
	collection();

}

void MyDockWidget::slot_menu(QPoint pos)
{

	QMenu * menu = new QMenu(this);
	QAction * editDevice = new QAction(trUtf8("Синхронизация"), this);

	connect(editDevice, SIGNAL(triggered()), this, SLOT(slotEditRecord()));     
	menu->addAction(editDevice);
	menu->popup(mainTable->viewport()->mapToGlobal(pos));

}

QString MyDockWidget::get_ip()
{
	QString tmp_ip = "";
	emit need_ip(db_name, tmp_ip);
	return tmp_ip;
}

void MyDockWidget::setDb_ip()
{
	QString tmp_ip;
	tmp_ip = get_ip();
	if (tmp_ip == DB_ip)
		return;
	DB_ip = tmp_ip;
	qDebug() << db_name << DB_ip;
	cur_thr->quit();
	QThread::sleep(1);
	cur_thr->setIp(DB_ip);
	cur_thr->start();
	cur_thr->waitForConnection();
	QThread::sleep(2);
	collection();
	QThread::sleep(1); //Без этого слипа глючит ползунок 	LastCollection();
}

void MyDockWidget::clear_btn_clicked()
{
	dataVect.clear();
	table_model->clear();
	createTableHeaders();
}

MyDockWidget::~MyDockWidget()
{

}

void MyDockWidget::error(QString msg)
{
	QMessageBox msgBox;
	msgBox.setText(msg);
	msgBox.setIcon(QMessageBox::Warning);
	msgBox.addButton(QMessageBox::Ok);
	QPixmap pix(":img/ok.png");
	msgBox.button(QMessageBox::Ok)->setIcon(pix);
	msgBox.button(QMessageBox::Ok)->setIconSize(pix.size());
	msgBox.button(QMessageBox::Ok)->setText("");
	msgBox.exec();
}

//без автопрокрутки
void MyDockWidget::startSearch()
{
	if (autofl == false)
	{
		timer_dw.stop();
		ignor_autosl = true;
		ignor = false;
		table_model->clear();
		auto_num_table = 0; //нумерация с 1, посмотреть перемещение скрола и изменение нумерации
		vbar->show();
		firstInterval = false;
		interval = false;
		cur_thr->offInterval(); //остановка запроса 
		changeProgressLabel(5, "Запрашиваю данные из БД");
		//progressLabel->setText("Запрашиваю данные из БД");
		numRecordsDown = 0;
		//numRecordsUp = 10000;
		//countStrings = 10000;
		cursorDown = false;
		createTableHeaders();
		//	ignor = false;
		blockDown = 0;
		//blockUp = 10000;
		testTime.start();
		testTime.restart();
		ignor = true;
		vbar->setValue(0);
		cur_thr->needDataBlock(blockDown, blockUp, &standartFindList, 1);
		ignor = false;
	}
	else
		startIntervalSearch();
}

//автопрокрутка
void MyDockWidget::startIntervalSearch()
{
	if (autofl == true)
	{
		emit toLog("автопрокрутка вход");
		cur_thr->offInterval();
		timer_dw.stop();
		ignor_autosl = false;
		table_model->clear();
		cur_thr->setQueryList(standartFindList);
		vbar->hide();

		//mainTable->scrollToBottom();
		//	firstInterval = true;
		numRecordsDown = 0;
		numRecordsUp = 200;
		countStrings = 200;
		cursorDown = true;

		cur_thr->needCount(&standartFindList);

		int a = getCount();	// start pos

		emit toLog(QString("размер в автопрокрутке А = %1").arg(a));

		mainTable->verticalScrollBar()->setValue(a);
		int b = 200;	// block_size

		if (a > 200)
		{
			a -= 200;
		}
		else
		{
			//		b = a;
			a = 0;
		}
		auto_num_table = a;
		firstInterval = true;

		cur_thr->needDataBlock(a, b, &standartFindList, 0);

		emit toLog(QString("start pos = %1").arg(a));
		emit toLog(QString("размер блока данных = %1").arg(b));
		//	vbar->setMaximum(getCount());
		ignor = false;
		blockDown = 0;
		blockUp = 200;
		interval = true;

		emit toLog("доходит до runInterval");

		cur_thr->runInterval(800);
		timer_dw.start(1000);

		emit toLog("автопрокрутка выход");
		createTableHeaders();
	}
	else 
		startSearch();
	
}

void MyDockWidget::createTableHeaders()
{
	if (table_model)
		table_model->setHorizontalHeaderLabels(headers_list);
	mainTable->verticalHeader()->hide();
	mainTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
	mainTable->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
	mainTable->resizeColumnsToContents();
	mainTable->resizeRowsToContents();
	//mainTable->scrollToBottom();
}

void MyDockWidget::Clickbox(int state)
{
	emit toLog("нажатие кликбокса");
	if ((state == Qt::Checked))
	{
		emit toLog("автопрокрутка нажали");
		autofl = true;
		startIntervalSearch();
		clear_btn->setVisible(true);
	}
	else
	{
		emit toLog("автопрокрутка откл");
		autofl = false;
		startSearch();
		clear_btn->setVisible(false);
	}
}

void MyDockWidget::showTable()
{
	emit toLog(QString("работаем с вектором для %1").arg(db_name));

	if ((interval) && (!firstInterval))
	{
		std::vector<QVariant> vect;

		vect = cur_thr->getIntervalDataBlock();
		emit toLog(QString("пришло в vect = %1").arg(vect.size()));
		if (vect.empty())
		{
			return;
		}
		if ((vect.size() == CommonDBInterface::INTERVAL_DATA_SIZE) || dataVect.empty())
		{
			emit toLog("vect = 200 or datavect = 0");
			dataVect.swap(vect);
			emit toLog("замена datavect");
			return;
		}
		emit toLog("вычисляем сдвиг");
		int msgs_to_pop = dataVect.size() + vect.size() - CommonDBInterface::INTERVAL_DATA_SIZE;
		std::vector<QVariant> tmp_vector;
		if (msgs_to_pop < 0)
		{
			msgs_to_pop = 0;
		}
		emit toLog(QString("temp_vector = %1").arg(tmp_vector.size()));
		emit toLog(QString("msg_to pop = %1").arg(msgs_to_pop));
		emit toLog(QString("datavect_size = %1").arg(dataVect.size()));
		emit toLog(QString("vect_size = %1").arg(vect.size()));
		std::copy(dataVect.begin() + msgs_to_pop, dataVect.end(), std::back_inserter(tmp_vector));

		std::copy(vect.begin(), vect.end(), std::back_inserter(tmp_vector));
		emit toLog(QString("размер до сложения num_msg= %1").arg(num_msg));
		//		num_msg = num_msg+msgs_to_pop;
		emit toLog(QString("размер после сложения num_msg= %1").arg(num_msg));
		emit toLog(QString("размер перед записью auto_num_table= %1").arg(auto_num_table));
		//		auto_num_table += num_msg;
		auto_num_table = (auto_num_table - dataVect.size()) + msgs_to_pop;
		emit toLog(QString("auto_num_table = %1").arg(auto_num_table));
		emit toLog(QString("temp_vector после всех добавлений = %1").arg(tmp_vector.size()));
		dataVect.swap(tmp_vector);
		emit toLog(QString("datavect_size после подмены = %1").arg(dataVect.size()));

		//if (firstInterval)
		//{
		//table_model->clear();
		//createTableHeaders();
		//	firstInterval = false;
		//}
	}
	else
	{
		firstInterval = false;
		//		dataVect.clear();
		dataVect = cur_thr->getDataBlock();
		noauto_num_table = blockDown;
		vbar->setMaximum(getCount());
		int a1 = getCount();
		int size1 = vbar->value();
		if ((size1) < (a1 - 199))
		{
			vbar->setSingleStep(200);
		}
		else
		{
			vbar->setValue(a1);

			//			blockDown = a1-45;
		}
	}
	ignor = true;
	inWork = true;
}

void MyDockWidget::showData()
{
	mainTable->setModel(new_model);
	table_model->clear();
	table_model->deleteLater();
	table_model = new_model;

	emit toLog(QString("закончили модель для %1").arg(db_name));
	endTable();
}

void MyDockWidget::endTable()
{
	progressLabel->setText("Вывожу обмены...");

	if (interval)
	{
		mainTable->scrollToBottom();
		//if (mainTable->verticalScrollBar()->value() > (mainTable->verticalScrollBar()->maximum() - 3))
		//	mainTable->scrollToBottom();
	}
	if (cursorDown)
	{
		QTimer::singleShot(1 * 1500, this, SLOT(cursorUpdate()));	//TODO fix: ну //таблица медленно рисуется и не получается сразу курсор вниз выставить
		cursorDown = false;
	}
	else
		QTimer::singleShot(1 * 1000, this, SLOT(ignorTimer()));	//немного фиксит ложные срабатывания скролла
	mainTable->resizeColumnsToContents();
	/*	if (vect.empty())
	progressLabel->setText("Запрос не выдал результатов");
	else
	progressLabel->setText("Завершено"); */
	QApplication::processEvents();
	if (!interval)
	{
		mainTable->verticalScrollBar()->setValue(new_slider_value - mainTable->verticalScrollBar()->pageStep() / 2);
		mainTable->setCurrentIndex(table_model->index(new_slider_value, 0));
	}
	progressBar->setValue(230);
	progressBar->reset();
}

void MyDockWidget::synchronization(const QModelIndex &index)
{
	//	if (QString(typeid(*this).name()).contains("ProtocolWidget"))
	QModelIndex dt_table = table_model->index(index.row(), 1); //отсчет начинается с 0 /строка, столбец по таблице
	QString dt_string = dt_table.data().toString();
	if (QString(typeid(*this).name()).contains("MonitorWidget"))
	{
		dt_string.chop(4);
	}
	qint64 dt = QDateTime::fromString(dt_string, "dd.MM.yyyy hh:mm:ss.zzz").toMSecsSinceEpoch();
	emit synchron_dt(dt);
}


void MyDockWidget::collection(bool show)
{
	//coll_list.clear();

	cur_thr->needCollectionNames();
	QThread::sleep(1);
	//std::list<std::string> coll_list = cur_thr->getCollList();
	//	QStringList qlistColls;
	qlistColls.clear();
	coll_list = cur_thr->getCollList();

	for (int i = 0; i < coll_list.size(); i++)
	{
		qlistColls.push_back(QString::fromStdString(coll_list.front()));
		coll_list.pop_front();
		coll_list.push_back("");
	}
	model = new QStringListModel(this);
	model->setStringList(QStringList{});
	model->setStringList(qlistColls);
	/*if (show)
	dlg->exec();*/
}

void MyDockWidget::slideBarIsMoved(int n)
{
	if (ignor || inWork || interval)
		return;
	delta = 43;
	int prv = mainTable->verticalScrollBar()->value();
	qDebug() << prv << mainTable->verticalScrollBar()->pageStep();

	//листаем вниз
	if ((mainTable->verticalScrollBar()->value() + mainTable->verticalScrollBar()->pageStep()) > (numRecordsUp - 5))
	{
		qDebug() << prev_dt << prv << mainTable->verticalScrollBar()->pageStep();
		prev_dt = table_model->item((prv-1) + mainTable->verticalScrollBar()->pageStep(), 1)->data(44).toLongLong();
	
		qDebug() << prev_dt<< prv << mainTable->verticalScrollBar()->pageStep();
		ignor = true;
		table_model->clear();
		createTableHeaders();
		mainTable->verticalScrollBar()->setSingleStep(1);
		blockDown += countStrings - delta;
		//				numRecordsDown = blockDown;
		//				blockUp += countStrings - delta;
		//				numRecordsUp += countStrings - delta;
		cursorDown = true;
		vbar->setValue(blockDown + 100);
		testTime.restart();
		cur_thr->needDataBlock(blockDown, countStrings, &standartFindList, 0, 0);
		//ignor = false;
		return;
	}
	//ignor = true;

	//листаем вверх
	if ((mainTable->verticalScrollBar()->value() < (numRecordsDown + 1)))
	{

		prev_dt = table_model->item(prv, 1)->data(44).toLongLong();
		//mainTable->scrollToBottom();
		ignor = true;
		if (blockDown == 0)
		{
			ignor = false;
			return;
		}
		table_model->clear();
		createTableHeaders();
		blockDown -= countStrings - delta;
		//		blockUp -= countStrings - delta;
		cursorDown = true;
		if (blockDown < delta)
		{
			blockDown = 0;
			//			blockUp = countStrings;
			cursorDown = false;
		}
		// numRecordsDown = blockDown;
		//numRecordsUp = blockUp;
		//		vbar->setValue(blockDown);
		vbar->setValue(blockDown - 100);
		testTime.restart();
		cur_thr->needDataBlock(blockDown, countStrings, &standartFindList, 0, 0);
	}
	//	ignor = false;
}

void MyDockWidget::slideVBarIsMoved(int n)
{
	QToolTip::showText(QCursor::pos(), QString::number(vbar->value()), vbar);
	if (ignor || inWork || interval)
	{
		return;
	}
	else
	{
		int a2 = getCount();
		int size = vbar->value();
		blockDown = vbar->value();
		//	blockUp = blockDown;
		ignor = true;
		table_model->clear();
		//new_model->clear();
		createTableHeaders();
		blockDown -= 150;
		if (blockDown < 0)
			blockDown = 0;
		vbar->setValue(blockDown);

		//		vbar->setValue(blockDown);

		cur_thr->needDataBlock(blockDown, countStrings, &standartFindList, 0);
	}
}

int MyDockWidget::getCount()
{
	return cur_thr->getCount();
}

void MyDockWidget::changeProgressLabel(int value, QString msg)
{
	progressBar->setValue(value);
	progressLabel->setText(msg);
	QApplication::processEvents();
}

void MyDockWidget::synchron_finished(int _count)
{
	vbar->setValue(_count + 100);
}

void MyDockWidget::synchron_query(qint64 dt)
{
	synchronizeFindList = standartFindList;
	QString tmp_dt_string = QDateTime::fromMSecsSinceEpoch(dt).toString("dd.MM.yyyy hh:mm:ss.zzz");
	synchronizeFindList[0].insert("MSK2", tmp_dt_string);
	cur_thr->synchronize(&synchronizeFindList);
}


void MyDockWidget::print_doc()
{
	QString file_f = QFileDialog::getSaveFileName(this, QString("%1 Сохранение").arg(db_name)/*tr("Сохранить")*/, QDir::currentPath(), tr("(*.html)"));
	// QFile file("print.html");

	//QTextStream stream(&file);
	//stream << strStream;

	//	QString strStream;
	QFile file(file_f);
	if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
		return;
	QTextStream out(&file);

	QModelIndexList selectedIndexes = mainTable->selectionModel()->selectedIndexes();

	int col = 0;
	int row = 0;
	int colCount;
	int rowCount;

	if (selectedIndexes.count() != 0)	// если печатаем выделенное
	{
		QModelIndex current = selectedIndexes[0];
		col = current.column();
		row = current.row();
		colCount = col;
		rowCount = row;
		// количество столбцов
		for (int i = 0; i < selectedIndexes.count(); ++i)
		{
			if (i + 1 < selectedIndexes.count())
			{
				QModelIndex next = selectedIndexes[i + 1];
				if (next.row() != current.row())
				{
					break;
				}
				colCount++;
			}
		}
		//количество строк
		for (int i = 0; i < selectedIndexes.count(); ++i)
		{
			if (i + 1 < selectedIndexes.count())
			{
				QModelIndex next = selectedIndexes[i + 1];
				if (next.row() != current.row())
				{
					rowCount++;
					current = next;
				}
			}
		}
	}
	else
	{
		colCount = mainTable->model()->columnCount();
		rowCount = mainTable->model()->rowCount();
	}

	out << "<html>\n"
		"<head>\n"
		"<meta Content=\"Text/html; charset=UTF-8\">\n"
		<< QString("<title>%1</title>\n").arg("Print")
		<< "<style>\n"
		<< "   body {\n"
		"margin: 0; \n"
		"}\n"
		<< "</style>\n"
		<< "</head>\n"
		"<body bgcolor=#ffffff link=#5000A0 margin=0>\n"
		"<table border=1 cellspacing=0 cellpadding=2 margin=0>\n";

	// headers
	out << "<thead><tr bgcolor=#f0f0f0>";
	for (int icolumn = col; icolumn <= colCount - 1; icolumn++)
		if (!mainTable->isColumnHidden(icolumn))
			out << QString("<th><font size=2>%1</font></th>").arg(mainTable->model()->headerData(icolumn, Qt::Horizontal).toString());
	out << "</tr></thead>\n";

	// data table
	for (int irow = row; irow <= rowCount - 1; irow++) {
		out << "<tr>";
		for (int icolumn = col; icolumn <= colCount - 1; icolumn++) {
			if (!mainTable->isColumnHidden(icolumn)) {
				QString data = mainTable->model()->data(mainTable->model()->index(irow, icolumn)).toString().simplified();
				out << QString("<td bkcolor=0><font size=1>%1</font></td>").arg((!data.isEmpty()) ? data : QString("&nbsp;"));
			}
		}
		out << "</tr>\n";
	}
	out << "</table>\n"
		"</body>\n"
		"</html>\n";

	file.close();
	//	QDesktopServices::openUrl(QUrl("print.html"));
	QFileInfo fileInfo(file_f);
	QString dir = QDir::currentPath();
	QUrl Url("file:///" + file_f, QUrl::TolerantMode);
	QDesktopServices::openUrl(Url);
}

void MyDockWidget::set_filter_widget(MyFilterWidget* _filter_widget)
{
	if (filter_dialog != NULL)
		delete filter_dialog;

	filter_dialog = new FilterDialog(_filter_widget);
}

void MyDockWidget::filter_btn_clicked()
{
	if (filter_dialog == NULL)
	{
		return;
	}

	if (filter_dialog->exec() == QDialog::Accepted)
	{
		standartFindList = filter_dialog->getQueryStruct();
		filter_lbl->show();
		filter_lbl->setText(filter_dialog->textFromList());
		if (autofl == true)
			startIntervalSearch();
		else
			startSearch();
	}
}

FilterDialog::FilterDialog(MyFilterWidget* _filter_widget) : QDialog(), filter_widget(_filter_widget)
{
	QVBoxLayout* main_lay = new QVBoxLayout(this);

	main_lay->addWidget(filter_widget);

	QHBoxLayout* btn_lay = new QHBoxLayout(this);

	okButton = new QPushButton(this);
	okButton->setFlat(true);
	QPixmap pix(":img/ok.png");
	okButton->setIcon(pix);
	okButton->setIconSize(QSize(30, 29));

	cancelButton = new QPushButton(this);
	cancelButton->setFlat(true);
	QPixmap pix2(":img/cancel.png");
	cancelButton->setIcon(pix2);
	cancelButton->setIconSize(QSize(30, 29));

	btn_lay->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Fixed));
	btn_lay->addWidget(okButton);
	btn_lay->addWidget(cancelButton);

	main_lay->addLayout(btn_lay);
	connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);

	connect(okButton, &QPushButton::clicked, this, &QDialog::accept);
	

}

