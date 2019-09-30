#ifndef PROTOCOLPLUGIN_H
#define PROTOCOLPLUGIN_H

#include <QDockWidget>

#include "MyDockWidget.h"
#include "DBPluginInterface.hpp"

class ProtocolWidget : public MyDockWidget
{
	Q_OBJECT
public:
	ProtocolWidget(const QString& title, QString ip, QWidget* parent = 0)
		: MyDockWidget(title, ip, "Protocol", QStringList() << "№" << "MSK" << "БВ" << "Сообщение", parent)
	{
		WordItemDelegate* word_delegate = new WordItemDelegate;
		mainTable->setItemDelegateForColumn(3, word_delegate);
		connect(cur_thr, &DBReaderThread::finishedRead, this, &ProtocolWidget::updateData, Qt::DirectConnection);
	}
public:
	virtual void updateData() override;
};


class ProtocolPlugin : public QObject, public DBPluginInterface
{
	Q_OBJECT
		Q_PLUGIN_METADATA(IID "ProtocolPlugin");
	Q_INTERFACES(DBPluginInterface)

public:
	virtual ~ProtocolPlugin() { clearFilterWidget(); clearDockWidget(); }
	virtual QString getName() { return "Протокол"; };
	virtual QWidget* getFilterWidget(QWidget *parent = 0);
	virtual MyDockWidget* getDockWidget(const QString& title, QString ip, QWidget* parent = 0);
	virtual void clearFilterWidget();
	virtual void clearDockWidget();
	virtual QList<QMap<QString, QVariant> > getQuery();
private:
	ProtocolWidget* dock_widg;
	QWidget* filter_widg;
};
#endif // PROTOCOLPLUGIN_H
