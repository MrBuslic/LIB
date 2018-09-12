#include <QCoreApplication>
#include <QFile>
#include <QTextStream>
#include <QString>
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    QFile tmp_file("d:/contacts.vcf");
    QTextStream tmp_stream(&tmp_file);
    tmp_file.open(QIODevice::ReadOnly);

    QFile out_file("d:/contacts_out.vcf");
    QTextStream out_stream(&out_file);
    out_file.open(QIODevice::WriteOnly);

    QStringList found_list;
    QStringList cur_list;

    QString cur_tel = "";
    QString tmp_str;
    while(!tmp_stream.atEnd())
    {
        tmp_str = tmp_stream.readLine();
        cur_list << tmp_str;
        if (tmp_str.contains("TEL;CELL"))
        {
            cur_tel = tmp_str.right(tmp_str.length()-1-tmp_str.lastIndexOf(QChar(':')));
        }
        if (tmp_str.contains("END:VCARD"))
        {
            if ((cur_tel != "") && !found_list.contains(cur_tel))
            {
                found_list << cur_tel;
                foreach (QString str, cur_list)
                {
                    out_stream << str << "\r\n";
                }
            }
            cur_list.clear();
            cur_tel = "";
        }
    }
    tmp_file.close();
    out_file.close();
    return a.exec();
}
