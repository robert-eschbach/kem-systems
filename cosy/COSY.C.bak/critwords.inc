

/* Include file critwords.c from knuthbend.c */




/* Prozedur- und Funktionsdeklarationen des Moduls critwords.pas. */


extern take_new_packet(list_of_crit_words **packet, list_of_crit_words **garbage);

extern insert_crit_word(list_of_crit_words **crit_words, regelmenge **left_rule, regelmenge **right_rule, list_of_crit_words **garbage, wort cword, wort cpair1, wort cpair2, three ord_type_, integer *function_g_, integer (*syllabl_table_)[95], regelmenge *set_of_rules_);

extern delete_crit_word(list_of_crit_words **crit_words, regelmenge **rule, list_of_crit_words **garbage);

extern generate_all_overlap(regelmenge *set_of_rules, regelmenge *new_element, list_of_crit_words **pairs, list_of_crit_words **garbage, int *count, boolean equal, three ord_type, integer *function_g_, integer (*syllabl_table)[95], int *plus_overlap);


/* End. */
