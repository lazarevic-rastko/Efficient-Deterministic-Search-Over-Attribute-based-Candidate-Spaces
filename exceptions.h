#ifndef _EXCEPTIONS
#define _EXCEPTIONS

#include<exception>
using std:: exception;

class SetOfAnswersAlreadyExsist : public std::exception {
public:
	SetOfAnswersAlreadyExsist() : std::exception ("GRESKA - Set odgovora se ponavlja u sistemu!") {}
};
class NameAlreadyExsist :public std::exception {
public:
	NameAlreadyExsist() : std::exception("GRESKA - ime vec postoji u sistemu!") {};
};
class InputIsNotCorect :public std::exception {
public:
	InputIsNotCorect() : std::exception("Sistem ne moze da pronadje primerke sa ovakvim osobinama. Proverite vas unos!") {};
};
class AnswersFormatIsNotValid :public exception {
public:
	AnswersFormatIsNotValid() :exception("FAJL NIJE ISPRAVAN\nFormat odgovora nije validan!(Broj odgovora ne odgovara broju pitanja)") {};

};
class ElementDoesNotExist:public exception {
public:
	ElementDoesNotExist() : exception("Element sa takvim setom odgovora ne postoji!") {};
};
class QuestionsAreNotInFile :public exception {
public:
	QuestionsAreNotInFile() : exception("FAJL NIJE ISPRAVAN - pitanja nisu regularno ucitana!") {};
};
class AnswersAreNotInFile :public exception {
public:
	AnswersAreNotInFile() : exception("FAJL NIJE ISPRAVAN - odgovori nisu regularno ucitani") {};
};
//poslednji se ne koristi
class UndefinedSituation : public exception {
public:
	UndefinedSituation() :exception("Pogadjanje u jednom pokusaju nije moguce.") {};
};

#endif