#include "test_server_visualize_plugin.h"
#include <qdatetime.h>
#include <qfileinfo.h>
#include <qdatastream.h>
#include <qboxlayout.h>

QWidget* TestServerPlugin::getWidget(const QString& panel_name, QWidget* parent)
{
	widg = new QWidget(parent);

	QHBoxLayout* lay = new QHBoxLayout(widg);

	QLabel* test_label = new QLabel(panel_name + "TTTTTTTT");
	lay->addWidget(test_label);
	return widg;
}

void TestServerPlugin::clearWidgets()
{
	if (widg != NULL)
		delete widg;
}