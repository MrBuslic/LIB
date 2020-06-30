#include "my_git.h"

int cred_acquire_cb(git_cred **out,
	const char * url,
	const char * username_from_url,
	unsigned int allowed_types,
	void * payload)
{
	int error;
	error = git_cred_ssh_key_new(out, "git", NULL, "C:/Users/speed/Documents/key3", NULL);
	return error;
}

MyGit::MyGit()
{
	git_libgit2_init();
}

MyGit::~MyGit()
{
	git_libgit2_shutdown();
}

git_repository* MyGit::open_repository(QString name)
{
	git_repository* repo;
	int error = git_repository_open(&repo, name.toStdString().c_str());
	if (error != 0){
		return NULL;
	}
	return repo;
}

int MyGit::commit(git_repository* repo, QString name, QString email, git_index* index, QString commit_message)
{
	if (repo != NULL){
		git_signature *me = NULL;
		//int error = git_signature_default(&me, repo);
		int error = git_signature_now(&me, name.toStdString().data(), email.toStdString().data());

		git_object *head_commit;
		error = git_revparse_single(&head_commit, repo, "HEAD^{commit}");
		git_commit *commit = (git_commit*)head_commit;
		git_tree* tree = NULL;
		git_oid tree_id;

		error = git_index_write_tree(&tree_id, index);
		error = git_tree_lookup(&tree, repo, &tree_id);

		const git_commit *parents[] = { 0, 0 };
		parents[0] = commit;
		git_oid new_commit_id;
		error = git_commit_create(
			&new_commit_id,
			repo,
			"HEAD",
			me,
			me,
			"UTF-8",
			commit_message.toStdString().data(),
			tree,
			1,
			parents
			);

		if (error != 0){
			return -7;
		}
		return 0;
	}
	else{
		return -7;
	}
}

git_remote* MyGit::remote_connect(git_repository* repo, QString repo_name)
{
	if (repo != NULL){
		git_remote* remote = NULL;
		git_strarray remotes = { 0 };
		int error;
		QString remote_name;
		if (repo_name == "")
		{
			error = git_remote_list(&remotes, repo);
			remote_name = *remotes.strings;
		}
		else
			remote_name = repo_name;
		error = git_remote_lookup(&remote, repo, remote_name.toStdString().c_str());
		QString url = git_remote_url(remote);
		if (url.startsWith("git") || url.startsWith("ssh")){
			git_remote_callbacks callbacks = GIT_REMOTE_CALLBACKS_INIT;
			callbacks.credentials = cred_acquire_cb;

			error = git_remote_connect(remote, GIT_DIRECTION_PUSH, &callbacks, NULL, NULL);
		}
		else{
			error = git_remote_connect(remote, GIT_DIRECTION_PUSH, NULL, NULL, NULL);
		}
		if (error != 0){
			return NULL;
		}
		return remote;
	}
	else{
		return NULL;
	}
}

int MyGit::push(git_repository* repo)
{
	git_remote* remote = remote_connect(repo);
	if (remote != NULL){
		git_strarray push_refspecs = { 0 };
		int error = git_remote_get_push_refspecs(&push_refspecs, remote);
		if (error != 0){
			return error;
		}

		error = git_remote_add_push(repo, git_remote_name(remote), "refs/heads/master:refs/heads/master");
		if (error != 0){
			return error;
		}

		git_push_options options;
		error = git_push_init_options(&options, GIT_PUSH_OPTIONS_VERSION);
		if (error != 0){
			return error;
		}

		error = git_remote_upload(remote, &push_refspecs, &options);
		if (error != 0){
			return error;
		}
		if (error != 0){
			return error;
		}
		return 0;
	}
	else{
		return -7;
	}
}

