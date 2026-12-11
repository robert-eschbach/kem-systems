

/* Include file faktor.c from hypo_gen.c */





/* Prozedur- und Funktionsdeklarationen des Moduls faktor.pas. */


extern maxform *faktorisiere_wort(wort w1);

extern maxl_nach_maxfl(maxform *ml, str_maxf **wl);

extern zeige_mischform(char *l_mischform_, char *r_mischform_, boolean mit_nr);

extern zeige_array_exp(t_reg *rg, int anz_exp, int trenner);

extern untersuche_regel(regelmenge *r_ptr, char *l_mischf_, char *r_mischf_, str_maxf **l_passend, str_maxf **r_passend);

extern str_exp_nach_array_exp(char *ex1_, char *ex2_, integer *exp, int *anz_exp, int *trenner);

extern show_exp_struktur(t_mf_block *bl);

extern fakt_rules(regelmenge **set_of_rules, number_list *rule_numbers);

extern comp_fakt(regelmenge *set_of_rules, number_list *rule_numbers, int erste_zahl);

extern comp_fakt_strukt(regelmenge *set_of_rules, number_list *rule_numbers, int erste_zahl);


/* End. */
