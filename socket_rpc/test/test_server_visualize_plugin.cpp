#include "test_server_visualize_plugin.h"
#include <qdatetime.h>
#include <qfileinfo.h>
#include <qdatastream.h>
#include <qboxlayout.h>

QString TestServerPluginViz::GreySt = "QLabel {"
"border-style: solid;"
"border-width: 1px;"
"border-color: black; "
"qproperty-alignment: AlignCenter;"
"background-color : lightGray"
"}";


QString TestServerPluginViz::GreenSt = "QLabel { background-color : qlineargradient(x1: 0, y1: 0, x2: 0, y2: 1, stop: 0 rgb(172, 209, 156), stop: 1 rgb(138, 191, 115)); color : black;}";


QWidget* TestServerPlugin::getWidget(const QString& panel_name, QWidget* parent)
{
	widg = new TestServerPluginViz(parent);

	return widg;
}

TestServerPluginViz::TestServerPluginViz(QWidget* parent) : QWidget(parent)//, db_th("ТМ ТЕСТ test")
{
	QGridLayout* v_lay = new QGridLayout(this);
	label1 = new QLabel("Генератор");
	label2 = new QLabel("Анализатор");
	label1->setStyleSheet(GreySt);
	label2->setStyleSheet(GreySt);
	label1->setFixedSize(300, 200);
	label2->setFixedSize(300, 200);
	v_lay->addWidget(label1);
	v_lay->addWidget(label2);
	v_lay->setAlignment(Qt::AlignCenter);


}



void TestServerPlugin::clearWidgets()
{
	if (widg != NULL)
		delete widg;
}