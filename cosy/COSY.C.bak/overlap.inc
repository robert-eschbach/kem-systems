

/* Include file overlap.c from critwords.c */












/* Prozedur- und Funktionsdeklarationen des Moduls overlap.pas. */

extern boolean eq(wort w1, wort w2);

extern wort ds_n_rest(wort word1, int n);

extern int most_left_position(wort w1, wort w2);

extern wort match_ch(wort word1, char ch);

extern regelmenge *generate_critical_pair_overlap(regelmenge *r1, regelmenge *r2, int pos, int length);

extern regelmenge *generate_critical_pair_in(regelmenge *r1, regelmenge *r2, int pos, int length);

extern regelmenge *check_only_in(boolean change, regelmenge *r1, regelmenge *r2, regelmenge *menge_der_regeln);

extern regelmenge *check_only_overlap(boolean change, regelmenge *r1, regelmenge *r2, regelmenge *menge_der_regeln);

extern regelmenge *check(regelmenge *r1, regelmenge *r2, regelmenge *menge_der_regeln);

extern generate_all_critical_pairs(regelmenge *rm1, regelmenge *rm2, regelmenge *menge_der_regeln, int *anzahl_der_kritischen_paare, int obergrenze, boolean init, regelmenge **critical_pair_list, int *plus_overlap);


/* End. */
