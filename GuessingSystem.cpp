#include"exceptions.h"
#include "GuessingSystem.h"

#include<fstream>
#include<iostream>
#include<set>
#include<utility>
using namespace std;

GuessingSystem::GuessingSystem():fileName_(""){}

void GuessingSystem::openTerminal(){
	ifstream file;
	//Funkcija koja pokrece rad terminala
	//Objedinjuje sve funkcionalnosti klase kroz interaktivnu konzolu
	cout << "***************************"<<endl;
	cout << "G U E S I N G   S Y S T E M" << endl;
	cout << "***************************" << endl;
	cout << "K O M A N D E:" << endl;
	cout << "---------------------------------------------------" << endl;
	cout << "LOAD - ucitava novi fajl u sistem " << endl;
	cout << "GUESS - zapocinje proces pogadjanja" << endl;
	cout << "TRY - zapocinje proces pogadanja" << endl;
	cout << "za najmanji broj koraka"<<endl;
	cout << "INFO - daje informaciju u primerku sa" << endl;
	cout << "zadatim imenom" << endl;
	cout << "NEW - ucitava novi primerak" << endl;
	cout << "DELETE - brise, imenom zadat, primerak" << endl;
	cout << "EXIT - okoncava rad termianala" << endl;
	//cout<< NEW_COMAND - 
	cout << "---------------------------------------------------" << endl;
	cout << "*** - oznaka za pitanje na koje odgovor nije poznat" << endl;
	//cout << "ukoliko vam pri unosu nije poznat odgovor na neko pitanje unosite taj simbol"<<endl;
	cout << "---------------------------------------------------" << endl;
	
	string comand;
	int status=OFF;
	cout << "Unesite komande: ";
	cin >> comand;
	try {
		while (comand != "EXIT") {
			if (comand == "LOAD") { 
				if (file.is_open())file.close();
				fileLoading(file);status = ON; }
			else if (comand == "GUESS" && status) { guessComand(); status = ON; }
			else if (comand == "TRY" && status) { 
				try { tryComand(); }
				catch (UndefinedSituation* e) { cout << e->what() << endl; }
			}
			else if (comand == "INFO" && status) { infoComand(); }
			else if (comand == "NEW" && status) { comandNew(); }
			else if (comand == "DELETE" && status) { deleteComand(); }
			//else if(comand=="NEW_COMAND"){}...//nova komanda
			else if (comand == "EXIT" && status) { file.close(); break; }
			else {
				cout << "Unos komande nije prihvatljiv!" << endl;
			}
			cout << "Nova komanda: ";
			cin >> comand;
		}
	}
	//ovde vrsimo "hvatanje" vaznih izuzetaka, sa odgovarajucom porukom
	catch (SetOfAnswersAlreadyExsist* e) { cout << e->what(); }
	catch (NameAlreadyExsist* e) { cout << e->what(); }
	catch (AnswersFormatIsNotValid* e) { cout << e->what(); }
	catch (QuestionsAreNotInFile* e) { cout << e->what(); }
	catch (AnswersAreNotInFile* e) { cout << e->what(); }
}

void GuessingSystem::guessComand(){
	//vrsi pogadjanje elementa, ciklicnim unosom odgovora na postavljana pitanja iz baze
	try {
		string answer = "", result;
		for (int i = 0;i < questions_.getNumOfQue();i++) {
			string temp = "";
			cout << questions_.getQuestion(i).getQuestionText();
			if (questions_.getQuestion(i).noAnswers()) { 
				cout << endl << "Ovo pitanje se preskace - u bazi nema ponudjenih odgovora!" << endl;
				answer += (NO_ANSWER+ SEP);
				continue;
			}
;			//cout<<" ( ";questions_.getQuestion(i).writeAnswers();cout << " ) ";
			cin >> temp;
			while (questions_.getQuestion(i).notValidAnswer(temp)) {
				cout << "Odgovor nije validan! Ponovite unos: ";
				cin >> temp;
			}
			answer += (temp + SEP);
		}
		cout << "Trazeni primerak je: " << elementStructure_.findByAnswers(answer)->getName() << endl;
	}
	catch (ElementDoesNotExist* e) { cout << e->what() << endl;}//u slucaju nepostojanja primerka sa datim osobinama, bacamo izuzetak
}

