#include "PasswordWindow.h"
#include <QBoxLayout>
#include <QLabel>
#include <QMessageBox>

static MsgFromUsersDB currentUser;
static bool users_connected = false;
static std::shared_ptr<UsersDBController> users_db_ctrl;

void users::connectUsersDB()
{
	if (!users_connected)
	{
		users_db_ctrl = std::shared_ptr<UsersDBController>(new MongoUsersDBController_v3);
		if (users_db_ctrl->tryConnect("users", instr::GetIpFromSettings("users_db"), true))
			users_connected = true;
	}
}

std::shared_ptr<UsersDBController> users::getUsersCtrl()
{
	return users_db_ctrl;
}

void users::setCurrentUser(MsgFromUsersDB _user)
{
	currentUser = _user;
}
MsgFromUsersDB users::getCurrentUser()
{
	return currentUser;
}

PasswordWindow::PasswordWindow(QString _name, QWidget* parent) : QDialog(parent)
{
	//users_db_ctrl = std::shared_ptr<UsersDBController>(new MongoUsersDBController);
	//if (!users_db_ctrl->tryConnect("users", "127.0.0.1", true)){
	//	QMessageBox *mbox = new QMessageBox(0);
	//	mbox->setWindowTitle("Ошибка");
	//	mbox->setText("Не удалось подключиться к базе!");
	//	mbox->setStandardButtons(QMessageBox::Ok);
	//	mbox->exec();
	//}

	users::connectUsersDB();

	QVBoxLayout* main_lay = new QVBoxLayout;
	QHBoxLayout* hor_lay = new QHBoxLayout;
	QVBoxLayout* vert_lay = new QVBoxLayout;
	QHBoxLayout* btn_lay = new QHBoxLayout;

	this->setFixedSize(500, 200);
	this->setWindowTitle("Аутентификация");

	QPixmap logo_pic(":icons/logo.jpg");
	QLabel* logo_label = new QLabel;
	logo_label->setPixmap(logo_pic);
	logo_label->setFixedSize(70, 99);

	QFont title_font("Calibri", 14);
	QLabel* first_title = new QLabel("Для входа в "+_name);
	first_title->setFont(title_font);
	QLabel* second_title = new QLabel("введите персональный логин и пароль");
	second_title->setFont(title_font);

	accept_btn = new QPushButton("ОК");
	exit_btn = new QPushButton("Выход");

	users = users::getUsersCtrl()->getUsersLogins();
	//QStringList login_list;
	//login_list << "Калинин О.В. СОКБ-44";
	//login_list << "Коротков Т.С. СОКБ-44";
	//login_list << "Любченко В.В. СОКБ-44";
	//login_list << "Филатов П.С. СОКБ-41";
	//login_list << "Госачинский А.В. СОКБ-41";

	login_edit = new SearchBox;
	login_edit->setPlaceholderText("Введите логин"); 
	login_edit->setListData(users.keys());
	login_edit->setFont(instr::mainFont());
	//login_edit->setFixedWidth(200);
	password_edit = new QLineEdit;
	password_edit->setPlaceholderText("Введите пароль");
	password_edit->setEchoMode(QLineEdit::Password);
	password_edit->setFont(instr::mainFont());
	//password_edit->setFixedWidth(200);

	main_lay->addWidget(first_title, 0, Qt::AlignHCenter);
	main_lay->addWidget(second_title, 0, Qt::AlignHCenter);

	vert_lay->addWidget(login_edit);
	vert_lay->addWidget(password_edit);
	
	btn_lay->addWidget(accept_btn);
	btn_lay->addWidget(exit_btn);
	vert_lay->addLayout(btn_lay);

	hor_lay->addWidget(logo_label);
	hor_lay->addLayout(vert_lay, 1);
	main_lay->addLayout(hor_lay);
	connect(accept_btn, &QPushButton::clicked, this, &PasswordWindow::acceptBtnClicked);
	connect(exit_btn, &QPushButton::clicked, this, &QDialog::reject);
	this->setLayout(main_lay);
}

PasswordWindow::~PasswordWindow()
{
}

void PasswordWindow::acceptBtnClicked()
{
	QMap<QString, int>::iterator tmp_id = users.find(login_edit->currentText());
	if (tmp_id == users.end())
		return;
	if (users::getUsersCtrl()->authenticateUser(*tmp_id, password_edit->text()))
	{
		users::setCurrentUser(users::getUsersCtrl()->getUserById(*tmp_id));

		accept();
	}
	else
		QMessageBox::critical(this, "Ошибка ввода пароля", QString("Ошибка ввода пароля. Проверьте текущий язык и нажата ли CAPSLOCK."));
}

int users::convertAccessRightsToInt(QString accessRights)
{
	int accessNumber;
	if (accessRights == "Представитель МО\\ОТК")
		accessNumber = 0;
	if (accessRights == "Оператор")
		accessNumber = 1;
	if (accessRights == "Руководитель работ")
		accessNumber = 2;
	if (accessRights == "Администратор")
		accessNumber = 3;
	if (accessRights == "Главный администратор")
		accessNumber = 4;
	return accessNumber;
}

QString users::convertIntToAccessRights(int accessNumber)
{
	QString acceessRights;
	if (accessNumber == 0)
		acceessRights = "Представитель МО\\ОТК";
	if (accessNumber == 1)
		acceessRights = "Оператор";
	if (accessNumber == 2)
		acceessRights = "Руководитель работ";
	if (accessNumber == 3)
		acceessRights = "Администратор";
	if (accessNumber == 4)
		acceessRights = "Главный администратор";
	return acceessRights;
}