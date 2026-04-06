#include <iostream>
#include <libpq-fe.h>
#include <string>

using namespace std;

int main() {

	const char* conninfo = "host=localhost dbname = fraud_db user= postgres password=YOUR_PASSWORD_HERE";

	PGconn* conn = PQconnectdb(conninfo);
	if (PQstatus(conn) != CONNECTION_OK) {
		cout << "HATA! Veritabanina baglanamadik!";
		cout << "\n\n";
		PQfinish(conn);
		return 1;
		}
	cout << "Baglanti basarili!";
	cout << "\n\n";



	PGresult* res = PQexec(conn, "SELECT time_step , amount , v14 FROM credit_card_data WHERE class=1");

	if (PQresultStatus(res) != PGRES_TUPLES_OK) {
		cout << "Sorgu hatasi : " << PQerrorMessage(conn);
		PQclear(res);
		return 1;
	}

	int satirSayisi = PQntuples(res);
	cout << "Toplam " << satirSayisi << "adet dolandiricilik vakasi bulundu!"<<"\n\n";

	cout << "----HIRSIZLIK VAKALARI LISTESI----"<<"\n";
	cout << "----------------------------------"<< "\n";

	cout << " NO\tZAMAN\tMIKTAR\tV14\n";

	double toplamV14 = 0;
	for (int i = 0; i < satirSayisi; i++) {
		string zaman = PQgetvalue(res, i, 0);
		string miktar = PQgetvalue(res, i, 1);
		string v14_metin = PQgetvalue(res, i, 2);
		double v14_sayi = stod(v14_metin);

		toplamV14 = toplamV14 + stod(v14_metin);

		cout << i + 1 << "\t" << zaman << "\t" << miktar << "\t" << v14_metin;
		cout << "\n\n";

	}

	cout << "------------------------------"<<"\n";
	double ortalamaV14 = toplamV14 / satirSayisi;
	cout << "ARASTIRMA ANALIZI : Ortalama V14 degeri : " << ortalamaV14 <<"\n\n";

	cout << "----RANDOM TEST ASAMASI----"<<"\n";
	cout << "----------------------------"<<"\n";
	cout << "NO \t GERCEK v14 \t GERCEK TAHMIN \t ALGORITMA TAHMINI"<<"\n";
	
	PGresult* resTest = PQexec(conn, "SELECT class , v14 FROM credit_card_data ORDER BY class DESC LIMIT 1000 ");

	if (PQresultStatus(resTest) == PGRES_TUPLES_OK) {

		int testAdet = PQntuples(resTest);
		for (int j = 0; j < testAdet; j++) {
			string gercekClass = PQgetvalue(resTest, j, 0);
			string v14Degeri = PQgetvalue(resTest, j, 1);
			double v14Sayi = stod(v14Degeri);

			cout << j + 1 << "\t";

			cout << v14Sayi << "\t\t";

			if (gercekClass == "1") {
				cout << "FRAUD" << "\t\t";
			}
			else {
				cout << "NORMAL" << "\t\t";
			}


			//algoritma tahminini bu tabloya aktarıyorum.

			if (v14Sayi < -4) {
				cout << "SUPHELI";
			}
			else {
				cout << "TEMIZ";
			}
			cout << "\n";
		}
	}
		PQclear(res);
		PQclear(resTest);
		PQfinish(conn);
		return 0;

	}
