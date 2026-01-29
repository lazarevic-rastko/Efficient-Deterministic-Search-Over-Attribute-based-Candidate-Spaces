#ifndef _DATA_SET
#define _DATA_SET

#include"SetElement.h"
#include<set>
using std::set;

#define EMPTY_SET 0 //makro koji je indikator da je skup prazan

//objekte ove klase cemo koristiti kao strukturu u koju cemo pakovati nase podatke
//cine ga: skup ,tipa string, names_ gde cemo cuvati imena (ovo aktivaramo samo ako od nas to zahtevaju) 
//skup ,tipa SetElement, elements_ gde cuvamo podatake o nasim primercima
//i objekat klase SetElement hellperOne_ koji ce nam biti od koristi za neke funkcionalnosti

class DataSet {
public:
	void loadFile( ifstream& file, QuestionVector& queVec);
	void addElement(SetElement& el,QuestionVector& queVec);
	void clearDataSet();
	set<SetElement>::iterator findByAnswers(string& chek);
	set<SetElement>::iterator findLowerBound(string& ans);
	set<SetElement>::iterator findUpperBound(string& ans);
	set<SetElement>& getElements();
	set<string>& getNames();

private:
	SetElement hellperOne_;
	set<SetElement> elements_;
	set<string> names_;
};

#endif