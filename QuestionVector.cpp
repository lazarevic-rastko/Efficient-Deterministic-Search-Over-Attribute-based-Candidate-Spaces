#include"exceptions.h"
#include"Question.h"
#include "QuestionVector.h"
#include "SetElement.h"

#include<fstream>
#include<iostream>
using namespace std;

void QuestionVector::createQuestionVector(ifstream& file){
	//iz objekta ifstream cita se prva linija teksta
	//kreiraju se objekti tipa Question, i dodaju u strukturu podataka vector
	string line;
	getline(file,line);
	if (line.empty())throw new QuestionsAreNotInFile();
	string word = "";
	for (int i = 0;i < line.length();i++) {
		if (line[i] != ',')word += line[i];
		else { addNewQuestion(word);word = ""; }
	}
	addNewQuestion(word);
}

void QuestionVector::addNewQuestion(string& questionText){
	allQuestions_.push_back(Question(questionText));//ubacuje novi element u kolekciju allQuestions_
}

int QuestionVector::getNumOfQue()const{
	return allQuestions_.size();//vraca broj pitanja
}

void QuestionVector::clearQuestionVector(){
	allQuestions_.clear();//vrsi praznjenje kolekcije pitanja
}

void QuestionVector::writeAllQuestions() const{
	//vrsi ispis svih pitanja sa separatorm |
	for (int i = 0;i<allQuestions_.size();i++) {
		cout<<allQuestions_[i].getQuestionText()<<SEP;
	}
	cout << endl;
}

Question& QuestionVector::getQuestion (int queNum){
	//vraca referencu na pitanje iz kolekcije pod rednim brojem queNum
	return allQuestions_[queNum];
}
