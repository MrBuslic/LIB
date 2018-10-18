#include "Perv_obr.h"

void Perv_obr::calc()
{
	
	// Объявление кадров
	//	unsigned short *ADDR_X, *ADDR_X2, *ADDR_F1, *ADDR_F, *ADDR_K;
	//	unsigned short *ADDR_TNP;
	int N_cadr = 5;
	int N;
	// Создание и задание управляющих и траекторных значений
	Par_com = new par_com_t;		// Параметры кадра
	Film_Param = new Film_Param_t;	// Параметры фильма
	// размеры строк
	Par_com->ny = 3072;
	Par_com->nx = 3072;
	// размеры и количество зон
	Par_com->Nzo = 6;
	Par_com->Nzs = 6;
	Par_com->Zstr = 512;
	Par_com->Zots = 512;

	Par_com->Q = 16384;
	// Параметры Тнп
	Par_com->nk = 8;
	Par_com->nf = 9;

	Par_com->d[0] = 3584;
	Par_com->d[1] = 2048;
	Par_com->d[2] = 2048;
	Par_com->d[3] = 0;

	// Создание кадров
	Film_Param->ADDR_X = (unsigned short *)malloc(Par_com->ny * Par_com->nx * sizeof (short));
	Film_Param->ADDR_X2 = (unsigned short *)malloc(Par_com->ny * Par_com->nx * sizeof (short));
	Film_Param->ADDR_F1 = (unsigned short *)malloc(Par_com->ny * Par_com->nx * sizeof (short));
	Film_Param->ADDR_F = (unsigned short *)malloc(Par_com->ny * Par_com->nx * sizeof (short));
	Film_Param->ADDR_K = (unsigned short *)malloc(Par_com->ny * Par_com->nx * sizeof (short));

	Film_Param->ADDR_TNP = (unsigned short *)malloc(Par_com->Q * Par_com->nk * Par_com->nf);

	Film_Param->ADDR_R1 = (struct_R1 *)malloc(Par_com->D);

	// временно заполняем новый кадр (единоразово)
	get_cadr(Par_com, Film_Param->ADDR_X);


	Par_com->a[0][0][0] = 972;	Par_com->a[0][0][0] = 1000;	Par_com->a[0][0][0] = 1025;	Par_com->a[0][0][0] = 1051;	Par_com->a[0][0][0] = 1221;	Par_com->a[0][0][0] = 16383;
	/*	959           1000           1010           1050           1192          16383
	959           1000           1010           1051           1194          16383
	960           1000           1009           1047           1186          16383



	/*
	Параметры кусочно-линейных преобразований

	Канал 1
	a
	972           1000           1025           1051           1221          16383
	959           1000           1010           1050           1192          16383
	959           1000           1010           1051           1194          16383
	960           1000           1009           1047           1186          16383
	b
	-7.0714285     12.2000000      1.7307692     -0.8294117     -0.0007254
	-2.3902439     14.7000000      2.1500000     -0.8873239     -0.0005924
	-2.3902439     14.6000000      2.1463414     -0.8881118     -0.0005925
	-2.4000000     15.5555555      2.3421052     -0.8920863     -0.0005922
	c
	7385         -11886          -1155           1536            524
	2804         -14286          -1610           1579            522
	2804         -14186          -1608           1581            522
	2816         -15140          -1807           1579            522
	Канал 2
	a
	957           1000           1057           1119           1364          16383
	937           1000           1017           1116           1319          16383
	936           1000           1018           1118           1324          16383
	939           1000           1017           1110           1309          16383
	b
	-5.6744186      6.6315789      0.6935483     -0.6571428     -0.0010653
	-1.9047619     10.2941176      1.0606060     -0.7241379     -0.0008629
	-1.8906250      9.9444444      1.0300000     -0.7184466     -0.0008632
	-1.9508196     10.3529411      1.0860215     -0.7286432     -0.0008624
	c
	5942          -6364            -87           1424            529
	2297          -9902           -512           1480            526
	2282          -9553           -479           1476            526
	2344          -9960           -535           1479            526
	Канал 3
	a
	932           1000           1128           1271           1615          16383
	899           1000           1032           1265           1550          16383
	898           1000           1032           1271           1558          16383
	902           1000           1030           1251           1530          16383
	b
	-4.2500000      3.4921875      0.3006993     -0.5174418     -0.0015574
	-1.4158415      6.5937500      0.4978540     -0.5789473     -0.0012809
	-1.4019607      6.5937500      0.4895397     -0.5783972     -0.0012816
	-1.4387755      6.9000000      0.5248868     -0.5878136     -0.0012118
	c
	4473          -3269            331           1371            538
	1785          -6225             66           1428            533
	1771          -6225             75           1432            533
	1810          -6529             37           1429            532
	Канал 4
	a
	890           1000           1287           1616           2071          16383
	837           1000           1059           1601           1983          16383
	834           1000           1060           1615           1998          16383
	842           1000           1057           1571           1946          16383
	b
	-3.0363636      1.7979094      0.1276595     -0.4197802     -0.0023057
	-1.0122699      4.1525423      0.2343173     -0.4712041     -0.0018750
	-1.0000000      4.1000000      0.2306306     -0.4725848     -0.0018769
	-1.0379746      4.2631578      0.2470817     -0.4800000     -0.0018009
	c
	3214          -1620            530           1414            550
	1359          -3806            344           1473            543
	1346          -3754            348           1483            543
	1386          -3915            330           1472            542
	Канал 5
	a
	819           1000           1642           2391           2937          16383
	731           1000           1111           2358           2831          16383
	728           1000           1113           2388           2862          16383
	740           1000           1107           2290           2757          16383
	b
	-2.0939226      0.9096573      0.0560747     -0.3663003     -0.0034954
	-0.6951672      2.5135135      0.1106655     -0.4059196     -0.0028040
	-0.6911764      2.4867256      0.1082352     -0.4050632     -0.0028844
	-0.7153846      2.5981308      0.1158072     -0.4111349     -0.0027153
	c
	2227           -777            625           1635            569
	1020          -2189            481           1699            558
	1015          -2163            485           1710            559
	1041          -2272            476           1682            556
	Канал 6
	a
	700           1000           2436           4134           4686          16383
	554           1000           1213           4060           4569          16383
	547           1000           1217           4126           4635          16383
	568           1000           1205           3905           4416          16383
	b
	-1.4100000      0.4526462      0.0253239     -0.3677536     -0.0057279
	-0.4708520      1.4835680      0.0516332     -0.3889980     -0.0046554
	-0.4635761      1.4562211      0.0508765     -0.3889980     -0.0047667
	-0.4814814      1.5268292      0.0544444     -0.3874755     -0.0045124
	c
	1499           -364            677           2302            606
	773          -1182            555           2344            588
	766          -1154            556           2371            590
	785          -1223            551           2277            586
	Канал 7
	a
	500           1000           4215           8048           8443          16383
	257           1000           1415           7883           8289          16383
	246           1000           1422           8032           8432          16383
	281           1000           1397           7536           7954          16383
	b
	-0.9360000      0.2230171      0.0114792     -0.4911392     -0.0124685
	-0.3122476      0.8506024      0.0239641     -0.4778325     -0.0101309
	-0.3090185      0.8388625      0.0234493     -0.4825000     -0.0104389
	-0.3212795      0.8841309      0.0250855     -0.4641148     -0.0094910
	c
	980           -179            713           4758            716
	592           -571            599           4555            678
	588           -560            600           4663            683
	602           -603            597           4284            667
	Канал 8
	a
	170           1000           8202          16383          16383          16383
	1           1000           1793          15975          16123          16383
	1           1000           1808          16383          16383          16383
	1           1000           1760          15219          15315          16383
	b
	-0.6156626      0.1088586      0.0051338              -              -
	-0.2542542      0.4905422      0.0114229     -1.0675675     -0.5346153
	-0.2542542      0.4814356      0.0111835              -              -
	-0.2522522      0.5078947      0.0120365     -1.4375000     -0.1479400
	c
	617           -108            743              -              -
	512           -233            627          17863           9271
	512           -223            627              -              -
	512           -248            625          22685           2936
	*/



	// DateTime - члены 
	// цикл по кадрам - запуск функции обработки
	for (N = 0; N < N_cadr; N++){
		Obr_Perv_main(Film_Param->ADDR_X, Par_com, N, Film_Param, Film_Param->ADDR_R1);
	}

	//richTextBox_output->Text = "Обработка выполнена";

	free(Film_Param->ADDR_X);
	free(Film_Param->ADDR_X2);
	free(Film_Param->ADDR_F1);
	free(Film_Param->ADDR_F);
	free(Film_Param->ADDR_K);
	free(Film_Param->ADDR_TNP);
}

