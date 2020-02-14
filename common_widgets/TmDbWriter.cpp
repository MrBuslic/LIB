#include "TmDbWriter.h"
#include "instruments.h"

void MCA_TM_Db_Writer::run()
{
	//SettingsManager sett("Cometa", "СПО АИК");
	mca_ctrl = std::make_unique<MongoTMDBController_v3>("tm_mca_db", "ТМ МЦА");
	QString conn = instr::GetIpFromSettings("tm_MCA_db");
	mca_tm_connected = mca_ctrl->tryConnect("", conn, false);
	log_timer = new QTimer;
	log_timer->setInterval(500);
	connect(log_timer, &QTimer::timeout, this, &MCA_TM_Db_Writer::timer_timeout, Qt::DirectConnection);
	log_timer->start();
	exec();
}

void MCA_TM_Db_Writer::add_message_list_db(std::vector<MsgFromTMDB>& msg_list)
{
	QMutexLocker lock(&msgs_mutex);
	if (msg_list.empty())
		return;
	std::copy(msg_list.begin(), msg_list.end(), std::back_inserter(msgs));
}

void MCA_TM_Db_Writer::add_message_db(MsgFromTMDB& msg)
{
	QMutexLocker lock(&msgs_mutex);
	msgs.push_back(msg);
}

void MCA_TM_Db_Writer::add_message(int tm_code, QVariant _data)
{
	MsgFromTMDB tmp_msg;
	tmp_msg.dt = (long long)(QDateTime::currentMSecsSinceEpoch());
	tmp_msg.tm_code = tm_code;
	tmp_msg.value = _data;
	add_message_db(tmp_msg);
}

void MCA_TM_Db_Writer::timer_timeout()
{
	std::vector<MsgFromTMDB> tmp_msgs;
	{
		QMutexLocker lock(&msgs_mutex);
		if (msgs.empty())
			return;
		tmp_msgs.swap(msgs);
	}
	log_timer->stop();
	if (mca_tm_connected && mca_ctrl->isConnected())
		mca_ctrl->insertTMData(tmp_msgs);
	log_timer->start();
}