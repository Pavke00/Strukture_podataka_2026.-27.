/*
8. Napisati program koji omogucava rad s binarnim stablom pretrazivanja. Treba
omoguciti unosenje novog elementa u stablo, ispis elemenata (inorder, preorder,
postorder i level order), brisanje i pronalazenje nekog elementa.
*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MALLOC_ERROR (-1)
#define SUCCESS (0)

//pravilo stabla: livo su manji, desno su veci (vridi za svaki cvor, ne samo za root)
struct treeNode;
typedef struct treeNode* Position;
typedef struct treeNode {
	int broj;
	Position left;	//manji od mene
	Position right;	//veci od mene
}TreeNode;

Position createNode(int number);
Position insertNode(Position root, int number);
Position findNode(Position root, int number);
Position findMin(Position root);
Position deleteNode(Position root, int number);
int printInorder(Position root);
int printPreorder(Position root);
int printPostorder(Position root);
int printLevel(Position root, int level);
int printLevelOrder(Position root);
int deleteAll(Position root);


int main() {

	Position root = NULL;	//prazno stablo, nema head-a ko kod liste
	int choice = 0;
	int number = 0;

	while (1) {

		printf("\n1 - unos\n2 - brisanje\n3 - trazenje\n4 - ispis\n5 - izlaz\n> ");

		//ako upisem slovo umisto broja, ocisti unos da ne zablokira
		if (scanf("%d", &choice) != 1) {
			while (getchar() != '\n');
			continue;
		}

		//samo za 1, 2 i 3 mi triba broj
		if (choice >= 1 && choice <= 3) {
			printf("broj: ");
			if (scanf("%d", &number) != 1) {
				while (getchar() != '\n');
				printf("to nije broj\n");
				continue;
			}
		}

		switch (choice) {

		case 1:
			if (findNode(root, number) != NULL) {
				printf("broj %d vec postoji\n", number);
				break;
			}

			root = insertNode(root, number);	//root = jer se kod prvog unosa minja iz null

			//ako ga ni sad nema, malloc nije uspio
			if (findNode(root, number) == NULL) {
				deleteAll(root);
				return MALLOC_ERROR;
			}
			printf("broj %d dodan\n", number);
			break;

		case 2:
			if (findNode(root, number) == NULL) {
				printf("broj %d ne postoji\n", number);
				break;
			}

			root = deleteNode(root, number);	//root = jer mozda brisem bas root
			printf("broj %d izbrisan\n", number);
			break;

		case 3:
			if (findNode(root, number) == NULL) {
				printf("broj %d ne postoji\n", number);
			}
			else {
				printf("broj %d je u stablu\n", number);
			}
			break;

		case 4:
			if (root == NULL) {
				printf("stablo je prazno\n");
				break;
			}

			printf("inorder:   ");
			printInorder(root);
			printf("\npreorder:  ");
			printPreorder(root);
			printf("\npostorder: ");
			printPostorder(root);
			printf("\nlevel order:\n");
			printLevelOrder(root);
			break;

		case 5:
			deleteAll(root);
			return SUCCESS;

		default:
			printf("krivi unos\n");
		}
	}



	return 0;
}



Position createNode(int number) {

	Position newNode = NULL;

	newNode = (Position)malloc(sizeof(TreeNode));

	if (newNode == NULL) {
		printf("greska pri alokaciji memorije\n");
		return NULL;
	}

	newNode->broj = number;
	newNode->left = NULL;	//novi je uvik list, nema dice
	newNode->right = NULL;

	return newNode;

}


Position insertNode(Position root, int number) {

	//dosao sam do praznog mista -> tu ide novi
	if (root == NULL) {
		return createNode(number);
	}

	//root->left = ... jer se tako novi cvor zakaci za roditelja
	if (number < root->broj) {
		root->left = insertNode(root->left, number);
	}
	else if (number > root->broj) {
		root->right = insertNode(root->right, number);
	}

	return root;	//ako je isti broj ne radim nista

}


Position findNode(Position root, int number) {

	if (root == NULL) {
		return NULL;	//dosao do kraja, nema ga
	}

	//manji -> trazi livo, veci -> trazi desno, inace sam ga nasao
	if (number < root->broj) {
		return findNode(root->left, number);
	}
	else if (number > root->broj) {
		return findNode(root->right, number);
	}

	return root;

}


Position findMin(Position root) {

	//najmanji je skroz livo
	while (root != NULL && root->left != NULL) {
		root = root->left;
	}

	return root;

}


Position deleteNode(Position root, int number) {

	Position temp = NULL;

	if (root == NULL) {
		return NULL;
	}

	//prvo ga triba nac (isto ko findnode)
	if (number < root->broj) {
		root->left = deleteNode(root->left, number);
	}
	else if (number > root->broj) {
		root->right = deleteNode(root->right, number);
	}

	//nasao sam ga i ima dvoje dice -> ne brisem cvor nego mu prominim broj
	else if (root->left != NULL && root->right != NULL) {
		temp = findMin(root->right);	//najmanji od vecih, on smi doc na ovo misto
		root->broj = temp->broj;
		root->right = deleteNode(root->right, temp->broj);	//sad ga imam dvaput, izbrisi onog dole
	}

	//nasao sam ga i ima jedno dite ili nijedno -> dite dolazi na njegovo misto
	else {
		temp = root;	//zapamti ga za free
		if (root->left == NULL) {
			root = root->right;	//ako nema nijedno ovo je null, i to je ok
		}
		else {
			root = root->left;
		}
		free(temp);
	}

	return root;

}


//sva 3 ispisa su ista, samo se minja di je printf
//in = ja u sredini, pre = ja prvi, post = ja zadnji

int printInorder(Position root) {

	if (root == NULL) {
		return 0;
	}

	printInorder(root->left);
	printf("%d ", root->broj);	//ispadne sortirano
	printInorder(root->right);


	return 0;

}


int printPreorder(Position root) {

	if (root == NULL) {
		return 0;
	}

	printf("%d ", root->broj);
	printPreorder(root->left);
	printPreorder(root->right);


	return 0;

}


int printPostorder(Position root) {

	if (root == NULL) {
		return 0;
	}

	printPostorder(root->left);
	printPostorder(root->right);
	printf("%d ", root->broj);


	return 0;

}


int printLevel(Position root, int level) {

	int count = 0;

	if (root == NULL) {
		return 0;
	}

	//level = koliko jos razina moram dole, kad je 0 tu sam
	if (level == 0) {
		printf("%d ", root->broj);
		return 1;
	}

	count += printLevel(root->left, level - 1);
	count += printLevel(root->right, level - 1);


	return count;	//koliko ih je ispisao na toj razini

}


int printLevelOrder(Position root) {

	int level = 0;

	//razina po razina, stanem kad na nekoj nema nikoga
	while (printLevel(root, level) > 0) {
		printf("\n");
		level++;
	}


	return level;	//broj razina

}


int deleteAll(Position root) {

	if (root == NULL) {
		return 0;
	}

	//ko postorder: prvo dica pa onda ja (inace izgubim adrese)
	deleteAll(root->left);
	deleteAll(root->right);
	free(root);



	return 0;
}