void Perv_obr::get_cadr(par_com_t *par_com, unsigned short *ADDR_X)
{
	int i, k;
	//	FileStream^ file;
	//	int N1; 
	int size = Par_com->ny * Par_com->nx;// * sizeof (short);
	/*
	if (filename != ""){
	//Считываем файл для преобразования
	try {
	file = gcnew FileStream(filename, FileMode::Open);
	} catch (Exception^) {
	richTextBox_output->Text = "Ошибка открытия файла: " + filename + "\r\n";
	return;
	}

	N1 = (int) file->Length / size;
	//Закрываем файл
	file->Close();
	}
	else {
	richTextBox_output->Text += "Кадр не задан\r\n";
	return;
	}
	*/
	for (i = 0, k = 0; i < size; i++, k++){
		ADDR_X[i] = k;
		if (k == par_com->Q) k = 0;
	}
	return;
}

int Perv_obr::Obr_Perv_main(
	// Вход
	unsigned short *ADDR_X
	, par_com_t *Par_com		// Параметры кадра
	, int N_kadr				// номер текущего кадра
	, Film_Param_t *Film_Param	// Параметры фильма
	// Выход
	, struct_R1 *ADDR_R1		// Массив R1
	)
{


	//	int i;


	if (N_kadr == 0){
		// 0й кадр - создаем фон
		memcpy(Film_Param->ADDR_F, Film_Param->ADDR_X, Par_com->ny * Par_com->nx * sizeof (short));
	}
	// не 0й кадр, обычная обработка
	else {
		MezhKadr(Par_com, Film_Param->ADDR_X, Film_Param->ADDR_F, Film_Param->ADDR_X2);
		Filtration(Par_com, Film_Param->ADDR_TNP, Film_Param->ADDR_X, Film_Param->ADDR_F1, Film_Param->ADDR_K);


	}



	return (0);
}

