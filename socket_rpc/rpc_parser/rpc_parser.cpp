#include "socket_rpc.h"
#include "rpc_header.h"
#include <QCryptographicHash>

#ifdef WIN32

int __stdcall WinMain(HINSTANCE, HINSTANCE, LPSTR cmdLine, int)
{
	int argc = __argc;
	char** argv = __argv;

#else
int main(int argc, char **argv)
{
#endif
	//QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
	//QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
	//QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
	if (argc != 4)
		return 1;
	QString source_file(argv[1]);
	QString target_path(argv[2]);
	QString server_name(argv[3]);
	if (!target_path.endsWith("/"))
		target_path += "/";

	QFile in_file(source_file);

	if (!in_file.open(QIODevice::ReadOnly))
		return 1;

	QByteArray in_arr = in_file.readAll();
	in_file.close();
	QByteArray hash_arr = QCryptographicHash::hash(in_arr, QCryptographicHash::Sha256);
	hash_arr += AIK_RPC_VERSION;
	QFile hash_file(target_path + "/" + server_name + ".hash");
	if (hash_file.exists() && hash_file.open(QIODevice::ReadOnly))
	{
		QByteArray old_hash = hash_file.readAll();
		hash_file.close();
		if (old_hash == hash_arr)
			return 0;
	}

	hash_file.open(QIODevice::WriteOnly);
	hash_file.write(hash_arr);
	hash_file.close();

	RPC_PARSER rpc_parser(source_file, target_path, server_name);
	rpc_parser.parse();
	rpc_parser.form_srv_h();
	rpc_parser.form_srv_cpp();
	rpc_parser.form_client_h();
	rpc_parser.form_client_cpp();
	return 0;
}
