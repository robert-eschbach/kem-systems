

/* Include file handle_tietze.c from ip_handling.c */



/* Prozedur- und Funktionsdeklarationen des Moduls handle_tietze.pas. */



extern int min_gew(wort w, integer *function_g_);

extern int gew(wort w, integer *function_g_);

extern char max_elem(wort w, integer (*syllable_table)[95]);

extern max_elems(wort w, long int *buchst, char *m_el, int *anz, integer (*syllable_table)[95]);

extern print_precedence_extended(FILE *outfile, char b1, char b2);

extern s_buchst(long int *buchst_);

extern lese_buchst(char *b);

extern lese_zahl(int *n);


extern handle_tietze(wort wort1, wort wort2, int tietze_handling, integer *function_g, int ord_type, integer (*syllable_table)[95], regelmenge *set_of_rules);


/* End. */
