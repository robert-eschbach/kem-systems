

/* Include file dekl.c from ableitung.c */

#include <math.h>


/* Dies sind die Deklarationen fuer        *
 *       Zeichen des Alphabets,            *
 *       Worte,                            *
 *       Regeln,                           *
 *       und Regelmenge.                   */

#define SLASH           '\134' /* backslash */
#define MAXLENG         4096   /* aus dekl.pas maximal 2100*/
#define MAXIMUM1        1000   /* aus multimat.pas */
#define LASTCH          126   /* aus multimat.pas */
#define MAXINT          32767

#define F_CHAR          '!'
#define L_CHAR          '\177'   /* fuer syllable_table */
#define ORD_TR_SY       '-'
    /* Trenn-Symbol fuer Ordnung: ab-cd-ef */

#define MAXEXP          10   /* fuer faktor.pas */


#define ZMAX            50   /* aus hypo_gen.pas */
#define SMAX            20   /* aus hypo_gen.pas */

#define EPS             1e-6   /* aus hypo_gen.pas */


typedef int integer;

typedef void (*voidfkt)();

/* Typen vom Modul inout.pas */


typedef char f_n_range;

typedef char f_n_type[63];


typedef struct statistic_params {

   integer total_npairs;
   integer total_elim_pairs;
   integer total_lg1;
   integer total_lg2;
   integer total_failed;
   integer total_found;

   integer tot_mrules;
   integer tot_min_lg1;
   integer tot_min_lg2;
   integer tot_min_failed;
   integer tot_min_found;

   integer tot_time;
   integer tot_min_time;
   integer tot_norm_time;
   integer tot_elim_time;

   integer tot_plus_overlap;
   integer tot_plus_steps;
   integer tot_normal_steps;
   integer tot_mplus_steps;
   integer tot_mnormal_steps;

} statistic_params;





/* Typen vom Modul orderings.pas */


typedef integer g_type[L_CHAR];
typedef char two;



/* Typen allgemein */


typedef char symbol;

typedef char zkette[MAXLENG];
typedef char kurz_zkette[256];

typedef struct wort {
   zkette str;
   integer length;
} wort;

#define LI_1            0
#define LI_N            1
#define PO_1            2


typedef struct marked_pt_crit_words {
   char mark;
   struct list_of_crit_words *pt;
} marked_pt_crit_words;

typedef struct list_of_crit_words {
   wort crit_word;
   wort crit_pair1;
   wort crit_pair2;
   struct list_of_crit_words *pred;
   struct list_of_crit_words *succ;
   marked_pt_crit_words next_left;
   marked_pt_crit_words last_left;
   struct regelmenge *rule_left;
   marked_pt_crit_words next_right;
   marked_pt_crit_words last_right;
   struct regelmenge *rule_right;
} list_of_crit_words;



typedef struct str_maxf {
   char w[MAXLENG + 1];
   integer anz_bst;
   struct str_maxf *next_x;
} str_maxf;

typedef struct eltern_rec {
   integer el1;
   integer el2;
} eltern_rec;

typedef struct regel {
   wort links;
   wort rechts;
   str_maxf *l_maxf;
   str_maxf *r_maxf;
} regel;

typedef struct regelmenge {
   /*Groesse am 26.11.90: 552 bytes*/
   regel r;
   integer nr;
   eltern_rec eltern;
   struct regelmenge *nach;
   struct regelmenge *next_x;
   boolean marked;
   boolean pc_po_mark;
   marked_pt_crit_words crit_words;
} regelmenge;

typedef long type_of_sigma[9];

typedef short range;

typedef char field[MAXLENG + 1];

typedef struct simple_list {
   wort word;
   struct simple_list *next_x;
} simple_list;

typedef struct number_list {
   integer number;
   struct number_list *next_x;
} number_list;

typedef integer table[L_CHAR - F_CHAR + 1][L_CHAR - F_CHAR + 1];
typedef char rl_status_typ[L_CHAR - F_CHAR + 1];

typedef struct status_rec {
   char strategie;
   char alpha;
   char reduce_strategy;
   char ord_type;
   char lex_ord_dir;
   char choose_priority;
   char norm_strategy;
   char take_rules;
   char pair_strategy;
   char pair_criteria;
   char last_crit;
   char incomp_pairs;
   char tietze_handling;
   boolean pc_po_marked;
   integer maximum;
   integer max_pairs;
   integer pp_intervall;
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
   boolean rule_history;
} status_rec;

typedef struct statistic_rec {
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
   integer all_time;
   integer all_norm_time;
   integer all_min_time;
   integer all_elim_time;
} statistic_rec;

typedef struct undo_record {
   type_of_sigma u_alphabet;
   g_type u_function_g;
   table u_syllable_table;
   rl_status_typ u_rl_status;
   status_rec u_status;
   statistic_rec u_stat1;
   statistic_params u_statistic;
   integer u_iter_count;
   regelmenge *u_set_of_rules;
   regelmenge *u_postponing_set;
   regelmenge *u_ptr1;
   regelmenge *u_ptr2;
   regelmenge *u_ptr3;
   struct undo_record *next_x;
} undo_record;



