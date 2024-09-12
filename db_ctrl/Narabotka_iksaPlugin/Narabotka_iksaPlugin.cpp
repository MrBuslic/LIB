#include "Narabotka_iksaPlugin.h"
#include <QMessageBox>
#include <QApplication>
#include <qclipboard.h>
#include "instruments.h"
#include "rpc_loger.h"

void Narabotka_iksaWidget::updateData()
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
	MsgFromNarabotkaDB obj = qvariant_cast<MsgFromNarabotkaDB>(q_obj);
//	qint64 tmp_long = obj.dt;
//	QString tmp_time_str = QDateTime::fromMSecsSinceEpoch(tmp_long).toString("dd.MM.yyyy hh:mm:ss.zzz");
	//QStandardItem* msk_item = new QStandardItem(tmp_time_str);
//	msk_item->setData(tmp_long, 44);
//	st_list.push_back(msk_item);	//MSK
	//if (tmp_long == prev_dt)
	//if ((!prev_dt_found) && (tmp_long >= prev_dt))
	//{
//		new_slider_value = i;
	//	prev_dt_found = true;
//	}
//начало заполнения
//st_list.push_back(new QStandardItem(QDateTime::fromTime_t(obj.bv * 4).toUTC().toString("hh:mm:ss")));	//БВ BV кому нужно
st_list.push_back(new QStandardItem(QString("%1").arg(obj.Name_pr)));	//_Name_pr
st_list.push_back(new QStandardItem(QString("%1").arg(obj.Nomer_pr)));	//_Nomer_pr
st_list.push_back(new QStandardItem(QString("%1").arg(obj.used)));	//_used
QStandardItem* new_sd_item;
new_sd_item = new QStandardItem(QString("%1").arg(obj.narabotka));
QFont serifFont("Consolas", 10, QFont::Bold);
serifFont.setCapitalization(QFont::AllUppercase);
new_sd_item->setFont(serifFont);
new_sd_item->setData(obj.narabotka, 44);
st_list.push_back(new_sd_item); // _narabotka
// конец заполнения

	new_model->appendRow(st_list);
	i++;
	}
emit updateTable();
}


Narabotka_iksaWidget::Narabotka_iksaWidget(const QString& title, QString ip, QWidget* parent)
	: MyDockWidget(title, ip, "Narabotka_iksa", QStringList() <<"№" <<  "Наименование" << "Заводской номер" << "Используется" << "Наработка, мин" , parent)
{
connect(cur_thr, &DBReaderThread::finishedRead, this, &Narabotka_iksaWidget::updateData, Qt::DirectConnection);
mainTable->setContextMenuPolicy(Qt::CustomContextMenu);
connect(mainTable, SIGNAL(customContextMenuRequested(QPoint)), this, SLOT(slot_menu_Narabotka_iksa(QPoint)));
}

void Narabotka_iksaWidget::slot_menu_Narabotka_iksa(QPoint pos)
{
}

void Narabotka_iksaWidget::info_dlg()
{
}

void Narabotka_iksaWidget::dlg_Narabotka_iksa(QString adr, QString padr, QString SD, QString countSD, QString whoIs)
{
}

void Narabotka_iksaWidget::Any_dlg(QString SD)
{
}

Narabotka_iksaFilter::Narabotka_iksaFilter(QWidget *parent):MyFilterWidget(parent)
{
	QVBoxLayout *v_layout = new QVBoxLayout(this);
	v_layout->setMargin(11);
	v_layout->setSpacing(8);
}

void Image::form_image(QList<QList<unsigned char> >& data)
{
}

void Image::paintEvent(QPaintEvent *)
{
}

QList<QMap<QString, QVariant> > Narabotka_iksaFilter::getQueryStruct()
{
	list.clear();
	return list;
}

void Narabotka_iksaFilter::setDefaultFilters()
{
}

void Narabotka_iksaFilter::setAllFilters()
{
}

QString Narabotka_iksaFilter::textFromList()
{
	QString formStr = "";
	return formStr;
}

MyFilterWidget* Narabotka_iksaPlugin::getFilterWidget(QWidget *parent)
{
	return new Narabotka_iksaFilter(parent);
}

MyDockWidget* Narabotka_iksaPlugin::getDockWidget(const QString& title, QString ip, QWidget* parent)
{
	clearDockWidget(title);
	dock_widg = new Narabotka_iksaWidget(title, ip, parent);
	return dock_widg;
}

void Narabotka_iksaPlugin::clearFilterWidget()
{
if (filter_widg == NULL)
  delete filter_widg;
}

void Narabotka_iksaPlugin::clearDockWidget(const QString& title)
{
if (dock_widg == NULL)
  delete dock_widg;
}
