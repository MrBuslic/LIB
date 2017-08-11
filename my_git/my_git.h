#ifndef MYGIT_H
#define MYGIT_H

#include "my_git_global.h"
#include "git2.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QSpacerItem>
#include <QGridLayout>

class MYGIT_EXPORT MyGit
{
public:
	MyGit();
	~MyGit();
	git_repository* open_repository(QString name);
	int commit(git_repository* repo, git_index* index, QString commit_message);	
	int push(git_repository* repo);
	int pull(git_repository* repo);
private:
	git_remote* remote_connect(git_repository* repo);
};

#endif // MYGIT_H
