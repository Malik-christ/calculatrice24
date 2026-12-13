#include "base24.h" // inclus le fichier d'en-tête base24.h qui contient les définitions et déclarations nécessaires pour la conversion en base 24
#include "parser.h" // inclus le fichier d'en-tête parser.h qui contient les définitions et déclarations nécessaires pour l'analyse syntaxique
#include <limits.h>  // inclus la bibliothèque limits.h pour accéder aux limites des types de données
#include <iostream> // inclus la bibliothèque iostream pour l'entrée/sortie standard
#include <cctype> // inclus la bibliothèque cctype pour les fonctions de manipulation de caractères
#include <cassert> // inclus la bibliothèque cassert pour les assertions
#include <cstring> // inclus la bibliothèque cstring pour les fonctions de manipulation de chaînes de caractères
#include "lexer.h"// inclus le fichier d'en-tête lexer.h qui contient les définitions et déclarations nécessaires pour l'analyse lexicale
#include <string>// inclus la bibliothèque string pour la manipulation de chaînes de caractères

using namespace std; 

int digit_value(char c) // char c reçoit un caractère et retourne sa valeur numérique correspondante
{
	if (c >= '0' && c <= '9') // vérifie si le caractère est un chiffre entre '0' et '9'
		return c - '0'; // retourne la valeur numérique du chiffre


	if (c >= 'A' && c <= 'N') // vérifie si le caractère est cpmpris entre 'A' et 'N'
		return c - 'A' + 10; // retourne la valeur numérique de la lettre (A=10, B=11, ..., N=23)

	return -1; // retourne -1 si le caractère n'est pas valide


}

//notre 2e fonction