int MyGit::pull(git_repository* repo)
{
	git_remote* remote = remote_connect(repo);
	if (remote != NULL){
		int error = git_remote_fetch(remote, NULL, NULL, NULL); ///fetch
		if (error != 0){
			return error;
		}

		//merge начало
		git_object* head_commit;
		error = git_revparse_single(&head_commit, repo, "HEAD^{commit}");
		if (error != 0){
			return error;
		}
		git_commit *local_commit = (git_commit*)head_commit;

		QString remote_name = git_remote_name(remote);
		git_object* featch_commit;
		error = git_revparse_single(&featch_commit, repo, (remote_name + "/master").toStdString().c_str());
		if (error != 0){
			return error;
		}
		git_commit* remote_commit = (git_commit*)featch_commit;

		git_annotated_commit* their_heads;
		error = git_annotated_commit_from_fetchhead(&their_heads, repo, (remote_name + "/master").toStdString().c_str(), git_remote_url(remote), git_commit_id(remote_commit));
		if (error != 0){
			return error;
		}
		const git_annotated_commit* annotated_commit = const_cast<const git_annotated_commit*>(their_heads);


		git_merge_options merge_options;
		error = git_merge_init_options(&merge_options, GIT_MERGE_OPTIONS_VERSION);
		if (error != 0){
			return error;
		}
		merge_options.file_favor = GIT_MERGE_FILE_FAVOR_UNION;

		git_checkout_options checkout_options;
		error = git_checkout_init_options(&checkout_options, GIT_CHECKOUT_OPTIONS_VERSION);
		if (error != 0){
			return error;
		}
		checkout_options.checkout_strategy = GIT_CHECKOUT_FORCE;

		error = git_merge(repo, &annotated_commit, 1, &merge_options, &checkout_options);
		if (error != 0){
			return error;
		}
		//merge конец
		//commit для merge начало
		git_signature *me = NULL;
		error = git_signature_default(&me, repo);
		if (error != 0){
			return error;
		}

		git_tree* tree;
		git_object* tree_obj;
		error = git_revparse_single(&tree_obj, repo, "HEAD^{tree}");
		if (error != 0){
			return error;
		}

		git_index *	index = NULL;
		error = git_repository_index(&index, repo);
		if (error != 0){
			return error;
		}
		error = git_index_update_all(index, NULL, NULL, NULL);
		if (error != 0){
			return error;
		}
		error = git_index_write(index);
		if (error != 0){
			return error;
		}

		git_oid parentCommitId;
		git_commit *parent;
		git_oid remoteParentCommitId;
		git_commit *remoteParent;
		error = git_reference_name_to_id(&parentCommitId, repo, "ORIG_HEAD");
		if (error != 0){
			return error;
		}
		error = git_commit_lookup(&parent, repo, &parentCommitId);
		if (error != 0){
			return error;
		}
		error = git_reference_name_to_id(&remoteParentCommitId, repo, "MERGE_HEAD");
		if (error != 0){
			return error;
		}
		error = git_commit_lookup(&remoteParent, repo, &remoteParentCommitId);
		if (error != 0){
			return error;
		}

		const git_commit *parents[2] = { parent, remoteParent };

		git_oid new_commit_id;
		error = git_commit_create(
			&new_commit_id,
			repo,
			"HEAD",
			me,
			me,
			"UTF-8",
			"Merge commit",
			(git_tree *)tree_obj,
			2,
			parents);
		if (error != 0){
			return error;
		}
		//commit для merge конец
		return 0;
	}
	else{
			return -7;
	}
}

int MyGit::create_new_repo(const QString& repo_path, bool bare)
{
	QDir repo_dir(repo_path);
	if (!repo_dir.exists()){
		repo_dir.mkdir(repo_path);
	}
	git_repository *repo = NULL;
	int error = git_repository_init(&repo, repo_path.toStdString().data(), bare);
	if (error != 0)
		return error;
	return 0;
}

int MyGit::set_remote(git_repository* repo, const QString& remote_path, const QString& remote_name)
{
	git_remote *new_remote = NULL;
	int error = git_remote_create(&new_remote, repo, remote_name.toStdString().data(), remote_path.toStdString().data());
	if (error != 0)
		return error;
	return 0;
}

int MyGit::create_initial_commit(git_repository* repo)
{
	git_signature *sig;
	git_index *index;
	git_oid tree_id, commit_id;
	git_tree *tree;
	int error = git_signature_default(&sig, repo);
	if (error != 0)
		return error;
	error = git_repository_index(&index, repo);
	if (error != 0)
		return error;
	error = git_index_write_tree(&tree_id, index);
	if (error != 0)
		return error;
	git_index_free(index);
	error = git_tree_lookup(&tree, repo, &tree_id);
	if (error != 0)
		return error;
	error = git_commit_create_v(
		&commit_id, repo, "HEAD", sig, sig,
		NULL, "Initial commit", tree, 0);
	if (error != 0)
		return error;
	git_tree_free(tree);
	git_signature_free(sig);
	return 0;
}