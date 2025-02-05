

/* Include file speicher.c from faktor.c */



/* Variablen- Prozedur- und Funktionsdeklarationen des Moduls Speicher.pas. */


extern frei(regelmenge *r_ptr);

extern frei_str_maxf(str_maxf *ptr);

extern frei_r_bereich(r_bereich_elem *ptr);

extern frei_mf(mf_elem *ptr);

extern frei_mischf(mischf_elem *ptr);

extern frei_list_of_str_maxf(str_maxf *anf, str_maxf *ende);

extern frei_r_bereich_liste(r_bereich_elem *anf, r_bereich_elem *ende);

extern frei_mf_liste(mf_elem *anf, mf_elem *ende);

extern frei_mischf_liste(mischf_elem *anf, mischf_elem *ende);

extern rek_frei_r_bereich_liste(r_bereich_elem *anf, r_bereich_elem *ende);

extern frei_t_reg(t_reg *ptr);

extern frei_t_reg_liste(t_reg **ptr);

extern frei_t_mf_block(t_mf_block *ptr);

extern frei_alle_t_mf_block(t_mf_block *block);

extern frei_t_sub_hypo(t_sub_hypo *ptr);

extern frei_alle_sub_hypos(t_sub_hypo *ptr);

extern frei_t_hypothesis(t_hypothesis *ptr);

extern frei_alle_hypothesis(t_hypothesis *ptr);


extern neu(regelmenge **r_ptr);

extern neu_str_maxf(str_maxf **ptr);

extern neu_r_bereich(r_bereich_elem **ptr);

extern neu_mf(mf_elem **ptr);

extern neu_mischf(mischf_elem **ptr);

extern neu_t_reg(t_reg **ptr);

extern neu_t_mf_block(t_mf_block **ptr);

extern neu_t_sub_hypo(t_sub_hypo **ptr);

extern neu_t_hypothesis(t_hypothesis **ptr);


/* End. */