int Perv_obr::MezhKadr(
	par_com_t *Par_com		// Параметры кадра
	// Вход
	, unsigned short *ADDR_X			// Входной кадр после вычитания карты темнового тока
	, unsigned short *ADDR_F			// Входная карта фона
	// Выход
	, unsigned short *ADDR_X2			// Выходной кадр
	)
{
	int i, j; 		// Ввод номера строки и номера отсчета в строке информационного кадра 

	int i_max = Par_com->ny;     // границы номеров строк 
	int j_max = Par_com->nx;     // границы номеров отсчетов


	// цикл по строкам
	for (i = 0; i < i_max; i++){
		// цикл по отсчетам
		for (j = 0; j < j_max; j++) {
			ADDR_X2[i*j_max + j] = ADDR_X[i*j_max + j] - ADDR_F[i*j_max + j] + Par_com->X0;
			// Проверка на границы минимума и максимума
			if (ADDR_X2[i*j_max + j] < 0)
				ADDR_X2[i*j_max + j] = 0;
			if (ADDR_X2[i*j_max + j] > Par_com->Q)
				ADDR_X2[i*j_max + j] = Par_com->Q;
		} // по отсчетам
	} // по строкам

	return (0);
}

int Perv_obr::Filtration(
	// вход
	par_com_t *Par_com	// Параметры кадра
	, unsigned short *ADDR_TNP		// Таблица нелинейных преобразований
	, unsigned short *ADDR_X		// входной кадр

	// выход
	, unsigned short *ADDR_F1	// Выходной кадр после фильтрации
	, unsigned short *ADDR_K		// Карта каналов

	)
{
	int i, j;//, k;
	/*
	формат таблицы нелинейных преобразований
	[амплитуда][номер функции][номер канала]
	*/
	unsigned short *Tnp = ADDR_TNP;
	unsigned short *addr_x = ADDR_X;
	unsigned short *addr_F1 = ADDR_F1;
	unsigned short *addr_k = ADDR_K;

	unsigned short *ampl;

	//	int addr;

	ampl = (unsigned short *)malloc(Par_com->nk*sizeof(short));

	// Очистка массива F1 для дальнейшей работы
	for (j = 0; j < Par_com->nx; j++){
		addr_F1[j] = 0;
	}
	for (i = 1; i < Par_com->ny; i++){
		memcpy(&addr_F1[i*Par_com->nx], addr_F1, Par_com->ny * Par_com->nx * sizeof (short));
	}

	/*
	// цикл по всем отсчетам кадра (кроме первой и последней строки, первого и последнего отсчета)
	for (i = 1; i < (Par_com->ny-1); i++){
	for (j = 1; j < (Par_com->nx-1); j++){
	// цикл по каналам
	for (k = 0; k < Par_com->nk; k++){
	ampl[k] = Par_com->d[0];
	// -1 строка
	//ampl[k] = Tnp[ (addr_x[(i-1)*Par_com->nx + j-1])*Par_com->nk*Par_com->nf  + 0*Par_com->nk + k] ;//+
	// -1 -1
	// поправить коэффициенты
	addr = (i-1)*Par_com->nx + j-1;
	if (addr_x[addr] < a[0][0][k]){
	ampl[k] += Par_com->Qt/2;
	} else if (addr_x[addr] < a[4][1][k]){
	ampl[k] += (int) (addr_x[addr] * b[3][0][k] + c[4][0][k]);
	} else if (addr_x[addr] < a[4][2][k]){
	ampl[k] += (int) (addr_x[addr] * b[4][1][k] + c[4][1][k]);
	} else if (addr_x[addr] < a[4][3][k]){
	ampl[k] += (int) (addr_x[addr] * b[4][2][k] + c[4][2][k]);
	} else if (addr_x[addr] < a[4][4][k]){
	ampl[k] += (int) (addr_x[addr] * b[4][3][k] + c[4][3][k]);
	} else if (addr_x[addr] < a[4][5][k]){
	ampl[k] += (int) (addr_x[addr] * b[4][4][k] + c[4][4][k]);
	} else {
	ampl[k] += Par_com->Qt/2;
	}
	// -1 0
	addr++;
	if (addr_x[addr] < a[0][0][k]){
	ampl[k] += Par_com->Qt/2;
	} else if (addr_x[addr] < a[0][1][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][0][k] + c[0][0][k]);
	} else if (addr_x[addr] < a[0][2][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][1][k] + c[0][1][k]);
	} else if (addr_x[addr] < a[0][3][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][2][k] + c[0][2][k]);
	} else if (addr_x[addr] < a[0][4][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][3][k] + c[0][3][k]);
	} else if (addr_x[addr] < a[0][5][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][4][k] + c[0][4][k]);
	} else {
	ampl[k] += Par_com->Qt/2;
	}
	// -1 +1
	addr++;
	if (addr_x[addr] < a[0][0][k]){
	ampl[k] += Par_com->Qt/2;
	} else if (addr_x[addr] < a[0][1][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][0][k] + c[0][0][k]);
	} else if (addr_x[addr] < a[0][2][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][1][k] + c[0][1][k]);
	} else if (addr_x[addr] < a[0][3][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][2][k] + c[0][2][k]);
	} else if (addr_x[addr] < a[0][4][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][3][k] + c[0][3][k]);
	} else if (addr_x[addr] < a[0][5][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][4][k] + c[0][4][k]);
	} else {
	ampl[k] += Par_com->Qt/2;
	}
	// текущая строка
	// 0 -1
	addr = i*Par_com->nx + j-1;
	if (addr_x[addr] < a[0][0][k]){
	ampl[k] += Par_com->Qt/2;
	} else if (addr_x[addr] < a[0][1][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][0][k] + c[0][0][k]);
	} else if (addr_x[addr] < a[0][2][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][1][k] + c[0][1][k]);
	} else if (addr_x[addr] < a[0][3][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][2][k] + c[0][2][k]);
	} else if (addr_x[addr] < a[0][4][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][3][k] + c[0][3][k]);
	} else if (addr_x[addr] < a[0][5][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][4][k] + c[0][4][k]);
	} else {
	ampl[k] += Par_com->Qt/2;
	}
	// 0 0
	addr++;
	if (addr_x[addr] < a[0][0][k]){
	ampl[k] += Par_com->Qt/2;
	} else if (addr_x[addr] < a[0][1][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][0][k] + c[0][0][k]);
	} else if (addr_x[addr] < a[0][2][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][1][k] + c[0][1][k]);
	} else if (addr_x[addr] < a[0][3][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][2][k] + c[0][2][k]);
	} else if (addr_x[addr] < a[0][4][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][3][k] + c[0][3][k]);
	} else if (addr_x[addr] < a[0][5][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][4][k] + c[0][4][k]);
	} else {
	ampl[k] += Par_com->Qt/2;
	}
	// 0 +1
	addr++;
	if (addr_x[addr] < a[0][0][k]){
	ampl[k] += Par_com->Qt/2;
	} else if (addr_x[addr] < a[0][1][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][0][k] + c[0][0][k]);
	} else if (addr_x[addr] < a[0][2][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][1][k] + c[0][1][k]);
	} else if (addr_x[addr] < a[0][3][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][2][k] + c[0][2][k]);
	} else if (addr_x[addr] < a[0][4][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][3][k] + c[0][3][k]);
	} else if (addr_x[addr] < a[0][5][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][4][k] + c[0][4][k]);
	} else {
	ampl[k] += Par_com->Qt/2;
	}
	// +1 строка
	// +1 -1
	addr = (i+1)*Par_com->nx + j-1;
	if (addr_x[addr] < a[0][0][k]){
	ampl[k] += Par_com->Qt/2;
	} else if (addr_x[addr] < a[0][1][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][0][k] + c[0][0][k]);
	} else if (addr_x[addr] < a[0][2][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][1][k] + c[0][1][k]);
	} else if (addr_x[addr] < a[0][3][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][2][k] + c[0][2][k]);
	} else if (addr_x[addr] < a[0][4][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][3][k] + c[0][3][k]);
	} else if (addr_x[addr] < a[0][5][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][4][k] + c[0][4][k]);
	} else {
	ampl[k] += Par_com->Qt/2;
	}
	// +1 0
	addr++;
	if (addr_x[addr] < a[0][0][k]){
	ampl[k] += Par_com->Qt/2;
	} else if (addr_x[addr] < a[0][1][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][0][k] + c[0][0][k]);
	} else if (addr_x[addr] < a[0][2][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][1][k] + c[0][1][k]);
	} else if (addr_x[addr] < a[0][3][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][2][k] + c[0][2][k]);
	} else if (addr_x[addr] < a[0][4][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][3][k] + c[0][3][k]);
	} else if (addr_x[addr] < a[0][5][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][4][k] + c[0][4][k]);
	} else {
	ampl[k] += Par_com->Qt/2;
	}
	// +1 +1
	addr++;
	if (addr_x[addr] < a[0][0][k]){
	ampl[k] += Par_com->Qt/2;
	} else if (addr_x[addr] < a[0][1][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][0][k] + c[0][0][k]);
	} else if (addr_x[addr] < a[0][2][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][1][k] + c[0][1][k]);
	} else if (addr_x[addr] < a[0][3][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][2][k] + c[0][2][k]);
	} else if (addr_x[addr] < a[0][4][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][3][k] + c[0][3][k]);
	} else if (addr_x[addr] < a[0][5][k]){
	ampl[k] += (int) (addr_x[addr] * b[0][4][k] + c[0][4][k]);
	} else {
	ampl[k] += Par_com->Qt/2;
	}
	} // по каналам
	// ищем максимум
	addr = i*Par_com->nx + j;
	addr_F1[addr] = ampl[0];
	for  (k = 1; k < Par_com->nk; k++){
	if (ampl[k] > addr_F1[addr]) addr_F1[addr] = ampl[k];
	}
	} // по отсчетам
	} // по строкам
	*/


	return (0);
}

