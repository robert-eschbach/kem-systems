

/* Include file normalf.c from knuthbend.c */



/* Prozedur- und Funktionsdeklarationen des Moduls normalf.pas. */



extern simple_list *schnitt(simple_list *l1, simple_list *l2, int ord_type, integer *function_g_, integer (*syllabl_table_)[95]);

extern int anzahl(simple_list *l1);

extern sons(list **sons_list, wort father, regelmenge *rule);

extern insert_close(list *sons_list, boolean *inserted, int ord_type, integer *function_g_, integer (*syllabl_table)[95], list *open, list *close, regelmenge *set_of_rules);

extern insert_open(list **sons_list, list **open, list **close);

extern normalform(wort crit_pair, regelmenge *set_of_rules, int ord_type, integer *function_g_, integer (*syllabl_table)[95], simple_list **norm_list);


/* End. */
