#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include "receipts.h"	// strukture, #define-ovi i deklaracije - ko da su napisani ovde iznad main-a

int main()
{
	// head glavne liste: lokalna varijabla, ne cuva racun -> head.next je PRVI (najstariji) racun
	// { 0 } -> sve na nulu: prazan datum, articleHead.next = NULL, next = NULL
	Receipt head = { 0 };
	char name[MAX_NAME] = { 0 };
	char dateFrom[DATE_LENGTH] = { 0 };
	char dateTo[DATE_LENGTH] = { 0 };
	int choice = 0;
	int status = SUCCESS;

	status = readAllReceipts(RECEIPTS_FILE, &head);
	if (status != SUCCESS)
	{
		deleteAll(&head);	// mozda je dio racuna vec ucitan
		return status;
	}

	printf("Ucitani racuni (sortirano):\n");
	printAllReceipts(head.next);

	while (1)
	{
		printf("\n1 - potrosnja na artikl\n2 - top artikl u razdoblju\n0 - izlaz\nOdabir: ");
		if (scanf("%d", &choice) != 1 || choice == 0)
			break;

		if (choice != 1 && choice != 2)
		{
			printf("Nepostojeci odabir.\n");
			continue;
		}

		// %49[^\n] = cijeli red do Entera, pa naziv moze imati razmak
		if (choice == 1)
		{
			printf("Naziv artikla: ");
			scanf(" %49[^\n]", name);
		}

		printf("Od datuma (YYYY-MM-DD): ");
		scanf("%10s", dateFrom);
		printf("Do datuma (YYYY-MM-DD): ");
		scanf("%10s", dateTo);

		if (choice == 1)
			status = queryArticle(head.next, name, dateFrom, dateTo);
		else
			status = findTopArticle(head.next, dateFrom, dateTo);

		// "nije nadeno" (pozitivno) je normalno, ali sistemska greska (negativno) prekida program
		if (status < 0)
			break;
	}

	// svaki malloc -> free: brise sve racune i sve njihove artikle
	deleteAll(&head);

	return SUCCESS;
}