/*******************************************************************************/


/* Typen vom Modul faktor.pas */


typedef struct mischf_elem {
   char mischform[MAXLENG + 1];
   str_maxf *passende_mf;
   boolean passt;
   char exp[MAXLENG + 1];
   struct mischf_elem *next_x;
   struct mischf_elem *prev;
} mischf_elem;

typedef struct mf_elem {
   mischf_elem *passende;
   struct mf_elem *next_x;
} mf_elem;

typedef struct r_bereich_elem {
   regelmenge *regel_x;
   integer regel_nr;
   mf_elem *l_passende;
   mf_elem *r_passende;
   mf_elem *l_akt;
   mf_elem *r_akt;
   struct r_bereich_elem *next_x;
   struct r_bereich_elem *prev;
} r_bereich_elem;


typedef integer t_exp_arr[MAXEXP];

typedef struct t_reg {
   t_exp_arr exp;
   integer reg_nr;
   integer lfd_nr;
   boolean marke;
   struct t_reg *next_x;
} t_reg;


typedef struct t_mf_block {
   integer block_nr;
   char l_mischf[MAXLENG + 1];
   char r_mischf[MAXLENG + 1];
   integer anz_exp;
   integer trenner;
   integer act_reg_nr;
   t_reg *first_reg;
   struct t_mf_block *next_x;
} t_mf_block;

typedef struct t_exp_struktur {
   t_mf_block *first_block;
   t_mf_block *act_block;
   t_reg *act_reg;
   integer act_block_nr;
} t_exp_struktur;


/*******************************************************************************/



/* Typen vom Modul hypo_gen.pas */


typedef float matrix[ZMAX][SMAX];
typedef float zvektor[ZMAX];
typedef float svektor[SMAX];
typedef integer zv_vektor[ZMAX];
typedef integer spv_vektor[SMAX];
typedef float vektor[ZMAX + 1];



typedef struct t_sub_hypo {
   struct t_sub_hypo *next_x;
   integer erg_nr;
   short hypo_art;
   union {
      struct {
         integer d_x;
         integer d_y;
         integer p;
         integer q;
      } U0;
      struct {
         zvektor x;
         integer ret;
      } U1;
      struct {
         vektor ai;
         vektor ai_horner;
         vektor fi;
         integer grad;
      } U2;
   } UU;
} t_sub_hypo;


typedef struct t_hypothesis {
   struct t_hypothesis *next_x;
   boolean gueltig;
   integer anz_hypos;
   number_list *args;
   number_list *ergs;
   integer anz_args;
   integer anz_ergs;
   t_sub_hypo *hypos;
} t_hypothesis;



/* Typen vom Modul ableitung.pas */


typedef struct rliste {
   regelmenge *anfang;
   regelmenge *naechste_regel;
} rliste;



/* Typen vom Modul critwords.pas */


typedef char three;




/* Typen vom Modul multimat.pas */


typedef short range1;

typedef short range2;

typedef char range3;

typedef integer g_feld[LASTCH - 31][MAXIMUM1 + 1];
typedef range1 f_feld[MAXIMUM1];
typedef regelmenge *out_feld[MAXIMUM1 + 1];

typedef struct matched_at {
   range1 endpos;
   regelmenge *outpat;
   struct matched_at *next_x;
   boolean marked;
} matched_at;



/* Typen vom Modul normalf.pas */



typedef struct list {
   wort word;
   integer weight;
   struct list *close_next;
   struct list *open_next;
} list;




/* Typen vom Modul overlap.pas */


typedef wort word;


/*  BASE.INS.PAS, /sys/ins, ceb-jrw, 03/19/90
    base include file for customer use   */


/*  Common datatypes:  */


typedef uchar binteger;
   /* positive 8 bit integer */
typedef unsigned short pinteger;
   /* positive 16 bit integer */
typedef int linteger;
   /* positive 31 bit integer */

/*  Common status datatype returned by most Apollo-supplied procedures:  */


typedef union status__dollar_t {
   struct {
      boolean fail;   /* true if module couldn't handle error */
      char subsys;   /* subsystem code */
      uchar modc;   /* module code */
      integer code;   /* module specific error */
   } U1;
   integer all;   /* used for testing for specific value */
} status__dollar_t;


#define STATUS__dollar_OK      0   /* returned if called proc successful */


/*  System clock types:  */

typedef int time__dollar_clockh_t;
   /* high 32 bits of time__dollar_clock */

typedef union time__dollar_clock_t {
   struct {
      time__dollar_clockh_t high;
      pinteger low;
   } U1;
   struct {
      pinteger high16;
      linteger low32;
   } U2;
} time__dollar_clock_t;





/* End. */
