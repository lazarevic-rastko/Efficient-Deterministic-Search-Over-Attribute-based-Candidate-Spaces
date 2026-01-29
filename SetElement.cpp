#include "setElement.h"

#include <iostream>
using namespace std;

SetElement::SetElement(string line) :answersCompresd_("") {
	name_ = processInput(line); //konstruktor sa formalnim parametrom line, koji predstavlja jednu liniju teksta iz ulaznog fajla
}

SetElement::SetElement(): answersCompresd_(""), name_("") {}

string SetElement::getAnswersCompresd() const{
	return answersCompresd_; //funkcija koja vra?a konkateniran string odgovora za dati primerak
}

string SetElement::getName()const {
	return name_; //funkcija koja vra?a ime datog primerka
}

string SetElement::getAnswer(int ansNum) const{
	return answers_[ansNum];  //funkcija koja vra?a odgovor na ansNum pitanje po redu iz vektora odgovora, gde je prvo pitanje na nultoj pozijiciji
}

int SetElement::getNumOfAnswers() const{
	return answers_.size(); //funkcija koja vra?a broj odgovora za dati primerak, ovo sustinski treba da vrati broj pitanja 
}

void SetElement::setAnswersCompresd(string answ){
	answersCompresd_ = answ; //postavlja vrednost konkateniranog stringa odgovora na answ
}

void SetElement::setName(string name){
	name_ = name; //postavlja vrednost imena primerka na name
}

void SetElement::writeAnswerWithIndex(int num)const{
	cout<<answers_[num]; //ispisuje odgovr na num-to pitanje, gde numeracija pitanja krece od 0
}

string SetElement::processInput(string line) {
	//funkcija koja vrsi isecanje i konkatenciju jednog reda teksta iz fajla i popunjava polja objekta
	//povratna vrednost funkcije predstavlja zadnju rec, tj. ime primerka
	//separator za isecanje je zarez, dok konkatenira sa |
	string word = "";
	for (int i = 0;i < line.length();i++) {
		if (line[i] != ',') {
			word += line[i];
		}
		else { word = (word.length() == 0) ? NO_ANSWER : word;
		answers_.push_back(word);
		answersCompresd_ += ( word+ SEP);word = ""; }
	}
	return word;
}

