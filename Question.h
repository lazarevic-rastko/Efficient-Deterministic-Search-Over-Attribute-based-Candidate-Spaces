#ifndef _QUESTION
#define _QUESTION

#include<set>
#include<string>

//using namespace std;
using std::string;
using std::set;
using std::ifstream;

//U objektu ove kalse cuvaju se informacije o pitanjima
//polje questionText_ sadrzi tekst samog pitanja
//allAnswers_ je skup svih odgovora na dato pitanje

class Question{
public:
	Question(string questionText);
	void addNewAnswer(string newAnswer);
	string getQuestionText()const;
	void writeAnswers()const;
	string getMinAnswer()const;
	string getMaxAnswer()const;
	set<string>& getAnswers();
	bool noAnswers()const;
	bool notValidAnswer(string ans)const;
private:
	string questionText_;
	set<string> allAnswers_;
};

#endif 
