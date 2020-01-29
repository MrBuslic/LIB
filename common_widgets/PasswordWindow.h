#ifndef PASSWORDWINDOW_H
#define PASSWORDWINDOW_H
#ifdef WIN32
#include <WinSock2.h>
#endif

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include "SearchBox.h"
#include "instruments.h"
#include "UsersDBController.hpp"

namespace users
{
	void setCurrentUser(MsgFromUsersDB _user);
	MsgFromUsersDB getCurrentUser();
	int convertAccessRightsToInt(QString accessRiggts);
	QString convertIntToAccessRights(int accessNumber);
	std::shared_ptr<UsersDBController> getUsersCtrl();
	void connectUsersDB();
}

class PasswordWindow : public QDialog
{
      Q_OBJECT
public:
	PasswordWindow(QString _name, QWidget* parent = 0);
	~PasswordWindow();

private:
	SearchBox* login_edit;
	QLineEdit* password_edit;
	QPushButton* accept_btn;
	QPushButton* exit_btn;
	QMap<QString, int> users;

public slots:
	void acceptBtnClicked();
};



#endif//PASSWORDWINDOW_H