void Perv_obr::CadrToQ10()
{
	int i;
	int N_Cadr;
	int size;
	//FileStream^ file;
	QByteArray array3;
	QByteArray byte_array;
	QByteArray picture_array;
	//String^ FileNameToSave;


	Par_com = new par_com_t;

	if (rezhim == "SHPK"){
		Par_com->ny = 2038;
		Par_com->nx = 4608;
	}
	else if (rezhim == "UPK"){
		Par_com->ny = 1528;
		Par_com->nx = 4608;
	}

	size = Par_com->nx * Par_com->ny * sizeof (unsigned short);

	//richTextBox_output->Text = "Начало преобразования формата Cadr в Q10" + "\r\n";

	//picture_array = gcnew array <unsigned short>(size / 2);
	
	//picture_array.resize(size / 2);
	//picture_array.fill(0);
	//byte_array.resize(size);
	//byte_array.fill(0);

	// подсчитываем количество кадров
	if (filename != ""){
		//Считываем файл для преобразования
		QFile file(filename);
		if (!file.open(QIODevice::ReadOnly))
		{
			//richTextBox_output->Text = "Ошибка открытия файла: " + filename + "\r\n";
			return;
		}
		N_Cadr = (int)file.size() / size;
		//Закрываем файл
		file.close();

	}

	//richTextBox_output->Text += "Всего " + N_Cadr + " кадров \r\n";

	QFile file(filename);
	if (!file.open(QIODevice::ReadOnly))
	{
		//richTextBox_output->Text = "Ошибка открытия файла: " + filename + "\r\n";
		return;
	}
	QDataStream stream(&file);
	// цикл по кадрам
	for (i = 0; i < N_Cadr; i++){
		// считываем текущий кадр
		/*		GetCadr (i, picture_array);
		// Записываем текущий кадр
		SaveCadrQ10 (i, picture_array);
		*/
		if (filename != "")
		{
			//Считываем файл для преобразования
	
			//file = gcnew FileStream(filename, FileMode::Open);

			//Создаем массив для чтения из файла
			int size = Par_com->nx*Par_com->ny * 2;
			if (i*size > file.size())
				return;
			file.seek(i*size);
			byte_array = file.read(size);
			//stream >> byte_array;
			
			array3.resize(48);

			if (rezhim == "SHPK"){
				// формирование "заголовка" (скопированы из настоящего q10)
				array3[0] = 0x05;
				array3[1] = 0xf6;
				array3[2] = 0x07;
				array3[3] = 0x00;
				array3[4] = 0x00;
				array3[5] = 0x00;
				array3[6] = 0x12;
				array3[7] = 0x00;
				array3[8] = 0x00;
				array3[9] = 0x00;
				array3[10] = 0x00;
				array3[11] = 0x00;
				array3[12] = 0x00;
				array3[13] = 0x00;
				array3[14] = 0x00;
				array3[15] = 0x00;
				array3[16] = 0x00;
				array3[17] = 0x00;
				array3[18] = 0x00;
				array3[19] = 0x00;
				array3[20] = 0x00;
				array3[21] = 0x00;
				array3[22] = 0x00;
				array3[23] = 0x00;
				array3[24] = 0x00;
				array3[25] = 0x00;
				array3[26] = 0x00;
				array3[27] = 0x00;
				array3[28] = 0x00;
				array3[29] = 0x00;
				array3[30] = 0xda;
				array3[31] = 0x07;
				array3[32] = 0x0c;
				array3[33] = 0x00;
				array3[34] = 0x16;
				array3[35] = 0x00;
				array3[36] = 0x06;
				array3[37] = 0x00;
				array3[38] = 0x1e;
				array3[39] = 0x00;
				array3[40] = 0xd1;
				array3[41] = 0x22;
				array3[42] = 0xdb;
				array3[43] = 0xf9;
				array3[44] = 0x7e;
				array3[45] = 0x6a;
				array3[46] = 0x30;
				array3[47] = 0x40;
			}
			else if (rezhim == "UPK"){
				array3[0] = 0x04;
				array3[1] = 0xf8;
				array3[2] = 0x05;
				array3[3] = 0x00;
				array3[4] = 0x00;
				array3[5] = 0x00;
				array3[6] = 0x12;
				array3[7] = 0x00;
				array3[8] = 0x00;
				array3[9] = 0x00;
				array3[10] = 0x00;
				array3[11] = 0x00;
				array3[12] = 0x00;
				array3[13] = 0x00;
				array3[14] = 0x00;
				array3[15] = 0x00;
				array3[16] = 0x00;
				array3[17] = 0x00;
				array3[18] = 0x00;
				array3[19] = 0x00;
				array3[20] = 0x00;
				array3[21] = 0x00;
				array3[22] = 0x0c;
				array3[23] = 0xbe;
				array3[24] = 0x40;
				array3[25] = 0x7b;
				array3[26] = 0xbb;
				array3[27] = 0x46;
				array3[28] = 0xbf;
				array3[29] = 0xbf;
				array3[30] = 0xdb;
				array3[31] = 0x07;
				array3[32] = 0x06;
				array3[33] = 0x00;
				array3[34] = 0x16;
				array3[35] = 0x00;
				array3[36] = 0x01;
				array3[37] = 0x00;
				array3[38] = 0x18;
				array3[39] = 0x00;
				array3[40] = 0xd3;
				array3[41] = 0x4d;
				array3[42] = 0x62;
				array3[43] = 0x10;
				array3[44] = 0x58;
				array3[45] = 0x19;
				array3[46] = 0x4a;
				array3[47] = 0x40;
			}

			// сохранение
			/*	for (i = 0, j = 0; i < picture_array->Length/2; i=i+2){
			//	 picture_array[i++] = byte_array[2*i] + 256*byte_array[2*i + 1]
			byte_array[j++] = (unsigned char)picture_array[i];
			byte_array[j++] = (unsigned char)(picture_array[i]/256);
			}
			*/
			QString FileNameToSave1 = QString("%1/%2.q10").arg(FileNameToSave).arg(QString::number(i + 1));
			
			QFile fileW(FileNameToSave1);
			fileW.open(QIODevice::WriteOnly);
			QDataStream streamW(&fileW);
			streamW.setByteOrder(QDataStream::LittleEndian);
			streamW.setFloatingPointPrecision(QDataStream::SinglePrecision);
			//streamW << array3 << byte_array;
			streamW.writeRawData(array3.data(), array3.size());
			streamW.writeRawData(byte_array.data(), byte_array.size());
			//file = gcnew FileStream(FileNameToSave, FileMode::Create);
			//file->Write(array3, 0, array3->Length);
			//file->Write(byte_array, 0, byte_array->Length);
			fileW.close();
			
			//richTextBox_output->Text += i + " кадр записан." + "\r\n";
		}
	}



}/*
private: System::Void button_SaveFile_Click(System::Object^  sender, System::EventArgs^  e) {
}
private: System::Void openFileDialog_FileOk(System::Object^  sender, System::ComponentModel::CancelEventArgs^  e) {
}
private: System::Void checkBox_SaveToOrigin_CheckedChanged(System::Object^  sender, System::EventArgs^  e) {
			 if (checkBox_SaveToOrigin->Checked == true){
				 FolderToSave = FolderToSave2;
			 }
			 else {
				 FolderToSave = FolderToSave3;
			 }
}
}*/