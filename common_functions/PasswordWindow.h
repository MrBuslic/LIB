#ifndef PASSWORDWINDOW_H
#define PASSWORDWINDOW_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include "SearchBox.h"
#include "instruments.h"
#include "UsersDBController.hpp"

class PasswordWindow : public QDialog
{
      Q_OBJECT
public:
	PasswordWindow(QString _name, QWidget* parent = 0);
	~PasswordWindow();
	MsgFromUsersDB getCurrentUser();
private:
	SearchBox* login_edit;
	QLineEdit* password_edit;
	QPushButton* accept_btn;
	QPushButton* exit_btn;
	std::shared_ptr<UsersDBController> users_db_ctrl;
	QMap<QString, int> users;
	int user_id = 0;
public slots:
	void acceptBtnClicked();
};



#endif//PASSWORDWINDOW_H
