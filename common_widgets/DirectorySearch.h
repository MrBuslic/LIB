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
*	\class DirectorySearch
*	\brief Класс отображения окна поиска каталогов
*/
class DirectorySearch :
	public QDialog
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса DirectorySearch
	*	\param _title - заголовок окна
	*	\param _multiple_selection - флаг возможности множественного выбора
	*	\param path - начальная директория поиска 
	*/
	DirectorySearch(const QString& _title, bool _multiple_selection = false, const QString& path = "", bool only_dirs = false);
	/**
	*	\brief Деструктор класса DirectorySearch
	*/
	~DirectorySearch();
	/**
	*	\brief Получение выбранной директории
	*	\return Выбранная директория
	*/
	QString get_current_dir();
	/**
	*	\brief Получение списка выбранных файлов
	*	\return Список выбранных файлов
	*/
	QStringList get_current_files();
private:
	///Путь к репозиторию Исполняемые файлы
	QString action_repo;
	///Путь к репозиторию ПО ЦБК
	QString cbk_repo;
	///Путь к репозиторию МИП
	QString mip_repo;
	///Путь к репозиторию Массивы БКОИ
	QString bkoi_repo;
	///Путь к репозиторию Циклограммы
	QString ciclo_repo;
	///Путь к репозиторию Техническая документация
	QString doc_repo;
	///Путь к репозиторию Аудиофайлы
	QString audio_repo;
	///Путь к репозиторию Имитация
	QString imit_repo;
	///Путь к репозиторию Эталоны
	QString standarts_repo;
	///Путь к репозиторию Сценарии
	QString scenar_repo;
	///Обращение к файловой системе
	QFileSystemModel* model;
	///Дерево каталогов
	QTreeView* treeView;
	///Кнопка Ок
	QPushButton* ok_btn;
	///Кнопка Отмена
	QPushButton* cancel_btn;
	///Выбранная директория
	QString current_dir;
	///Список выбранных файлов
	QStringList current_files;
	///Флаг возможности множественного выбора
	bool multiple_selection;
	///Путь к репозиториям
	QString repos_path;
	///Таймер
	QTimer* timer;
	///Данные текущего пользователя
	MsgFromUsersDB user;
	/**
	*	\brief Определение принадлежности папки к папкам верхнего уровня
	*	\param path - папка, для которой нужно определить уровень
	*	\return Флаг принадлежности
	*/
	bool is_top_level(QString path);
private slots:
	/**
	*	\brief Выбор директории
	*/
	void set_current_dir();
	/**
	*	\brief Скрытие персональных папок пользователей
	*/
	void hide_personal_folders();
	/**
	*	\brief Проверка папки на персональное хранилище
	*	\param index - индекс папки в модели
	*/
	void check_folder(const QModelIndex & index);
	/**
	*	\brief Отображение контекстного меню
	*	\param point - точка, в которой необходимо открыть контекстное меню
	*/
	void show_context_menu(const QPoint& point);
	/**
	*	\brief Создание новой папки
	*/
	void add_dir();
};

#endif
