/*
7. Napisati program koji pomocu vezanih listi (stabala) predstavlja strukturu direktorija.
Omoguciti unos novih direktorija i pod-direktorija, ispis sadrzaja direktorija i
povratak u prethodni direktorij. Tocnije program treba preko menija simulirati
koristenje DOS naredbi: 1- "md", 2 - "cd dir", 3 - "cd..", 4 - "dir" i 5 - izlaz.
*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME (50)
#define MALLOC_ERROR (-1)
#define DIR_EXISTS (1)
#define SUCCESS (0)

//svaki direktorij zna: prvo dijete, sljedeceg brata i roditelja
struct directory;
typedef struct directory* Position;
typedef struct directory {
	char ime[MAX_NAME];
	Position child;		//prvi poddirektorij (dole)
	Position sibling;	//sljedeci direktorij u istom folderu (desno)
	Position parent;	//di se vracam na cd..
}Directory;

Position createDirectory(char* name, Position parent);
Position findDirectory(Position current, char* name);
int makeDirectory(Position current, char* name);
Position goBack(Position current);
int printDirectory(Position current);
int printPath(Position current);
int deleteAll(Position first);


int main() {

	Directory root = { "C:", NULL, NULL, NULL };
	Position current = &root;	//current = direktorij di sam trenutno
	Position found = NULL;
	char name[MAX_NAME] = "";
	int choice = 0;
	int result = 0;

	while (1) {

		printf("\n1 - md\n2 - cd dir\n3 - cd..\n4 - dir\n5 - izlaz\n");
		printPath(current);
		printf("> ");

		//ako upisem slovo umisto broja, ocisti unos da ne zablokira
		if (scanf("%d", &choice) != 1) {
			while (getchar() != '\n');
			continue;
		}

		switch (choice) {

		case 1:
			printf("ime novog direktorija: ");
			scanf("%s", name);
			result = makeDirectory(current, name);
			if (result == DIR_EXISTS) {
				printf("direktorij %s vec postoji\n", name);
			}
			else if (result == MALLOC_ERROR) {
				deleteAll(root.child);
				return MALLOC_ERROR;
			}
			break;

		case 2:
			printf("u koji direktorij: ");
			scanf("%s", name);
			found = findDirectory(current, name);
			if (found == NULL) {
				printf("direktorij %s ne postoji\n", name);
			}
			else {
				current = found;
			}
			break;

		case 3:
			current = goBack(current);
			break;

		case 4:
			printDirectory(current);
			break;

		case 5:
			//brisem od root.child jer root nije mallocan
			deleteAll(root.child);
			return 0;

		default:
			printf("krivi unos\n");
		}
	}



	return 0;
}



Position createDirectory(char* name, Position parent) {

	Position newDir = NULL;

	newDir = (Position)malloc(sizeof(Directory));

	if (newDir == NULL) {
		printf("greska pri alokaciji memorije\n");
		return NULL;
	}

	strcpy(newDir->ime, name);
	newDir->child = NULL;
	newDir->sibling = NULL;
	newDir->parent = parent;

	return newDir;

}


Position findDirectory(Position current, char* name) {

	//idem po listi dice od current (prvo dite pa udesno po sibling)
	Position temp = current->child;

	while (temp != NULL && strcmp(temp->ime, name) != 0) {
		temp = temp->sibling;
	}

	return temp;	//NULL ako nije nasao

}


int makeDirectory(Position current, char* name) {

	Position newDir = NULL;
	Position temp = NULL;

	if (findDirectory(current, name) != NULL) {
		return DIR_EXISTS;
	}

	newDir = createDirectory(name, current);
	if (newDir == NULL) {
		return MALLOC_ERROR;
	}

	//nema dice ili novi ide abecedno ispred prvog -> stavi ga na pocetak
	if (current->child == NULL || strcmp(name, current->child->ime) < 0) {
		newDir->sibling = current->child;
		current->child = newDir;
		return SUCCESS;
	}

	//inace trazi onog iza kojeg ide (isto ko sortirani unos u listu)
	temp = current->child;
	while (temp->sibling != NULL && strcmp(temp->sibling->ime, name) < 0) {
		temp = temp->sibling;
	}

	newDir->sibling = temp->sibling;
	temp->sibling = newDir;


	return SUCCESS;

}


Position goBack(Position current) {

	//root nema roditelja, ostajem di jesam
	if (current->parent == NULL) {
		return current;
	}

	return current->parent;

}


int printDirectory(Position current) {

	Position temp = current->child;
	int count = 0;

	printf("sadrzaj direktorija ");
	printPath(current);
	printf("\n");

	while (temp != NULL) {
		printf("\t<DIR>\t%s\n", temp->ime);
		count++;
		temp = temp->sibling;
	}

	if (count == 0) {
		printf("\t(prazno)\n");
	}


	return count;

}


int printPath(Position current) {

	//rekurzija: prvo ispisi put do roditelja pa onda sebe -> C:\dir1\dir2
	if (current->parent != NULL) {
		printPath(current->parent);
		printf("\\");
	}

	printf("%s", current->ime);


	return 0;

}


int deleteAll(Position first) {

	if (first == NULL) {
		return 0;
	}

	//prvo obrisi brata i svu dicu pa tek onda sebe (inace izgubim adrese)
	deleteAll(first->sibling);
	deleteAll(first->child);
	free(first);



	return 0;
}