void GuessingSystem::tryComand() {
	//for (auto it = elementStructure_.getElements().begin();it != elementStructure_.getElements().end();it++)
	// cout << it->getAnswersCompresd()<<endl;

	//Deklaracija neophodnih promenjivih za rad
	int numOfAtempts;
	SetElement tempUpp, tempLow;
	//set<SetElement>::iterator itOne, itTwo,itTemp;
	pair<set<SetElement>::iterator, bool> lower,upper;
	string answers="",temp,max,min;

	//Vrsi kontrolu nad radom sa unosom
	cout << "Unesite broj pokusaja: ";cin >> numOfAtempts;
	while (numOfAtempts <= 0 || numOfAtempts > questions_.getNumOfQue())
	{ cout << "Nevazeci unos! ";cout << "Ponovo unesite: "; cin >> numOfAtempts; }

	//Prolazi kroz numOfAtempts pitanja
	for (int i = 0;i < numOfAtempts;i++) {
		cout << questions_.getQuestion(i).getQuestionText() << " ";

		//ovim uslov se obradjuje situacija kad na pitanje nemamo uopste odgovora u bazi
		if (questions_.getQuestion(i).noAnswers()) {
			cout << endl << "Ovo pitanje se preskace - u bazi nema ponudjenih odgovora!" << endl;
			answers += (NO_ANSWER + '|');
			//if (numOfAtempts == 1)throw new UndefinedSituation();
			numOfAtempts = (numOfAtempts + 1 > numOfAtempts) ? numOfAtempts + 1 : numOfAtempts;
			continue;
		}

		//dalje se proverava validnost unetog odgovora na dato pitanje
		//cout << " ( ";questions_.getQuestion(i).writeAnswers();cout << " ) ";
		cin >> temp;
		while (questions_.getQuestion(i).notValidAnswer(temp)) {
			cout << "Odgovor nije validan! Ponovite unos: ";
			cin >> temp;
		}
		//prvo vrsimo konkatenaciju odgovora
		answers += (temp + SEP);

		//privremeni elementi
		tempLow.setAnswersCompresd(answers);//figurise donju granicu u skupu SetElements-a (sadrze answers u sebi) 
		tempUpp.setAnswersCompresd(answers+HIGH_CHAR+SEP);//figurise gornju granicu  u skupu SetElements-a  

		int distanceWow;
		lower=elementStructure_.getElements().insert(tempLow);//umetanje donje granice u skup --- tip pair
		upper=elementStructure_.getElements().insert(tempUpp);//umetanje gornje granice u skup --- tip pair

		auto itLow = lower.first;
		// ako dodavanje nije uspesno znaci da takav primerak vec postoji i sitem ga dohvata
		if (!lower.second) { cout <<"Sistem je idetifikovao primerak: "<<lower.first->getName() << endl;return; }

		distanceWow = distance(lower.first,upper.first)-1;//gledamo efektivnu udaljenost izmedju iteratora na lower i upper
		cout<<"Broj trenutno identifikovanih primeraka: "<< distanceWow << endl;//ispisuje opseg elemenata koje je sistem locirao

		//indikator da element ne postoji u skupu
		if (distanceWow == 0) { cout << "Element ne postoji u skupu! "<<endl; return; }
		//indikator da u sistemu postoji jedinstven primerak za date osobine
		if (distanceWow == 1) { cout << "Sistem je idetifikovao primerak: "<<(++itLow)->getName()<<endl;return; }

		//izbacujemo privremene elemente
		elementStructure_.getElements().erase(tempLow);
		elementStructure_.getElements().erase(tempUpp);
	}
	//za konacan ispis svih elemenata koji zadovoljavaju set odgovora
	lower = elementStructure_.getElements().insert(tempLow);
	upper = elementStructure_.getElements().insert(tempUpp);

	auto itLow = lower.first;
	auto itUper = upper.first;
	for (itLow++;itLow != itUper;itLow++) {
		cout<<itLow->getName() << endl;
	}
}

void GuessingSystem::setFileName(string fileName){
	//postavlja ime fajla
	fileName_ = fileName;
}

void GuessingSystem::fileLoading(ifstream& file){
	//vrsi rad sa ulaznom datotekom, tj. vrsi ucitavanje podataka u sistem
	string temp;
	questions_.clearQuestionVector();
	elementStructure_.clearDataSet();
	cout << "Sistem je spreman za prihvatanje novog fajla!"<<endl;
	cout << "Unesite ime fajla: ";
	cin >> temp;
	file.open(temp);
	while (!file.is_open()) {
		std::cout << "Fajl je nepostojeci" << endl;
		std::cout << "Unesite ime fajla ponovo: ";
		cin >> temp;
		file.open(temp);
	}
	setFileName(temp);
	questions_.createQuestionVector(file);
	elementStructure_.loadFile(file, questions_);
	cout << "Novi fajl je ucitan!" << endl;
}

void GuessingSystem::infoComand(){
	//daje informacije o primerku sa ucitanim imenom
	string inputName1;
	cout << "Unesite ime: ";
	cin.ignore();
	getline(cin, inputName1);
	for (auto it = elementStructure_.getElements().begin();it != elementStructure_.getElements().end();it++) {
		if (it->getName() == (inputName1)) {
			for (int i = 0;i < questions_.getNumOfQue();i++) {
				cout << questions_.getQuestion(i).getQuestionText()<<" - ";
				it->writeAnswerWithIndex(i);cout << endl;
			} 
			return;
		}
	}
		cout << "Ime primerka nije pronadjeno!" << endl;
}

void GuessingSystem::comandNew(){
	//vrsi dodavanje novog elementa u sistem
	string answer="",temp;
	cout << "Sada mozete dodati novi primerak!"<<endl;
	for (int i = 0;i < questions_.getNumOfQue();i++) {
		cout << questions_.getQuestion(i).getQuestionText();
		cin >> temp;
		answer += (temp)+',';
	}
	cout << "Unesite ime: ";
	cin.ignore();
	getline(cin, temp);
	answer += temp;
	SetElement tempEl(answer);
	elementStructure_.addElement(tempEl, questions_);
}

void GuessingSystem::deleteComand(){
	//vrsi brisanje primerka, sa unetim imenom, iz sistema
	cout << "Unesite naziv primerka koji zelite da izbacite: ";
	string inputName1;
	cin.ignore();
	getline(cin, inputName1);
	for (auto it = elementStructure_.getElements().begin();it != elementStructure_.getElements().end();it++) {
		if (it->getName() == (inputName1)) {
			//for (int i = 0;i < it->getNumOfAnswers();i++) {
				//questions_.getQuestion(i).getAnswers().erase(it->getAnswer(i));
			//}
			elementStructure_.getElements().erase(it);
			elementStructure_.getNames().erase(inputName1);
			cout << "Element je uspesno uklonjen!" << endl;
			return; 
		}
	}
	cout << "Ime primerka nije pronadjeno!" << endl;
}