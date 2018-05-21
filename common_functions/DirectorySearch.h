#ifndef DIRECTORY_SEARCH_H
#define DIRECTORY_SEARCH_H

#include <QDialog>
#include <QString>
#include <QLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QFileSystemModel>
#include <QTreeView>
#include <QFileInfo>
#include <QSettings>
#include <QTimer>
#include <QMenu>
#include <QInputDialog>
#include "UsersDBController.hpp"
#include "instruments.h"

/**
*	\class MainWidget
*	\brief Главный класс файлового менеджера
*/
class DirectorySearch :
	public QDialog
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MainWidget
	*	\param path - путь к репозиториям
	*/
	DirectorySearch(const QString& _title, bool _multiple_selection = false, const QString& path = "");
	/**
	*	\brief Деструктор класса MainWidget
	*/
	~DirectorySearch();
	QString get_current_dir();
	QStringList get_current_files();
private:
	QString action_repo;
	QString cbk_repo;
	QString mip_repo;
	QString bkoi_repo;
	QString ciclo_repo;
	QString doc_repo;
	QString audio_repo;
	QString imit_repo;
	QString standarts_repo;
	QString scenar_repo;
	///Обращение к файловой системе
	QFileSystemModel* model;
	///Дерево каталогов
	QTreeView* treeView;
	QPushButton* ok_btn;
	QPushButton* cancel_btn;
	QString current_dir;
	QStringList current_files;
	bool multiple_selection;
	QString repos_path;
	QTimer* timer;
	MsgFromUsersDB user;
	bool is_top_level(QString path);
	QTime t;
private slots:
	void set_current_dir();
	void hide_personal_folders();
	void check_folder(const QModelIndex & index);
	void show_context_menu(const QPoint& point);
	void add_dir();
};

#endif
