

/* Include file criteria.c from inout.c */


/* Prozedur- und Funktionsdeklarationen des Moduls criteria.pas. */



extern mark_rule_pc_po(regelmenge *regel_x);

extern mark_rules_pc_po(regelmenge *regelmenge_x);

extern boolean criteria_mod(boolean change, int criteria, regelmenge *compare1, regelmenge *compare2, regelmenge *menge_der_regeln, int pos, int len);

extern boolean criteria_kb_overlap(boolean change, int criteria, regelmenge *compare1, regelmenge *compare2, regelmenge *menge_der_regeln, int pos, int len);

extern boolean criteria_kb_in(boolean change, int criteria, regelmenge *compare1, regelmenge *compare2, regelmenge *menge_der_regeln, int pos, int len);


/* End. */
