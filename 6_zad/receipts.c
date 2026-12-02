#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "receipts.h"

//  STVARANJE CVOROVA 

// novi racun: datum + PRAZNA lista artikala (articleHead.next = NULL)
ReceiptPosition createReceipt(char* date)
{
	ReceiptPosition newReceipt = NULL;

	newReceipt = (ReceiptPosition)malloc(sizeof(Receipt));
	if (newReceipt == NULL)
	{
		printf("Greska pri alokaciji memorije!\n");
		return NULL;
	}

	strcpy(newReceipt->date, date);
	// head artikala ne cuva podatke, bitno je samo da mu je next = NULL
	strcpy(newReceipt->articleHead.name, "");
	newReceipt->articleHead.quantity = 0;
	newReceipt->articleHead.price = 0;
	newReceipt->articleHead.next = NULL;
	newReceipt->next = NULL;

	return newReceipt;
}

// novi artikl: alociraj -> upisi vrijednosti -> next = NULL
ArticlePosition createArticle(char* name, int quantity, double price)
{
	ArticlePosition newArticle = NULL;

	newArticle = (ArticlePosition)malloc(sizeof(Article));
	if (newArticle == NULL)
	{
		printf("Greska pri alokaciji memorije!\n");
		return NULL;
	}

	strcpy(newArticle->name, name);
	newArticle->quantity = quantity;
	newArticle->price = price;
	newArticle->next = NULL;

	return newArticle;
}

//  SORTIRANO UMETANJE  

// racun ide na mjesto po datumu (najstariji prvi)
int insertReceiptSorted(ReceiptPosition head, ReceiptPosition newReceipt)
{
	ReceiptPosition current = head;

	// strcmp radi za datume jer YYYY-MM-DD ide od najvece jedinice (godina) prema najmanjoj (dan)
	// <= 0 -> racun s ISTIM datumom ostaje ispred, novi ide iza njega
	while (current->next != NULL && strcmp(current->next->date, newReceipt->date) <= 0)
		current = current->next;

	// current je sad racun IZA kojeg ide novi
	newReceipt->next = current->next;	// 1) novi pokazuje na ostatak liste
	current->next = newReceipt;			// 2) tek onda current pokazuje na novi

	return SUCCESS;
}

// isto kao gore, samo se usporeduje naziv umjesto datuma
int insertArticleSorted(ArticlePosition head, ArticlePosition newArticle)
{
	ArticlePosition current = head;

	while (current->next != NULL && strcmp(current->next->name, newArticle->name) <= 0)
		current = current->next;

	newArticle->next = current->next;
	current->next = newArticle;

	return SUCCESS;
}

//  CITANJE DATOTEKA 

// cita JEDAN racun: prvi red datum, ostali redovi "naziv, kolicina, cijena"
int readReceiptFile(char* fileName, ReceiptPosition head)
{
	FILE* filePointer = NULL;
	ReceiptPosition newReceipt = NULL;
	ArticlePosition newArticle = NULL;
	char date[DATE_LENGTH] = { 0 };
	char name[MAX_NAME] = { 0 };
	int quantity = 0;
	double price = 0;

	filePointer = fopen(fileName, "r");
	if (filePointer == NULL)
	{
		printf("Datoteka %s se ne moze otvoriti!\n", fileName);
		return FILE_NOT_OPENED;
	}

	// %10s -> najvise 10 znakova, tolko ima datum
	if (fscanf(filePointer, " %10s", date) != 1)
	{
		printf("Datoteka %s nema datum!\n", fileName);
		fclose(filePointer);
		return FILE_NOT_OPENED;
	}

	newReceipt = createReceipt(date);
	if (newReceipt == NULL)
	{
		fclose(filePointer);
		return MALLOC_ERROR;
	}

	// racun ODMAH ide u glavnu listu -> ako kasnije pukne malloc artikla,
	// deleteAll u main-u ce osloboditi i racun i artikle koji su vec dodani
	insertReceiptSorted(head, newReceipt);

	// %49[^,] = citaj sve znakove DO ZAREZA (naziv smije imati razmak, "kruh bijeli")
	// razmak na pocetku preskace '\n' iz proslog reda
	while (fscanf(filePointer, " %49[^,], %d, %lf", name, &quantity, &price) == 3)
	{
		newArticle = createArticle(name, quantity, price);
		if (newArticle == NULL)
		{
			fclose(filePointer);
			return MALLOC_ERROR;
		}

		// artikl ide u listu SVOG racuna -> saljemo adresu njegovog articleHead
		insertArticleSorted(&newReceipt->articleHead, newArticle);
	}

	fclose(filePointer);

	return SUCCESS;
}

