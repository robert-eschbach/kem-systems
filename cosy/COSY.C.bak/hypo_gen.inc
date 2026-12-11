

/* Include file hypo_gen.c from kommando.c */





/* Prozedur- und Funktionsdeklarationen des Moduls hypo_gen.pas. */


extern generate_hypothesis(int nr, number_list *numbers, boolean all);

extern check_hypothesis(regelmenge *rules_new, number_list *numbers);

extern take_example(number_list *numbers);

extern choose_act_hypo(number_list *sub_hypos, int hypo);

extern show_act_hypo(void);

extern show_act_examples(void);


/* End. */
