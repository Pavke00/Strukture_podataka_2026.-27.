/*
6. Napisati program koji cita datoteku racuni.txt u kojoj su zapisani nazivi svih datoteka koji
predstavljaju pojedini racun. Na pocetku svake datoteke je zapisan datum u kojem vremenu je
racun izdat u formatu YYYY-MM-DD. Svaki sljedeci red u datoteci predstavlja artikl u formatu
naziv, kolicina, cijena. Potrebno je formirati vezanu listu racuna sortiranu po datumu. Svaki cvor
vezane liste sadrzava vezanu listu artikala sortiranu po nazivu artikla. Nakon toga potrebno je
omoguciti upit kojim ce korisnik saznati koliko je novaca sveukupno potroseno na specificni
artikl u odredenom vremenskom razdoblju i u kojoj je kolicini isti kupljen.

Dodatni dio:
a) Statistika artikla - uz glavni upit ispisuje prosjecnu, najnizu i najvisu cijenu
   te datum najjeftinije kupnje.
b) Top artikl u razdoblju - privremena sortirana lista u kojoj se isti artikli zbrajaju.
*/

// header guard: ako je receipts.h vec ukljucen, preskoci ga (da se nista ne definira dvaput)
#ifndef RECEIPTS_H
#define RECEIPTS_H

#define RECEIPTS_FILE ("racuni.txt")
#define MAX_NAME (50)
#define DATE_LENGTH (11)	// "YYYY-MM-DD" = 10 znakova + '\0'

// 0 = sve OK, pozitivno = korisnicka greska, negativno = sistemska greska
#define SUCCESS (0)
#define NOT_FOUND (1)
#define FILE_NOT_OPENED (-1)
#define MALLOC_ERROR (-2)

// ARTIKL = cvor u maloj (okomitoj) listi unutar jednog racuna
struct _Article;
typedef struct _Article* ArticlePosition;
typedef struct _Article
{
	char name[MAX_NAME];
	int quantity;
	double price;			// cijena za JEDAN komad
	ArticlePosition next;	// sljedeci artikl po abecedi
} Article;

// RACUN = cvor u glavnoj (vodoravnoj) listi
struct _Receipt;
typedef struct _Receipt* ReceiptPosition;
typedef struct _Receipt
{
	char date[DATE_LENGTH];
	Article articleHead;	// head liste artikala - obicna varijabla UNUTAR racuna, nije pokazivac
	ReceiptPosition next;	// sljedeci racun po datumu
} Receipt;

// cvor privremene liste za b) - jedan artikl sa zbrojem sa SVIH racuna
struct _ArticleSum;
typedef struct _ArticleSum* SumPosition;
typedef struct _ArticleSum
{
	char name[MAX_NAME];
	int quantity;			// ukupna kolicina
	double money;			// ukupno potroseno (kolicina * cijena, zbrojeno)
	SumPosition next;
} ArticleSum;

// stvaranje cvorova
ReceiptPosition createReceipt(char* date);
ArticlePosition createArticle(char* name, int quantity, double price);

// sortirano umetanje
int insertReceiptSorted(ReceiptPosition head, ReceiptPosition newReceipt);
int insertArticleSorted(ArticlePosition head, ArticlePosition newArticle);

// citanje datoteka
int readReceiptFile(char* fileName, ReceiptPosition head);
int readAllReceipts(char* fileName, ReceiptPosition head);

// ispis i upiti
int printAllReceipts(ReceiptPosition first);
int queryArticle(ReceiptPosition first, char* name, char* dateFrom, char* dateTo);
int findTopArticle(ReceiptPosition first, char* dateFrom, char* dateTo);
int addToSum(SumPosition head, char* name, int quantity, double money);

// oslobadanje memorije
int deleteArticles(ArticlePosition head);
int deleteSumList(SumPosition head);
int deleteAll(ReceiptPosition head);

#endif
