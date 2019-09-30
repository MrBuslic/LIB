#ifndef FRAMEPLUGIN_H
#define FRAMEPLUGIN_H

#include <QDockWidget>

#include "MyDockWidget.h"
#include "DBPluginInterface.hpp"

class FrameWidget : public MyDockWidget
{
	Q_OBJECT
public:
	FrameWidget(const QString& title, QString ip, QWidget* parent = 0)
		: MyDockWidget(title, ip, "Frame", QStringList() << "№" << "MSK" << "БВ"
			<< "Метка" << "Папка" << "Номер\nИК" << "Режим" << "КФК\nЧБН" << "МД\nЦБК" << "Квитанции"
			<< "ККС" << "ДТК" << "КС" << "q10", parent)
	{
		connect(cur_thr, &DBReaderThread::finishedRead, this, &FrameWidget::updateData, Qt::DirectConnection);
	}
public:
	virtual void updateData() override;
};

class FramePlugin : public QObject, public DBPluginInterface
{
	Q_OBJECT
		Q_PLUGIN_METADATA(IID "FramePlugin");
	Q_INTERFACES(DBPluginInterface)

public:
	virtual ~FramePlugin() { clearFilterWidget(); clearDockWidget(); }
	virtual QString getName() { return "Кадровый журнал"; };
	virtual QWidget* getFilterWidget(QWidget *parent = 0);
	virtual MyDockWidget* getDockWidget(const QString& title, QString ip, QWidget* parent = 0);
	virtual void clearFilterWidget();
	virtual void clearDockWidget();
	virtual QList<QMap<QString, QVariant> > getQuery();
private:
	FrameWidget* dock_widg;
	QWidget* filter_widg;
};
#endif // FRAMEPLUGIN_H
