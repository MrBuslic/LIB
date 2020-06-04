#ifndef MCATMDBWRITER_H
#define MCATMDBWRITER_H

#include <QThread>
#include "TMDBController.hpp"

enum MPSHR_K
{
	MSHR_0 = 0,
	MSHR_1 = 1,
	MSHR_OFF = 2
};

enum MCA_TM_CODES
{
	MPSH_NUM = 201,
	MPR_NUM = 202,
	MPR_FRAME_MODE = 203,

	MKI_SOST = 211,
	MKI_FRAME_MODE = 212,

	RM_7_ANT = 221,
	RM_7_LIT = 222,
	RM_7_FRAME_MODE = 223,

	KPRD_ANT = 231,
	KPRD_LIT = 232
};

//Запись сообщений в БД ТМ МЦА
class MCA_TM_Db_Writer : public QThread
{
	Q_OBJECT
public:
	MCA_TM_Db_Writer() : mca_tm_connected(false){};
	void run();
	~MCA_TM_Db_Writer() {};
private:
	std::unique_ptr<TMDBController> mca_ctrl;
	bool mca_tm_connected;
	QMutex msgs_mutex;
	QTimer* log_timer;
	std::vector<MsgFromTMDB> msgs;
public slots:
	void add_message_list_db(std::vector<MsgFromTMDB>& msg_list);
	void add_message_db(MsgFromTMDB& msg);
	void add_message(int tm_code, QVariant _data);
	void timer_timeout();
};

#endif