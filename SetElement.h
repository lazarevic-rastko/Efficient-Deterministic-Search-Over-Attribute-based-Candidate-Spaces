#ifndef _SET_ELEMENT
#define _SET_ELEMENT

#include"QuestionVector.h"
#include<string>
#include<vector>
using std::string;

#define NO_ANSWER "***" //za pitanja koja nemaju odgovor umecemo ovaj string
#define SEP '|'

//Objekti ove klase se koriste kao elementi baze podataka, u kojim cemo cuvati podatke iz ulaznog fajla


class SetElement {
public:
	SetElement(string line);
	SetElement();
	string getAnswersCompresd() const;
	string getName()const;
	string getAnswer(int index)const;
	int getNumOfAnswers()const;
	void setAnswersCompresd(string answ);
	void setName(string name);
	void writeAnswerWithIndex(int num)const;
	bool operator<(const SetElement& otherSetElem) const {
		//operator < koji je preklopeljen za rad implementacije ovog objekta kao elementa skupa
		//definise se za konkateniran string odgovora na pitanja
		return answersCompresd_ < otherSetElem.answersCompresd_;
	}
private:
	string processInput(string line);
	string answersCompresd_; //konkatenirani odgovori na pitanja
	string name_;			 //ime primerka
	vector <string> answers_; //odgovori na pitanja u vektoru
};

#endif