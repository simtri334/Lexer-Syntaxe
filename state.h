#pragma once
#include <string>

class Automate;
class Symbole;


class State {
public:
    State(std::string n) : name(n) {}
    virtual ~State() {}
    virtual bool transition(Automate& automate, Symbole* s) = 0;
protected:
    std::string name;
};

class State0 : public State { public: State0(); bool transition(Automate&, Symbole*) override; };
class State1 : public State { public: State1(); bool transition(Automate&, Symbole*) override; };
class State2 : public State { public: State2(); bool transition(Automate&, Symbole*) override; };
class State3 : public State { public: State3(); bool transition(Automate&, Symbole*) override; };
class State4 : public State { public: State4(); bool transition(Automate&, Symbole*) override; };
class State5 : public State { public: State5(); bool transition(Automate&, Symbole*) override; };
class State6 : public State { public: State6(); bool transition(Automate&, Symbole*) override; };
class State7 : public State { public: State7(); bool transition(Automate&, Symbole*) override; };
class State8 : public State { public: State8(); bool transition(Automate&, Symbole*) override; };
class State9 : public State { public: State9(); bool transition(Automate&, Symbole*) override; };