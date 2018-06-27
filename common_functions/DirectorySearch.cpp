#include "DirectorySearch.h"

DirectorySearch::DirectorySearch(const QString& _title, bool _multiple_selection, const QString& path)
{
	multiple_selection = _multiple_selection;
	user = instr::getCurrentUser();
	setWindowTitle(_title);
	QSettings settings("Cometa", "file_manager");
	repos_path = settings.value("settings/repository_path", NULL).toString();
	action_repo = repos_path + "/Исполняемые файлы";
	cbk_repo = repos_path + "/ПО ЦБК";
	mip_repo = repos_path + "/МИП";
	bkoi_repo = repos_path + "/Массивы БКОИ";
	ciclo_repo = repos_path + "/Циклограммы";
	doc_repo = repos_path + "/Техническая документация";
	audio_repo = repos_path + "/Аудиофайлы";
	imit_repo = repos_path + "/Имитация";
	standarts_repo = repos_path + "/Эталоны";
	scenar_repo = repos_path + "/Сценарии";
	model = new QFileSystemModel;
	treeView = new QTreeView;
	model->setRootPath(QDir::rootPath());
	treeView->setModel(model);
	treeView->setHeaderHidden(true);
	treeView->setColumnHidden(1, true);
	treeView->setColumnHidden(2, true);
	treeView->setColumnHidden(3, true);
	treeView->setMinimumHeight(200);
	QModelIndex index = model->index(path);
	treeView->setRootIndex(index);
	if (multiple_selection)
		treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);

	ok_btn = new QPushButton(this);
	ok_btn->setText("OK");
	cancel_btn = new QPushButton(this);
	cancel_btn->setText("Отмена");
	connect(ok_btn, &QPushButton::clicked, this, &DirectorySearch::set_current_dir);
	connect(cancel_btn, &QPushButton::clicked, this, &DirectorySearch::reject);
	connect(treeView, &QTreeView::activated, this, &DirectorySearch::set_current_dir);

	QVBoxLayout* lout = new QVBoxLayout(this);
	lout->addWidget(treeView);
	lout->addWidget(ok_btn);
	lout->addWidget(cancel_btn);
	timer = new QTimer(this);
	if (user.access_rights == ACCESS_RIGHTS::GUEST || user.access_rights == ACCESS_RIGHTS::USER){
		connect(treeView, &QTreeView::expanded, this, &DirectorySearch::check_folder);
	}
	if (user.access_rights != ACCESS_RIGHTS::GUEST){
		treeView->setContextMenuPolicy(Qt::CustomContextMenu);
		connect(treeView, &QTreeView::customContextMenuRequested, this, &DirectorySearch::show_context_menu);
	}
}

DirectorySearch::~DirectorySearch()
{

}

void DirectorySearch::set_current_dir()
{
	if (treeView->currentIndex().isValid()){
		if (!multiple_selection){
			QModelIndex index = treeView->currentIndex();
			QString tmp_dir = model->fileInfo(index).absoluteFilePath();
			current_dir = tmp_dir;
			accept();
		}
		else{
			QModelIndexList index_list = treeView->selectionModel()->selectedRows();
			for (int i = 0; i < index_list.length(); i++){
				QModelIndex index = index_list[i];
				QString tmp_dir = model->fileInfo(index).absoluteFilePath();
				current_files.append(tmp_dir);
				accept();
			}
		}
	}
}

void DirectorySearch::hide_personal_folders()
{
	timer->stop();
	disconnect(timer, &QTimer::timeout, this, &DirectorySearch::hide_personal_folders);
	QModelIndex tmp_index = model->index(repos_path + "/Исполняемые файлы/Персональные хранилища");
	treeView->collapse(tmp_index);
	treeView->expand(tmp_index);
	QModelIndex tmp_child_index;
	for (int i = 0; i < model->rowCount(tmp_index); i++){
		tmp_child_index = model->index(i, 0, tmp_index);
		if (model->fileInfo(tmp_child_index).absoluteFilePath() != repos_path + "/Исполняемые файлы/Персональные хранилища/" + user.getLogin()){
			treeView->setRowHidden(i, tmp_index, true);
		}
	}
}

