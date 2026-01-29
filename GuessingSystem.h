#ifndef _GUESSING_SYSTEM
#define _GUESSING_SYSTEM

#include"DataSet.h"

#define OFF 0  //indikator neaktivnog stanja
#define ON 1   //indikator aktivnog stanja
#define HIGH_CHAR '}' //pomocni karakter za "leksikografsku jacinu"

class GuessingSystem {
public:
	GuessingSystem();
	void openTerminal();
private:
	void guessComand();
	void tryComand();
	void infoComand();
	void comandNew();
	void deleteComand();
	void setFileName(string fileName);
	void fileLoading(ifstream& file);
	//NOVE KOMANDE U OVOM ODELJKU

	QuestionVector questions_;
	DataSet elementStructure_;
	string fileName_;
};
/*
DODATNE INFORMACIJE 
- stil kodiranja: CamelCase
- jezik kodiranje: Engleski (engleska latinica)
- jezik interfejsa: Srpski (srpska latinica (ASCII - kodiranje))
- polja klasa oznacena sa _ (npr. int polje_), formalni parametri funkcija clanica klasa bez _
- Preporuceni redosled citanja koda:
1. SetElement
2. Question
3. QuestionVector
4. DataSet
5. GuessingSystem
 ;)
*/
#endif