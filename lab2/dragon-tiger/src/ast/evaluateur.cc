#include "evaluateur.hh"
#include "../utils/errors.hh"



namespace ast {


void evaluateur::visit(const IntegerLiteral &literal) {
  // Règle 1 : Un entier vaut lui-même
  result = literal.value;
}

void evaluateur::visit(const BinaryOperator &binop) {
  // 1. On visite (évalue) le côté gauche
  binop.get_left().accept(*this);
  int left = result; // On sauvegarde le résultat de gauche

  // 2. On visite (évalue) le côté droit
  binop.get_right().accept(*this);
  int right = result; // On sauvegarde le résultat de droite

  // 3. On fait le calcul
  switch (binop.op) {
    case o_plus:   result = left + right; break;
    case o_minus:  result = left - right; break;
    case o_times:  result = left * right; break;
    case o_divide: 
      if (right == 0) 
        utils::error(binop.loc, "division by zero");
      result = left / right; 
      break;
    
    // Comparaisons (Vrai = 1, Faux = 0)
    case o_eq:  result = (left == right); break;
    case o_neq: result = (left != right); break;
    case o_lt:  result = (left < right); break;
    case o_le:  result = (left <= right); break;
    case o_gt:  result = (left > right); break;
    case o_ge:  result = (left >= right); break;


    default: 
      utils::error(binop.loc, "internal error: unknown operator in evaluator");
  }
}

void evaluateur::visit(const Sequence &seq) {
  const auto exprs = seq.get_exprs();

  // Règle du TP : Une séquence vide est une erreur
  if (exprs.empty())
    utils::error(seq.loc, "empty sequence is not allowed in evaluator");

  // On évalue toutes les expressions une par une
  for (auto expr : exprs) {
    expr->accept(*this);
    // 'result' est mis à jour à chaque tour.
    // À la fin de la boucle, 'result' contient la valeur de la DERNIÈRE expression.
  }
}

void evaluateur::visit(const IfThenElse &ite) {
  // 1. On évalue la condition
  ite.get_condition().accept(*this);

  // 2. Si le résultat n'est pas 0 (Vrai)
  if (result != 0) {
    ite.get_then_part().accept(*this);
  } 
  // 3. Sinon (Faux)
  else {
    ite.get_else_part().accept(*this);
  }
}


// L'énoncé dit : "Tous les autres nœuds devraient augmenter une erreur"

void evaluateur::visit(const StringLiteral &e) {
  utils::error(e.loc, "evaluation of StringLiteral not implemented");
}

void evaluateur::visit(const Let &e) {
  utils::error(e.loc, "evaluation of Let not implemented");
}

void evaluateur::visit(const Identifier &e) {
  utils::error(e.loc, "evaluation of Identifier not implemented");
}

void evaluateur::visit(const VarDecl &e) {
  utils::error(e.loc, "evaluation of VarDecl not implemented");
}

void evaluateur::visit(const FunDecl &e) {
  utils::error(e.loc, "evaluation of FunDecl not implemented");
}

void evaluateur::visit(const FunCall &e) {
  utils::error(e.loc, "evaluation of FunCall not implemented");
}

void evaluateur::visit(const WhileLoop &e) {
  utils::error(e.loc, "evaluation of WhileLoop not implemented");
}

void evaluateur::visit(const ForLoop &e) {
  utils::error(e.loc, "evaluation of ForLoop not implemented");
}

void evaluateur::visit(const Break &e) {
  utils::error(e.loc, "evaluation of Break not implemented");
}

void evaluateur::visit(const Assign &e) {
  utils::error(e.loc, "evaluation of Assign not implemented");
}

} // namespace ast