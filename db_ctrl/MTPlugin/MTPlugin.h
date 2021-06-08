#ifndef MTPLUGIN_H
#define MTPLUGIN_H

//#include <QDockWidget>
#include <QPainter>
#include <qprocess.h>
#include "MyDockWidget.h"
//#include "../AT_converter/ATSettings.hpp"
#include "DBPluginInterface.hpp"
//#include "XMLReader.h"
//#include"../AT_converter/cbk_inf_descriptor.h"

enum COLS
{
	NUMBER = 0,
	MSK = 1,
	TP_FRM = 2,
	NUMBER_RAD = 3,
	NUMBER_REPEATS = 4,
	INVERSION = 5,
	MODIFICATION_CODE = 6,
	MODE = 7,
	NUMBER_LB = 8,
	NUMBER_PACKET = 9,
	UNK = 10,
	DATA = 11
};



class Image : public QWidget
{
	Q_OBJECT
public:
	Image();
	void form_image(QList<QList<unsigned char> >& data);
private:
	QImage Qim;
	int rows;
	int cols;
protected:
	void paintEvent(QPaintEvent *);
};

class MTWidget : public MyDockWidget
{
	Q_OBJECT
public:
	MTWidget(const QString& title, QString ip, QWidget* parent = 0);
		/*: MyDockWidget(title, ip, "AT", QStringList() << "№" << "MSK" << "БВ"
			<< "Метка" << "Папка" << "Номер\nИК" << "Режим" << "КФК\nЧБН" << "МД\nЦБК" << "Квитанции"
			<< "ККС" << "ДТК" << "КС" << "q10", parent)
	{
		connect(cur_thr, &DBReaderThread::finishedRead, this, &ATWidget::updateData, Qt::DirectConnection);
	}*/
private:
	QAction * synch_MT;
//	QAction * translateToQ10Button;
	//QAction * IKViewButton;
	//QAction * analysisButton;
	//QMenu * menu;
	//QDialog *info_dlg_md;
//	QString checkOkState(OK ok, QString SD, QList<OK> okList, int &color, bool MDCBK, bool ifState = false);
	void Any_dlg(QString SD);

	///-- Обработчик кадра;
//	ProcessATInf pfi;
	///-- Кадровые настройки;
//	ATParams::ATParmsMap fpm;
	QString remote_MT_path;
public:
	virtual void updateData() override;
public slots:
	//void Q10View();
	//void IKView();
	virtual void slot_menu_MT(QPoint pos);
	void dlg_MT(QString adr, QString padr, QString SD, QString countSD, QString whoIs = "");
	void info_dlg();
	//void MDCBKClicked(const QModelIndex &index);
};


class MTFilter : public MyFilterWidget
{
	Q_OBJECT
public:
	MTFilter(QWidget *parent = 0);
public:
	virtual QList<QMap<QString, QVariant> > getQueryStruct();
	virtual QString textFromList();

	/// -- Поле МСК;
	QLineEdit *MSK1Edit;
	/// -- Поле МСК;
	QLineEdit *MSK2Edit;
	QLabel *MSKLabel;
	QLabel *BTLabel;
	/// -- Поле ботвого времени;
	QLineEdit *BT1Edit;
	/// -- Поле бортового времени;
	QLineEdit *BT2Edit;
	QLabel *nomerIKLabel;
	QLineEdit *nStartMTEdit;
	QLineEdit *nEndMTEdit;
	QGroupBox *modeGroupBox;
	/// -- Кнопка формат ИК;
	QPushButton *FormatIK15;
	/// -- Кнопка формат ИК;
	QPushButton *FormatIK8;
	/// -- Кнопка формат ИК;
	QPushButton *FormatIKWTF8;

	QLabel *MD_CBK_Label;
	QComboBox *MD_CBK_ComboBox;
	QLabel *DTK_Label;
	QHBoxLayout *modeLayout;
	QComboBox *DTK_ComboBox;
	QLabel *Kvitancii_Label;
	QComboBox *Kvitancii_ComboBox;
	QLabel *KFKlabel;
	QLineEdit *KFKEdit1;
	QLineEdit *KFKEdit2;
	QGridLayout *mdLayout;
	///// -- Кнопка конвертации в q10;
	//QPushButton *translateToQ10Button;
	///// -- Кнопка просмотра ИК;
	//QPushButton *IKViewButton;
	/// -- Кнопка поиска;
	QPushButton *findButton;
	/// -- Компановка;
	QHBoxLayout *h_filterIKLayout;
	/// -- Компановка;
	QGridLayout *DB_IKmini1GridLayout;
	/// -- Компановка;
	QGridLayout *DB_IKmini2GridLayout;
	/// -- Компановка;
	QGridLayout *DB_IKmini3GridLayout;
	/// -- Групбокс фильтр ИК;
	QGroupBox *filter1IkGroupBox;
	/// -- Групбокс фильтр ИК;
	QGroupBox *filter2IkGroupBox;

	QList<QMap<QString, QVariant> > list;

	QPushButton * cleanFilter_btn;
	QPushButton * saveFilter_btn;
	QPushButton * loadFilter_btn;
	QString settings_dir_path;
public slots:
	//void setFormatIKButton();

	//void MSKTextCheck(QString str);
	
	void setDefaultFilters();
	void setAllFilters();
	//void CleanFilters();
	//void LoadFilters();
	//void SaveFilters();
};

class MTPlugin : public QObject, public DBPluginInterface
{
	Q_OBJECT
		Q_PLUGIN_METADATA(IID "MTPlugin");
	Q_INTERFACES(DBPluginInterface)

public:
	virtual ~MTPlugin() { clearFilterWidget(); clearDockWidget(""); }
	virtual QString getName() { return "БД МТ"; };
	virtual QString getDBName() { return "mt_db"; };
	virtual MyFilterWidget* getFilterWidget(QWidget *parent = 0);
	virtual MyDockWidget* getDockWidget(const QString& title, QString ip, QWidget* parent = 0);
	virtual void clearFilterWidget();
	virtual void clearDockWidget(const QString& title);
private:
	MTWidget* dock_widg;
	MyFilterWidget* filter_widg;
};
#endif // MTPLUGIN_H
