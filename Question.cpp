#include "Question.h"
#include"SetElement.h"

#include<iostream>
using namespace std;

Question::Question(string questionText):questionText_(questionText){}

void Question::addNewAnswer(string newAnswer){
	//vrsi dodavanje novog odgovora
	allAnswers_.insert(newAnswer);
}

string Question::getQuestionText() const{
	//vraca tekst datog pitanje
	return questionText_;
}

void Question::writeAnswers() const{
	//vrsi ispis svih odgovora na dato pitanje
	for (auto it = allAnswers_.begin();it != (--allAnswers_.end());it++) { 
		if (*it == NO_ANSWER)continue;
		cout << *it << ","; }
	cout << *(--allAnswers_.end());
}

string Question::getMinAnswer()const{
	//Ova funkcionalnost se ne koristi
	//vraca pitanje koje je leksikografski najmanje
	if (!allAnswers_.empty()) {
		return *(--allAnswers_.end());
	}
	else { return""; }
}

string Question::getMaxAnswer()const{
	//Ova funkcionalnost se ne koristi
	//vraca pitanje koje je leksikografski najvise
	if (!allAnswers_.empty()) {
		return *allAnswers_.begin();
	}
	else return "";

}

set<string>& Question::getAnswers(){
	//vraca referencu na odgovore
	return allAnswers_;
}

bool Question::noAnswers() const{
	//vraca da li na dato pitanje postoji odgovora, bez da se racuna NO_ANSWER(***)
	//cout << allAnswers_.size();
	return (allAnswers_.size()==1 && (*allAnswers_.begin())==NO_ANSWER) || allAnswers_.empty();
}

bool Question::notValidAnswer(string ans) const{
	//vrsi proveru da li je string zadat sa ans pripadu skupu odgovora na dato pitanje
	//ako ans ne pripada skupu odgovora vraca true, inace false
	return allAnswers_.find(ans)==allAnswers_.end();
}