// cita racuni.txt i za svaki naziv datoteke pozove readReceiptFile
int readAllReceipts(char* fileName, ReceiptPosition head)
{
	FILE* filePointer = NULL;
	char receiptFileName[MAX_NAME] = { 0 };
	int status = SUCCESS;

	filePointer = fopen(fileName, "r");
	if (filePointer == NULL)
	{
		printf("Datoteka %s se ne moze otvoriti!\n", fileName);
		return FILE_NOT_OPENED;
	}

	// jedan red = jedan naziv datoteke
	while (fscanf(filePointer, " %49s", receiptFileName) == 1)
	{
		status = readReceiptFile(receiptFileName, head);

		// ako jedan racun fali -> poruka je vec ispisana, idemo na sljedeci
		// ali ako je pukao malloc -> nema smisla nastavljati
		if (status == MALLOC_ERROR)
		{
			fclose(filePointer);
			return MALLOC_ERROR;
		}
	}

	fclose(filePointer);

	return SUCCESS;
}

// ISPIS 

// za provjeru jesu li liste dobro slozene
int printAllReceipts(ReceiptPosition first)
{
	ReceiptPosition receipt = first;
	ArticlePosition article = NULL;

	while (receipt != NULL)
	{
		printf("\nRacun %s\n", receipt->date);

		// articleHead je varijabla (ne pokazivac) -> zato TOCKA: .next
		article = receipt->articleHead.next;
		while (article != NULL)
		{
			printf("   %-15s %3d x %.2f\n", article->name, article->quantity, article->price);
			article = article->next;
		}

		receipt = receipt->next;
	}

	return SUCCESS;
}

// UPITI 

// glavni upit + a) statistika
int queryArticle(ReceiptPosition first, char* name, char* dateFrom, char* dateTo)
{
	ReceiptPosition receipt = first;
	ArticlePosition article = NULL;
	double totalMoney = 0;
	int totalQuantity = 0;
	int timesBought = 0;		// na koliko je stavki naden -> 0 znaci "prvi put"
	double minPrice = 0;
	double maxPrice = 0;
	char minDate[DATE_LENGTH] = { 0 };

	// lista je sortirana po datumu -> cim je racun NOVIJI od dateTo, svi iza su jos noviji -> STOP
	while (receipt != NULL && strcmp(receipt->date, dateTo) <= 0)
	{
		// racuni stariji od dateFrom se samo preskacu
		if (strcmp(receipt->date, dateFrom) >= 0)
		{
			// ISTI trik za artikle: sortirani su po nazivu -> cim je naziv iza trazenog po abecedi, STOP
			article = receipt->articleHead.next;
			while (article != NULL && strcmp(article->name, name) <= 0)
			{
				if (strcmp(article->name, name) == 0)
				{
					totalMoney += article->quantity * article->price;
					totalQuantity += article->quantity;

					// a) prvi nalaz odmah postaje i min i max, poslije usporedujemo
					if (timesBought == 0 || article->price < minPrice)
					{
						minPrice = article->price;
						strcpy(minDate, receipt->date);	// pamtimo i KADA je bilo najjeftinije
					}
					if (timesBought == 0 || article->price > maxPrice)
						maxPrice = article->price;

					timesBought++;
				}
				article = article->next;
			}
		}
		receipt = receipt->next;
	}

	if (timesBought == 0)
	{
		printf("\nArtikl '%s' nije kupljen od %s do %s.\n", name, dateFrom, dateTo);
		return NOT_FOUND;
	}

	printf("\n'%s' od %s do %s:\n", name, dateFrom, dateTo);
	printf("   Ukupno potroseno: %.2f\n", totalMoney);
	printf("   Ukupna kolicina:  %d\n", totalQuantity);

	// a) prosjek = sav novac / svi komadi (stvarna prosjecna cijena jednog komada)
	if (totalQuantity > 0)
		printf("   Prosjecna cijena: %.2f\n", totalMoney / totalQuantity);
	printf("   Najniza cijena:   %.2f (%s)\n", minPrice, minDate);
	printf("   Najvisa cijena:   %.2f\n", maxPrice);

	return SUCCESS;
}

