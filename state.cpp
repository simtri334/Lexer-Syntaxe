#include "state.h"
#include "automate.h"
#include "symbole.h"
#include <iostream>

State0::State0() : State("S0") {}
State1::State1() : State("S1") {}
State2::State2() : State("S2") {}
State3::State3() : State("S3") {}
State4::State4() : State("S4") {}
State5::State5() : State("S5") {}
State6::State6() : State("S6") {}
State7::State7() : State("S7") {}
State8::State8() : State("S8") {}
State9::State9() : State("S9") {}


bool State0::transition(Automate& a, Symbole* s) {
    switch (int(*s)) {
        case INT:     a.decalage(s, new State3());         break;
        case OPENPAR: a.decalage(s, new State2());         break;
        case E:       a.transitionsimple(s, new State1()); break;
        default:      a.erreur();                          break;
    }
    return true;
}


bool State1::transition(Automate& a, Symbole* s) {
    switch (int(*s)) {
        case PLUS: a.decalage(s, new State4()); break;
        case MULT: a.decalage(s, new State5()); break;
        case FIN:  a.accepter();                break;
        default:   a.erreur();                  break;
    }
    return true;
}

bool State2::transition(Automate& a, Symbole* s) {
    switch (int(*s)) {
        case INT:     a.decalage(s, new State3());         break;
        case OPENPAR: a.decalage(s, new State2());         break;
        case E:       a.transitionsimple(s, new State6()); break;
        default:      a.erreur();                          break;
    }
    return true;
}


bool State3::transition(Automate& a, Symbole* s) {
    switch (int(*s)) {
        case PLUS:
        case MULT:
        case CLOSEPAR:
        case FIN: {
            Entier* val = static_cast<Entier*>(a.popSymbol()); 
            int v = val->getValeur();
            delete val;
            a.reduction(1, new Expression(v));    
            break;
        }
        default: a.erreur(); break;
    }
    return true;
}
bool State4::transition(Automate& a, Symbole* s) {
    switch (int(*s)) {
        case INT:     a.decalage(s, new State3());         break;
        case OPENPAR: a.decalage(s, new State2());         break;
        case E:       a.transitionsimple(s, new State7()); break;
        default:      a.erreur();                          break;
    }
    return true;
}


bool State5::transition(Automate& a, Symbole* s) {
    switch (int(*s)) {
        case INT:     a.decalage(s, new State3());         break;
        case OPENPAR: a.decalage(s, new State2());         break;
        case E:       a.transitionsimple(s, new State8()); break;
        default:      a.erreur();                          break;
    }
    return true;
}

bool State6::transition(Automate& a, Symbole* s) {
    switch (int(*s)) {
        case PLUS:     a.decalage(s, new State4()); break;
        case MULT:     a.decalage(s, new State5()); break;
        case CLOSEPAR: a.decalage(s, new State9()); break;
        default:       a.erreur();                  break;
    }
    return true;
}


bool State7::transition(Automate& a, Symbole* s) {
    switch (int(*s)) {
        case MULT:
            a.decalage(s, new State5());   // priorité * > +
            break;
        case PLUS:
        case CLOSEPAR:
        case FIN: {
            Expression* droite = static_cast<Expression*>(a.popSymbol()); // E droite
            a.popAndDestroySymbol();           // +
            Expression* gauche = static_cast<Expression*>(a.popSymbol()); // E gauche
            int v = gauche->getValeur() + droite->getValeur();
            delete gauche;
            delete droite;
            a.reduction(3, new Expression(v)); // r2 : E -> E + E
            break;
        }
        default: a.erreur(); break;
    }
    return true;
}


bool State8::transition(Automate& a, Symbole* s) {
    switch (int(*s)) {
        case PLUS:
        case MULT:
        case CLOSEPAR:
        case FIN: {
            Expression* droite = static_cast<Expression*>(a.popSymbol()); // E droite
            a.popAndDestroySymbol();           // *
            Expression* gauche = static_cast<Expression*>(a.popSymbol()); // E gauche
            int v = gauche->getValeur() * droite->getValeur();
            delete gauche;
            delete droite;
            a.reduction(3, new Expression(v)); // r3 : E -> E * E
            break;
        }
        default: a.erreur(); break;
    }
    return true;
}


bool State9::transition(Automate& a, Symbole* s) {
    switch (int(*s)) {
        case PLUS:
        case MULT:
        case CLOSEPAR:
        case FIN: {
            a.popAndDestroySymbol();           // )
            Expression* expr = static_cast<Expression*>(a.popSymbol()); // E
            a.popAndDestroySymbol();           // (
            int v = expr->getValeur();
            delete expr;
            a.reduction(3, new Expression(v)); // r4 : E -> ( E )
            break;
        }
        default: a.erreur(); break;
    }
    return true;
}