b24_status b24_to_ll(const char* str, long long* out) // fonction qui convertit une chaîne de caractères représentant un nombre en base 24 en un entier long long
{
	if (str == NULL || out == NULL)
		return B24_ERR_EMPTY;

	size_t debut = 0;

	// Ignorer les espaces au début
	while (str[debut] != '\0' &&
		std::isspace((unsigned char)str[debut]))
	{
		debut++;
	}

	if (str[debut] == '\0')
		return B24_ERR_EMPTY;

	size_t fin = debut;

	// Trouver la fin du texte
	while (str[fin] != '\0')
		fin++;

	// Ignorer les espaces à la fin
	while (fin > debut &&
		std::isspace((unsigned char)str[fin - 1]))
	{
		fin--;
	}

	size_t i = debut;
	bool negatif = false;

	// Vérifier le signe
	if (str[i] == '-' || str[i] == '+')
	{
		negatif = (str[i] == '-');
		i++;
	}

	if (i == fin)
		return B24_ERR_INVALID_CHAR;

	unsigned long long resultat = 0;
	unsigned long long limite = (unsigned long long)LLONG_MAX;

	if (negatif)
		limite++;

	// Lire les chiffres
	for (; i < fin; i++)
	{
		int digit = digit_value(str[i]);

		if (digit == -1)
			return B24_ERR_INVALID_CHAR;

		if (resultat > (limite - digit) / 24)
			return B24_ERR_OVERFLOW;

		resultat = resultat * 24 + digit;
	}

	// Appliquer le signe
	if (negatif)
	{
		if (resultat == (unsigned long long)LLONG_MAX + 1ULL)
			*out = LLONG_MIN;
		else
			*out = -(long long)resultat;
	}
	else
	{
		*out = (long long)resultat;
	}

	return B24_OK;
}




	b24_status ll_to_b24(long long value, char* buf, size_t size)// fonction qui convertit un entier long long en une chaîne de caractères représentant le nombre en base 24, value reçcoit le nbre à convertir, buf l'endroit ou le resultat sera stocké et size la taille du buffer
{
		if (buf == NULL || size == 0)
			return B24_ERR_EMPTY;

		bool negatif = (value < 0);

		unsigned long long nombre;

		if (negatif)
			nombre = 0ULL - (unsigned long long)value;
		else
			nombre = (unsigned long long)value;

		if (nombre == 0)
		{
			if (size < 2)
				return B24_ERR_OVERFLOW;

			buf[0] = '0';
			buf[1] = '\0';

			return B24_OK;
		}

		size_t debut = negatif ? 1 : 0;

		if (size < debut + 2)
			return B24_ERR_OVERFLOW;

		if (negatif)
			buf[0] = '-';

		size_t i = debut;

		while (nombre > 0)
		{
			if (i >= size - 1)
				return B24_ERR_OVERFLOW;

			int reste = nombre % 24;

			if (reste < 10)
				buf[i] = '0' + reste;
			else
				buf[i] = 'A' + (reste - 10);

			i++;

			nombre = nombre / 24;
		}

		buf[i] = '\0';

		size_t fin = i - 1;

		while (debut < fin)
		{
			char temp = buf[debut];
			buf[debut] = buf[fin];
			buf[fin] = temp;

			debut++;
			fin--;
		}

		return B24_OK;
	}



	
		void test_convertisseurs()
	{
		long long nombre;
		char texte[100];

		// Conversion base 24 vers decimal
		assert(b24_to_ll("2C", &nombre) == B24_OK);
		assert(nombre == 60);

		assert(b24_to_ll("-1A", &nombre) == B24_OK);
		assert(nombre == -34);

		assert(b24_to_ll("+1A", &nombre) == B24_OK);
		assert(nombre == 34);

		// Conversion decimal vers base 24
		assert(ll_to_b24(60, texte, 100) == B24_OK);
		assert(strcmp(texte, "2C") == 0);

		assert(ll_to_b24(-34, texte, 100) == B24_OK);
		assert(strcmp(texte, "-1A") == 0);

		assert(ll_to_b24(0, texte, 100) == B24_OK);
		assert(strcmp(texte, "0") == 0);
	}


	void test_espaces()
	{
		long long nombre;

		assert(b24_to_ll("  2C  ", &nombre) == B24_OK);
		assert(nombre == 60);

		assert(b24_to_ll("  -1A  ", &nombre) == B24_OK);
		assert(nombre == -34);
	}


	void test_erreurs()
	{
		long long nombre;
		char texte[100];

		// Caracteres invalides
		assert(b24_to_ll("2Z", &nombre) == B24_ERR_INVALID_CHAR);
		assert(b24_to_ll("2 C", &nombre) == B24_ERR_INVALID_CHAR);

		// Texte vide
		assert(b24_to_ll("", &nombre) == B24_ERR_EMPTY);
		assert(b24_to_ll("   ", &nombre) == B24_ERR_EMPTY);

		// Buffer trop petit
		assert(ll_to_b24(60, texte, 2) == B24_ERR_OVERFLOW);
	}


	void test_lexer()
	{
		token* tokens = NULL;
		size_t count = 0;

		size_t erreur = lexer_tokenize(
			"1A + 3 * (2C - 1)", &tokens, &count);

		assert(erreur == 0);
		assert(count == 10);

		assert(tokens[0].type == TOK_NUMBER);
		assert(tokens[0].value == 34);

		assert(tokens[1].type == TOK_PLUS);

		assert(tokens[2].type == TOK_NUMBER);
		assert(tokens[2].value == 3);

		assert(tokens[3].type == TOK_STAR);
		assert(tokens[4].type == TOK_LPAREN);

		assert(tokens[5].type == TOK_NUMBER);
		assert(tokens[5].value == 60);

		assert(tokens[6].type == TOK_MINUS);

		assert(tokens[7].type == TOK_NUMBER);
		assert(tokens[7].value == 1);

		assert(tokens[8].type == TOK_RPAREN);
		assert(tokens[9].type == TOK_END);

		lexer_free(tokens);

		cout << "Tests du lexer reussis !" << endl;
	}

	void test_cas_particuliers_lexer()
	{
		token* tokens = NULL;
		size_t count = 0;
		size_t erreur = 0;

		// TEST 1 : division
		erreur = lexer_tokenize("1A/2", &tokens, &count);

		assert(erreur == 0);
		assert(count == 4);
		assert(tokens[0].type == TOK_NUMBER);
		assert(tokens[0].value == 34);
		assert(tokens[1].type == TOK_SLASH);
		assert(tokens[2].type == TOK_NUMBER);
		assert(tokens[2].value == 2);
		assert(tokens[3].type == TOK_END);

		lexer_free(tokens);

		// TEST 2 : caractère inconnu
		tokens = NULL;
		count = 0;

		erreur = lexer_tokenize("1A @ 2", &tokens, &count);

		assert(erreur == 4);
		assert(tokens == NULL);
		assert(count == 0);

		// TEST 3 : expression vide
		tokens = NULL;
		count = 0;

		erreur = lexer_tokenize("", &tokens, &count);

		assert(erreur == 0);
		assert(count == 1);
		assert(tokens[0].type == TOK_END);

		lexer_free(tokens);

		// TEST 4 : expression contenant seulement des espaces
		tokens = NULL;
		count = 0;

		erreur = lexer_tokenize("   ", &tokens, &count);

		assert(erreur == 0);
		assert(count == 1);
		assert(tokens[0].type == TOK_END);

		lexer_free(tokens);

		cout << "Tests des cas particuliers du lexer reussis !" << endl;
	}


	void test_parser()
	{
		token* tokens = NULL;
		size_t count = 0;
		size_t erreur = 0;
		long long resultat;

		// TEST 1 : priorite de la multiplication
		erreur = lexer_tokenize("2 + 3 * 4", &tokens, &count);
		assert(erreur == 0);

		assert(parser_evaluate(tokens, count, &resultat) == EVAL_OK);
		assert(resultat == 14);

		lexer_free(tokens);

		// TEST 2 : priorite des parentheses
		tokens = NULL;
		count = 0;

		erreur = lexer_tokenize("(2 + 3) * 4", &tokens, &count);
		assert(erreur == 0);

		assert(parser_evaluate(tokens, count, &resultat) == EVAL_OK);
		assert(resultat == 20);

		lexer_free(tokens);

		// TEST 3 : priorite de la division
		tokens = NULL;
		count = 0;

		erreur = lexer_tokenize("A - 4 / 2", &tokens, &count);
		assert(erreur == 0);

		assert(parser_evaluate(tokens, count, &resultat) == EVAL_OK);
		assert(resultat == 8);

		lexer_free(tokens);

		cout << "Tests du parser reussis !" << endl;
	}



	int main()
	{
		int choix;

		do// boucle principale du programme qui affiche un menu et exécute les choix de l'utilisateur
		{
			cout << endl;
			cout << "===== CALCULATRICE BASE 24 =====" << endl;
			cout << "1. Tester les convertisseurs" << endl;
			cout << "2. Tester les erreurs Base24" << endl;
			cout << "3. Tester le lexer" << endl;
			cout << "4. Tester le parser" << endl;
			cout << "5. Effectuer une conversion" << endl;
			cout << "6. Quitter" << endl;
			cout << "Votre choix : ";// affiche le menu et demande à l'utilisateur de faire un choix

			if (!(cin >> choix))// vérifie si l'entrée de l'utilisateur est un entier valide
			{
				cin.clear();// réinitialise l'état d'erreur de l'entrée standard
				cin.ignore(10000, '\n');// ignore les caractères restants dans le flux d'entrée jusqu'à la fin de la ligne
				cout << "Choix invalide !" << endl;// affiche un message d'erreur si l'entrée n'est pas un entier valide
				continue;
			}

			switch (choix)// exécute le code correspondant au choix de l'utilisateur
			{
			case 1:// si l'utilisateur choisit 1, exécute les tests des convertisseurs
				test_convertisseurs();// appelle la fonction test_convertisseurs() pour tester les fonctions de conversion
				cout << "Tests des convertisseurs reussis !" << endl;
				break;

			case 2:
				test_espaces();
				test_erreurs();
				cout << "Tests des erreurs Base24 reussis !" << endl;
				break;

			case 3:
				test_lexer();
				test_cas_particuliers_lexer();
				break;

			case 4:
				test_parser();
				break;

			case 5:
			{
				int direction;// variable pour stocker la direction de conversion choisie par l'utilisateur

				cout << endl;
				cout << "1. Base 24 vers decimal" << endl;
				cout << "2. Decimal vers base 24" << endl;
				cout << "3. Calculer une expression en base 24" << endl;
				cout << "Votre choix : ";

				if (!(cin >> direction))
				{
					cin.clear();// réinitialise l'état d'erreur de l'entrée standard
					cin.ignore(10000, '\n');// ignore les caractères restants dans le flux d'entrée jusqu'à la fin de la ligne pour éviter les problèmes lors de la lecture des entrées suivantes
					cout << "Choix invalide !" << endl;
					break;
				}

				cin.ignore(10000, '\n');// ignore les caractères restants dans le flux d'entrée jusqu'à la fin de la ligne pour éviter les problèmes lors de la lecture des entrées suivantes

				if (direction == 1)
				{
					string texte;
					long long nombre;

					cout << "Entrez le nombre en base 24 : ";// demande à l'utilisateur d'entrer un nombre en base 24
					getline(cin, texte);// lit la ligne entière entrée par l'utilisateur et la stocke dans la variable texte

					b24_status statut = b24_to_ll(texte.c_str(), &nombre);// appelle la fonction b24_to_ll() pour convertir le nombre en base 24 en un entier long long

					if (statut == B24_OK)// vérifie si la conversion a réussi
						cout << "Resultat decimal : " << nombre << endl;// affiche le résultat de la conversion en base 10
					else
						cout << "Erreur de conversion !" << endl;// affiche un message d'erreur si la conversion a échoué
				}
				else if (direction == 2)// vérifie si l'utilisateur a choisi la conversion de decimal vers base 24
				{
					long long nombre;// variable pour stocker le nombre en base 10 entré par l'utilisateur
					char texte[100];// tableau de caractères pour stocker le résultat de la conversion en base 24

					cout << "Entrez le nombre decimal : ";// demande à l'utilisateur d'entrer un nombre en base 10

					if (!(cin >> nombre))// vérifie si l'entrée de l'utilisateur est un entier valide
					{
						cin.clear();// réinitialise l'état d'erreur de l'entrée standard
						cin.ignore(10000, '\n');// ignore les caractères restants dans le flux d'entrée jusqu'à la fin de la ligne pour éviter les problèmes lors de la lecture des entrées suivantes
						cout << "Nombre invalide !" << endl;// affiche un message d'erreur si l'entrée n'est pas un entier valide
						break;
					}

					b24_status statut = ll_to_b24(nombre, texte, 100);// appelle la fonction ll_to_b24() pour convertir le nombre en base 10 en une chaîne de caractères représentant le nombre en base 24

					if (statut == B24_OK)
						cout << "Resultat en base 24 : " << texte << endl;
					else
						cout << "Erreur de conversion !" << endl;
				}

				else if (direction == 3)
				{
					string expression;
					token* tokens = NULL;
					size_t count = 0;
					long long resultat;

					cout << "Entrez votre expression en base 24 : ";
					getline(cin, expression);

					size_t erreur = lexer_tokenize(expression.c_str(), &tokens, &count);

					if (erreur != 0)
					{
						cout << "Erreur lors de l'analyse de l'expression !" << endl;
					}
					else
					{
						eval_status statut = parser_evaluate(tokens, count, &resultat);

						if (statut == EVAL_OK)
						{
							char texte[100];
							b24_status conversion = ll_to_b24(resultat, texte, 100);
							if (conversion == B24_OK)
								cout << "Resultat en base 24 : " << texte << endl;
							else
								cout << "Erreur de conversion du resultat !" << endl;
						}
						else
						{
							if (statut == EVAL_ERR_DIV_ZERO)
								cout << "Division par zero impossible !" << endl;
							else if (statut == EVAL_ERR_OVERFLOW)
								cout << "Depassement de capacite !" << endl;
							else
								cout << "Erreur dans l'expression !" << endl;
						}
					}

					lexer_free(tokens);
				}
				else
				{
					cout << "Direction invalide !" << endl;// affiche un message d'erreur si l'utilisateur entre une direction de conversion invalide
				}

				break;// termine le bloc de code pour le choix 5 du menu
			}

			case 6:
				cout << "Au revoir !" << endl;// affiche un message d'au revoir lorsque l'utilisateur choisit de quitter le programme
				break;

			default:
				cout << "Choix invalide !" << endl;// affiche un message d'erreur si l'utilisateur entre un choix invalide
			}

		} while (choix != 6);

		return 0;
	}
	
		
	



	
	
	
