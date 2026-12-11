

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


extern int card();

extern aendere_status();

extern int zaehle_regeln();

extern print_diagramm();

extern copy_file();

extern wait_x();

extern plus_minus();

extern print_status();

extern print_status_terminal();

extern enter();

extern leave();

extern print_strat();

extern print_fail();

extern print_hit();

extern print_end();

extern print_status_changed();

extern print_deleted();

extern print_rules_added();

extern print_stop();

extern print_pairs_number();

extern print_rules();

extern print_all_pairs();

extern print_all_pairs_sorted();

extern print_wrong_rule();

extern print_rl_status();

extern print_weights();

extern print_ro();

extern print_ordering();

extern print_start();

extern print_overlap();

extern print_pairs();

extern print_list();

extern print_norms();

extern print_iter_numb();

extern print_iter_end();

extern print_interrupt();

extern print_no_start();

extern print_set_nil();

extern print_no_statistics();

extern print_not_completed();

extern print_illegal_letters();

extern print_weights_not_def();

extern print_ro_not_def();

extern print_precedence_incorrect();

extern print_precedence_not_total();

extern print_precedence_not_total1();

extern print_symbols_not_def();

extern print_rl_status_problems();

extern print_rule_not_exists();

extern print_number_changed();

extern cut_blanks();

extern int find_file();

extern show_special_pairs();

extern delete_rules();

extern rtest_lis();

extern red_stat();

extern short_stat();

extern over_stat();

extern mini_stat();

extern summary();

extern print_statistic();


/* End. */
