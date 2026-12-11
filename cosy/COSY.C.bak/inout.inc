

/* Include file inout.c from critwords.c */




/* Variablen vom Modul inout.pas */

FILE *protocol;
FILE *temp_protocol;
FILE *statistic;
FILE *temp_statistic;
FILE *infile;
FILE *outfile;

boolean temp_stat_open;
boolean temp_prot_open;

f_n_type f_name;
f_n_type protocol_file;
f_n_type statistic_file;
f_n_type temp_protocol_file;
f_n_type temp_statistic_file;
f_n_type dead_file;


statistic_params kbs_statistic;
statistic_params kbm_statistic;

char strategie;
char alpha;
char reduce_strategy;
char ord_type;
char lex_ord_dir;

field precedence_string;
integer prec_str_length;
table syllable_table;
rl_status_typ rl_status;
char choose_priority;
char norm_strategy;
char take_rules;
char pair_strategy;
char pair_criteria;
char last_crit;
char incomp_pairs;
char tietze_handling;
boolean no_ip_handling;
boolean pc_po_marked;
char hypothesis_gen;

integer new_rules;
integer maximum;
integer max_pairs;
integer pp_intervall;

integer number_pairs;
integer number_rules;
integer number_elim_pairs;
integer length_greater1;
integer length_greater2;
integer failed;
integer nfound;

integer mod_rules;
integer min_lg1;
integer min_lg2;
integer min_failed;
integer min_found;

integer plus_steps;
integer normal_steps;
integer min_plus_steps;
integer min_normal_steps;

integer plus_overlap;
boolean overlap_statistic;
boolean minimize_statistic;
boolean norm_listing;
boolean pair_listing;
boolean minimize_rules;
boolean sort_rules;
boolean interrupt;
integer inter_steps;
boolean protocol_steps;
boolean diagramm;
boolean choose_norms;
boolean reduce_test;
boolean made_test;
boolean made_run;
boolean all_norms;
boolean terminal;
boolean delete_x_x;
boolean interrupted;
boolean insert_x_x;
boolean rule_history;

boolean extended_x;
boolean ord_changed;
boolean status_changed;

regelmenge *add_rules;
regelmenge *completed_system[4];
regelmenge *generated_system;
regelmenge *rules_to_reduce;
regelmenge *reduced_rules;
regelmenge *rules_new;

regelmenge *all_rules;
regelmenge *all_rules_last;
regelmenge *all_rules_generated;
integer abs_rule_nr;
integer abs_rule_nr_interr;

regelmenge *postponing_set;
regelmenge *last_pp_element;

undo_record *undo_list;

regelmenge *dummy;
char i;
boolean weights_defined;
boolean ro_defined;
boolean varied;
boolean first;
boolean illegal_letters;
boolean rules_changed;
boolean once_changed;
boolean prec_total;
boolean echo_mode;

integer all_time;
integer all_norm_time;
integer all_min_time;
integer all_elim_time;

integer errstatus;
integer times_diagramm;

integer quit_count;
boolean quit_pressed;
integer is_remember;
boolean ir_remember;

integer haeufigkeit;   /* vorlaeufig fuer criteria */




/* Prozedur- und Funktionsdeklarationen des Moduls inout.pas. */


extern int card(long int *alphabet_);

extern aendere_status(int x, int y, char *str, int len);

extern int zaehle_regeln(regelmenge *rules);

extern print_diagramm(FILE *outfile, int anz, int art);

extern copy_file(FILE *glob_file, FILE *temp_file);

extern wait_x(int number);

extern plus_minus(FILE *outfile, boolean flag);

extern print_status(FILE *outfile);

extern print_status_terminal(void);

extern enter(char *proc_name_, int *timer);

extern leave(char *proc_name_, int time_used);

extern print_strat(FILE *outfile);

extern print_fail(FILE *outfile);

extern print_hit(FILE *outfile);

extern print_end(FILE *outfile);

extern print_status_changed(FILE *outfile);

extern print_deleted(FILE *outfile);

extern print_rules_added(FILE *outfile);

extern print_stop(FILE *outfile, char letter);

extern print_pairs_number(FILE *outfile, int count);

extern print_rules(FILE *outfile, regelmenge *rule, char *message_, char connect, boolean hist);

extern print_all_pairs(FILE *outfile, regelmenge *pairs);

extern print_all_pairs_sorted(FILE *outfile, list_of_crit_words *pairs);

extern print_wrong_rule(void);

extern print_rl_status(FILE *outfile, long int *alphabet_, char *rl_status_);

extern print_weights(FILE *outfile, long int *alphabet_, integer *function_g_);

extern print_ro(FILE *outfile, long int *alphabet_, integer *ro_);

extern print_ordering(FILE *outfile_, int o_type, long int *alphabet_, integer *function_g_, char *precedence_string_);

extern print_start(regelmenge *set_of_rules, long int *alphabet_, integer *function_g_, integer *ro_);

extern print_overlap(FILE *outfile, regelmenge *compare1, regelmenge *compare2);

extern print_pairs(FILE *outfile, wort cp1, wort cp2);

extern print_list(FILE *outfile, char *name_, simple_list *list_x);

extern print_norms(FILE *outfile, wort links, wort rechts, simple_list *norm_list1, simple_list *norm_list2, simple_list *cut_list);

extern print_iter_numb(FILE *outfile, int count);

extern print_iter_end(FILE *outfile, int count);

extern print_interrupt(void);

extern print_no_start(char *ini_, range *pos, range length);

extern print_set_nil(void);

extern print_no_statistics(void);

extern print_not_completed(void);

extern print_illegal_letters(void);

extern print_weights_not_def(void);

extern print_ro_not_def(void);

extern print_precedence_incorrect(void);

extern print_precedence_not_total(void);

extern print_precedence_not_total1(void);

extern print_symbols_not_def(void);

extern print_rl_status_problems(void);

extern print_rule_not_exists(int number);

extern print_number_changed(void);

extern cut_blanks(char *ini, int *length);

extern int find_file(char *name_, char *res_name, char *def_name_);

extern show_special_pairs(FILE *outfile, list_of_crit_words *pairs, regelmenge *set_of_rules, wort left, wort right);

extern delete_rules(regelmenge **set_of_rules, number_list *rule_numbers);

extern rtest_lis(FILE *outfile, statistic_params stat_par, char strat);

extern red_stat(FILE *outfile);

extern short_stat(FILE *outfile, statistic_params stat_par);

extern over_stat(FILE *outfile, statistic_params stat_par);

extern mini_stat(FILE *outfile, statistic_params stat_par);

extern summary(FILE *statistic, statistic_params stat_par, char letter);

extern print_statistic(statistic_params stat_par);


/* End. */
