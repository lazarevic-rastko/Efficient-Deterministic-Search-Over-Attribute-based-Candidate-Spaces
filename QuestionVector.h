#ifndef _QUESTION_VECTOR
#define _QUESTION_VECTOR

#include"Question.h"
#include<vector>
using std::vector;

//U objektu ove klase cuvaju se sva pitanja kojim sistem raspolaze
//allQuestions_ je vektor tipa Question, i cuva sva pitanja koja se ucitaju iz fajla

class QuestionVector {
public:
	void createQuestionVector(ifstream& file);
	int getNumOfQue()const;
	void clearQuestionVector();
	void writeAllQuestions() const;
	Question& getQuestion(int index);
private:
	void addNewQuestion(string& questionText);
	vector<Question> allQuestions_;
};

#endif 