//проверяем папку на предмет персонального хранилища. Если это оно, то скрываем лишние папки
//Если скрывать их сразу при открытии окна, получаем задержку в районе 2 секунд
void DirectorySearch::check_folder(const QModelIndex & index)
{
	if (model->fileInfo(index).absoluteFilePath() == repos_path + "/Исполняемые файлы/Персональные хранилища"){
		disconnect(treeView, &QTreeView::expanded, this, &DirectorySearch::check_folder);
		treeView->expand(index);
		connect(timer, &QTimer::timeout, this, &DirectorySearch::hide_personal_folders);
		timer->start(100);
	}
}

void DirectorySearch::show_context_menu(const QPoint& point)
{
	if (treeView->currentIndex().isValid()){ //только если что-то выбрано
		QString tmp_dir = model->fileInfo(treeView->currentIndex()).absoluteFilePath();
		QMenu contextMenu("Context menu", this);
		if (user.access_rights == ACCESS_RIGHTS::ADMIN || user.access_rights == ACCESS_RIGHTS::SUPERADMIN){
			contextMenu.addAction("Создать папку", this, SLOT(add_dir()));
			contextMenu.exec(treeView->viewport()->mapToGlobal(point));
		}
		if (user.access_rights == ACCESS_RIGHTS::SUPERUSER){
			if (tmp_dir.contains(repos_path) && tmp_dir != repos_path){
				contextMenu.addAction("Создать папку", this, SLOT(add_dir()));
				contextMenu.exec(treeView->viewport()->mapToGlobal(point));
			}
		}
		if (user.access_rights == ACCESS_RIGHTS::USER){
			if (tmp_dir.contains(repos_path) && !is_top_level(tmp_dir) && tmp_dir != repos_path){
				contextMenu.addAction("Создать папку", this, SLOT(add_dir()));
				contextMenu.exec(treeView->viewport()->mapToGlobal(point));
			}
		}
	}
}

void DirectorySearch::add_dir()
{
	QFileInfo dir = model->fileInfo(treeView->currentIndex()); //путь к выбранной папке или файлу
	QDir new_dir;
	if (dir.isFile()){
		new_dir = dir.absolutePath(); //если выбран файл, определяем путь без имени файла
	}
	else{
		new_dir = dir.absoluteFilePath();
	}
	bool bOk;
	bool flag = false;
	//цикл повторяется до тех пор, пока не будет введено свободное имя папки лиюо нажата отмена
	while (!flag){
		QString new_folder = QInputDialog::getText(0, "Новая папка", "Введите имя новой папки:", QLineEdit::Normal, "Новая папка", &bOk);
		if (bOk & new_folder != ""){
			flag = new_dir.mkdir(new_folder);
			if (!flag){
				QMessageBox::critical(this, "Новая папка", "Такая папка уже существует", QMessageBox::Ok);
			}
			else{
				QModelIndex index = model->index(new_dir.absolutePath() + "/" + new_folder);
				treeView->setCurrentIndex(index);
				treeView->expand(index);
			}
		}
		else
			flag = true;
	}
}

bool DirectorySearch::is_top_level(QString path)
{
	if (path == action_repo)
		return true;
	else if (path == cbk_repo)
		return true;
	else if (path == mip_repo)
		return true;
	else if (path == bkoi_repo)
		return true;
	else if (path == ciclo_repo)
		return true;
	else if (path == doc_repo)
		return true;
	else if (path == audio_repo)
		return true;
	else if (path == imit_repo)
		return true;
	else if (path == standarts_repo)
		return true;
	else if (path == scenar_repo)
		return true;
	else
		return false;
}

QString DirectorySearch::get_current_dir()
{
	return current_dir;
}

QStringList DirectorySearch::get_current_files()
{
	return current_files;
}