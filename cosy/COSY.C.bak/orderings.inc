

/* Include file orderings.c from criteria.c */


/* Prozedur- und Funktionsdeklarationen des Moduls orderings.pas. */



extern int lexical_order(wort x, wort y, integer (*syllable_table)[95]);

extern int lexical_order_ascii(wort x, wort y);

extern int ordering_type_i(wort x, wort y, integer (*syllable_table)[95]);

extern int ordering_type_ii(wort x, wort y);

extern int ordering_type_iii(wort x, wort y, integer *g_, integer (*syllable_table)[95]);

extern clear_table(integer (*syllable_table)[95]);

extern clear_rl_status(char *rl_status);

extern init_table(integer (*syllable_table)[95], two precedence);

extern init_rl_status(char *rl_status, char d);

extern trans_huelle(integer (*syllable_table)[95], boolean *ok);

extern change_table(integer (*syllable_table)[95], char *precedence_string_, int length, boolean *ok);

extern change_rl_status(char *rl_status, char d, char *status_string_, int length);

extern init_precedence_string(long int *alphabet_, char *precedence_string, int *length, two number);

extern int syllable_ordering(wort w2, wort w1, integer (*syllable_table_)[95], regelmenge *set_of_rules_);

extern int smaller(int otype, wort x, wort y, integer *g_, integer (*syllable_table)[95], regelmenge *set_of_rules);

extern boolean equal(wort x, wort y);


/* End. */
