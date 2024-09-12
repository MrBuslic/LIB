#ifndef Narabotka_iksaPLUGIN_H
#define Narabotka_iksaPLUGIN_H

#include <QPainter>
#include <qprocess.h>
#include "MyDockWidget.h"
#include "DBPluginInterface.hpp"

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

class Narabotka_iksaWidget : public MyDockWidget
{
	Q_OBJECT
public:
	Narabotka_iksaWidget(const QString& title, QString ip, QWidget* parent = 0);
private:
	QAction * synch_Narabotka_iksa;
	void Any_dlg(QString SD);
	QString remote_Narabotka_iksa_path;
public:
	virtual void updateData() override;
public slots:
	virtual void slot_menu_Narabotka_iksa(QPoint pos);
	void dlg_Narabotka_iksa(QString adr, QString padr, QString SD, QString countSD, QString whoIs = "");
	void info_dlg();
};


class Narabotka_iksaFilter : public MyFilterWidget
{
Q_OBJECT
public:
	Narabotka_iksaFilter(QWidget *parent = 0);
public:
	virtual QList<QMap<QString, QVariant> > getQueryStruct();
	virtual QString textFromList();
	QList<QMap<QString, QVariant> > list;
public slots:
	void setDefaultFilters();
	void setAllFilters();
};

class Narabotka_iksaPlugin : public QObject, public DBPluginInterface
{
	Q_OBJECT
		Q_PLUGIN_METADATA(IID "Narabotka_iksaPugin");
	Q_INTERFACES(DBPluginInterface)

public:
	virtual ~Narabotka_iksaPlugin() { clearFilterWidget(); clearDockWidget(""); }
	virtual QString getName() { return "БД Наработка ИКСА"; };
	virtual QString getDBName() { return "Narabotka_iksa_db"; };
	virtual MyFilterWidget* getFilterWidget(QWidget *parent = 0);
	virtual MyDockWidget* getDockWidget(const QString& title, QString ip, QWidget* parent = 0);
	virtual void clearFilterWidget();
	virtual void clearDockWidget(const QString& title);
private:
	Narabotka_iksaWidget* dock_widg;
	MyFilterWidget* filter_widg;
};
#endif // Narabotka_iksaPLUGIN_H