// b) privremena lista: isti naziv -> zbroji, novi naziv -> ubaci sortirano
int addToSum(SumPosition head, char* name, int quantity, double money)
{
	SumPosition current = head;
	SumPosition newSum = NULL;

	// < 0 (a ne <= 0) -> stajemo ISPRED istog naziva, da ga mozemo provjeriti
	while (current->next != NULL && strcmp(current->next->name, name) < 0)
		current = current->next;

	// taj artikl vec postoji u listi -> samo dodaj, NE pravi novi cvor
	if (current->next != NULL && strcmp(current->next->name, name) == 0)
	{
		current->next->quantity += quantity;
		current->next->money += money;
		return SUCCESS;
	}

	// ne postoji -> novi cvor izmedu current i current->next
	newSum = (SumPosition)malloc(sizeof(ArticleSum));
	if (newSum == NULL)
	{
		printf("Greska pri alokaciji memorije!\n");
		return MALLOC_ERROR;
	}

	strcpy(newSum->name, name);
	newSum->quantity = quantity;
	newSum->money = money;

	newSum->next = current->next;
	current->next = newSum;

	return SUCCESS;
}

// b) napravi privremenu listu, nadi najveci zbroj, ispisi, obrisi listu
int findTopArticle(ReceiptPosition first, char* dateFrom, char* dateTo)
{
	ArticleSum sumHead = { .name = "", .quantity = 0, .money = 0, .next = NULL };
	ReceiptPosition receipt = first;
	ArticlePosition article = NULL;
	SumPosition current = NULL;
	SumPosition top = NULL;
	int status = SUCCESS;

	// 1) prolaz kroz racune - isti uvjeti za razdoblje kao u queryArticle
	while (receipt != NULL && strcmp(receipt->date, dateTo) <= 0)
	{
		if (strcmp(receipt->date, dateFrom) >= 0)
		{
			// ovdje tribam SVE artikle racuna, pa nema ranijeg stajanja
			article = receipt->articleHead.next;
			while (article != NULL)
			{
				status = addToSum(&sumHead, article->name, article->quantity,
					article->quantity * article->price);
				if (status != SUCCESS)
				{
					deleteSumList(&sumHead);
					return status;
				}
				article = article->next;
			}
		}
		receipt = receipt->next;
	}

	if (sumHead.next == NULL)
	{
		printf("\nNema racuna od %s do %s.\n", dateFrom, dateTo);
		return NOT_FOUND;
	}

	// 2) ispis privremene liste + trazenje maksimuma u ISTOM prolazu
	printf("\nZbroj po artiklima od %s do %s:\n", dateFrom, dateTo);
	current = sumHead.next;
	while (current != NULL)
	{
		printf("   %-15s %3d kom  %8.2f\n", current->name, current->quantity, current->money);

		if (top == NULL || current->money > top->money)
			top = current;

		current = current->next;
	}

	printf("\nTop artikl: '%s' - potroseno %.2f (%d kom)\n", top->name, top->money, top->quantity);

	// 3) lista je bila samo privremena -> oslobodi je
	deleteSumList(&sumHead);

	return SUCCESS;
}

// OSLOBADANJE MEMORIJE 

// uvijek isti obrazac: zapamti prvog, head ga preskoci, free
int deleteArticles(ArticlePosition head)
{
	ArticlePosition toDelete = NULL;

	while (head->next != NULL)
	{
		toDelete = head->next;
		head->next = toDelete->next;
		free(toDelete);
	}

	return SUCCESS;
}

int deleteSumList(SumPosition head)
{
	SumPosition toDelete = NULL;

	while (head->next != NULL)
	{
		toDelete = head->next;
		head->next = toDelete->next;
		free(toDelete);
	}

	return SUCCESS;
}

int deleteAll(ReceiptPosition head)
{
	ReceiptPosition toDelete = NULL;

	while (head->next != NULL)
	{
		toDelete = head->next;
		head->next = toDelete->next;

		// PRVO artikli tog racuna, pa TEK ONDA racun
		// (da obrisem racun prvo, izgubio bi adresu njegovi artikala)
		deleteArticles(&toDelete->articleHead);
		free(toDelete);
	}

	return SUCCESS;
}
