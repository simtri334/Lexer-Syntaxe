#include <iostream>
#include "lexer.h"
#include "automate.h"


int main(void) {
   string chaine("(1+34)*123");

   Lexer l(chaine);
   Automate automate(&l);
   automate.lecture();
   if (automate.hasError()) {
      cout << "Erreur syntaxique" << endl;
      return 1;
   }

   cout << automate.getResult() << endl;
   return 0;
}

