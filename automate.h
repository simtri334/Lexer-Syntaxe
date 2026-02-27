#pragma once

#include <vector>

class Lexer;
class Symbole;
class State;

class Automate {
public:
	explicit Automate(Lexer* l);
	~Automate();

	void lecture();
	void run();

	void decalage(Symbole* s, State* e);
	void transitionsimple(Symbole* s, State* e);
	void reduction(int n, Symbole* s);

	Symbole* popSymbol();
	void popAndDestroySymbol();

	void accepter();
	void erreur();

	bool isAccepted() const;
	bool hasError() const;
	int getResult() const;

private:
	std::vector<Symbole*> symbolstack;
	std::vector<State*> statestack;
	Lexer* lexer;
	bool accepted;
	bool error;
	int result;
};
