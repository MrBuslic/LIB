#include "OKReader.h"

int OKController::encodeAddrPassData( const unsigned char pass, const unsigned char addr,
	const unsigned char sAddr, const unsigned char wordNum )
{
	if ((addr > 33) || (sAddr > 33) || (wordNum > 33))
		throw std::invalid_argument("Wrong address range");

	return (pass << 24) | (addr << 16) | (sAddr << 8) | wordNum;
}

int OKController::encodeAddrData(const unsigned char addr, const unsigned char sAddr, 
	const unsigned short wordNum)
{
	return encodeAddrPassData(wordNum / MAX_SADDR_WORDS, addr, sAddr, wordNum % MAX_SADDR_WORDS);
}

int OKController::getHashForDescr(const OKDesc* descr)
{
	int wordNum = static_cast<unsigned char>(descr->get<2>()) - 1; // в таблице номера слов с 1
	return encodeAddrData(static_cast<unsigned char>(descr->get<0>()), 
		static_cast<unsigned char>(descr->get<1>()), wordNum);
}

//////////////////////////////////////////////////////////////////////////

OKDATA::OKDATA(unsigned short low_bit, unsigned short hi_bit, const QString& comment, const std::vector<OK_CONSTANT>& data)
{
	bits.first = low_bit;
	bits.second = hi_bit;
	full_comment = comment;
	conts = data;
}

const OKDesc* OKController::getDescByNom(int num)
{
	try
	{
		return getDescByNomStrict(num);
	}
	catch (const std::exception&)
	{
		return guessDescByNom(num);
	}
}

const OKDesc* OKController::getDescByNomStrict(int num) const
{
	//int	tmp_num = (num * -1) + 1;
	//OKS::const_iterator itr = oks.find(tmp_num);
	//if(itr == oks.end())
 //       throw std::logic_error(QString("Обращение к несуществующему ОК %1")\
	//	.arg(tmp_num).toLocal8Bit());

	//return &itr->second;
	OKS::const_iterator itr = oks.find(num);
	if(itr == oks.end())
	       throw std::logic_error(QString("Обращение к несуществующему ОК %1")\
			.arg(num).toLocal8Bit());

return &itr->second;
}

const OKDesc* OKController::guessDescByNom(int num)
{
	OKS::const_iterator itr = dynamic_oks.find(num);
	if(itr != dynamic_oks.end())
		return &itr->second;

	// ищем и формируем новую запись про ОК
	const OKDesc* desc = nullptr;
	int tmpId = num - 1;
	for (; tmpId > num - MAX_OK_UNWIND; --tmpId)
	{
		try
		{
			desc = getDescByNomStrict(tmpId);
			break;
		}
		catch (const std::exception&)
		{
			// pass
		}
	}
	try
	{
		if (desc == nullptr)
			throw std::logic_error(QString("Обращение к несуществующему ОК %1"
				"(попытка подобрать однобитный не удалась)").arg(num).toLocal8Bit());
	}
	catch (...)
	{
		//something
	}

	int okOffset = (tmpId - num);

	OKDATA newDescData = desc->get<3>();

	int newOkBound = newDescData.bits.first - okOffset;
	newDescData.bits = std::make_pair(newOkBound, newOkBound);

	newDescData.full_comment = QString("автосгенерирован из векторного сигнала ОК %1")\
		.arg(num);

	dynamic_oks[num] = OKDesc(desc->get<0>(), desc->get<1>(), desc->get<2>(), 
		newDescData, desc->get<4>(), desc->get<5>());

	return &dynamic_oks.find(num)->second;
}

void OKController::checkOKNumsValid(const QVariantList& OKS) const
{
	QString msg = "";
	QVariantList::const_iterator nums_itr = OKS.constBegin();
	for(; nums_itr != OKS.constEnd(); ++nums_itr)
	{
		OKS::const_iterator itr = oks.find(nums_itr->toInt() & 0xFBFF/*Для очистки 10го бита ОКК*/); // HACKHACK: hedger: зачем это нужно?
		if(itr == oks.end())
			msg += QString("Недействительный номер ОК %1\r\n")\
			.arg(nums_itr->toInt());
	}
	if(msg != "")
        throw std::logic_error(msg.toLocal8Bit());
}

QString OKController::getOKName(int okNumber) const
{
	auto it = ok2name.left.find(okNumber);
	if (it == ok2name.left.end())
        throw std::logic_error(QString("Недействительный номер ОК %1")\
		.arg(okNumber).toLocal8Bit());
	else if (it->second.startsWith("__"))
        throw std::logic_error(QString("Для ОК с номером %1 имя не предусмотрено")\
		.arg(okNumber).toLocal8Bit());

	return it->second;
}

int OKController::getOKNumber(const QString& name) const
{
	auto it = ok2name.right.find(name);
	if (it == ok2name.right.end())
        throw std::logic_error(QString("Имя %1 отсутствует в таблице ОК")\
		.arg(name).toLocal8Bit());

	return it->second;
}

int OKController::getMaxWordNumber(const unsigned char addr, const unsigned char saddr) const
{
	auto it = addr_words.find(encodeAddrData(addr, saddr, 0));
	if (it == addr_words.end())
		return -1; // FIXME
	//throw std::exception(QString("Для А/ПА %1/%2 отсутствуют сигналы ОК")\
	//.arg(addr).arg(saddr).toLocal8Bit());

	return it->second;
}

int OKController::getDeviceID(const QString& devName) const
{
	auto it = dev_names.find(devName);
	if(it == dev_names.end())
        throw std::logic_error((QString("Не найдено описание устройства %1")\
		.arg(devName)).toLocal8Bit());

	return it->second;
}

int OKController::getOkDevice(const int ok_num) const
{
	auto it = OKController::ok_devs.find(ok_num);
	if(it != OKController::ok_devs.end())
        throw std::logic_error((QString("Не найден ОК %1")\
		.arg(ok_num)).toLocal8Bit());
	return it->second;
}

int OKController::getM4MessagePartInfo(int msgNum, int wordNum)
{
	auto it = m4_words.find(encodeCbkMsgHash(msgNum, wordNum));
	if (it == m4_words.end())
		return 0; // FIXME: hedger: вернуть
		//throw std::invalid_argument("Указанный фрагмент сообщения ЦБК не определён!");
	
	return it->second;
}

void OKController::getDeviceOKs(int dev_id, std::vector<int>& ok_vect) const
{
	ok_vect.clear();
	std::for_each(ok_devs.begin(), ok_devs.end(),
						[dev_id, &ok_vect](const std::pair<int, int >& itr) {
						if (itr.second == dev_id)
							ok_vect.push_back(itr.first);
				});
}

OK_CONSTANT::OK_CONSTANT(unsigned int constant, const QString& const_name) : m_const(constant)
{
	name = const_name;
}
