

/* Include file service.c from inout.c */












/* Prozedur- und Funktionsdeklarationen des Moduls service.pas. */


extern insert_last(regelmenge **first, regelmenge **last, wort le, wort ri, boolean pc_po_marke, int el1, int el2, int nummer, boolean neue_nr);

extern insert_marked(regelmenge **first, regelmenge **last, wort le, wort ri, boolean mark, boolean pc_po_marke, int el1, int el2, int nummer, boolean neue_nr);

extern insert_rear(wort left, wort right, regelmenge **last_element, boolean marked, boolean pc_po_marke, int el1, int el2, int nummer, boolean neue_nr);

extern insert_rear_pp(wort left, wort right, regelmenge **first_element, regelmenge **last_element, boolean marked, boolean pc_po_marke);

extern regelmenge *append(regelmenge *x, regelmenge *y);

extern concat(regelmenge **x, regelmenge *y, regelmenge **s);

extern swap_x_x(wort *a, wort *b);

extern set_numbers(regelmenge *ptr);

extern regelmenge *copy_of_set(regelmenge *set1);

extern boolean drin(wort word_x, simple_list *list_x, int ord_type, integer *function_g_, integer (*syllabl_table_)[95]);

extern smallest1(wort *element, simple_list *list_x, int o_type, integer *function_g_, integer (*syllabl_table_)[95]);

extern smallest2(wort *element, simple_list *list_x, simple_list *not_list, int o_type, integer *function_g_, integer (*syllabl_table_)[95]);

extern largest1(wort *element, simple_list *list_x, int o_type, integer *function_g_, integer (*syllabl_table_)[95]);

extern largest2(wort *element, simple_list *list_x, simple_list *not_list, int o_type, integer *function_g_, integer (*syllabl_table_)[95]);


/* End. */
