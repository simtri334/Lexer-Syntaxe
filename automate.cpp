#include "automate.h"

#include <iostream>

#include "lexer.h"
#include "state.h"
#include "symbole.h"


Automate::Automate(Lexer* l) : lexer(l), accepted(false), error(false), result(0) {
    statestack.push_back(new State0());
}

Automate::~Automate() {
    for (Symbole* s : symbolstack) delete s;
    for (State*   e : statestack)  delete e;
}


void Automate::lecture() {
    run();
}

void Automate::run() {
    while (!accepted && !error) {
        Symbole* s = lexer->Consulter();
        statestack.back()->transition(*this, s);
    }
}


void Automate::decalage(Symbole* s, State* e) {
    symbolstack.push_back(s);
    statestack.push_back(e);
    lexer->Avancer();
}

void Automate::transitionsimple(Symbole* s, State* e) {
    symbolstack.push_back(s);
    statestack.push_back(e);
}


void Automate::reduction(int n, Symbole* s) {
    for (int i = 0; i < n; i++) {
        delete statestack.back();
        statestack.pop_back();
    }
    statestack.back()->transition(*this, s);
}


Symbole* Automate::popSymbol() {
    Symbole* s = symbolstack.back();
    symbolstack.pop_back();
    return s;
}

void Automate::popAndDestroySymbol() {
    delete symbolstack.back();
    symbolstack.pop_back();
}

// états terminaux

void Automate::accepter() {
    // L'expression finale (non-terminal E) est au sommet de la pile de symboles.
    if (!symbolstack.empty())
        result = static_cast<Expression*>(symbolstack.back())->getValeur();
    accepted = true;
}

void Automate::erreur() {
    std::cerr << "Erreur syntaxique" << std::endl;
    error = true;
}


bool Automate::isAccepted() const { return accepted; }
bool Automate::hasError()   const { return error;    }
int  Automate::getResult()  const { return result;   }
