#ifndef MYGIT_H
#define MYGIT_H

#include "git2.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QSpacerItem>
#include <QDir>

/**
*	\class MainWidget
*	\brief Основной класс для работы с библиотекой libgit2
*/
class MyGit
{
public:
	/**
	*	\brief Конструктор класса MyGit
	*/
	MyGit();
	/**
	*	\brief Деструктор класса MyGit
	*/
	~MyGit();
	/**
	*	\brief Открытие репозитория
	*	\param name - имя репозитория, который требуется открыть 
	*	\return Ссылка на открытый репозиторий
	*/
	git_repository* open_repository(QString name);
	/**
	*	\brief Осуществление коммита
	*	\param repo - репозиторий, в котором требуется осуществить коммит
	*	\param index - текущий индекс состояния файлов
	*	\param commit_message - сообщение репозитория
	*	\return 0, если коммит выполнен успешно; иначе - код ошибки
	*/
	int commit(git_repository* repo, QString name, QString email, git_index* index, QString commit_message);	
	/**
	*	\brief Осуществление push
	*	\param repo - репозиторий, для которого требуется выполнить push
	*	\return 0, если push выполнен успешно; иначе - код ошибки
	*/
	int push(git_repository* repo);
	/**
	*	\brief Осуществление pull
	*	\param repo - репозиторий, для которого требуется выполнить pull
	*	\return 0, если pull выполнен успешно; иначе - код ошибки
	*/
	int pull(git_repository* repo);
	int create_new_repo(const QString& repo_path, bool bare = false);
	int set_remote(git_repository* repo, const QString& remote_path, const QString& remote_name);
	int create_initial_commit(git_repository *repo);
private:
	/**
	*	\brief Открытие удаленного репозитория
	*	\param repo - локальный репозиторий, для которого требуется открыть удаленный
	*	\return Ссылка на удаленный репозиторий
	*/
	git_remote* remote_connect(git_repository* repo, QString repo_name = "");
};

#endif // MYGIT_H
