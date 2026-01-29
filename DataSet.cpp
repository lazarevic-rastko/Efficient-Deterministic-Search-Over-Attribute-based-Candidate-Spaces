#include "DataSet.h"
#include"exceptions.h"
#include "Question.h"
#include"QuestionVector.h"

#include<fstream>
#include<iostream>
using namespace std;

void DataSet::loadFile( ifstream& file, QuestionVector& queVec){
	//ovde vrsimo citanje fajla, liniju po liniju, primamo kao formalne parametre
	// reference na ulazni datotecni stream i objekat klase QuestionVector
	string line;
	while (getline(file, line)) {
		if (line.empty())continue; //prazna linija se preskace
		SetElement temp(line); //kreiramo novi objekat SetElement
		addElement(temp,queVec); //dodajemo ga u odgovarajuci skup
	}
	if (elements_.size() == EMPTY_SET)throw new AnswersAreNotInFile(); //ako ne procitamo nikakve informacije bacamo izuzetak
}

void DataSet::addElement(SetElement& el,QuestionVector& queVec){
	//vrsi se dodavanje novog elementa, kako samog objekta SetElement 
	//po potrebi i imena koje je u njemu sadrzano
	if (el.getNumOfAnswers() != queVec.getNumOfQue())throw new AnswersFormatIsNotValid();
	if (elements_.insert(el).second == false)throw new SetOfAnswersAlreadyExsist();
	//if (ansElements_.insert(el.getName()).second == false) throw new NameAlreadyExsist();

	//pri dodavanju svakog elementu vrsimo azuriranje baze odgovora na svako pitanje
	for (int i = 0;i < el.getNumOfAnswers();i++) {
		queVec.getQuestion(i).addNewAnswer(el.getAnswer(i));
	}
}

void DataSet::clearDataSet(){
	//pozivamo funkcije za ciscenje kontejnera i stavlja vrednosti atributa objekata na "neutralne, genericke"
	names_.clear();
	elements_.clear();
	hellperOne_.setAnswersCompresd("");
	hellperOne_.setName("");
}

set<SetElement>::iterator  DataSet::findByAnswers(string& ans){
	//vrsi pretragu kolekcije SetElements prema stringu ans
	//ako element ne postoji baca izuzetak
	hellperOne_.setAnswersCompresd(ans);
	if (elements_.find(hellperOne_)!=elements_.end()) { return elements_.find(hellperOne_); }
	else throw new ElementDoesNotExist();
}

set<SetElement>::iterator  DataSet::findLowerBound(string& ans) {
	//Ova funkcionalnost se ne koristi, ali vraca donje ogranicenje skupa
	hellperOne_.setAnswersCompresd(ans);
	return elements_.lower_bound(hellperOne_);
}

set<SetElement>::iterator DataSet::findUpperBound(string& ans){
	//Ova funkciolanost se ne koristi ali vraca gornje ograncenje skupa

	hellperOne_.setAnswersCompresd(ans);
	//try {findByAnswers(ans); }
	//catch (ElementDoesNotExist) { return elements_.upper_bound(hellperOne_); }
	return elements_.upper_bound(hellperOne_);
	//return --elements_.upper_bound(hellperOne_);
}

set<SetElement>& DataSet::getElements(){
	//vraca referencu na skup
	return elements_;
}

set<string>& DataSet::getNames(){
	//vraca referencu na skup
	return names_;
}
