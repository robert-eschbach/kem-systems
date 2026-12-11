/* Output from p2c, the Pascal-to-C translator */
/* From input file "kommando.pas" */



#include "p2c.h"
#include "p2clib.inc"
#include "prakt.inc"
#include "dekl.inc"
#include "inout.inc"
#include "orderings.inc"
#include "service.inc"
#include "help.inc"
#include "zkette.inc"
#include "criteria.inc"
#include "speicher.inc"
#include "handle_tietze.inc"
#include "faktor.inc"
#include "hypo_gen.inc"
#include "oberfl.inc"


boolean go_99;
boolean incomp;
boolean sm_ok;   /*von knuthbend.pas*/
integer iter_count;   /*von knuthbend.pas*/
regelmenge *g_last_element;   /*von knuthbend.pas*/
g_type ro;   /*von knuthbend.pas*/



extern make_rules();

/*von knuthbend.pas*/

extern normalize();


/*von knuthbend.pas*/





save_status(undo_list, alph_, func_g_, syl_tab, rules, pp_set, ptr1,
            ptr2, ptr3)
   undo_record **undo_list;
   type_of_sigma alph_;
   g_type func_g_;
   table syl_tab;
   regelmenge *rules;
   regelmenge *pp_set;
   regelmenge *ptr1;
   regelmenge *ptr2;
   regelmenge *ptr3;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 1                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : undo_list, syl_tab                                   **/
   /**                                                                   **/
   /**      -val. : alph, rules,ptr1, ptr2, ptr3,                        **/
   /**                                                                   **/
   /**     -glob.:  alle Status-Informationen                            **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : save_status sichert den momentanen Status in der    **/
   /** -----------  undo_list. Gesichert werden: Das Alphabet, die       **/
   /**              syllable_table, die postponing-Menge, die Regelmenge **/
   /**              rules und drei Zeiger darauf.                        **/
   /**                                                                   **/
   /***********************************************************************/
   type_of_sigma alph;
   g_type func_g;
   undo_record *h_list;
   regelmenge *cre;
   undo_record *with;
   int alpha1, alpha2;
   int omega;

   /**/
   P_setcpy(alph, alph_);

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      func_g[alpha1] = func_g_[alpha1];

   h_list = (undo_record *)malloc(sizeof(undo_record));
   with = h_list;   /*with*/
   P_setcpy(with->u_alphabet, alph);

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      with->u_function_g[alpha1] = func_g[alpha1];

   omega = sizeof( *syl_tab ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      for ( alpha2 = 0; alpha2 < omega; alpha2++ )
         with->u_syllable_table[alpha1][alpha2] = syl_tab[alpha1][alpha2];
   
   memcpy(with->u_rl_status, rl_status, sizeof(rl_status_typ));

   with->u_status.strategie = strategie;
   with->u_status.alpha = alpha;
   with->u_status.reduce_strategy = reduce_strategy;
   with->u_status.ord_type = ord_type;
   with->u_status.lex_ord_dir = lex_ord_dir;
   with->u_status.choose_priority = choose_priority;
   with->u_status.norm_strategy = norm_strategy;
   with->u_status.take_rules = take_rules;
   with->u_status.pair_strategy = pair_strategy;
   with->u_status.pair_criteria = pair_criteria;
   with->u_status.last_crit = last_crit;
   with->u_status.incomp_pairs = incomp_pairs;
   with->u_status.tietze_handling = tietze_handling;
   with->u_status.pc_po_marked = pc_po_marked;
   with->u_status.maximum = maximum;
   with->u_status.max_pairs = max_pairs;
   with->u_status.pp_intervall = pp_intervall;
   with->u_status.overlap_statistic = overlap_statistic;
   with->u_status.minimize_statistic = minimize_statistic;
   with->u_status.norm_listing = norm_listing;
   with->u_status.pair_listing = pair_listing;
   with->u_status.minimize_rules = minimize_rules;
   with->u_status.sort_rules = sort_rules;
   with->u_status.interrupt = interrupt;
   with->u_status.inter_steps = inter_steps;
   with->u_status.protocol_steps = protocol_steps;
   with->u_status.diagramm = diagramm;
   with->u_status.choose_norms = choose_norms;
   with->u_status.reduce_test = reduce_test;
   with->u_status.rule_history = rule_history;

   with->u_stat1.all_elim_time = all_elim_time;
   with->u_stat1.all_min_time = all_min_time;
   with->u_stat1.all_norm_time = all_norm_time;
   with->u_stat1.all_time = all_time;
   with->u_stat1.failed = failed;
   with->u_stat1.length_greater1 = length_greater1;
   with->u_stat1.length_greater2 = length_greater2;
   with->u_stat1.min_failed = min_failed;
   with->u_stat1.min_found = min_found;
   with->u_stat1.min_lg1 = min_lg1;
   with->u_stat1.min_lg2 = min_lg2;
   with->u_stat1.min_normal_steps = min_normal_steps;
   with->u_stat1.min_plus_steps = min_plus_steps;
   with->u_stat1.mod_rules = mod_rules;
   with->u_stat1.nfound = nfound;
   with->u_stat1.normal_steps = normal_steps;
   with->u_stat1.number_elim_pairs = number_elim_pairs;
   with->u_stat1.number_pairs = number_pairs;
   with->u_stat1.number_rules = number_rules;
   with->u_stat1.plus_overlap = plus_overlap;
   with->u_stat1.plus_steps = plus_steps;

   if (strategie == 1)
      with->u_statistic = kbs_statistic;
   else
      with->u_statistic = kbm_statistic;
   with->u_iter_count = iter_count;

   with->u_postponing_set = copy_of_set(pp_set);
   /*u_set_of_rules  :=copy_of_set(rules);*/

   cre = NULL;
   if (rules != NULL)
   {
      cre = (regelmenge *)malloc(sizeof(regelmenge));
      cre->r = rules->r;
      cre->pc_po_mark = rules->pc_po_mark;
      if (rules == ptr1)
         with->u_ptr1 = cre;
      if (rules == ptr2)
         with->u_ptr2 = cre;
      if (rules == ptr3)
         with->u_ptr3 = cre;
      rules = rules->next_x;
      with->u_set_of_rules = cre;
   }
   else
      with->u_set_of_rules = NULL;
   while (rules != NULL)
   {
      cre->next_x = (regelmenge *)malloc(sizeof(regelmenge));
      cre = cre->next_x;
      cre->r = rules->r;
      cre->pc_po_mark = rules->pc_po_mark;
      if (rules == ptr1)
         with->u_ptr1 = cre;
      if (rules == ptr2)
         with->u_ptr2 = cre;
      if (rules == ptr3)
         with->u_ptr3 = cre;
      rules = rules->next_x;
   }
   if (cre != NULL)
      cre->next_x = NULL;
   if (strategie == 1)   /*kbs*/
      with->u_ptr1 = copy_of_set(ptr1);

   with->next_x = *undo_list;
   *undo_list = h_list;
   /**/
}  /*save_status*/


restore_status(undo_list, alph, func_g, syl_tab, rules, pp_set, ptr1,
               ptr2, ptr3)
   undo_record **undo_list;
   type_of_sigma alph;
   g_type func_g;
   table syl_tab;
   regelmenge **rules;
   regelmenge **pp_set;
   regelmenge **ptr1;
   regelmenge **ptr2;
   regelmenge **ptr3;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 1                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : undo_list, syl_tab                                   **/
   /**                                                                   **/
   /**      -val. : alph, rules,ptr1, ptr2, ptr3,                        **/
   /**                                                                   **/
   /**     -glob.: alle Status-Informationen                             **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : restore_status stellt den letzten  Status in der    **/
   /** -----------  undo_list wieder her. Rueckgesetzt werden:           **/
   /**              Das Alphabet, die syllable_table, die Regelmenge     **/
   /**              rules und drei Zeiger darauf.                        **/
   /**                                                                   **/
   /***********************************************************************/
   undo_record *with;
   int alpha1, alpha2;
   int omega;

   if (*undo_list == NULL)
      printf("\n --->>  There is nothing left to UNDO !!!\n\n");
   else
   {
      with = *undo_list;
      P_setcpy(alph, with->u_alphabet);

      omega = sizeof( g_type ) / sizeof( integer );
      for ( alpha1 = 0; alpha1 < omega; alpha1++ )
         func_g[alpha1] = with->u_function_g[alpha1];

      omega = sizeof( *syl_tab ) / sizeof( integer );
      for ( alpha1 = 0; alpha1 < omega; alpha1++ )
         for ( alpha2 = 0; alpha2 < omega; alpha2++ )
            syl_tab[alpha1][alpha2] = with->u_syllable_table[alpha1][alpha2];

      memcpy(rl_status, with->u_rl_status, sizeof(rl_status_typ));

      strategie = with->u_status.strategie;
      alpha = with->u_status.alpha;
      reduce_strategy = with->u_status.reduce_strategy;
      ord_type = with->u_status.ord_type;
      lex_ord_dir = with->u_status.lex_ord_dir;
      choose_priority = with->u_status.choose_priority;
      norm_strategy = with->u_status.norm_strategy;
      take_rules = with->u_status.take_rules;
      pair_strategy = with->u_status.pair_strategy;
      pair_criteria = with->u_status.pair_criteria;
      last_crit = with->u_status.last_crit;
      incomp_pairs = with->u_status.incomp_pairs;
      tietze_handling = with->u_status.tietze_handling;
      pc_po_marked = with->u_status.pc_po_marked;
      maximum = with->u_status.maximum;
      max_pairs = with->u_status.max_pairs;
      pp_intervall = with->u_status.pp_intervall;
      overlap_statistic = with->u_status.overlap_statistic;
      minimize_statistic = with->u_status.minimize_statistic;
      norm_listing = with->u_status.norm_listing;
      pair_listing = with->u_status.pair_listing;
      minimize_rules = with->u_status.minimize_rules;
      sort_rules = with->u_status.sort_rules;
      interrupt = with->u_status.interrupt;
      inter_steps = with->u_status.inter_steps;
      protocol_steps = with->u_status.protocol_steps;
      diagramm = with->u_status.diagramm;
      choose_norms = with->u_status.choose_norms;
      reduce_test = with->u_status.reduce_test;
      rule_history = with->u_status.rule_history;

      print_status_terminal();

      all_elim_time = with->u_stat1.all_elim_time;
      all_min_time = with->u_stat1.all_min_time;
      all_norm_time = with->u_stat1.all_norm_time;
      all_time = with->u_stat1.all_time;
      failed = with->u_stat1.failed;
      length_greater1 = with->u_stat1.length_greater1;
      length_greater2 = with->u_stat1.length_greater2;
      min_failed = with->u_stat1.min_failed;
      min_found = with->u_stat1.min_found;
      min_lg1 = with->u_stat1.min_lg1;
      min_lg2 = with->u_stat1.min_lg2;
      min_normal_steps = with->u_stat1.min_normal_steps;
      min_plus_steps = with->u_stat1.min_plus_steps;
      mod_rules = with->u_stat1.mod_rules;
      nfound = with->u_stat1.nfound;
      normal_steps = with->u_stat1.normal_steps;
      number_elim_pairs = with->u_stat1.number_elim_pairs;
      number_pairs = with->u_stat1.number_pairs;
      number_rules = with->u_stat1.number_rules;
      plus_overlap = with->u_stat1.plus_overlap;
      plus_steps = with->u_stat1.plus_steps;

      if (strategie == 1)
         kbs_statistic = with->u_statistic;
      else
         kbm_statistic = with->u_statistic;
      iter_count = with->u_iter_count;


      *rules = with->u_set_of_rules;
      *pp_set = with->u_postponing_set;
      *ptr1 = with->u_ptr1;
      *ptr2 = with->u_ptr2;
      *ptr3 = with->u_ptr3;
      *undo_list = (*undo_list)->next_x;
   }
}  /*restore_status*/


/* Local variables for get_command: */
struct LOC_get_command {
   boolean *ready;
   boolean *interrupted;
   regelmenge **set_of_rules;
   list_of_crit_words **pairs;
   long *akt_alphabet;
   long *alphabet;
   int *function_g;
   integer (*syllable_table)[L_CHAR - F_CHAR + 1];
   boolean *undo;
   regelmenge **h_ptr1;
   regelmenge **h_ptr2;
   regelmenge **h_ptr3;
   field ini;
   range i;
   boolean ok;
} ;



standardize_input(ini, length, LINK)
   field ini;
   range *length;
   struct LOC_get_command *LINK;
{  /**STANDARDIZE_INPUT**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : GET_FILE,                 #*/
   /*#                                         READ_FILE,                #*/
   /*#                                         GET_COMMAND               #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : ini, length                                          #*/
   /*#                                                                   #*/
   /*#     -glob. : maxleng, ready                                       #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : STANDARDIZE_INPUT entfernt alle in 'ini' vorkom-    #*/
   /*# -----------   mende Leerzeichen und wandelt Gross- in Kleinbuch-  #*/
   /*#               staben um.                                          #*/
   /*#               Falls 'ini' mit '.' endet wird ready:=true, an-     #*/
   /*#               sonsten wird ein '.' angehaengt.                    #*/
   /*#               'length' wird angepasst.                            #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   range n;


   n = MAXLENG + 1;
   while (n > 1 && ini[n - 1] == ' ')
      n--;
   if (ini[n - 1] == '.')
   {
      *LINK->ready = true;
      ini[n - 1] = ';';
   }
   else if (ini[n - 1] != ';')
   {
      n++;
      ini[n - 1] = ';';
   }

   *length = 1;
   LINK->i = 1;
   while (LINK->i <= n)
   {
      if (ini[LINK->i - 1] != ' ')
      {
         if (isupper(ini[LINK->i - 1]))
            ini[*length - 1] = _tolower(ini[LINK->i - 1]);
         else
            ini[*length - 1] = ini[LINK->i - 1];
         LINK->i++;
         (*length)++;
      }
      else
         LINK->i++;
   }

}  /**STANDARDIZE_INPUT**/



boolean check_alphabet(alphabet_, rules, LINK)
   type_of_sigma alphabet_;
   regelmenge *rules;
   struct LOC_get_command *LINK;
{  /**CHECK_ALPHABET**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : GET_RULES                 /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -val. : alphabet, rules                                      /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description :  CHECK_ALPHABET = false  <==>  im r-Bereich eines   /*/
   /*/ -----------    Listenelements von 'rules' tritt ein Zeichen auf,  /*/
   /*/                das nicht Element von 'alphabet' ist.              /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   type_of_sigma alphabet;
   integer i;
   boolean stop;
   int forlim;


   P_setcpy(alphabet, alphabet_);
   stop = false;
   while (rules != NULL && !stop)
   {
      forlim = rules->r.links.length;
      for (i = 0; i < forlim; i++)
      {
         if (!P_inset(rules->r.links.str[i], alphabet))
            stop = true;
      }
      forlim = rules->r.rechts.length;
      for (i = 0; i < forlim; i++)
      {
         if (!P_inset(rules->r.rechts.str[i], alphabet))
            stop = true;
      }
      rules = rules->next_x;
   }
   return (!stop);
}  /**CHECK_ALPHABET**/




extend_akt_alphabet(rules, LINK)
   regelmenge *rules;
   struct LOC_get_command *LINK;
{  /**extend_akt_alphabet**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : GET_RULES                 /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -val. :   rules                                              /*/
   /*/      -glob.:   akt_alphabet                                       /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description :  Diese Prozedur aktualisiert die                    /*/
   /*/ -----------    'akt_alphabet' - Menge.                            /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   integer i;
   int forlim;
   int set[9];


   while (rules != NULL)
   {
      forlim = rules->r.links.length;
      for (i = 0; i < forlim; i++)
         P_addset(LINK->akt_alphabet, rules->r.links.str[i]);
      forlim = rules->r.rechts.length;
      for (i = 0; i < forlim; i++)
         P_addset(LINK->akt_alphabet, rules->r.rechts.str[i]);
      rules = rules->next_x;
   }
}  /**extend_akt_alphabet**/














build_rule(word_x, rest, error, seperator)
   wort *word_x;
   wort *rest;
   boolean *error;
   char seperator;
{  /**BUILD_RULE**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : GET_RULES                 /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : word, rest, error                                    /*/
   /*/                                                                   /*/
   /*/      -val. : seperator                                            /*/
   /*/                                                                   /*/
   /*/     -glob. : infile                                               /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description :  BUILD_RULE liest von 'infile' solange Zeichen      /*/
   /*/ -----------    zeilenweise ein bis 'seperator' gefunden oder eof  /*/
   /*/                erreicht ist.                                      /*/
   /*/                error = true  <==>  kein 'seperator' gefunden      /*/
   /*/                'word' wird durch Konkatenation von 'rest' und den /*/
   /*/                bis zum 'seperator' eingelesenen, von Blank ver-   /*/
   /*/                schiedenen, Zeichen aufgebaut.                     /*/
   /*/                'rest' ergibt sich aus den uebrig eingelesenen     /*/
   /*/                Zeichen.                                           /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   boolean stop;
   field ini;
   integer length;
   integer pos;



   stop = false;
   *word_x = *rest;

   while (!P_eof(infile) && !stop)
   {
      P_readlnpaoc(infile, ini, sizeof(field));
      cut_blanks(ini, &length);

      pos = index3(ini, seperator);
      if (pos == 0)
         *word_x = conc1(*word_x, substr2(ini, 1, length));
      else
      {
         *word_x = conc1(*word_x, substr2(ini, 1, pos - 1));

         if (length - pos > 0)
            *rest = substr2(ini, pos + 1, length - pos);
         else
         {
            memcpy(rest->str,
              "                                                                                                                                                                                                                                                               ",
              sizeof(zkette));
            rest->length = 0;
         }

         stop = true;
      }
   }
   *error = !stop;
}  /**BUILD_RULE**/












get_rules(set_of_rules, alphabet_, r_number, terminal, additional,
          neue_nr, LINK)
   regelmenge **set_of_rules;
   type_of_sigma alphabet_;
   int r_number;
   boolean terminal;
   boolean additional;
   boolean neue_nr;
   struct LOC_get_command *LINK;
{  /**GET_RULES**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by :  SCAN                     #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : set_of_rules                                         #*/
   /*#                                                                   #*/
   /*#      -val. : alphabet, r_number, terminal                         #*/
   /*#                                                                   #*/
   /*#     -glob. : input, output, infile                                #*/
   /*#              CUT_BLANKS, INSERT_LAST (aus Modul SERVICE)          #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : GET_RULES liest in Abhaengigkeit von 'terminal'     #*/
   /*# -----------   'r_number' von Regeln von 'input' oder 'infile' ein #*/
   /*#               und baut daraus eine Liste von vorne nach hinten    #*/
   /*#               auf.                                                #*/
   /*#               Es wird eine Konsistenzueberpruefung zwischen den   #*/
   /*#               Regeln und dem Alphabet durchgefuehrt.              #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   type_of_sigma alphabet;
   integer number;
   wort left;
   wort right;
   wort rest;
   regelmenge *rules;
   regelmenge *last;
   boolean error;
   integer pos;
   integer lengt;
   regelmenge *h_all_rules;
   regelmenge *h_all_rules_last;
   integer h_abs_rule_nr;
   int forlim;
   long longdummy=0;

   P_setcpy(alphabet, alphabet_);
   illegal_letters = false;
   h_all_rules = all_rules;
   h_all_rules_last = all_rules_last;
   h_abs_rule_nr = abs_rule_nr;

   if (terminal)
   {
      printf("\n\n");

      

      if (additional)
         printf("             *   ADDITIONAL_RULES !!!  *\n");
      else
         printf("             *      NEW_RULES !!!      *\n");

      

      printf("\n\n");

      rules = NULL;
      forlim = r_number;
      for (number = 1; number <= forlim; number++)
      {
         printf("\n        %4d.   left_side  : ", number);
         P_readlnpaoc(stdin, LINK->ini, sizeof(field));
         cut_blanks(LINK->ini, &lengt);
         left = substr2(LINK->ini, 1, lengt);
         printf("        %4d.   right_side : ", number);
         P_readlnpaoc(stdin, LINK->ini, sizeof(field));
         cut_blanks(LINK->ini, &lengt);
         right = substr2(LINK->ini, 1, lengt);
         if (additional && *LINK->interrupted)   /*-2:addit. rule*/
            insert_last(&rules, &last, left, right, false, -2, -2, 0,
                        neue_nr);
         else
            insert_last(&rules, &last, left, right, false, -1, -1, 0,
                        neue_nr);
                /*-1:init. rule*/
         printf("\n");
      }
      printf("\n\n\n");

      if (!check_alphabet(alphabet, rules, LINK))
      {
         all_rules = h_all_rules;
         all_rules_last = h_all_rules_last;
         abs_rule_nr = h_abs_rule_nr;
         print_illegal_letters();
      }
      else
         *set_of_rules = rules;
   }
   else
   {
      rules = NULL;
      number = 1;
      memcpy(rest.str,
        "                                                                                                                                                                                                                                                               ",
        sizeof(zkette));
      rest.length = 0;
      pos = 0;
      do
      {
         if (rest.length > 0)
            pos = index4(rest, SLASH);

         if (pos == 0 || rest.length == 0)
            build_rule(&left, &rest, &error, SLASH);
         else
         {
            left = substr1(rest, 1, pos - 1);
            if (rest.length - pos > 0)
               rest = substr1(rest, pos + 1, rest.length - pos);
            else
            {
               memcpy(rest.str,
                 "                                                                                                                                                                                                                                                               ",
                 sizeof(zkette));
               rest.length = 0;
            }

         }
         if (!error)
         {
            if (rest.length > 0)
               pos = index4(rest, ';');
            else
               pos = 0;
            if (pos == 0)
            {
               build_rule(&right, &rest, &error, ';');
               if (!error)
               {
                  number++;
                  if (additional && *LINK->interrupted)
                         /*-2:addit. rule*/
                            insert_last(&rules, &last, left, right,
                                        false, -2, -2, 0, neue_nr);
                  else
                     insert_last(&rules, &last, left, right, false,
                                 -1, -1, 0, neue_nr);
                         /*-1:init. rule*/
               }
            }
            else
            {
               right = substr1(rest, 1, pos - 1);
               number++;
               if (additional && *LINK->interrupted)
                      /*-2:addit. rule*/
                         insert_last(&rules, &last, left, right,
                                     false, -2, -2, 0, neue_nr);
               else
                  insert_last(&rules, &last, left, right, false, -1,
                              -1, 0, neue_nr);
                      /*-1:init. rule*/
               if (rest.length - pos > 0)
                  rest = substr1(rest, pos + 1, rest.length - pos);
               else
               {
                  memcpy(rest.str,
                    "                                                                                                                                                                                                                                                               ",
                    sizeof(zkette));
                  rest.length = 0;
               }
            }
         }
      } while (!(error || number == r_number + 1));

      if (error)
         printf("\007--->>  ERROR ON FILE: incorrect rules !!!\n\n");
      else if (!check_alphabet(alphabet, rules, LINK))
      {
         all_rules = h_all_rules;
         all_rules_last = h_all_rules_last;
         abs_rule_nr = h_abs_rule_nr;
         printf(
           "\007--->>  ERROR ON FILE: rules have illegal letters !!!\n\n");
      }
      else
      {
         if (*LINK->interrupted)
            rules_changed = true;
         *set_of_rules = rules;
      }
   }


   if (!additional)
      P_expset(LINK->akt_alphabet, longdummy);
   extend_akt_alphabet(*set_of_rules, LINK);

}  /**GET_RULES**/

/* Local variables for scan: */
struct LOC_scan {
   struct LOC_get_command *LINK;
   field ini;
   boolean *ready;
   boolean *exit;
   boolean *terminal;
   boolean *interrupted;
   range i;
   integer context;
   integer retcode;
   f_n_type file_found;
   integer dummy_number;
} ;


get_file(ready, exit, terminal, interrupted, LINK)
   boolean *ready;
   boolean *exit;
   boolean *terminal;
   boolean *interrupted;
   struct LOC_scan *LINK;
{  /**GET_FILE**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : ready, exit, terminal, interrupted                   /*/
   /*/                                                                   /*/
   /*/     -glob. : maxleng, infile, f_name                              /*/
   /*/              STANDARDIZE_INPUT                                    /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : GET_FILE oeffnet und liest zeilenweise die Datei    /*/
   /*/ -----------   'infile'.                                           /*/
   /*/               Die Eingaben werden gescanned und interpretiert.    /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   range j;
   range k;
   boolean komm;
   char str1[256];


   *terminal = false;
   if (infile != NULL)
   {
      sprintf(str1, "%s", LINK->file_found);
      infile = freopen(str1, "r+", infile);
   }
   else
   {
      sprintf(str1, "%s", LINK->file_found);
      infile = fopen(str1, "r+");
   }
   if (infile == NULL)
   {
      sprintf(str1, "%s", LINK->file_found);
      infile = fopen(str1, "w+");
   }
   if (infile == NULL)
      errstatus = _EscIO(FileNotFound);
   rewind(infile);
   while (!P_eof(infile) && !*ready && !*exit)
   {
      P_readlnpaoc(infile, LINK->ini, sizeof(field));

      if (strncmp(LINK->ini,
            "                                                                                                                                                                                                                                                                ",
            sizeof(field)) != 0)
      {
         /*entfernen von kommentar: # .. # oder # .. eol*/
         komm = false;
         for (k = 0; k < MAXLENG; k++)
         {
            if (LINK->ini[k] == '#')
            {
               if (komm)
               {
                  komm = false;
                  LINK->ini[k] = ' ';
               }
               else
                  komm = true;
            }
            if (komm)
               LINK->ini[k] = ' ';
         }

         standardize_input(LINK->ini, &j, LINK->LINK);
         if (echo_mode)
            printf("%.*s\n", j - 1, LINK->ini);
         scan(LINK->ini, 1, j - 1, ready, exit, terminal, interrupted,
              LINK->LINK);
      }

   }  /*while*/

   if (P_eof(infile))
      *terminal = true;
   if (!*ready)
   {
      if (infile != NULL)
         fclose(infile);
      infile = NULL;
   }
}  /**GET_FILE**/


print_error(letter, LINK)
   char letter;
   struct LOC_scan *LINK;
{
   printf("\007--->>  ERROR:  ' %c... ' is not a correct command !!!\n\n",
          letter);
}







scan_new(ini_, pos, length, letter, LINK)
   field ini_;
   range *pos;
   range length;
   char letter;
   struct LOC_scan *LINK;
{  /**SCAN_NEW**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by :                           /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length, letter                                  /*/
   /*/                                                                   /*/
   /*/     -glob. : PRINT_ERROR                                          /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_NEW sucht in 'ini' ab der Position 'pos' nach  /*/
   /*/ -----------   dem ersten Vorkommen von 'letter'.                  /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   print_error(letter, LINK);
   while (*pos < length && ini[*pos - 1] != ';')
      (*pos)++;

}  /**SCAN_NEW**/





scan_end(ini_, pos, length, ok, boolparam, LINK)
   field ini_;
   range *pos;
   range length;
   boolean *ok;
   boolean boolparam;
   struct LOC_scan *LINK;
{  /**SCAN_END**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by :                           /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos, ok                                              /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length, boolparam                               /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_END scanned 'ini' ab der Position 'pos'        /*/
   /*/ -----------   in Abhaengigkeit von 'boolparam' bis zum naechsten  /*/
   /*/               Vorkommen von ';' bzw. '.' und merkt sich evtl.     /*/
   /*/               Fehler in 'ok'.                                     /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   *ok = false;
   while (*pos < length && islower(ini[*pos - 1]))
      (*pos)++;

   if (boolparam && (ini[*pos - 1] == ';' || ini[*pos - 1] == '.')
       || !boolparam && ini[*pos - 1] == ':')
      *ok = true;
   else
   {
      while (*pos < length && ini[*pos - 1] != ';')
         (*pos)++;
   }
}  /**SCAN_END**/



scan_slash(ini_, pos, length, ok, LINK)
   field ini_;
   range *pos;
   range length;
   boolean *ok;
   struct LOC_scan *LINK;
{  /**SCAN_SLASH**/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   *ok = false;
   while (*pos < length && islower(ini[*pos - 1]))
      (*pos)++;

   if (ini[*pos - 1] == SLASH || ini[*pos - 1] == ';'
       || ini[*pos - 1] == '.')
      *ok = true;
   else
   {
      while (*pos < length && ini[*pos - 1] != ';')
         (*pos)++;
   }
}  /**SCAN_SLASH**/











scan_slash_only(ini_, pos, length, slash_found, LINK)
   field ini_;
   range *pos;
   range length;
   boolean *slash_found;
   struct LOC_scan *LINK;
{  /**SCAN_SLASH_ONLY**/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   while (*pos < length && ini[*pos - 1] != SLASH)
      (*pos)++;

   if (ini[*pos - 1] == SLASH)
      *slash_found = true;
   else
      *slash_found = false;

}  /**SCAN_SLASH_ONLY**/



scan_optional_char(ini_, pos, length, gesucht_, begrenzer_, gefunden,
                   LINK)
   field ini_;
   range *pos;
   range length;
   type_of_sigma gesucht_;
   type_of_sigma begrenzer_;
   char *gefunden;
   struct LOC_scan *LINK;
{  /**SCAN_OPTIONAL_CHAR**/
   field ini;
   type_of_sigma gesucht;
   type_of_sigma begrenzer;

   memcpy(ini, ini_, sizeof(field));
   P_setcpy(gesucht, gesucht_);
   P_setcpy(begrenzer, begrenzer_);
   while (*pos < length && !(P_inset(ini[*pos - 1], gesucht)
                             || P_inset(ini[*pos - 1], begrenzer)))
      (*pos)++;

   *gefunden = ini[*pos - 1];
}  /**SCAN_OPTIONAL_CHAR**/












put_rules_only(set_of_rules, LINK)
   regelmenge *set_of_rules;
   struct LOC_scan *LINK;
{  /**PUT_RULES_ONLY**/

   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   /*'                                                                   '*/
   /*' level : 3                   called_by : PUT_FILE                  '*/
   /*'                                                                   '*/
   /*' parameters :                                                      '*/
   /*' ----------                                                        '*/
   /*'     -glob. : infile, set_of-rules                                 '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*' description : PUT_RULES legt die Regelmenge 'set_of_rules' im     '*/
   /*' -----------   Kommandoformat auf die Datei 'infile' ab.           '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   integer i;
   integer counter;
   regelmenge *ptr;
   regelmenge *rules;
   char str1[256];
   int forlim;
   char *chardummy;

   chardummy = NULL;
   if (outfile != NULL)
   {
      sprintf(str1, "%s", LINK->file_found);
      outfile = freopen(str1, "r+", outfile);
   }
   else
   {
      sprintf(str1, "%s", LINK->file_found);
      outfile = fopen(str1, "r+");
   }
   if (outfile == NULL)
   {
      sprintf(str1, "%s", LINK->file_found);
      outfile = fopen(str1, "w+");
   }
   if (outfile == NULL)
      errstatus = _EscIO(FileNotFound);
   if (outfile != NULL)
      rewind(outfile);
   else
      outfile = fopen(tmpnam(chardummy), "w+");
   if (outfile == NULL)
      errstatus = _EscIO(FileNotFound);

   rules = set_of_rules;

   counter = 0;
   ptr = set_of_rules;
   while (ptr != NULL)
   {
      ptr = ptr->next_x;
      counter++;
   }

   if (counter > 0)
   {
      fprintf(outfile, "nr:%10d;\n", counter);
      forlim = counter;
      for (i = 1; i <= forlim; i++)
      {
         if (rules->r.links.length > 0)
            fprintf(outfile, "%.*s",
                    rules->r.links.length, rules->r.links.str);
         fprintf(outfile, "%c\n", SLASH);
         if (rules->r.rechts.length > 0)
            fprintf(outfile, "%.*s",
                    rules->r.rechts.length, rules->r.rechts.str);
         fprintf(outfile, ";\n");
         rules = rules->next_x;
      }
   }

   if (outfile != NULL)
      fclose(outfile);
   outfile = NULL;

   printf("--->>  SAVED on file :   ");
   printf("       %s\n\n", LINK->file_found);

}  /**PUT_RULES_ONLY**/

/* Local variables for put_file: */
struct LOC_put_file {
   struct LOC_scan *LINK;
} ;

put_switch(switch_x, short1, short2, LINK)
   boolean switch_x;
   char short1;
   char short2;
   struct LOC_put_file *LINK;
{  /**PUT_SWITCH**/

   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   /*'                                                                   '*/
   /*' level : 3                   called_by : PUT_FILE                  '*/
   /*'                                                                   '*/
   /*' parameters :                                                      '*/
   /*' ----------                                                        '*/
   /*'      -val. : switch, short1, short2                               '*/
   /*'                                                                   '*/
   /*'     -glob. : infile                                               '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*' description : PUT_SWITCH schreibt die Belegung von 'switch' mit   '*/
   /*' -----------   Hilfe von 'short1' und 'short2' im Kommandoformat   '*/
   /*'               in die Datei 'infile'.                              '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   if (!switch_x)
      fprintf(outfile, "-");
   fprintf(outfile, "%c%c; ", short1, short2);
}  /**PUT_SWITCH**/




put_rules(rules, to_reduce, LINK)
   regelmenge **rules;
   boolean to_reduce;
   struct LOC_put_file *LINK;
{  /**PUT_RULES**/

   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   /*'                                                                   '*/
   /*' level : 3                   called_by : PUT_FILE                  '*/
   /*'                                                                   '*/
   /*' parameters :                                                      '*/
   /*' ----------                                                        '*/
   /*'     -glob. : infile                                               '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*' description : PUT_RULES legt in Abhaengigkeit von 'to_reduce' die '*/
   /*' -----------   Regelmenge 'set_of_rules' oder 'rules_to_reduce' im '*/
   /*'               Kommandoformat auf die Datei 'infile' ab.           '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   regelmenge *ptr;
   integer i;
   integer counter;
   int forlim;

   ptr = *rules;
   counter = 0;
   while (ptr != NULL)
   {
      ptr = ptr->next_x;
      counter++;
   }

   if (counter > 0)
   {
      ptr = *rules;
      fprintf(outfile, "nr:%10d", counter);
      if (to_reduce)
         fprintf(outfile, "%crt\n", SLASH);
      else
         fprintf(outfile, "%ccr\n", SLASH);
      forlim = counter;
      for (i = 1; i <= forlim; i++)
      {
         if (ptr->r.links.length > 0)
            fprintf(outfile, "%.*s",
                    ptr->r.links.length, ptr->r.links.str);
         fprintf(outfile, "%c\n", SLASH);
         if (ptr->r.rechts.length > 0)
            fprintf(outfile, "%.*s",
                    ptr->r.rechts.length, ptr->r.rechts.str);
         fprintf(outfile, ";\n");
         ptr = ptr->next_x;
      }
   }
}  /**PUT_RULES**/








put_alphabet(LINK)
   struct LOC_put_file *LINK;
{  /**PUT_ALPHABET**/

   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   /*'                                                                   '*/
   /*' level : 3                   called_by : PUT_FILE                  '*/
   /*'                                                                   '*/
   /*' parameters :                                                      '*/
   /*' ----------                                                        '*/
   /*'      -ref. :                                                      '*/
   /*'                                                                   '*/
   /*'      -val. :                                                      '*/
   /*'                                                                   '*/
   /*'     -glob. :  infile                                              '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*' description : PUT_ALPHABET legt das Alphabet im Kommandoformat    '*/
   /*' -----------   auf die Datei 'infile' ab.                          '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   integer i;


   fprintf(outfile, "na:sp;\n");
   for (i = F_CHAR; i <= L_CHAR; i++)
   {
      if (P_inset(i, LINK->LINK->LINK->alphabet))
         fprintf(outfile, "%c", i);
   }
   fprintf(outfile, ";\n");
}  /**PUT_ALPHABET**/

/* Local variables for put_precedence: */
struct LOC_put_precedence {
   struct LOC_put_file *LINK;
   integer i;
   integer ges_len;
} ;



boolean forts_komm(w, c, LINK)
   wort w;
   char c;
   struct LOC_put_precedence *LINK;
{
   boolean nein;
   char b;
   short temp;

   nein = false;
   if (w.length == 0)
   {
      for (temp = F_CHAR; temp <= L_CHAR; temp++)
      {
         b = temp;
         if (LINK->LINK->LINK->LINK->syllable_table[b - F_CHAR]
             [c - F_CHAR] == 1)
            nein = true;
      }
      if (!nein)
      {
         nein = true;
         for (temp = F_CHAR; temp <= L_CHAR; temp++)
         {
            b = temp;
            if (b != c
                && LINK->LINK->LINK->LINK->syllable_table[b - F_CHAR]
                   [c - F_CHAR] == 0)
               nein = false;
         }
      }
   }
   else
   {  /*w.length>0*/
      if (LINK->LINK->LINK->LINK->syllable_table[w.str[w.length - 1]
                                                 - F_CHAR]
          [c - F_CHAR] != 1)
         nein = true;
      else
      {
         for (temp = F_CHAR; temp <= L_CHAR; temp++)
         {
            b = temp;
            if (LINK->LINK->LINK->LINK->syllable_table[w.str[w.length - 1]
                                                       - F_CHAR]
                [b - F_CHAR] == 1
                && LINK->LINK->LINK->LINK->syllable_table[b - F_CHAR]
                   [c - F_CHAR] == 1)
               nein = true;
         }
      }
   }
   return (!nein);
}



w_prec_komm(w, s, LINK)
   wort w;
   boolean s;
   struct LOC_put_precedence *LINK;
{
   wort ww;
   char bu;
   short temp;
   int forlim;

   for (temp = F_CHAR; temp <= L_CHAR; temp++)
   {
      bu = temp;
      if (forts_komm(w, bu, LINK))
      {
         s = false;
         ww = w;
         ww.length++;
         ww.str[ww.length - 1] = bu;
         w_prec_komm(ww, true, LINK);
      }
   }

   if (w.length > 1 && s)
   {
      forlim = w.length;
      for (LINK->i = 1; LINK->i <= forlim; LINK->i++)
         fprintf(outfile, "%c", w.str[LINK->i - 1]);
      fprintf(outfile, "%c", ORD_TR_SY);

      LINK->ges_len += w.length;
      if (LINK->ges_len > MAXLENG / 2.0 - 10)
      {
         fprintf(outfile, "\n");
         LINK->ges_len = 0;
      }

   }
}


put_precedence(LINK)
   struct LOC_put_file *LINK;
{  /**PUT_PRECEDENCE**/

   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   /*'                                                                   '*/
   /*' level : 3                   called_by : PUT_FILE                  '*/
   /*'                                                                   '*/
   /*' parameters :                                                      '*/
   /*' ----------                                                        '*/
   /*'      -ref. :                                                      '*/
   /*'                                                                   '*/
   /*'      -val. :                                                      '*/
   /*'                                                                   '*/
   /*'     -glob. :  infile                                              '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*' description : PUT_PRECEDENCE legt die Vorordnung im Kommandoformat'*/
   /*' -----------   auf die Datei 'infile' ab.                          '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   struct LOC_put_precedence V;
   wort w;


   V.LINK = LINK;
   V.ges_len = 0;
   fprintf(outfile, "np:sp;\n");
   w.length = 0;
   w_prec_komm(w, true, &V);
   fprintf(outfile, ";\n");
}  /**PUT_PRECEDENCE**/












put_rl_status(LINK)
   struct LOC_put_file *LINK;
{

   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   /*'                                                                   '*/
   /*' level : 3                   called_by : PUT_FILE                  '*/
   /*'                                                                   '*/
   /*' parameters :                                                      '*/
   /*' ----------                                                        '*/
   /*'      -ref. :                                                      '*/
   /*'                                                                   '*/
   /*'      -val. :                                                      '*/
   /*'                                                                   '*/
   /*'     -glob. :  infile                                              '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*' description : PUT_STATUS legt den RL_STATUS  im Kommandoformat    '*/
   /*' -----------   auf die Datei 'infile' ab.                          '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   char c;
   short temp;

   fprintf(outfile, "ss:sp;\n");

   for (temp = F_CHAR; temp <= L_CHAR; temp++)
   {
      c = temp;
      if (P_inset(c, LINK->LINK->LINK->alphabet)
          && rl_status[c - F_CHAR] == 'l')
         fprintf(outfile, "%c", c);
   }
   fprintf(outfile, ";\n");

   for (temp = F_CHAR; temp <= L_CHAR; temp++)
   {
      c = temp;
      if (P_inset(c, LINK->LINK->LINK->alphabet)
          && rl_status[c - F_CHAR] == 'r')
         fprintf(outfile, "%c", c);
   }
   fprintf(outfile, ";\n");

}  /*PUT_RL_STATUS*/










put_values(LINK)
   struct LOC_put_file *LINK;
{

   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   /*'                                                                   '*/
   /*' level : 3                   called_by : PUT_FILE                  '*/
   /*'                                                                   '*/
   /*' parameters :                                                      '*/
   /*' ----------                                                        '*/
   /*'     -glob. :  infile, alphabet, function_g                        '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*' description : PUT_VALUES legt die Gewichtung der Buchstaben von   '*/
   /*' -----------   'alphabet' im Kommandoformat auf die Datei 'infile' '*/
   /*'               ab.                                                 '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   integer i;

   for (i = F_CHAR; i <= L_CHAR; i++)
   {
      if (P_inset(i, LINK->LINK->LINK->alphabet))
         fprintf(outfile, "%c:%10d;\n",
                 i, LINK->LINK->LINK->function_g[i - 1]);
   }
}










put_ro(LINK)
   struct LOC_put_file *LINK;
{

   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   /*'                                                                   '*/
   /*' level : 3                   called_by : PUT_FILE                  '*/
   /*'                                                                   '*/
   /*' parameters :                                                      '*/
   /*' ----------                                                        '*/
   /*'     -glob. :  infile, alphabet, ro                                '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*' description : PUT_RO legt die RO-Gewichtung der Buchstaben von    '*/
   /*' -----------   'alphabet' im Kommandoformat auf die Datei 'infile' '*/
   /*'               ab.                                                 '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   integer i;

   for (i = F_CHAR; i <= L_CHAR; i++)
   {
      if (P_inset(i, LINK->LINK->LINK->alphabet))
         fprintf(outfile, "%c:%10d;\n", i, ro[i - 1]);
   }
}








put_norm_strat(LINK)
   struct LOC_put_file *LINK;
{

   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   /*'                                                                   '*/
   /*' level : 3                   called_by : PUT_FILE                  '*/
   /*'                                                                   '*/
   /*' parameters :                                                      '*/
   /*' ----------                                                        '*/
   /*'      -ref. :                                                      '*/
   /*'                                                                   '*/
   /*'      -val. :                                                      '*/
   /*'                                                                   '*/
   /*'     -glob. :  infile                                              '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*' description : PUT_ALPHABET legt das Alphabet im Kommandoformat    '*/
   /*' -----------   auf die Datei 'infile' ab.                          '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   fprintf(outfile, "ns:");
   switch (norm_strategy)
   {

    case 1:
      fprintf(outfile, "aa");
      break;

    case 2:
      fprintf(outfile, "oa");
      break;

    case 3:
      fprintf(outfile, "oo");
      break;

    case 4:
      fprintf(outfile, "al");
      break;
   }
   fprintf(outfile, ";");

   put_switch(choose_norms, 'c', 'n', LINK);

   fprintf(outfile, "cp:");
   switch (choose_priority)
   {

    case 1:
      fprintf(outfile, "sf");
      break;

    case 2:
      fprintf(outfile, "lf");
      break;
   }
   fprintf(outfile, ";");

   fprintf(outfile, "tr:");
   switch (take_rules)
   {

    case 1:
      fprintf(outfile, "al");
      break;

    case 2:
      fprintf(outfile, "no");
      break;

    case 3:
      fprintf(outfile, "on");
      break;
   }
   fprintf(outfile, ";\n");

}






put_red_strat(LINK)
   struct LOC_put_file *LINK;
{

   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   /*'                                                                   '*/
   /*' level : 3                   called_by : PUT_FILE                  '*/
   /*'                                                                   '*/
   /*' parameters :                                                      '*/
   /*' ----------                                                        '*/
   /*'      -ref. :                                                      '*/
   /*'                                                                   '*/
   /*'      -val. :                                                      '*/
   /*'                                                                   '*/
   /*'     -glob. :  infile                                              '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*' description : PUT_ALPHABET legt das Alphabet im Kommandoformat    '*/
   /*' -----------   auf die Datei 'infile' ab.                          '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   fprintf(outfile, "rs:");
   switch (reduce_strategy)
   {

    case 1:
      fprintf(outfile, "bf");
      break;

    case 2:
      fprintf(outfile, "sr");
      break;

    case 3:
      fprintf(outfile, "sm");
      break;

    case 5:
      fprintf(outfile, "ss");
      break;

    case 6:
      fprintf(outfile, "lm");
      break;

    case 7:
      fprintf(outfile, "pa");
      break;

    case 8:
      fprintf(outfile, "al");
      break;
   }
   fprintf(outfile, ";\n");
}












put_file(LINK)
   struct LOC_scan *LINK;
{  /**PUT_FILE**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 0                   called_by :                           /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -val. : set_of_rules                                         /*/
   /*/                                                                   /*/
   /*/     -glob. :                                                      /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : PUT_FILE legt die aktuelle Umgebung auf die Datei   /*/
   /*/ -----------   'outfile' ab.                                       /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   struct LOC_put_file V;
   char str1[256];
   char *chardummy;

   chardummy = NULL;
   V.LINK = LINK;
   if (outfile != NULL)
   {
      sprintf(str1, "%s", LINK->file_found);
      outfile = freopen(str1, "r+", outfile);
   }
   else
   {
      sprintf(str1, "%s", LINK->file_found);
      outfile = fopen(str1, "r+");
   }
   if (outfile == NULL)
   {
      sprintf(str1, "%s", LINK->file_found);
      outfile = fopen(str1, "w+");
   }
   if (outfile == NULL)
      errstatus = _EscIO(FileNotFound);
   if (outfile != NULL)
      rewind(outfile);
   else
      outfile = fopen(tmpnam(chardummy), "w+");
   if (outfile == NULL)
      errstatus = _EscIO(FileNotFound);
   fprintf(outfile, "cs:");
   if (strategie == 1)
      fprintf(outfile, "kbs");
   else if (strategie == 2)
      fprintf(outfile, "kbm");
   else if (strategie == 3)
      fprintf(outfile, "all");
   fprintf(outfile, "; ");
   put_switch(minimize_rules, 'm', 'r', &V);
   put_switch(sort_rules, 's', 'r', &V);
   fprintf(outfile, "\n\nda;   # delete all rules\n\n");




   put_alphabet(&V);

   fprintf(outfile, "\nwo:%12d;\n", ord_type);

   if ((int)ord_type == 3)
      put_values(&V);
   if ((int)ord_type == 5)
   {
      put_values(&V);
      put_ro(&V);
   }

   fprintf(outfile, "\n");

   put_precedence(&V);

   fprintf(outfile, "\n");

   if (lex_ord_dir == 1)
      fprintf(outfile, "xx:lr;\n");
   else
      fprintf(outfile, "xx:rl;\n");

   fprintf(outfile, "\n");

   if ((int)ord_type == 4)
   {
      put_rl_status(&V);
      fprintf(outfile, "\n");
   }

   put_norm_strat(&V);

   fprintf(outfile, "\n");

   put_red_strat(&V);

   fprintf(outfile, "\n");

   put_switch(protocol_steps, 'p', 'r', &V);
   put_switch(pair_listing, 'p', 'l', &V);
   put_switch(norm_listing, 'n', 'l', &V);
   put_switch(minimize_statistic, 'm', 's', &V);
   put_switch(overlap_statistic, 'o', 's', &V);
   put_switch(reduce_test, 'r', 't', &V);
   put_switch(rule_history, 'h', 'i', &V);
   fprintf(outfile, "\n\nmn:%10d; ", maximum);


   fprintf(outfile, "mp:%10d; \n\n", max_pairs);


   put_rules(LINK->LINK->set_of_rules, false, &V);

   put_rules(&rules_to_reduce, true, &V);

   fprintf(outfile, "\n");


   if (outfile != NULL)
      fclose(outfile);
   outfile = NULL;

   printf("--->>  SAVED on file :   ");
   printf("       %s\n\n", LINK->file_found);

}  /**PUT_FILE**/






scan_strat(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{  /**SCAN_STRAT**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 0                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : strategy                                             /*/
   /*/              SCAN_END, SCAN_NEW                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_STRAT scanned und interpretiert aus 'ini' ab   /*/
   /*/ -----------   der Position 'pos' die Vervollstaendigungsstrategie /*/
   /*/               'strategy'.                                         /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;
   boolean ok;


   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &ok, false, LINK);
   if (ok)
   {
      (*pos)++;
      if (*pos < length - 1)
      {
         if (ini[*pos - 1] == 'a' && ini[*pos] == 'l')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
            {
               if (strategie != 3)
               {
                  if (*LINK->interrupted)
                     status_changed = true;
                  strategie = 3;
                  aendere_status(2, 3, "all", 3);
               }
            }
            else
               scan_new(ini, pos, length, 'c', LINK);
         }
         else if (*pos < length - 2)
         {
            if (ini[*pos - 1] == 'k' && ini[*pos] == 'b')
            {
               if (ini[*pos + 1] == 's')
               {
                  *pos += 3;
                  scan_end(ini, pos, length, &ok, true, LINK);
                  if (ok)
                  {
                     if (strategie != 1)
                     {
                        if (*LINK->interrupted)
                           status_changed = true;
                        strategie = 1;
                        aendere_status(2, 3, "kbs", 3);
                     }
                  }
                  else
                     scan_new(ini, pos, length, 'c', LINK);
               }
               else if (ini[*pos + 1] == 'm')
               {
                  *pos += 3;
                  scan_end(ini, pos, length, &ok, true, LINK);
                  if (ok)
                  {
                     if (strategie != 2)
                     {
                        if (*LINK->interrupted)
                           status_changed = true;
                        strategie = 2;
                        aendere_status(2, 3, "kbm", 3);
                     }
                  }
                  else
                     scan_new(ini, pos, length, 'c', LINK);
               }
               else
                  scan_new(ini, pos, length, 'c', LINK);
            }
            else
               scan_new(ini, pos, length, 'c', LINK);
         }
         else
            scan_new(ini, pos, length, 'c', LINK);
      }
      else
         scan_new(ini, pos, length, 'c', LINK);
   }
   else
      scan_new(ini, pos, length, 'c', LINK);





}  /**SCAN_STRAT**/







scan_number(ini_, pos, length, number, ok, LINK)
   field ini_;
   range *pos;
   range length;
   int *number;
   boolean *ok;
   struct LOC_scan *LINK;
{  /**SCAN_NUMBER**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 0                   called_by :                           /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos, number, ok                                      /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_NUMBER scanned und interpretiert aus 'ini' ab  /*/
   /*/ -----------   der Position 'pos' eine Integer-Zahl.               /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;
   range i;

   memcpy(ini, ini_, sizeof(field));
   *ok = true;
   (*pos)++;
   i = *pos;
   while (i <= length && ini[i - 1] != ';' && ini[i - 1] != SLASH && *ok)
   {
      if (!isdigit(ini[i - 1]))
         *ok = false;
      i++;
   }
   if (i == *pos)
      *ok = false;
   if (*ok)
   {
      *number = 0;
      while (isdigit(ini[*pos - 1]))
      {
         *number = *number * 10 + ini[*pos - 1] - '0';
         (*pos)++;
      }
   }
}  /**SCAN_NUMBER**/


boolean drin_x(number, rule_numbers)
   int number;
   number_list *rule_numbers;
{
   boolean result;

   result = false;
   while (rule_numbers != NULL)
   {
      if (rule_numbers->number == number)
         result = true;
      rule_numbers = rule_numbers->next_x;
   }
   return (result);
}






scan_all_numbers(ini_, pos, length, rule_numbers, erste_zahl, ok,
                 LINK)
   field ini_;
   range *pos;
   range length;
   number_list **rule_numbers;
   int *erste_zahl;
   boolean *ok;
   struct LOC_scan *LINK;
{  /**SCAN_ALL_NUMBERS**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 0                   called_by :                           /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos, number, ok                                      /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_ALL_NUMBERS scanned und interpretiert aus      /*/
   /*/ -----------   'ini' ab der Position 'pos' eine oder mehrere       /*/
   /*/               (durch Komma getrennte) Integer-Zahlen.             /*/
   /*/               Erweiterung: i1-i2                                  /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;
   range i;
   number_list *numbers2;
   integer number;
   integer j;
   integer old_number;
   boolean again;
   int forlim;


   memcpy(ini, ini_, sizeof(field));
   again = true;
   *rule_numbers = NULL;
   old_number = -1;
   while (again)
   {
      *ok = true;
      (*pos)++;
      i = *pos;

      while (i <= length && ini[i - 1] != ';' && ini[i - 1] != SLASH
             && ini[i - 1] != ',' && ini[i - 1] != '-' && *ok)
      {
         if (!isdigit(ini[i - 1]))
            *ok = false;
         i++;
      }

      if (i == *pos)
         *ok = false;
      if (*ok)
      {
         number = 0;
         while (isdigit(ini[*pos - 1]))
         {
            number = number * 10 + ini[*pos - 1] - '0';
            (*pos)++;
         }

         if (ini[*pos - 1] == '-')
            old_number = number;
         else
         {
            if (old_number == -1)
               old_number = number;
            if (old_number > number)
            {
               *ok = false;
               *pos = i;
               again = false;
            }
            forlim = number;
            for (j = old_number; j <= forlim; j++)
            {
               if (!drin_x(j, *rule_numbers))
               {
                  if (*rule_numbers == NULL)
                     *erste_zahl = j;
                  numbers2 = (number_list *)malloc(sizeof(number_list));
                  numbers2->number = j;
                  numbers2->next_x = *rule_numbers;
                  *rule_numbers = numbers2;
               }
            }
            old_number = -1;
         }

         if (ini[*pos - 1] == ';' || ini[*pos - 1] == SLASH)
            again = false;
      }
      else
      {
         *pos = i;
         again = false;
      }

   }  /*while again*/
}  /**SCAN_ALL_NUMBERS**/














get_value(g, alphabet_, LINK)
   g_type g;
   type_of_sigma alphabet_;
   struct LOC_scan *LINK;
{  /**GET_VALUE**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 0                   called_by :                           /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. :                                                      /*/
   /*/                                                                   /*/
   /*/      -val. :                                                      /*/
   /*/                                                                   /*/
   /*/     -glob. :                                                      /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description :                                                     /*/
   /*/ -----------                                                       /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   type_of_sigma alphabet;
   integer i;
   integer length;
   boolean ok;
   range pos1;
   range pos2;
   field zahl;
   integer number;
   int set[9];


   P_setcpy(alphabet, alphabet_);
   weights_defined = true;
   if (*LINK->terminal)
   {
      printf(
        "\n\n\n\n           ***************** WEIGHTS : *****************\n");
      printf(
        "           ******** G:Alphabet --> Integer !!   ********\n\n");
      for (i = F_CHAR; i <= L_CHAR; i++)
      {
         if (P_inset(i, alphabet))
         {
            do
            {
               printf("                    G(%c) = ? ", i);
               /*readln(g[i]);*/
               P_readlnpaoc(stdin, zahl, sizeof(field));
               cut_blanks(zahl, &length);
               pos2 = 0;
               scan_number(zahl, &pos2, length, &number, &ok, LINK);
               if (ok)
                  g[i - 1] = number;
               else
                  printf(
                    "\n\n--->>  This is no correct weight  !!!\n\n\n");
            } while (!ok);
         }
      }
      printf("\n\n\n\n\n\n");
   }
   else
   {
      i = card(alphabet);
      ok = true;
      while (!P_eof(infile) && i > 0 && ok)
      {
         P_readlnpaoc(infile, LINK->ini, sizeof(field));
         cut_blanks(LINK->ini, &length);
         pos1 = 1;
         if (pos1 < length)
         {
            if (P_inset(LINK->ini[pos1 - 1], alphabet)
                && LINK->ini[pos1] == ':')
            {
               P_remset(alphabet, LINK->ini[pos1 - 1]);
               pos2 = pos1 + 1;
               scan_number(LINK->ini, &pos2, length, &number, &ok,
                           LINK);
               if (ok)
               {
                  g[LINK->ini[pos1 - 1] - 1] = number;
                  i--;
               }
            }
            else
            {
               ok = false;
               weights_defined = false;
            }
         }
         else
         {
            ok = false;
            weights_defined = false;
         }
      }
      printf("\n\n");
      if (i > 0)
         printf("\007--->>  ERROR ON FILE: incorrect weights !!!\n\n");
   }
}  /**GET_VALUE**/




get_ro_value(rro, alphabet_, LINK)
   g_type rro;
   type_of_sigma alphabet_;
   struct LOC_scan *LINK;
{  /**GET_RO_VALUE**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 0                   called_by :                           /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. :                                                      /*/
   /*/                                                                   /*/
   /*/      -val. :                                                      /*/
   /*/                                                                   /*/
   /*/     -glob. :                                                      /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description :                                                     /*/
   /*/ -----------                                                       /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   type_of_sigma alphabet;
   integer i;
   integer length;
   boolean ok;
   range pos1;
   range pos2;
   field zahl;
   integer number;
   int set[9];


   P_setcpy(alphabet, alphabet_);
   ro_defined = true;
   if (*LINK->terminal)
   {
      printf(
        "\n\n\n\n           *****************    RO   : *****************\n");
      printf(
        "           ******* RO:Alphabet --> Integer !!   ********\n\n");
      for (i = F_CHAR; i <= L_CHAR; i++)
      {
         if (P_inset(i, alphabet))
         {
            do
            {
               printf("                    RO(%c) = ? ", i);
               P_readlnpaoc(stdin, zahl, sizeof(field));
               cut_blanks(zahl, &length);
               pos2 = 0;
               scan_number(zahl, &pos2, length, &number, &ok, LINK);
               if (ok && number > 0)
                  rro[i - 1] = number;
               else
                  printf(
                    "\n\n--->>  This is no correct RO-value  !!!\n\n\n");
            } while (!(ok && number > 0));
         }
      }
      printf("\n\n\n\n\n\n");
   }
   else
   {
      i = card(alphabet);
      ok = true;
      while (!P_eof(infile) && i > 0 && ok)
      {
         P_readlnpaoc(infile, LINK->ini, sizeof(field));
         cut_blanks(LINK->ini, &length);
         pos1 = 1;
         if (pos1 < length)
         {
            if (P_inset(LINK->ini[pos1 - 1], alphabet)
                && LINK->ini[pos1] == ':')
            {
               P_remset(alphabet, LINK->ini[pos1 - 1]);
               pos2 = pos1 + 1;
               scan_number(LINK->ini, &pos2, length, &number, &ok,
                           LINK);
               if (ok && number > 0)
               {
                  rro[LINK->ini[pos1 - 1] - 1] = number;
                  i--;
               }
            }
            else
            {
               ok = false;
               ro_defined = false;
            }
         }
         else
         {
            ok = false;
            ro_defined = false;
         }
      }
      printf("\n\n");
      if (i > 0)
         printf("\007--->>  ERROR ON FILE: incorrect RO-values !!!\n\n");
   }
}  /**GET_RO_VALUE**/









get_alphabet(alphabet, terminal, LINK)
   type_of_sigma alphabet;
   boolean terminal;
   struct LOC_scan *LINK;
{

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by :                           /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : alphabet                                             /*/
   /*/                                                                   /*/
   /*/      -val. : terminal                                             /*/
   /*/                                                                   /*/
   /*/     -glob. : alpha, input, infile,                                /*/
   /*/              CUT_BLANKS                                           /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : GET_ALPHABET liest in Abhaengigkeit von 'terminal'  /*/
   /*/ -----------   ein neues alphabet von 'input' oder 'infile' ein.   /*/
   /*/               Blanks werden dabei ueberlesen.                     /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   integer pos;
   integer length;
   boolean stop;
   int forlim;
   type_of_sigma set;
   long longdummy=0;

   illegal_letters = false;
   alpha = 2;
   /*         alphabet:=[ ];*/
   if (terminal)
   {
      printf("\n\n");
      
      printf("             *     NEW_ALPHABET !!!    *\n");
      
      printf("\n\n                Symbols (without seperators): \n\n");
      printf("                ");
      P_readlnpaoc(stdin, LINK->ini, sizeof(field));
      cut_blanks(LINK->ini, &length);
      if (*LINK->ini == '-')
      {
         forlim = length;
         for (pos = 0; pos < forlim; pos++)
         {
            if (LINK->ini[pos] != ORD_TR_SY)
               P_remset(alphabet, LINK->ini[pos]);
         }
      }
      else
      {
         P_expset(alphabet, longdummy);
         forlim = length;
         for (pos = 0; pos < forlim; pos++)
         {
            if (LINK->ini[pos] != ORD_TR_SY)
               P_addset(alphabet, LINK->ini[pos]);
         }
      }
      printf("\n\n\n");
   }
   else
   {
      P_expset(alphabet, longdummy);
      stop = false;
      while (!P_eof(infile) && !stop)
      {
         P_readlnpaoc(infile, LINK->ini, sizeof(field));
         cut_blanks(LINK->ini, &length);
         pos = 1;
         while (!stop && pos <= length)
         {
            if (LINK->ini[pos - 1] == ';')
               stop = true;
            else
            {
               if (LINK->ini[pos - 1] != ORD_TR_SY)
                  P_addset(alphabet, LINK->ini[pos - 1]);
               pos++;
            }
         }
      }
   }
   if ((int)ord_type == 3 && terminal)
      get_value(LINK->LINK->function_g, alphabet, LINK);
   else if ((int)ord_type == 3)
      weights_defined = false;

   if ((int)ord_type == 5 && terminal)
   {
      get_value(LINK->LINK->function_g, alphabet, LINK);
      get_ro_value(ro, alphabet, LINK);
   }
   else if ((int)ord_type == 5)
   {
      weights_defined = false;
      ro_defined = false;
   }


}




get_precedence(alphabet_, terminal, syllable_table, neu, LINK)
   type_of_sigma alphabet_;
   boolean terminal;
   table syllable_table;
   int neu;
   struct LOC_scan *LINK;
{

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by :                           /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : alphabet                                             /*/
   /*/                                                                   /*/
   /*/      -val. : terminal                                             /*/
   /*/                                                                   /*/
   /*/     -glob. : alpha, input, infile,                                /*/
   /*/              CUT_BLANKS                                           /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : GET_ALPHABET liest in Abhaengigkeit von 'terminal'  /*/
   /*/ -----------   ein neues alphabet von 'input' oder 'infile' ein.   /*/
   /*/               Blanks werden dabei ueberlesen.                     /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   type_of_sigma alphabet;
   integer pos;
   integer length;
   boolean stop;
   boolean ok;
   boolean ok1;
   field ini;
   integer str_length;
   int forlim;

   P_setcpy(alphabet, alphabet_);
   str_length = 0;
   ok = true;
   ok1 = true;
   if (neu == 1)
      clear_table(syllable_table);
   if (terminal)
   {
      printf("\n\n");
      
      if (neu == 1)
         printf("             *    NEW_PRECEDENCE !!!   *\n");
      else
         printf("             *    EXTEND_PRECEDENCE !!!   *\n");
      
      printf("\n\n                Symbols ordered (largest first): \n\n");
      printf("                ");
      P_readlnpaoc(stdin, ini, sizeof(field));
      cut_blanks(ini, &length);
      forlim = length;
      for (pos = 0; pos < forlim; pos++)
      {
         if (!(P_inset(ini[pos], alphabet) || ini[pos] == ORD_TR_SY))
            ok = false;
         else
            str_length++;
      }
      prec_str_length = str_length;
      memcpy(precedence_string, ini, sizeof(field));
      change_table(syllable_table, precedence_string, prec_str_length,
                   &ok1);


      printf("\n\n\n");
   }
   else
   {
      stop = false;
      while (!P_eof(infile) && !stop)
      {
         P_readlnpaoc(infile, ini, sizeof(field));
         cut_blanks(ini, &length);
         str_length = 0;
         pos = 1;
         while (!stop && pos <= length)
         {
            if (ini[pos - 1] == ';')
               stop = true;
            else
            {
               if (!(P_inset(ini[pos - 1], alphabet)
                     || ini[pos - 1] == ORD_TR_SY))
                  ok = false;
               else
                  str_length++;
               pos++;

            }
         }  /*while*/
         if (ok1)
         {
            prec_str_length = str_length;
            memcpy(precedence_string, ini, sizeof(field));
            change_table(syllable_table, precedence_string,
                         prec_str_length, &ok1);
         }
      }  /*while*/
   }  /*else*/


   if (!ok1)
      print_precedence_incorrect();
   if (!ok)
      print_symbols_not_def();
   if (ok && ok1)
   {
      make_rules(LINK->LINK->set_of_rules, ord_type, &number_rules, 1);
      if (go_99)
         return;
      prec_total = true;
   }
}





get_rl_status(alphabet_, terminal, rl_status, neu, LINK)
   type_of_sigma alphabet_;
   boolean terminal;
   rl_status_typ rl_status;
   int neu;
   struct LOC_scan *LINK;
{

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by :                           /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : alphabet                                             /*/
   /*/                                                                   /*/
   /*/      -val. : terminal                                             /*/
   /*/                                                                   /*/
   /*/     -glob. : alpha, input, infile,                                /*/
   /*/              CUT_BLANKS                                           /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : GET_RL_STATUS liest in Abhaengigkeit von 'terminal' /*/
   /*/ -----------   einen neuen rl_Status von 'input' oder 'infile' ein./*/
   /*/               Blanks werden dabei ueberlesen.                     /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   type_of_sigma alphabet;
   integer pos;
   integer length;
   boolean stop;
   boolean ok1;
   boolean ok2;
   type_of_sigma test_alpha;
   field ini;
   integer str_length;
   rl_status_typ h_rl_status;
   type_of_sigma set;
   int forlim;
   long longdummy=0;

   P_setcpy(alphabet, alphabet_);
   str_length = 0;
   ok1 = true;
   ok2 = true;
   P_expset(test_alpha, longdummy);
   memcpy(h_rl_status, rl_status, sizeof(rl_status_typ));
   if (neu == 1)
      clear_rl_status(h_rl_status);
   if (terminal)
   {
      printf("\n\n");
      
      if (neu == 1)
         printf("             *    NEW_STATUS !!!   *\n");
      else
         printf("             *    EXTEND_STATUS !!!   *\n");
      
      printf("\n\n                Symbols with Status \"left\": \n\n");
      printf("                ");
      P_readlnpaoc(stdin, ini, sizeof(field));
      cut_blanks(ini, &length);
      forlim = length;
      for (pos = 0; pos < forlim; pos++)
      {
         if (!P_inset(ini[pos], alphabet))
            ok1 = false;
         else
         {
            str_length++;
            P_addset(test_alpha, ini[pos]);
         }
      }

      printf("\n\n\n");
   }
   else
   {
      stop = false;
      while (!P_eof(infile) && !stop)
      {
         P_readlnpaoc(infile, ini, sizeof(field));
         cut_blanks(ini, &length);
         pos = 1;
         while (!stop && pos <= length)
         {
            if (ini[pos - 1] == ';')
               stop = true;
            else
            {
               if (!P_inset(ini[pos - 1], alphabet))
                  ok1 = false;
               else
               {
                  str_length++;
                  P_addset(test_alpha, ini[pos - 1]);
               }
               pos++;
            }
         }
      }
   }

   if (ok1 && ok2)
   {
      change_rl_status(h_rl_status, 'l', ini, str_length);

      str_length = 0;
      if (terminal)
      {
         printf("\n\n                Symbols with Status \"right\": \n\n");
         printf("                ");
         P_readlnpaoc(stdin, ini, sizeof(field));
         cut_blanks(ini, &length);
         forlim = length;
         for (pos = 0; pos < forlim; pos++)
         {
            if (!P_inset(ini[pos], alphabet))
               ok1 = false;
            else if (P_inset(ini[pos], test_alpha))
               ok2 = false;
            else
               str_length++;
         }


         printf("\n\n\n");
      }
      else
      {
         stop = false;
         while (!P_eof(infile) && !stop)
         {
            P_readlnpaoc(infile, ini, sizeof(field));
            cut_blanks(ini, &length);
            pos = 1;
            while (!stop && pos <= length)
            {
               if (ini[pos - 1] == ';')
                  stop = true;
               else
               {
                  if (!P_inset(ini[pos - 1], alphabet))
                     ok1 = false;
                  else if (P_inset(ini[pos - 1], test_alpha))
                     ok2 = false;
                  else
                     str_length++;
                  pos++;
               }
            }
         }
      }

      if (ok1 && ok2)
         change_rl_status(h_rl_status, 'r', ini, str_length);

   }

   if (!ok1)
      print_symbols_not_def();
   if (!ok2)
      print_rl_status_problems();
   if (ok1 && ok2)
   {
      memcpy(rl_status, h_rl_status, sizeof(rl_status_typ));
      make_rules(LINK->LINK->set_of_rules, ord_type, &number_rules, 1);
   }
}










scan_alp(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{  /**SCAN_ALP**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 0                   called_by :                           /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : alpha, alphabet                                      /*/
   /*/              SCAN_NEW, SCAN_END, GET_ALPHABET                     /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_ALP scanned und interpretiert aus 'ini' ab der /*/
   /*/ -----------   Position 'pos' den Alphabet-Typ.                    /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;
   long set[4];
   long set1[5];
   long set2[5];
   long set3[3];
   long set4[L_CHAR / 32 + 2];
   long set5[3];
   long longdummy=0;

   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
   if (LINK->LINK->ok)
   {
      (*pos)++;
      if (*pos < length - 1)
      {
         if (ini[*pos - 1] == 'd' && ini[*pos] == 'l')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               alpha = 1;
               P_setunion(LINK->LINK->alphabet, P_setunion(set2,
                            P_addsetr(P_expset(set, longdummy), 'A', 'Z'),
                            P_addsetr(P_expset(set1, longdummy), 'a', 'z')),
                          P_addsetr(P_expset(set3, longdummy), '0', '9'));
               if ((int)ord_type == 3 && *LINK->terminal)
                  get_value(LINK->LINK->function_g,
                            LINK->LINK->alphabet, LINK);
               else if ((int)ord_type == 3)
                  weights_defined = false;

               if ((int)ord_type == 5 && *LINK->terminal)
               {
                  get_value(LINK->LINK->function_g,
                            LINK->LINK->alphabet, LINK);
                  get_ro_value(ro, LINK->LINK->alphabet, LINK);
               }
               else if ((int)ord_type == 5)
               {
                  weights_defined = false;
                  ro_defined = false;
               }

               if (!check_alphabet(LINK->LINK->alphabet,
                                   *LINK->LINK->set_of_rules,
                                   LINK->LINK))
               {
                  illegal_letters = true;
                  print_illegal_letters();
               }
               else
               {
                  /* prec_total:=true;*/
                  illegal_letters = false;
               }
            }
            else
               scan_new(ini, pos, length, 'a', LINK);
         }
         else if (ini[*pos - 1] == 'a' && ini[*pos] == 's')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               alpha = 3;
               P_addset(P_expset(set5, longdummy), SLASH);
               P_addset(set5, ';');
               P_addset(set5, '-');
               P_setdiff(LINK->LINK->alphabet,
                         P_addsetr(P_expset(set4, longdummy), F_CHAR, L_CHAR),
                         P_addset(set5, '.'));
               if ((int)ord_type == 3 && *LINK->terminal)
                  get_value(LINK->LINK->function_g,
                            LINK->LINK->alphabet, LINK);
               else if ((int)ord_type == 3)
                  weights_defined = false;

               if ((int)ord_type == 5 && *LINK->terminal)
               {
                  get_value(LINK->LINK->function_g,
                            LINK->LINK->alphabet, LINK);
                  get_ro_value(ro, LINK->LINK->alphabet, LINK);
               }
               else if ((int)ord_type == 5)
               {
                  weights_defined = false;
                  ro_defined = false;
               }

               if (!check_alphabet(LINK->LINK->alphabet,
                                   *LINK->LINK->set_of_rules,
                                   LINK->LINK))
               {
                  illegal_letters = true;
                  print_illegal_letters();
               }
               else
               {
                  /* prec_total:=true;*/
                  illegal_letters = false;
               }
            }
            else
               scan_new(ini, pos, length, 'a', LINK);
         }
         else if (ini[*pos - 1] == 's' && ini[*pos] == 'p')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               get_alphabet(LINK->LINK->alphabet, *LINK->terminal,
                            LINK);
               if (!check_alphabet(LINK->LINK->alphabet,
                                   *LINK->LINK->set_of_rules,
                                   LINK->LINK))
               {
                  illegal_letters = true;
                  print_illegal_letters();
               }
               else
                  illegal_letters = false;
            }
            else
               scan_new(ini, pos, length, 'n', LINK);
         }
         else
            scan_new(ini, pos, length, 'n', LINK);

      }
      else
         scan_new(ini, pos, length, 'n', LINK);
   }
   else
      scan_new(ini, pos, length, 'n', LINK);


}  /**SCAN_ALP**/













scan_precedence(ini_, pos, length, syllable_table, LINK)
   field ini_;
   range *pos;
   range length;
   table syllable_table;
   struct LOC_scan *LINK;
{  /**SCAN_PRECEDENCE**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 0                   called_by :                           /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : alpha, alphabet                                      /*/
   /*/              SCAN_NEW, SCAN_END, GET_ALPHABET                     /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_PRECEDENCE scanned und interpretiert aus 'ini' /*/
   /*/ -----------   ab der Position 'pos' den Vorordnung-Typ.           /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;
   boolean ok1;

   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
   if (LINK->LINK->ok)
   {
      (*pos)++;
      if (*pos < length - 1)
      {
         if (ini[*pos - 1] == 'a' && ini[*pos] == 's')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               init_precedence_string(LINK->LINK->alphabet,
                                      precedence_string,
                                      &prec_str_length, 1);
               clear_table(syllable_table);
               change_table(syllable_table, precedence_string,
                            prec_str_length, &ok1);
               make_rules(LINK->LINK->set_of_rules, ord_type,
                          &number_rules, 1);
            }
            else
               scan_new(ini, pos, length, 'n', LINK);
         }
         else if (ini[*pos - 1] == 'a' && ini[*pos] == 'l')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               init_table(syllable_table, 2);
               init_precedence_string(LINK->LINK->alphabet,
                                      precedence_string,
                                      &prec_str_length, 2);
               make_rules(LINK->LINK->set_of_rules, ord_type,
                          &number_rules, 1);
            }
            else
               scan_new(ini, pos, length, 'n', LINK);
         }
         else if (ini[*pos - 1] == 's' && ini[*pos] == 'p')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
               get_precedence(LINK->LINK->alphabet, *LINK->terminal,
                              syllable_table, 1, LINK);
            else
               scan_new(ini, pos, length, 'n', LINK);
         }
         else
            scan_new(ini, pos, length, 'n', LINK);
      }
      else
         scan_new(ini, pos, length, 'n', LINK);
   }
   else
      scan_new(ini, pos, length, 'n', LINK);
}  /**SCAN_PRECEDENCE**/












scan_rl_status(ini_, pos, length, rl_status, LINK)
   field ini_;
   range *pos;
   range length;
   rl_status_typ rl_status;
   struct LOC_scan *LINK;
{  /**SCAN_RL_STATUS**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 0                   called_by :                           /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : alpha, alphabet                                      /*/
   /*/              SCAN_NEW, SCAN_END, GET_ALPHABET                     /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_RL_STATUS scanned und interpretiert aus 'ini'  /*/
   /*/ -----------   ab der Position 'pos' den rl_status-Typ.            /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
   if (LINK->LINK->ok)
   {
      (*pos)++;
      if (*pos < length - 1)
      {
         if (ini[*pos - 1] == 'a' && ini[*pos] == 'l')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               init_rl_status(rl_status, 'l');
               make_rules(LINK->LINK->set_of_rules, ord_type,
                          &number_rules, 1);
            }
            else
               scan_new(ini, pos, length, 's', LINK);
         }
         else if (ini[*pos - 1] == 'a' && ini[*pos] == 'r')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               init_rl_status(rl_status, 'r');
               make_rules(LINK->LINK->set_of_rules, ord_type,
                          &number_rules, 1);
            }
            else
               scan_new(ini, pos, length, 's', LINK);
         }
         else if (ini[*pos - 1] == 's' && ini[*pos] == 'p')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
               get_rl_status(LINK->LINK->alphabet, *LINK->terminal,
                             rl_status, 1, LINK);
            else
               scan_new(ini, pos, length, 's', LINK);
         }
         else
            scan_new(ini, pos, length, 's', LINK);
      }
      else
         scan_new(ini, pos, length, 's', LINK);
   }
   else
      scan_new(ini, pos, length, 's', LINK);
}  /**SCAN_RL_STATUS**/











exec_tietze_transf(ersetze, durch, richtung, LINK)
   wort ersetze;
   wort durch;
   int richtung;
   struct LOC_scan *LINK;
{

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN_TIETZE_TRANSF        /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. :                                                      /*/
   /*/                                                                   /*/
   /*/      -val. : ersetze, durch richtung                              /*/
   /*/                                                                   /*/
   /*/     -glob. : set_of_rules                                         /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : exec_tietze_trans fuehrt die Tietze-Transf durch.   /*/
   /*/ -----------   In set_of_rules wird jedes Vorkommen von ersetze    /*/
   /*/               durch durch ersetzt. Ist richtung=1, geschieht dies /*/
   /*/               von links nach rechts, sonst umgekehrt.             /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   regelmenge *hilf;
   integer i1;

   /*            links_geaendert : boolean;
*/
   hilf = *LINK->LINK->set_of_rules;
   /*       hinter_hilf := set_of_rules;
          concat(set_of_rules,nil,g_last_element);
   */
   while (hilf != NULL)
   {
      /*         links_geaendert:=false;
*/
      i1 = 1;
      while (i1 != 0)
      {
         if (richtung == 1)
            i1 = index1(hilf->r.links, ersetze);
         else
            i1 = index1_r(hilf->r.links, ersetze);
         if (i1 != 0)
         {
            hilf->r.links = conc1(
                conc1(substr1(hilf->r.links, 1, i1 - 1), durch),
                substr1(hilf->r.links, i1 + ersetze.length,
                  hilf->r.links.length - i1 - ersetze.length + 1));
            /*            links_geaendert:=true;
*/
         }
      }

      i1 = 1;
      while (i1 != 0)
      {
         if (richtung == 1)
            i1 = index1(hilf->r.rechts, ersetze);
         else
            i1 = index1_r(hilf->r.rechts, ersetze);
         if (i1 != 0)
            hilf->r.rechts = conc1(
                conc1(substr1(hilf->r.rechts, 1, i1 - 1), durch),
                substr1(hilf->r.rechts, i1 + ersetze.length,
                  hilf->r.rechts.length - i1 - ersetze.length + 1));
      }
      /*
              if links_geaendert then
               begin
                if (hilf^.eltern.el1=-3) then  {bereits durch Interred. veraendert}
                 INSERT_REAR(hilf^.r.links,hilf^.r.rechts,g_last_element,marked,true,hilf^.eltern.el1,
                             hilf^.eltern.el2,0,true)
                else
                 INSERT_REAR(hilf^.r.links,hilf^.r.rechts,g_last_element,marked,true,-3,hilf^.nr,0,true);

                if (g_compare1=hilf) then g_compare1:=g_compare1^.next;
                if (g_compare2=hilf) then g_compare2:=g_compare2^.next;

                if (hilf=hinter_hilf) then
                 begin
                 set_of_rules:=set_of_rules^.next;
                 hinter_hilf:=hinter_hilf^.next;
                 end
                else
                 begin
                  hinter_hilf^.next:=hilf^.next;
                 end;
               end;

              if (not links_geaendert) then hinter_hilf:=hilf;
      */
      hilf = hilf->next_x;

   }

}  /**exec_tietze_transf**/








scan_tietze_transf(ini_, pos, length, syllable_table, LINK)
   field ini_;
   range *pos;
   range length;
   table syllable_table;
   struct LOC_scan *LINK;
{  /**SCAN_TIETZE_TRANSF**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : SCAN_END, SCAN_NEW                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_TIETZE_TRANSF scanned und interpretiert aus    /*/
   /*/ -----------   'ini' ab der Position 'pos' die Tietze-Transf. und  /*/
   /*/               fuehrt sie aus.                                     /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;
   field hilf1;
   field hilf2;
   integer le1;
   integer le2;
   integer ii;
   integer kk;
   wort wort1;
   wort wort2;
   boolean tietze_ok;
   regelmenge *letzte, *dummy;
   boolean l_r;
   boolean r_l;
   range forlim;
   int set[9];

   dummy = NULL;

   memcpy(ini, ini_, sizeof(field));

   scan_slash(ini, pos, length, &LINK->LINK->ok, LINK);

   if (LINK->LINK->ok)
   {
      
      printf("             *   TIETZE_TRANSFORMATION  *\n");
      
      printf("\n\n");

      l_r = false;
      r_l = false;

      if (ini[*pos - 1] != SLASH)
         l_r = true;
      else if (*pos <= length - 2)
      {
         if (ini[*pos] == 'l' && ini[*pos + 1] == 'r')
         {   /*von links nach rechts*/
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
               l_r = true;
         }
         else if (ini[*pos] == 'r' && ini[*pos + 1] == 'l')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
               r_l = true;
         }
      }

      if (l_r || r_l)
      {
         do
         {
            printf("                New symbol  : ");
            P_readlnpaoc(stdin, hilf1, sizeof(field));
            cut_blanks(hilf1, &le1);
            wort1 = substr2(hilf1, 1, le1);
            tietze_ok = true;
            if (wort1.length > 1)
            {
               tietze_ok = false;
               printf("\n--->>  Only one symbol please     !!!\n\n");
            }
            if (P_inset(*wort1.str, LINK->LINK->alphabet)
                || *wort1.str == ORD_TR_SY)
            {
               tietze_ok = false;
               printf("\n");
               if (*wort1.str == ORD_TR_SY)
                  printf("--->>  This is not a allowed symbol   !!!\n");
               else
                  printf("--->>  This is not a new symbol   !!!\n");
               printf("--->>  Please try one of the following :\n\n");
               kk = 0;
               printf("                ");
               for (ii = F_CHAR; ii <= L_CHAR; ii++)
               {
                  if (!P_inset(ii, LINK->LINK->alphabet))
                  {
                     if (ii != ORD_TR_SY)
                     {
                        printf("'%c' , ", ii);
                        kk++;
                     }
                     if (kk == 10)
                     {
                        kk = 0;
                        printf("\n                ");
                     }
                  }
               }
               printf("\n\n\n");
            }
         } while (!tietze_ok);

         do
         {
            printf("                String to substitute : ");
            P_readlnpaoc(stdin, hilf2, sizeof(field));
            cut_blanks(hilf2, &le2);
            wort2 = substr2(hilf2, 1, le2);
            tietze_ok = true;
            if (wort2.length <= 1)
            {
               tietze_ok = false;
               printf("\n--->>  This string is too short   !!!\n\n");
            }
            forlim = wort2.length;
            for (LINK->i = 1; LINK->i <= forlim; LINK->i++)
            {
               if (!P_inset(wort2.str[LINK->i - 1],
                            LINK->LINK->alphabet) && tietze_ok)
               {
                  tietze_ok = false;
                  printf(
                    "\n--->>  Illegal letter(s) in the string   !!!\n\n");
               }
            }

         } while (!tietze_ok);
         if (!*LINK->interrupted)
         {
            if (l_r)
               exec_tietze_transf(wort2, wort1, 1, LINK);
            else
               exec_tietze_transf(wort2, wort1, 2, LINK);
         }

         handle_tietze(wort1, wort2, tietze_handling,
                       LINK->LINK->function_g, ord_type,
                       syllable_table, *LINK->LINK->set_of_rules);

         /*neuen Buchstaben einfuegen*/
         P_addset(LINK->LINK->alphabet, *wort1.str);

         /*neue Regel einfuegen*/
         concat(LINK->LINK->set_of_rules, dummy, &letzte);
         if (letzte == g_last_element)
            insert_rear(wort2, wort1, &g_last_element, false, false,
                        -4, -4, 0, true);
         else
            insert_rear(wort2, wort1, &letzte, false, false, -4, -4,
                        0, true);

         make_rules(LINK->LINK->set_of_rules, ord_type, &number_rules,
                    1);
         if (go_99)
            return;
         printf("\n\n");
      }
      else
      {

         scan_new(ini, pos, length, 't', LINK);
      }
   }
   else
      scan_new(ini, pos, length, 't', LINK);

   /*von rechts nach links*/
}  /**SCAN_TIETZE_TRANSF**/









scan_take_rules(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : SCAN_END, SCAN_NEW                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_TAKE_RULES                                     /*/
   /*/ -----------                                                       /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
   if (LINK->LINK->ok)
   {
      if (*pos < length - 1)
      {
         (*pos)++;
         if (ini[*pos - 1] == 'a' && ini[*pos] == 'l')
         {
            (*pos)++;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (take_rules != 1)
               {
                  take_rules = 1;
                  aendere_status(24, 3, "al", 2);
               }
            }
            else
               print_error('t', LINK);
         }
         else if (ini[*pos - 1] == 'n' && ini[*pos] == 'o')
         {
            (*pos)++;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (take_rules != 2)
               {
                  take_rules = 2;
                  aendere_status(24, 3, "no", 2);
               }
            }
            else
               print_error('t', LINK);
         }
         else if (ini[*pos - 1] == 'o' && ini[*pos] == 'n')
         {
            (*pos)++;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (take_rules != 3)
               {
                  take_rules = 3;
                  aendere_status(24, 3, "on", 2);
               }
            }
            else
               print_error('t', LINK);
         }
         else
            scan_new(ini, pos, length, 't', LINK);
      }
      else
         scan_new(ini, pos, length, 't', LINK);
   }
   else
      scan_new(ini, pos, length, 't', LINK);
}









scan_norm_strat(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : reduce_strategy                                      /*/
   /*/              SCAN_END, SCAN_NEW                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_RED_STRAT scanned und interpretiert aus 'ini'  /*/
   /*/ -----------   ab der Position 'pos' die Reduktionsstrategie       /*/
   /*/               'reduce_strategy'.                                  /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
   if (LINK->LINK->ok)
   {
      if (*pos < length - 1)
      {
         (*pos)++;
         if (ini[*pos - 1] == 'a' && ini[*pos] == 'a')
         {
            (*pos)++;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (norm_strategy != 1)
               {
                  norm_strategy = 1;
                  aendere_status(15, 3, "aa", 2);
               }
            }
            else
               print_error('n', LINK);
         }
         else if (ini[*pos - 1] == 'o' && ini[*pos] == 'a')
         {
            (*pos)++;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (norm_strategy != 2)
               {
                  norm_strategy = 2;
                  aendere_status(15, 3, "oa", 2);
               }
            }
            else
               print_error('n', LINK);
         }
         else if (ini[*pos - 1] == 'o' && ini[*pos] == 'o')
         {
            (*pos)++;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (norm_strategy != 3)
               {
                  norm_strategy = 3;
                  aendere_status(15, 3, "oo", 2);
               }
            }
            else
               print_error('n', LINK);
         }
         else if (ini[*pos - 1] == 'a' && ini[*pos] == 'l')
         {
            (*pos)++;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (norm_strategy != 4)
               {
                  if (*LINK->interrupted)
                     status_changed = true;
                  norm_strategy = 4;
                  aendere_status(15, 3, "al", 2);
               }
            }
            else
               print_error('n', LINK);
         }
         else
            scan_new(ini, pos, length, 'n', LINK);
      }
      else
         scan_new(ini, pos, length, 'n', LINK);
   }
   else
      scan_new(ini, pos, length, 'n', LINK);
}







scan_red_strat(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{  /**SCAN_RED_STRAT**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : reduce_strategy                                      /*/
   /*/              SCAN_END, SCAN_NEW                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_RED_STRAT scanned und interpretiert aus 'ini'  /*/
   /*/ -----------   ab der Position 'pos' die Reduktionsstrategie       /*/
   /*/               'reduce_strategy'.                                  /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
   if (LINK->LINK->ok)
   {
      (*pos)++;
      if (*pos < length - 1)
      {
         if (ini[*pos - 1] == 'b' && ini[*pos] == 'f')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (reduce_strategy != 1)
               {
                  reduce_strategy = 1;
                  aendere_status(27, 3, "bf", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'r', LINK);
         }
         else if (ini[*pos - 1] == 's' && ini[*pos] == 'r')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (reduce_strategy != 2)
               {
                  reduce_strategy = 2;
                  aendere_status(27, 3, "sr", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'r', LINK);
         }
         else if (ini[*pos - 1] == 's' && ini[*pos] == 'm')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (reduce_strategy != 3)
               {
                  reduce_strategy = 3;
                  aendere_status(27, 3, "sm", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'r', LINK);
         }
         else if (ini[*pos - 1] == 'l' && ini[*pos] == 'm')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (reduce_strategy != 6)
               {
                  reduce_strategy = 6;
                  aendere_status(27, 3, "lm", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'r', LINK);
         }
         else if (ini[*pos - 1] == 'p' && ini[*pos] == 'a')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (reduce_strategy != 7)
               {
                  reduce_strategy = 7;
                  aendere_status(27, 3, "pa", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'r', LINK);
         }
         else if (ini[*pos - 1] == 'a' && ini[*pos] == 'l')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (reduce_strategy != 8)
               {
                  if (*LINK->interrupted)
                     status_changed = true;
                  reduce_strategy = 8;
                  aendere_status(27, 3, "al", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'r', LINK);
         }
         else if (ini[*pos - 1] == 's' && ini[*pos] == 's')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (reduce_strategy != 5)
               {
                  reduce_strategy = 5;
                  aendere_status(27, 3, "ss", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'r', LINK);
         }
         else
            scan_new(ini, pos, length, 'r', LINK);
      }
      else
         scan_new(ini, pos, length, 'r', LINK);
   }
   else
      scan_new(ini, pos, length, 'r', LINK);
}  /**SCAN_RED_STRAT**/




scan_pair_strat(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{  /**SCAN_PAIR_STRAT**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : pair_strategy                                        /*/
   /*/              SCAN_END, SCAN_NEW                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_PAIR_STRAT scanned und interpretiert aus 'ini' /*/
   /*/ -----------   ab der Position 'pos' die Startegie 'pair_strategy',/*/
   /*/               die die Reihenfolge der Bearbeitung der kritischen  /*/
   /*/               Paare bestimmt.                                     /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
   if (LINK->LINK->ok)
   {
      (*pos)++;
      if (*pos < length - 1)
      {
         if (ini[*pos - 1] == 'f' && ini[*pos] == 'c')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (pair_strategy != 1)
               {
                  pair_strategy = 1;
                  aendere_status(33, 3, "fc", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else if (ini[*pos - 1] == 's' && ini[*pos] == 'o')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (pair_strategy != 2)
               {
                  pair_strategy = 2;
                  aendere_status(33, 3, "so", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else
            scan_new(ini, pos, length, 'p', LINK);
      }
      else
         scan_new(ini, pos, length, 'p', LINK);
   }
   else
      scan_new(ini, pos, length, 'p', LINK);
}

print_fehler(crit1, crit2_)
   int crit1;
   char crit2_[256];
{  /**PRINT_FEHLER**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 3                   called_by : SCAN_PAIR_CRITERIA        /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. :                                                      /*/
   /*/                                                                   /*/
   /*/      -val. : crit1,crit2                                          /*/
   /*/                                                                   /*/
   /*/     -glob. :                                                      /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description :                                                     /*/
   /*/ -----------                                                       /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   char crit2[256];

   strcpy(crit2, crit2_);
   printf("--->>  It is not allowed to change the pair_criterion \n");
   printf("--->>  from ");
   switch (crit1)
   {

    case 1:
      printf("NO");
      break;

    case 2:
      printf("KA");
      break;

    case 3:
      printf("WI");
      break;

    case 4:
      printf("KU");
      break;

    case 5:
      printf("OP");
      break;

    case 6:
      printf("PO");
      break;

    case 7:
      printf("AL");
      break;
   }
   printf(" to %2s !!!\n", crit2);
}  /**PRINT_FEHLER**/






scan_pair_criteria(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{  /**SCAN_PAIR_CRITERIA**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : pair_strategy                                        /*/
   /*/              SCAN_END, SCAN_NEW                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_PAIR_CRITERIA scanned und interpretiert aus    /*/
   /*/ -----------   'ini' ab der Position 'pos' das Kriterium           /*/
   /*/               'pair_criteria', das die Elimination von kritischen /*/
   /*/               Paaren bestimmt.                                    /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;


   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
   if (LINK->LINK->ok)
   {
      (*pos)++;
      if (*pos < length - 1)
      {
         if (ini[*pos - 1] == 'n' && ini[*pos] == 'o')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (pair_criteria != 1)
               {
                  last_crit = pair_criteria;
                  pair_criteria = 1;
                  aendere_status(36, 3, "no", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else if (ini[*pos - 1] == 'k' && ini[*pos] == 'a')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (pair_criteria != 2)
               {
                  if (*LINK->interrupted && number_elim_pairs > 0
                      && (last_crit != 2 || pair_criteria != 1))
                     print_fehler(pair_criteria, "KA");
                  else
                  {
                     if (pair_criteria != 1)
                        last_crit = pair_criteria;
                     pair_criteria = 2;
                     aendere_status(36, 3, "ka", 2);
                  }
               }
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else if (ini[*pos - 1] == 'w' && ini[*pos] == 'i')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (pair_criteria != 3)
               {
                  if (*LINK->interrupted && number_elim_pairs > 0
                      && (last_crit != 3 && last_crit != 4
                          || pair_criteria != 1 && pair_criteria != 4))
                     print_fehler(pair_criteria, "WI");
                  else
                  {
                     if (pair_criteria != 1)
                        last_crit = pair_criteria;
                     pair_criteria = 3;
                     aendere_status(36, 3, "wi", 2);
                  }
               }
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else if (ini[*pos - 1] == 'k' && ini[*pos] == 'u')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (pair_criteria != 4)
               {
                  if (*LINK->interrupted && number_elim_pairs > 0
                      && (last_crit != 3 && last_crit != 4
                          || pair_criteria != 1 && pair_criteria != 3))
                     print_fehler(pair_criteria, "KU");
                  else
                  {
                     if (pair_criteria != 1)
                        last_crit = pair_criteria;
                     pair_criteria = 4;
                     aendere_status(36, 3, "ku", 2);
                  }
               }
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else if (ini[*pos - 1] == 'o' && ini[*pos] == 'p')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (pair_criteria != 5)
               {
                  if (*LINK->interrupted && number_elim_pairs > 0
                      && (last_crit != 5 || pair_criteria != 1))
                     print_fehler(pair_criteria, "OP");
                  else
                  {
                     if (pair_criteria != 1)
                        last_crit = pair_criteria;
                     pair_criteria = 5;
                     aendere_status(36, 3, "op", 2);
                  }
               }
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else if (ini[*pos - 1] == 'p' && ini[*pos] == 'o')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (pair_criteria != 6)
               {
                  if (*LINK->interrupted && number_elim_pairs > 0
                      && last_crit != 2 && pair_criteria != 2
                      && (last_crit != 6 || pair_criteria != 1))
                     print_fehler(pair_criteria, "PO");
                  else
                  {
                     if (pair_criteria != 1)
                        last_crit = pair_criteria;
                     pair_criteria = 6;
                     aendere_status(36, 3, "po", 2);
                  }
               }
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else if (ini[*pos - 1] == 'a' && ini[*pos] == 'l')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (pair_criteria != 7)
               {
                  pair_criteria = 7;
                  aendere_status(36, 3, "al", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else
            scan_new(ini, pos, length, 'p', LINK);
      }
      else
         scan_new(ini, pos, length, 'p', LINK);
   }
   else
      scan_new(ini, pos, length, 'p', LINK);
}  /** SCAN_PAIR_CRITERIA **/



scan_incomp_pairs(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{  /**SCAN_INCOMP_PAIRS**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : incomp_pairs                                         /*/
   /*/              SCAN_END, SCAN_NEW                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_INCOMP_PAIRS scanned und interpretiert aus     /*/
   /*/ -----------   'ini' ab der Position 'pos' den Param.              /*/
   /*/               'incomp_pairs', der die Vorgehensweise beim         /*/
   /*/               Auftreten von unvergleichbaren Paaren bestimmt.     /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
   if (LINK->LINK->ok)
   {
      (*pos)++;
      if (*pos < length - 1)
      {
         if (incomp_pairs == 3
             && (ini[*pos - 1] != 'p' || ini[*pos] != 'p')
             && postponing_set != NULL)
            printf("\n --->> Not allowed. Postponing-Set <> NIL !!!\n\n");
         else if (ini[*pos - 1] == 'p' && ini[*pos] == 'e')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (incomp_pairs != 1)
               {
                  incomp_pairs = 1;
                  aendere_status(39, 3, "pe", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'i', LINK);
         }
         else if (ini[*pos - 1] == 's' && ini[*pos] == 't')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (incomp_pairs != 2)
               {
                  incomp_pairs = 2;
                  aendere_status(39, 3, "st", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'i', LINK);
         }
         else if (ini[*pos - 1] == 'p' && ini[*pos] == 'p')
         {
            *pos += 2;
            scan_slash(ini, pos, length, &LINK->LINK->ok, LINK);
            if (LINK->LINK->ok)
            {
               if (incomp_pairs != 3)
               {
                  incomp_pairs = 3;
                  aendere_status(39, 3, "pp", 2);
               }
               if (ini[*pos - 1] == SLASH)
               {
                  if (*pos < length)
                  {
                     scan_number(ini, pos, length, &pp_intervall,
                                 &LINK->LINK->ok, LINK);
                     printf("neues pp-intervall: %12d\n",
                            pp_intervall);
                     if (!LINK->LINK->ok)
                        scan_new(ini, pos, length, 'i', LINK);
                  }
                  else
                     scan_new(ini, pos, length, 'i', LINK);
               }
            }
            else
               scan_new(ini, pos, length, 'i', LINK);
         }
         else if (ini[*pos - 1] == 'u' && ini[*pos] == 's')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (incomp_pairs != 4)
               {
                  incomp_pairs = 4;
                  aendere_status(39, 3, "us", 2);
               }
            }
            else
               scan_new(ini, pos, length, 'i', LINK);
         }
         else
            scan_new(ini, pos, length, 'i', LINK);
      }
      else
         scan_new(ini, pos, length, 'i', LINK);
   }
   else
      scan_new(ini, pos, length, 'i', LINK);


}  /**SCAN_INCOMP_PAIRS**/








scan_tietze_handling(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{  /**SCAN_TIETZE_HANDLING**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : pair_strategy                                        /*/
   /*/              SCAN_END, SCAN_NEW                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_TIETZE_HANDLING scanned und interpretiert aus  /*/
   /*/ -----------   'ini' ab der Position 'pos' den Param.              /*/
   /*/               'tietze_handling', der die Vorgehensweise bei der   /*/
   /*/               Tietze-Transformation bestimmt.                     /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
   if (LINK->LINK->ok)
   {
      (*pos)++;
      if (*pos < length - 1)
      {
         if (ini[*pos - 1] == 'a' && ini[*pos] == 'u')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (tietze_handling != 1)
               {
                  tietze_handling = 1;
                  aendere_status(42, 3, "au", 2);
               }
            }
            else
               scan_new(ini, pos, length, 't', LINK);
         }
         else if (ini[*pos - 1] == 'u' && ini[*pos] == 's')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (tietze_handling != 2)
               {
                  tietze_handling = 2;
                  aendere_status(42, 3, "us", 2);
               }
            }
            else
               scan_new(ini, pos, length, 't', LINK);
         }
         else
            scan_new(ini, pos, length, 't', LINK);
      }
      else
         scan_new(ini, pos, length, 't', LINK);
   }
   else
      scan_new(ini, pos, length, 't', LINK);
}  /**SCAN_TIETZE_HANDLING**/







scan_hypo_strat(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{  /**SCAN_HYPO_STRAT**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. :                                                      /*/
   /*/              SCAN_END, SCAN_NEW                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_HYPO_STRAT  scanned und interpretiert aus      /*/
   /*/ -----------   'ini' ab der Position 'pos' den Param.              /*/
   /*/               'hypothesis_gen', der die Vorgehensweise bei der    /*/
   /*/               Hypothesen-Generierung bestimmt.                    /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
   if (LINK->LINK->ok)
   {
      (*pos)++;
      if (*pos < length - 1)
      {
         if (ini[*pos - 1] == 'l' && ini[*pos] == 'i')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (hypothesis_gen != 1)
               {
                  hypothesis_gen = 1;
                  /*aendere_status(42,3,'au',2);*/
               }
            }
            else
               scan_new(ini, pos, length, 't', LINK);
         }
         else if (ini[*pos - 1] == 'p' && ini[*pos] == 'o')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               if (hypothesis_gen != 2)
               {
                  hypothesis_gen = 2;
                  /*aendere_status(42,3,'us',2);*/
               }
            }
            else
               scan_new(ini, pos, length, 'h', LINK);
         }
         else
            scan_new(ini, pos, length, 'h', LINK);
      }
      else
         scan_new(ini, pos, length, 'h', LINK);
   }
   else
      scan_new(ini, pos, length, 'h', LINK);
}  /**SCAN_HYPO_STRAT**/




scan_generate_hypo(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{  /**SCAN_GENERATE_HYPO**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. :                                                      /*/
   /*/              SCAN_END, SCAN_NEW                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_GENERATE_HYPO  scanned und interpretiert aus   /*/
   /*/ -----------   'ini' ab der Position 'pos' die Spezif. des Bereichs/*/
   /*/               fi/2,3,4 , fuer den eine Hypothese generiert werden /*/
   /*/               soll.                                               /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;
   integer nr;
   integer erste_zahl;
   number_list *numbers, *dummy;
   char b;
   long set[3];
   long set1[3];
   long longdummy=0;
   dummy = NULL;
   memcpy(ini, ini_, sizeof(field));
   P_addset(P_expset(set1, longdummy), '.');
   P_addset(set1, ';');
   scan_optional_char(ini, pos, length,
                      P_addset(P_expset(set, longdummy), ':'),
                      P_addset(set1, SLASH), &b, LINK);
   if (b == ':')
   {   /*gh:fi[/i,j[/all]]*/
      (*pos)++;
      if (*pos < length - 1)
      {
         if (ini[*pos - 1] == 'f')
         {
            nr = 0;
            scan_number(ini, pos, length, &nr, &LINK->LINK->ok, LINK);
            if (LINK->LINK->ok)
            {
               if (ini[*pos - 1] == SLASH)
               {   /*gh:fi/i,j/all oder gh:fi/all*/
                  if (ini[*pos] == 'a')
                  {   /*gh:fi/all*/
                     scan_end(ini, pos, length, &LINK->LINK->ok,
                              false, LINK);
                     generate_hypothesis(nr, dummy, true);
                  }
                  else
                  {
                     numbers = NULL;
                     scan_all_numbers(ini, pos, length, &numbers,
                                      &erste_zahl, &LINK->LINK->ok,
                                      LINK);
                     if (LINK->LINK->ok)
                     {
                        if (ini[*pos - 1] == SLASH)
                        {   /*gh:fi/i,j/all*/
                           if (ini[*pos] == 'a')
                           {   /*gh:fi/i,j/all*/
                              scan_end(ini, pos, length,
                                       &LINK->LINK->ok, false, LINK);
                              generate_hypothesis(nr, numbers, true);
                           }
                           else
                              scan_new(ini, pos, length, 'g', LINK);
                        }
                        else
                           generate_hypothesis(nr, numbers, false);
                     }
                     else
                        scan_new(ini, pos, length, 'g', LINK);
                  }
               }
               else  /*gh:fi*/
                  generate_hypothesis(nr, dummy, false);
            }
            else
               scan_new(ini, pos, length, 'g', LINK);
         }
         else
            scan_new(ini, pos, length, 'g', LINK);
      }
      else
         scan_new(ini, pos, length, 'g', LINK);
   }
   else if (b == SLASH)
   {
      nr = 1;
      if (ini[*pos] == 'a')
      {   /*gh:fi/all*/
         scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
         generate_hypothesis(nr, dummy, true);
      }
      else
      {
         numbers = NULL;
         scan_all_numbers(ini, pos, length, &numbers, &erste_zahl,
                          &LINK->LINK->ok, LINK);
         if (LINK->LINK->ok)
         {
            if (ini[*pos - 1] == SLASH)
            {   /*gh:fi/i,j/all*/
               if (ini[*pos] == 'a')
               {   /*gh:fi/i,j/all*/
                  scan_end(ini, pos, length, &LINK->LINK->ok, false,
                           LINK);
                  generate_hypothesis(nr, numbers, true);
               }
               else
                  scan_new(ini, pos, length, 'g', LINK);
            }
            else
               generate_hypothesis(nr, numbers, false);
         }
         else
            scan_new(ini, pos, length, 'g', LINK);
      }
   }
   else
   {
      nr = 1;
      numbers = NULL;
      generate_hypothesis(nr, numbers, false);
   }

   /*gh[/i,j][/all]*/
   /*gh*/
}  /**SCAN_GEN_HYPO**/




scan_check_hypo(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{  /**SCAN_CHECK_HYPO**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. :                                                      /*/
   /*/              SCAN_END, SCAN_NEW                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_CHECK_HYPO  scanned und interpretiert aus      /*/
   /*/ -----------   'ini' ab der Position 'pos' die Spezif. von Regeln, /*/
   /*/               fuer die die Hypothese getestet werden soll.        /*/
   /*/               Fehlt die Angabe von Regeln, werden alle neuen      /*/
   /*/               Regeln getestet, sonst nur die angegebenen neuen.   /*/
   /*/               Die Nummern sind relativ und die Beziehung          /*/
   /*/               Nummer<-->Regeln kann durch sh:ru/nr in Erfahrung   /*/
   /*/               gebracht werden.                                    /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;
   integer erste_zahl;
   number_list *numbers, *dummy;
   char b;
   boolean ok;
   long set[3];
   long set1[3];
   long longdummy=0;
   dummy = NULL;
   memcpy(ini, ini_, sizeof(field));
   P_addset(P_expset(set1, longdummy), '.');
   scan_optional_char(ini, pos, length,
                      P_addset(P_expset(set, longdummy), ':'),
                      P_addset(set1, ';'), &b, LINK);
   if (b == ':')
   {
      numbers = NULL;
      scan_all_numbers(ini, pos, length, &numbers, &erste_zahl, &ok,
                       LINK);
      if (ok)
         check_hypothesis(rules_new, numbers);
      else
         scan_new(ini, pos, length, 'c', LINK);
   }
   else
      check_hypothesis(rules_new, dummy);
}  /**SCAN_CHECK_HYPO**/



scan_take_example(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{  /**SCAN_CHECK_TAKE_EXAMPLE**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. :                                                      /*/
   /*/              SCAN_END, SCAN_NEW                                   /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_TAKE_EXAMPLE scanned und interpretiert aus     /*/
   /*/ -----------   'ini' ab der Position 'pos' die Spezif. von Faktor- /*/
   /*/               isierungen, die als Beispiele fuer die aktuelle     /*/
   /*/               Hypothese mit aufgenommen werden sollen.            /*/
   /*/               Fehlt die Angabe von Faktor., werden alle Faktor.,  /*/
   /*/               werden all diejenigen, die beim Aufruf von 'ch'     /*/
   /*/               als auf die Form und die Hypothese passend gekenn-  /*/
   /*/               zeichnet wurden. Sonst wird aus denjenigen, auf die /*/
   /*/               Form und/oder Hypothese passt, ausgewaehlt.         /*/
   /*/               Die Nummern sind relativ und die Beziehung          /*/
   /*/               Nummer<-->Regeln kann durch ch[:i,j,..] in Erfahrung/*/
   /*/               gebracht werden.                                    /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   field ini;
   integer erste_zahl;
   number_list *numbers, *dummy;
   char b;
   boolean ok;
   long set[3];
   long set1[3];
   long longdummy=0;
   dummy = NULL;
   memcpy(ini, ini_, sizeof(field));
   P_addset(P_expset(set1, longdummy), '.');
   scan_optional_char(ini, pos, length,
                      P_addset(P_expset(set, longdummy), ':'),
                      P_addset(set1, ';'), &b, LINK);
   if (b == ':')
   {
      numbers = NULL;
      scan_all_numbers(ini, pos, length, &numbers, &erste_zahl, &ok,
                       LINK);
      if (ok)
         take_example(numbers);
      else
         scan_new(ini, pos, length, 't', LINK);
   }
   else
      take_example(dummy);
}  /**SCAN_TAKE_EXAMPLE**/



get_rules_only(rules, neue_nr, LINK)
   regelmenge **rules;
   boolean neue_nr;
   struct LOC_scan *LINK;
{  /**GET_RULES_ONLY**/
   field ini;
   range pos;
   integer number;
   range length;
   char str1[256];


   if (infile != NULL)
   {
      sprintf(str1, "%s", LINK->file_found);
      infile = freopen(str1, "r+", infile);
   }
   else
   {
      sprintf(str1, "%s", LINK->file_found);
      infile = fopen(str1, "r+");
   }
   if (infile == NULL)
   {
      sprintf(str1, "%s", LINK->file_found);
      infile = fopen(str1, "w+");
   }
   if (infile == NULL)
      errstatus = _EscIO(FileNotFound);
   rewind(infile);
   if (!P_eof(infile))
   {
      P_readlnpaoc(infile, ini, sizeof(field));
      standardize_input(ini, &length, LINK->LINK);
      if (length >= 5)
      {
         if (*ini == 'n' && ini[1] == 'r')
         {
            pos = 3;
            scan_end(ini, &pos, length, &LINK->LINK->ok, false, LINK);
            if (LINK->LINK->ok)
            {
               number = 0;
               scan_number(ini, &pos, length, &number,
                           &LINK->LINK->ok, LINK);
               if (LINK->LINK->ok)
                  get_rules(rules, LINK->LINK->alphabet, number,
                            false, false, neue_nr, LINK->LINK);
               else
                  print_error('n', LINK);
            }
            else
               print_error('n', LINK);
         }
         else
            print_error('n', LINK);
      }
      else
         print_error('n', LINK);
   }
   else
      print_error('n', LINK);
   if (infile != NULL)
      fclose(infile);
   infile = NULL;
}  /*GET_RULES_ONLY**/









scan_new_rules(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{
   field ini;
   integer number_rules;

   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
   if (LINK->LINK->ok)
   {
      new_rules = 0;
      scan_number(ini, pos, length, &new_rules, &LINK->LINK->ok, LINK);
      if (LINK->LINK->ok)
      {
         if (ini[*pos - 1] != SLASH)
         {
            if (*LINK->interrupted)
               status_changed = true;
            if (new_rules > 0)
            {
               postponing_set = NULL;
               undo_list = NULL;
               all_rules = NULL;
               all_rules_last = NULL;
               abs_rule_nr = 0;
               get_rules(LINK->LINK->set_of_rules,
                         LINK->LINK->alphabet, new_rules,
                         *LINK->terminal, false, true, LINK->LINK);
               make_rules(LINK->LINK->set_of_rules, ord_type,
                          &number_rules, 1);
               if (go_99)
                  return;
               if (!*LINK->interrupted)
               {
                  for (LINK->i = 1; LINK->i <= 4; LINK->i++)
                     completed_system[LINK->i - 1] = NULL;
               }
            }
         }
         else
         {
            (*pos)++;
            if (*pos < length)
            {
               if (ini[*pos - 1] == 'r' && ini[*pos] == 't')
               {
                  scan_end(ini, pos, length, &LINK->LINK->ok, true,
                           LINK);
                  if (LINK->LINK->ok)
                  {
                     get_rules(&rules_to_reduce, LINK->LINK->alphabet,
                               new_rules, *LINK->terminal, false,
                               false, LINK->LINK);
                     make_rules(&rules_to_reduce, ord_type,
                                &number_rules, 1);
                  }
                  else
                     scan_new(ini, pos, length, 'n', LINK);
               }
               else if (ini[*pos - 1] == 'c' && ini[*pos] == 'r')
               {
                  scan_end(ini, pos, length, &LINK->LINK->ok, true,
                           LINK);
                  if (LINK->LINK->ok)
                  {
                     if (*LINK->interrupted)
                        status_changed = true;
                     if (new_rules > 0)
                     {
                        postponing_set = NULL;
                        undo_list = NULL;
                        all_rules = NULL;
                        all_rules_last = NULL;
                        abs_rule_nr = 0;
                        get_rules(LINK->LINK->set_of_rules,
                                  LINK->LINK->alphabet, new_rules,
                                  *LINK->terminal, false, true,
                                  LINK->LINK);
                        make_rules(LINK->LINK->set_of_rules, ord_type,
                                   &number_rules, 1);
                        if (go_99)
                           return;

                        if (!*LINK->interrupted)
                        {
                           for (LINK->i = 1; LINK->i <= 4; LINK->i++)
                              completed_system[LINK->i - 1] = NULL;
                        }
                     }
                  }
                  else
                     scan_new(ini, pos, length, 'n', LINK);
               }
               else
                  scan_new(ini, pos, length, 'n', LINK);
            }
            else
               scan_new(ini, pos, length, 'n', LINK);
         }
      }
      else
         scan_new(ini, pos, length, 'n', LINK);
   }
   else
      scan_new(ini, pos, length, 'n', LINK);


}







scan_add_rules(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{
   field ini;
   integer number_rules;

   memcpy(ini, ini_, sizeof(field));
   scan_end(ini, pos, length, &LINK->LINK->ok, false, LINK);
   if (LINK->LINK->ok)
   {
      new_rules = 0;
      scan_number(ini, pos, length, &new_rules, &LINK->LINK->ok, LINK);
      if (LINK->LINK->ok)
      {
         if (ini[*pos - 1] != SLASH)
         {
            if (new_rules > 0)
            {
               add_rules = NULL;
               get_rules(&add_rules, LINK->LINK->alphabet, new_rules,
                         *LINK->terminal, true, true, LINK->LINK);
               make_rules(&add_rules, ord_type, &LINK->dummy_number,
                          1);
               if (go_99)
                  return;
               if (!*LINK->interrupted)
               {
                  for (LINK->i = 1; LINK->i <= 4; LINK->i++)
                     completed_system[LINK->i - 1] = NULL;
                  if (*LINK->LINK->set_of_rules == NULL)
                     *LINK->LINK->set_of_rules = add_rules;
                  else
                     concat(LINK->LINK->set_of_rules, add_rules,
                            &dummy);
                  make_rules(LINK->LINK->set_of_rules, ord_type,
                             &number_rules, 1);
               }
               else
               {
                  if (add_rules != NULL)
                     insert_x_x = true;
                  rules_changed = true;
               }
            }
            else
               scan_new(ini, pos, length, 'i', LINK);
         }
         else
         {
            (*pos)++;
            if (*pos < length)
            {
               if (ini[*pos - 1] == 'r' && ini[*pos] == 't')
               {
                  scan_end(ini, pos, length, &LINK->LINK->ok, true,
                           LINK);
                  if (LINK->LINK->ok)
                  {
                     if (!*LINK->interrupted && new_rules > 0)
                     {
                        add_rules = NULL;
                        get_rules(&add_rules, LINK->LINK->alphabet,
                                  new_rules, *LINK->terminal, true,
                                  true, LINK->LINK);
                        make_rules(&add_rules, ord_type,
                                   &LINK->dummy_number, 1);
                        if (go_99)
                           return;
                        concat(&rules_to_reduce, add_rules, &dummy);
                        make_rules(&rules_to_reduce, ord_type,
                                   &number_rules, 1);
                     }
                  }
                  else
                     scan_new(ini, pos, length, 'i', LINK);
               }
               else if (ini[*pos - 1] == 'c' && ini[*pos] == 'r')
               {
                  scan_end(ini, pos, length, &LINK->LINK->ok, true,
                           LINK);
                  if (LINK->LINK->ok)
                  {
                     if (new_rules > 0)
                     {
                        add_rules = NULL;
                        get_rules(&add_rules, LINK->LINK->alphabet,
                                  new_rules, *LINK->terminal, true,
                                  true, LINK->LINK);
                        make_rules(&add_rules, ord_type,
                                   &LINK->dummy_number, 1);
                        if (go_99)
                           return;
                        if (!*LINK->interrupted)
                        {
                           for (LINK->i = 1; LINK->i <= 4; LINK->i++)
                              completed_system[LINK->i - 1] = NULL;
                           if (*LINK->LINK->set_of_rules == NULL)
                              *LINK->LINK->set_of_rules = add_rules;
                           else
                              concat(LINK->LINK->set_of_rules,
                                     add_rules, &dummy);
                           make_rules(LINK->LINK->set_of_rules,
                                      ord_type, &number_rules, 1);
                        }
                        else
                        {
                           if (add_rules != NULL)
                              insert_x_x = true;
                           rules_changed = true;
                        }
                     }
                  }
                  else
                     scan_new(ini, pos, length, 'i', LINK);
               }
               else
                  scan_new(ini, pos, length, 'i', LINK);
            }
            else
               scan_new(ini, pos, length, 'i', LINK);
         }
      }
      else
         scan_new(ini, pos, length, 'i', LINK);
   }
   else
      scan_new(ini, pos, length, 'i', LINK);
}




char *scan_fname(result, ini_, pos, length, flag, LINK)
   f_n_type result;
   field ini_;
   range *pos;
   range length;
   boolean flag;
   struct LOC_scan *LINK;
{
   field ini;
   range pos1;
   boolean slash_found;

   memcpy(ini, ini_, sizeof(field));
   pos1 = *pos;
   if (ini[*pos] == '"')
   {
      *pos += 2;
      while (ini[*pos - 1] != '"' && *pos <= length)
         (*pos)++;
      if (ini[*pos - 1] == '"')
         return (substr4(result, ini, pos1 + 2, *pos - pos1 - 2));
      else
         return (substr4(result, ini, pos1 + 2, *pos - pos1 - 3));
   }
   else if (flag)
   {
      scan_slash_only(ini, pos, length, &slash_found, LINK);
      if (slash_found)
         return (substr4(result, ini, pos1 + 1, *pos - pos1 - 1));
      else
         return (substr4(result, ini, pos1 + 1, length - pos1 - 1));
   }
   else
      return (substr4(result, ini, *pos + 1, length - *pos - 1));
}




scan_save(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{
   field ini;
   boolean slash_found;
   range pos1;
   range pos2;
   char str3[256];
   char *chardummy;

   chardummy = NULL;
   memcpy(ini, ini_, sizeof(field));
   pos1 = *pos;
   scan_fname(f_name, ini, pos, length, true, LINK);
   scan_slash_only(ini, pos, length, &slash_found, LINK);
   if (slash_found)
   {
      if (*pos <= length - 2)
      {
         pos2 = *pos + 2;
         if (ini[*pos] == 'c' && ini[*pos + 1] == 'r')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               /*f_name:=SUBSTR4(ini,pos1+1,pos-pos1-1);*/
               *pos = length;
               LINK->context = 0;
               LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
               if (LINK->retcode == 98962)
                  put_rules_only(*LINK->LINK->set_of_rules, LINK);
               else if (LINK->retcode & 1)
               {
                  printf("\n\007--->>  ERROR: ");
                  printf("file %-1s", LINK->file_found);
                  printf("     does already exist\n\n");
               }
               else
               {
                  printf("\n\007--->>  ERROR: ");
                  printf("incorrect filename\n\n");
               }
            }
            else
               scan_new(ini, pos, length, 's', LINK);
         }
         else if (ini[*pos] == 'g' && ini[*pos + 1] == 'r')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               /*f_name:=SUBSTR4(ini,pos1+1,pos-pos1-1);*/
               *pos = length;
               LINK->context = 0;
               LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
               if (LINK->retcode == 98962)
                  put_rules_only(generated_system, LINK);
               else if (LINK->retcode & 1)
               {
                  printf("\n\007--->>  ERROR: ");
                  printf("file %-1s", LINK->file_found);
                  printf("     does already exist\n\n");
               }
               else
               {
                  printf("\n\007--->>  ERROR: ");
                  printf("incorrect filename\n\n");
               }
            }
            else
               scan_new(ini, pos, length, 's', LINK);
         }
         else if (ini[*pos] == 'a' && ini[*pos + 1] == 'l')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               /*f_name:=SUBSTR4(ini,pos1+1,pos-pos1-1);*/
               *pos = length;
               LINK->context = 0;
               LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
               if (LINK->retcode == 98962)
                  put_file(LINK);
               else if (LINK->retcode & 1)
               {
                  printf("\n\007--->>  ERROR: ");
                  printf("file %-1s", LINK->file_found);
                  printf("     does already exist\n\n");
               }
               else
               {
                  printf("\n\007--->>  ERROR: ");
                  printf("incorrect filename\n\n");
               }
            }
            else
               scan_new(ini, pos, length, 's', LINK);
         }
         else if (ini[*pos] == 'r' && ini[*pos + 1] == 'r')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               /*f_name:=SUBSTR4(ini,pos1+1,pos-pos1-1);*/
               *pos = length;
               LINK->context = 0;
               LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
               if (LINK->retcode == 98962)
                  put_rules_only(reduced_rules, LINK);
               else if (LINK->retcode & 1)
               {
                  printf("\n\007--->>  ERROR: ");
                  printf("file %-1s", LINK->file_found);
                  printf("     does already exist\n\n");
               }
               else
               {
                  printf("\n\007--->>  ERROR: ");
                  printf("incorrect filename\n\n");
               }
            }
            else
               scan_new(ini, pos, length, 's', LINK);
         }
         else if (ini[*pos] == 'r' && ini[*pos + 1] == 't')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               /*f_name:=SUBSTR4(ini,pos1+1,pos-pos1-1);*/
               *pos = length;
               LINK->context = 0;
               LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
               if (LINK->retcode == 98962)
                  put_rules_only(rules_to_reduce, LINK);
               else if (LINK->retcode & 1)
               {
                  printf("\n\007--->>  ERROR: ");
                  printf("file %-1s", LINK->file_found);
                  printf("     does already exist\n\n");
               }
               else
               {
                  printf("\n\007--->>  ERROR: ");
                  printf("incorrect filename\n\n");
               }
            }
         }
         else if (!*LINK->interrupted)
         {
            if (ini[*pos] == 'p' && ini[*pos + 1] == 'r')
            {
               scan_end(ini, &pos2, length, &LINK->LINK->ok, true,
                        LINK);
               if (LINK->LINK->ok)
               {
                  /*f_name:=SUBSTR4(ini,pos1+1,pos-pos1-1);*/
                  *pos = length;
                  LINK->context = 0;
                  LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
                  if (LINK->retcode == 98962)
                  {
                     if (temp_protocol != NULL)
                     {
                        sprintf(str3, "%s", temp_protocol_file);
                        temp_protocol = freopen(str3, "r+",
                                                temp_protocol);
                     }
                     else
                     {
                        sprintf(str3, "%s", temp_protocol_file);
                        temp_protocol = fopen(str3, "r+");
                     }
                     if (temp_protocol == NULL)
                     {
                        sprintf(str3, "%s", temp_protocol_file);
                        temp_protocol = fopen(str3, "w+");
                     }
                     if (temp_protocol == NULL)
                        errstatus = _EscIO(FileNotFound);
                     temp_prot_open = true;
                     if (outfile != NULL)
                     {
                        sprintf(str3, "%s", LINK->file_found);
                        outfile = freopen(str3, "r+", outfile);
                     }
                     else
                     {
                        sprintf(str3, "%s", LINK->file_found);
                        outfile = fopen(str3, "r+");
                     }
                     if (outfile == NULL)
                     {
                        sprintf(str3, "%s", LINK->file_found);
                        outfile = fopen(str3, "w+");
                     }
                     if (outfile == NULL)
                        errstatus = _EscIO(FileNotFound);
                     if (outfile != NULL)
                        rewind(outfile);
                     else
                        outfile = fopen(tmpnam(chardummy), "w+");
                     if (outfile == NULL)
                        errstatus = _EscIO(FileNotFound);
                     copy_file(outfile, temp_protocol);
                     if (temp_protocol != NULL)
                        fclose(temp_protocol);
                     temp_protocol = NULL;
                     temp_prot_open = false;
                     if (outfile != NULL)
                        fclose(outfile);
                     outfile = NULL;
                     printf("--->>  SAVED on file :   ");
                     printf("       %s\n\n", LINK->file_found);
                  }
                  else if (LINK->retcode & 1)
                  {
                     printf("\n\007--->>  ERROR: ");
                     printf("file %-1s", LINK->file_found);
                     printf("     does already exist\n\n");
                  }
                  else
                  {
                     printf("\n\007--->>  ERROR: ");
                     printf("incorrect filename\n\n");
                  }
               }
               else
                  scan_new(ini, pos, length, 's', LINK);
            }
            else if (ini[*pos] == 's' && ini[*pos + 1] == 't')
            {
               scan_end(ini, &pos2, length, &LINK->LINK->ok, true,
                        LINK);
               if (LINK->LINK->ok)
               {
                  /*f_name:=SUBSTR4(ini,pos1+1,pos-pos1-1);*/
                  *pos = length;
                  LINK->context = 0;
                  LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
                  if (LINK->retcode == 98962)
                  {
                     if (temp_statistic != NULL)
                     {
                        sprintf(str3, "%s", temp_statistic_file);
                        temp_statistic = freopen(str3, "r+",
                                                 temp_statistic);
                     }
                     else
                     {
                        sprintf(str3, "%s", temp_statistic_file);
                        temp_statistic = fopen(str3, "r+");
                     }
                     if (temp_statistic == NULL)
                     {
                        sprintf(str3, "%s", temp_statistic_file);
                        temp_statistic = fopen(str3, "w+");
                     }
                     if (temp_statistic == NULL)
                        errstatus = _EscIO(FileNotFound);
                     temp_stat_open = true;
                     if (outfile != NULL)
                     {
                        sprintf(str3, "%s", LINK->file_found);
                        outfile = freopen(str3, "r+", outfile);
                     }
                     else
                     {
                        sprintf(str3, "%s", LINK->file_found);
                        outfile = fopen(str3, "r+");
                     }
                     if (outfile == NULL)
                     {
                        sprintf(str3, "%s", LINK->file_found);
                        outfile = fopen(str3, "w+");
                     }
                     if (outfile == NULL)
                        errstatus = _EscIO(FileNotFound);
                     if (outfile != NULL)
                        rewind(outfile);
                     else
                        outfile = fopen(tmpnam(chardummy), "w+");
                     if (outfile == NULL)
                        errstatus = _EscIO(FileNotFound);
                     copy_file(outfile, temp_statistic);
                     if (temp_statistic != NULL)
                        fclose(temp_statistic);
                     temp_statistic = NULL;
                     temp_stat_open = false;
                     if (outfile != NULL)
                        fclose(outfile);
                     outfile = NULL;
                     printf("--->>  SAVED on file :   ");
                     printf("       %s\n\n", LINK->file_found);
                  }
                  else if (LINK->retcode & 1)
                  {
                     printf("\n\007--->>  ERROR: ");
                     printf("file %-1s", LINK->file_found);
                     printf("     does already exist\n\n");
                  }
                  else
                  {
                     printf("\n\007--->>  ERROR: ");
                     printf("incorrect filename\n\n");
                  }

               }
               else
                  scan_new(ini, pos, length, 's', LINK);
            }
            else
               scan_new(ini, pos, length, 's', LINK);
         }
         else
            scan_new(ini, pos, length, 's', LINK);
      }
      else
         print_error('s', LINK);
   }
   else
   {
      /*f_name:=SUBSTR4(ini,pos1+1,length-pos1-1);*/
      *pos = length;
      LINK->context = 0;
      LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
      if (LINK->retcode == 98962)
         put_file(LINK);
      else if (LINK->retcode & 1)
      {
         printf("\n\007--->>  ERROR: ");
         printf("file %-1s", LINK->file_found);
         printf("     does already exist\n\n");
      }
      else
      {
         printf("\n\007--->>  ERROR: ");
         printf("incorrect filename\n\n");
      }

   }
}





scan_read(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{
   field ini;
   boolean slash_found;
   range pos1;
   range pos2;

   memcpy(ini, ini_, sizeof(field));
   pos1 = *pos;
   scan_fname(f_name, ini, pos, length, true, LINK);
   scan_slash_only(ini, pos, length, &slash_found, LINK);
   if (slash_found)
   {
      if (*pos <= length - 2)
      {
         pos2 = *pos + 3;
         if (ini[*pos] == 'c' && ini[*pos + 1] == 'r')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               /*f_name:=SUBSTR4(ini,pos1+1,pos-pos1-1);*/
               *pos = length;
               LINK->context = 0;
               LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
               if (LINK->retcode & 1)
                  get_rules_only(LINK->LINK->set_of_rules, true, LINK);
               else if (LINK->retcode == 98962)
               {
                  printf("\007--->>  ERROR: ");
                  printf("file %-1s", LINK->file_found);
                  printf("     does not exist\n\n");
               }
               else
               {
                  printf("\007--->>  ERROR: ");
                  printf("incorrect filename\n\n");
               }
            }
            else
               scan_new(ini, pos, length, 'r', LINK);
         }
         else if (ini[*pos] == 'r' && ini[*pos + 1] == 't')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               /*f_name:=SUBSTR4(ini,pos1+1,pos-pos1-1);*/
               *pos = length;
               LINK->context = 0;
               LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
               if (LINK->retcode & 1)
                  get_rules_only(&rules_to_reduce, false, LINK);
               else if (LINK->retcode == 98962)
               {
                  printf("\007--->>  ERROR: ");
                  printf("file %-1s", LINK->file_found);
                  printf("     does not exist\n\n");
               }
               else
               {
                  printf("\007--->>  ERROR: ");
                  printf("incorrect filename\n\n");
               }
            }
            else
               scan_new(ini, pos, length, 'r', LINK);
         }
         else if (ini[*pos] == 'a' && ini[*pos + 1] == 'l')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               /*f_name:=SUBSTR4(ini,pos1+1,pos-pos1-1);*/
               *pos = length;
               LINK->context = 0;
               LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
               if (LINK->retcode & 1)
               {
                  *LINK->terminal = false;
                  get_file(LINK->ready, LINK->exit, LINK->terminal,
                           LINK->interrupted, LINK);
               }
               else if (LINK->retcode == 98962)
               {
                  printf("\007--->>  ERROR: ");
                  printf("file %-1s", LINK->file_found);
                  printf("     does not exist\n\n");
               }
               else
               {
                  printf("\007--->>  ERROR: ");
                  printf("incorrect filename\n\n");
               }
            }
            else
               scan_new(ini, pos, length, 'r', LINK);
         }
         else
            scan_new(ini, pos, length, 'r', LINK);
      }
      else
         scan_new(ini, pos, length, 'r', LINK);
   }
   else
   {
      /*f_name:=SUBSTR4(ini,pos1+1,length-pos1-1);*/
      LINK->context = 0;
      LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
      *pos = length + 1;
      if (LINK->retcode & 1)
      {
         *LINK->terminal = false;
         get_file(LINK->ready, LINK->exit, LINK->terminal,
                  LINK->interrupted, LINK);
      }
      else if (LINK->retcode == 98962)
      {
         printf("\007--->>  ERROR: ");
         printf("file %-1s", LINK->file_found);
         printf("     does not exist\n\n");
      }
      else
      {
         printf("\007--->>  ERROR: ");
         printf("incorrect filename\n\n");
      }
   }
}


lese_kommentar(f_name_, am_ende, LINK)
   f_n_type f_name_;
   boolean am_ende;
   struct LOC_scan *LINK;
{
   f_n_type f_name;
   FILE *f;
   boolean fertig;
   integer d;
   integer last_pos;
   integer status;
   integer j;
   zkette zeile;
   char *chardummy;

   chardummy = NULL;
   memcpy(f_name, f_name_, sizeof(f_n_type));
   f = NULL;
   printf("\n\n");
   
   printf("             *   COMMENT !!!  *\n");
   
   printf("\n\n                Please enter comments that should  \n");
   printf("                be added to file: %s\n", f_name);
   printf("                (last char : #)\n");

   d = 0;
   if (f != NULL)
      f = freopen("comm123.temp", "r+", f);
   else
      f = fopen("comm123.temp", "r+");
   if (f == NULL)
      f = fopen("comm123.temp", "w+");
   if (f == NULL)
      status = _EscIO(FileNotFound);
   if (status == 0)
      d = 1;
   else
   {
      if (f != NULL)
         f = freopen("comm1234567.temp123", "r+", f);
      else
         f = fopen("comm1234567.temp123", "r+");
      if (f == NULL)
         f = fopen("comm1234567.temp123", "w+");
      if (f == NULL)
         status = _EscIO(FileNotFound);
      if (status == 0)
         d = 2;
      else
         printf("there are problems in kommando.pas:lese_kommentar!!!\n");
   }
   if (d > 0)
   {
      if (f != NULL)
         rewind(f);
      else
         f = fopen(tmpnam(chardummy), "w+");
      if (f == NULL)
         status = _EscIO(FileNotFound);
      fertig = false;
      do
      {
         P_readlnpaoc(stdin, zeile, sizeof(zkette));
         last_pos = MAXLENG;
         while (zeile[last_pos - 1] == ' ')
            last_pos--;
         if (zeile[last_pos - 1] == '#')
         {
            fertig = true;
            zeile[last_pos - 1] = ' ';
         }
         fprintf(f, "#   ");
         fprintf(f, "%.*s\n", MAXLENG, zeile);
      } while (!fertig);
      if (f != NULL)
         fclose(f);
      f = NULL;

      if (am_ende)
      {
         /*auf die jeweils 63 blanks kommt der Dateiname f_name*/
         if (d == 1)
         {
            memcpy(zeile,
              "cat comm123.temp >>                                                                  ; dlf comm123.temp                                                                                                                                                        ",
              sizeof(zkette));
            for (j = 1; j <= 63; j++)
               zeile[j + 20] = f_name[j - 1];
            system(zeile);
         }
         else
         {
            memcpy(zeile,
              "cat comm1234567.temp123 >>                                                                  ; dlf comm1234567.temp123                                                                                                                                          ",
              sizeof(zkette));
            for (j = 1; j <= 63; j++)
               zeile[j + 26] = f_name[j - 1];
            system(zeile);
         }
      }
      else if (d == 1)
      {
         memcpy(zeile,
           "cat                                                                  >> comm123.temp                                                                                                                                                                           ",
           sizeof(zkette));
         for (j = 1; j <= 63; j++)
            zeile[j + 3] = f_name[j - 1];
         system(zeile);
         memcpy(zeile,
           "dlf                                                                                                                                                                                                                                                            ",
           sizeof(zkette));
         for (j = 1; j <= 63; j++)
            zeile[j + 3] = f_name[j - 1];
         system(zeile);
         memcpy(zeile,
           "mv comm123.temp                                                                                                                                                                                                                                                ",
           sizeof(zkette));
         for (j = 1; j <= 63; j++)
            zeile[j + 16] = f_name[j - 1];
         system(zeile);
      }
      else
      {
         memcpy(zeile,
           "cat                                                                  >> comm1234567.temp123                                                                                                                                                                    ",
           sizeof(zkette));
         for (j = 1; j <= 63; j++)
            zeile[j + 3] = f_name[j - 1];
         system(zeile);
         memcpy(zeile,
           "dlf                                                                                                                                                                                                                                                            ",
           sizeof(zkette));
         for (j = 1; j <= 63; j++)
            zeile[j + 3] = f_name[j - 1];
         system(zeile);
         memcpy(zeile,
           "mv comm1234567.temp123                                                                                                                                                                                                                                         ",
           sizeof(zkette));
         for (j = 1; j <= 63; j++)
            zeile[j + 23] = f_name[j - 1];
         system(zeile);
      }

   }
   if (f != NULL)
      fclose(f);


}  /*lese_kommentar*/




scan_add_comment(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{
   field ini;
   boolean slash_found;
   boolean am_ende;
   boolean geoeffnet;
   boolean datei_ok;
   FILE *f;
   integer open_stat;
   integer i;
   char str1[256];

   memcpy(ini, ini_, sizeof(field));
   f = NULL;
   scan_fname(f_name, ini, pos, length, true, LINK);
   i = 63;
   while (f_name[i - 1] == ' ' && i > 1)
      i--;
   f_name[i] = '.';
   f_name[i + 1] = 'r';
   f_name[i + 2] = 'u';
   f_name[i + 3] = 'l';

   scan_slash_only(ini, pos, length, &slash_found, LINK);
   if (slash_found)
   {
      if (*pos <= length - 2)
      {
         if (ini[*pos] == 'b' && ini[*pos + 1] == 'e')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
               am_ende = false;
            else
               scan_new(ini, pos, length, 'a', LINK);
         }
         else if (ini[*pos] == 'e' && ini[*pos + 1] == 'n')
         {
            *pos += 2;
            scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
               am_ende = true;
            else
               scan_new(ini, pos, length, 'b', LINK);
         }
         else
            scan_new(ini, pos, length, 'c', LINK);
      }
      else
         scan_new(ini, pos, length, 'd', LINK);
   }
   else
      am_ende = true;

   geoeffnet = false;
   datei_ok = false;
   if (f != NULL)
   {
      sprintf(str1, "%s", f_name);
      f = freopen(str1, "r+", f);
   }
   else
   {
      sprintf(str1, "%s", f_name);
      f = fopen(str1, "r+");
   }
   if (f == NULL)
   {
      sprintf(str1, "%s", f_name);
      f = fopen(str1, "w+");
   }
   if (f == NULL)
      open_stat = _EscIO(FileNotFound);

   if (open_stat == 19333128)
   {
      geoeffnet = true;
      printf("\007--->>  ERROR: ");
      printf("file is open\n\n");
   }
   else if (open_stat == 0)
   {
      datei_ok = true;
      if (f != NULL)
         fclose(f);
      f = NULL;
   }
   else
   {
      printf("\007--->>  ERROR: ");
      printf("file %-1s", f_name);
      printf("     does not exist\n\n");
   }

   if (!geoeffnet && datei_ok)
      lese_kommentar(f_name, am_ende, LINK);

   if (f != NULL)
      fclose(f);
}  /*SCAN_ADD_COMMENT*/




print_file(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{
   field ini;
   boolean slash_found;
   range pos1;
   range pos2;


   memcpy(ini, ini_, sizeof(field));
   pos1 = *pos;
   scan_fname(f_name, ini, pos, length, true, LINK);
   scan_slash_only(ini, pos, length, &slash_found, LINK);
   if (slash_found)
   {
      if (*pos <= length - 2)
      {
         pos2 = *pos + 3;
         if (ini[*pos] == 'o' && ini[*pos + 1] == 'k')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               /*f_name:=SUBSTR4(ini,pos1+1,pos-pos1-1);*/
               *pos = length;
               LINK->context = 0;
               LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
               if (LINK->retcode & 1)
                  scan_system_cmd(LINK->file_found, 5);
               else if (LINK->retcode == 98962)
               {
                  printf("\007--->>  ERROR: ");
                  printf("file %-1s", LINK->file_found);
                  printf("     does not exist\n\n");
               }
               else
               {
                  printf("\007--->>  ERROR: ");
                  printf("incorrect filename\n\n");
               }
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else if (ini[*pos] == 'l' && ini[*pos + 1] == 'p')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               /*f_name:=SUBSTR4(ini,pos1+1,pos-pos1-1);*/
               *pos = length;
               LINK->context = 0;
               LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
               if (LINK->retcode & 1)
                  scan_system_cmd(LINK->file_found, 6);
               else if (LINK->retcode == 98962)
               {
                  printf("\007--->>  ERROR: ");
                  printf("file %-1s", LINK->file_found);
                  printf("     does not exist\n\n");
               }
               else
               {
                  printf("\007--->>  ERROR: ");
                  printf("incorrect filename\n\n");
               }
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else if (ini[*pos] == '3' && ini[*pos + 1] == '4')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               /*f_name:=SUBSTR4(ini,pos1+1,pos-pos1-1);*/
               *pos = length;
               LINK->context = 0;
               LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
               if (LINK->retcode & 1)
                  scan_system_cmd(LINK->file_found, 7);
               else if (LINK->retcode == 98962)
               {
                  printf("\007--->>  ERROR: ");
                  printf("file %-1s", LINK->file_found);
                  printf("     does not exist\n\n");
               }
               else
               {
                  printf("\007--->>  ERROR: ");
                  printf("incorrect filename\n\n");
               }
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else
            scan_new(ini, pos, length, 'p', LINK);
      }
      else
         scan_new(ini, pos, length, 'p', LINK);
   }
   else
   {
      /*f_name:=SUBSTR4(ini,pos1+1,length-pos1-1);*/
      LINK->context = 0;
      LINK->retcode = find_file(f_name, LINK->file_found, ".rul" );
      *pos = length + 1;
      if (LINK->retcode & 1)
         scan_system_cmd(LINK->file_found, 7);
      else if (LINK->retcode == 98962)
      {
         printf("\007--->>  ERROR: ");
         printf("file %-1s", LINK->file_found);
         printf("     does not exist\n\n");
      }
      else
      {
         printf("\007--->>  ERROR: ");
         printf("incorrect filename\n\n");
      }
   }
}














print_prot_stat(ini_, pos, length, prot, LINK)
   field ini_;
   range *pos;
   range length;
   boolean prot;
   struct LOC_scan *LINK;
{
   field ini;
   range pos2;


   memcpy(ini, ini_, sizeof(field));
   if (ini[*pos - 1] == SLASH)
   {
      if (*pos <= length - 2)
      {
         pos2 = *pos + 3;
         if (ini[*pos] == 'o' && ini[*pos + 1] == 'k')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               *pos = pos2;
               if (made_run)
               {
                  if (prot)
                     scan_system_cmd(LINK->file_found, 8);
                  else
                     scan_system_cmd(LINK->file_found, 11);
               }
               else
                  print_no_statistics();
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else if (ini[*pos] == 'l' && ini[*pos + 1] == 'p')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               *pos = pos2;
               if (made_run)
               {
                  if (prot)
                     scan_system_cmd(LINK->file_found, 9);
                  else
                     scan_system_cmd(LINK->file_found, 12);
               }
               else
                  print_no_statistics();
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else if (ini[*pos] == '3' && ini[*pos + 1] == '4')
         {
            scan_end(ini, &pos2, length, &LINK->LINK->ok, true, LINK);
            if (LINK->LINK->ok)
            {
               *pos = pos2;
               if (made_run)
               {
                  if (prot)
                     scan_system_cmd(LINK->file_found, 10);
                  else
                     scan_system_cmd(LINK->file_found, 13);
               }
               else
                  print_no_statistics();
            }
            else
               scan_new(ini, pos, length, 'p', LINK);
         }
         else
            scan_new(ini, pos, length, 'p', LINK);
      }
      else
         scan_new(ini, pos, length, 'p', LINK);
   }
   else if (made_run)
   {
      if (prot)
         scan_system_cmd(LINK->file_found, 10);
      else
         scan_system_cmd(LINK->file_found, 13);
   }
   else
      print_no_statistics();

}  /** PRINT_PROT_STAT **/

/* Local variables for scan_help: */
struct LOC_scan_help {
   struct LOC_scan *LINK;
} ;

select_help(ini_, pos, length, detail, brief, LINK)
   field ini_;
   range *pos;
   range length;
   voidfkt detail;
   voidfkt brief;
   struct LOC_scan_help *LINK;
{
   /*procedure*/
   /*procedure*/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   *pos += 2;
   scan_slash(ini, pos, length, &LINK->LINK->LINK->ok, LINK->LINK);
   if (LINK->LINK->LINK->ok)
   {
      if (ini[*pos - 1] == SLASH)
      {
         (*pos)++;
         if (*pos < length)
         {
            if (ini[*pos - 1] == 'b' && ini[*pos] == 'r')
            {
               *pos += 2;
               scan_end(ini, pos, length, &LINK->LINK->LINK->ok, true,
                        LINK->LINK);
               if (LINK->LINK->LINK->ok)
               {
                  (brief)();
               }
               else
                  print_error('h', LINK->LINK);
            }
            else
               print_error('h', LINK->LINK);
         }
         else
            print_error('h', LINK->LINK);
      }
      else
      {
         (detail)();
      }
   }
   else
      print_error('h', LINK->LINK);
}














scan_help(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{  /**SCAN_HELP**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : SCAN_END, SCAN_NEW,                                  /*/
   /*/              PUT_HELP_BO, PUT_HELP_CS, PUT_HELP_FL,               /*/
   /*/              PUT_HELP_IN, PUT_HELP_RF, PUT_HELP_RS,               /*/
   /*/              PUT_HELP_NA, PUT_HELP_NR, PUT_HELP_NS,               /*/
   /*/              PUT_HELP_SA, PUT_HELP_SH, PUT_HELP_WO,               /*/
   /*/              PUT_HELP_DN, PUT_HELP_DR                             /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_HELP scanned und interpretiert aus 'ini' ab    /*/
   /*/ -----------   der Position 'pos' die Help-Topics.                 /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   struct LOC_scan_help V;
   field ini;



   V.LINK = LINK;
   memcpy(ini, ini_, sizeof(field));
   if (*pos < length - 1)
   {
      if (ini[*pos - 1] == 'b' && ini[*pos] == 'o')
      {
         select_help(ini, pos, length, put_help_bo, put_help_bo_brief, &V);
      }
      else if (ini[*pos - 1] == 'c' && ini[*pos] == 'f')
      {
         select_help(ini, pos, length, put_help_cf, put_help_cf_brief, &V);
      }
      else if (ini[*pos - 1] == 'c' && ini[*pos] == 's')
      {
         select_help(ini, pos, length, put_help_cs, put_help_cs_brief, &V);
      }
      else if (ini[*pos - 1] == 'd' && ini[*pos] == 'n')
      {
         select_help(ini, pos, length, put_help_de, put_help_de_brief, &V);
      }
      else if (ini[*pos - 1] == 'd' && ini[*pos] == 'r')
      {
         select_help(ini, pos, length, put_help_dr, put_help_dr_brief, &V);
      }
      else if (ini[*pos - 1] == 'e' && ini[*pos] == 'p')
      {
         select_help(ini, pos, length, put_help_ep, put_help_ep_brief, &V);
      }
      else if (ini[*pos - 1] == 'e' && ini[*pos] == 's')
      {
         select_help(ini, pos, length, put_help_es, put_help_es_brief, &V);
      }
      else if (ini[*pos - 1] == 'f' && ini[*pos] == 'l')
      {
         select_help(ini, pos, length, put_help_fl, put_help_fl_brief, &V);
      }
      else if (ini[*pos - 1] == 'f' && ini[*pos] == 'r')
      {
         select_help(ini, pos, length, put_help_fr, put_help_fr_brief, &V);
      }
      else if (ini[*pos - 1] == 'i' && ini[*pos] == 'n')
      {
         select_help(ini, pos, length, put_help_in, put_help_in_brief, &V);
      }
      else if (ini[*pos - 1] == 'i' && ini[*pos] == 'p')
      {
         select_help(ini, pos, length, put_help_ip, put_help_ip_brief, &V);
      }
      else if (ini[*pos - 1] == 'i' && ini[*pos] == 'r')
      {
         select_help(ini, pos, length, put_help_ir, put_help_ir_brief, &V);
      }
      else if (ini[*pos - 1] == 'n' && ini[*pos] == 'a')
      {
         select_help(ini, pos, length, put_help_na, put_help_na_brief, &V);
      }
      else if (ini[*pos - 1] == 'n' && ini[*pos] == 'p')
      {
         select_help(ini, pos, length, put_help_np, put_help_np_brief, &V);
      }
      else if (ini[*pos - 1] == 'n' && ini[*pos] == 'r')
      {
         select_help(ini, pos, length, put_help_nr, put_help_nr_brief, &V);
      }
      else if (ini[*pos - 1] == 'n' && ini[*pos] == 's')
      {
         select_help(ini, pos, length, put_help_ns, put_help_ns_brief, &V);
      }
      else if (ini[*pos - 1] == 'p' && ini[*pos] == 'c')
      {
         select_help(ini, pos, length, put_help_pc, put_help_pc_brief, &V);
      }
      else if (ini[*pos - 1] == 'p' && ini[*pos] == 's')
      {
         select_help(ini, pos, length, put_help_ps, put_help_ps_brief, &V);
      }
      else if (ini[*pos - 1] == 'r' && ini[*pos] == 'f')
      {
         select_help(ini, pos, length, put_help_rf, put_help_rf_brief, &V);
      }
      else if (ini[*pos - 1] == 'r' && ini[*pos] == 's')
      {
         select_help(ini, pos, length, put_help_rs, put_help_rs_brief, &V);
      }
      else if (ini[*pos - 1] == 's' && ini[*pos] == 'a')
      {
         select_help(ini, pos, length, put_help_sa, put_help_sa_brief, &V);
      }
      else if (ini[*pos - 1] == 's' && ini[*pos] == 'e')
      {
         select_help(ini, pos, length, put_help_se, put_help_se_brief, &V);
      }
      else if (ini[*pos - 1] == 's' && ini[*pos] == 'h')
      {
         select_help(ini, pos, length, put_help_sh, put_help_sh_brief, &V);
      }
      else if (ini[*pos - 1] == 's' && ini[*pos] == 's')
      {
         select_help(ini, pos, length, put_help_ss, put_help_ss_brief, &V);
      }
      else if (ini[*pos - 1] == 't' && ini[*pos] == 'h')
      {
         select_help(ini, pos, length, put_help_th, put_help_th_brief, &V);
      }
      else if (ini[*pos - 1] == 'w' && ini[*pos] == 'o')
      {
         select_help(ini, pos, length, put_help_wo, put_help_wo_brief, &V);
      }
      else
      {
         printf(
           "\007-->>  There is no information about ' %c... ' !!!\n\n",
           ini[*pos - 1]);
         while (*pos < length && ini[*pos - 1] != ';')
            (*pos)++;
      }
   }
   else
   {
      printf("\007-->>  There is no information about ' %c... ' !!!\n\n",
             ini[*pos - 1]);
      while (*pos < length && ini[*pos - 1] != ';')
         (*pos)++;
   }
}  /**SCAN_HELP**/












show_strat(LINK)
   struct LOC_scan *LINK;
{  /**SHOW_STRAT**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/     -glob. : strategy, ord_type, minimize_rules,                  /*/
   /*/              sort_rules, norm_strategy, take_rules                /*/
   /*/              choose_norms, choose_priority, reduce_strategy       /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SHOW_STRAT schreibt eine Beschreibung der aktuellen /*/
   /*/ -----------   Strategien in 'output'.                             /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   printf("\n");
   
   printf("             *        STRATEGIES        *\n");
   
   printf("\n\n\n               completion_strategy (CS):  ");
   if (strategie == 1)
      printf("Knuth_Bendix_Standard (KBS)\n");
   else if (strategie == 2)
      printf("Knuth_Bendix_Modified (KBM)\n");
   else
   {
      printf("all disposable\n");
      printf(
        "                                     completion strategies (AL)\n");
   }
   printf("               wellfounded ordering (WO): %11d\n",
          ord_type);
   printf("               minimize_rules (MR):       ");
   if (minimize_rules)
      printf("          +\n");
   else
      printf("          -\n");
   printf("               sort_rules (SR):           ");
   if (sort_rules)
      printf("          +\n");
   else
      printf("          -\n");
   printf("\n               normalform_strategy (NS):  ");

   switch (norm_strategy)
   {

    case 1:
      printf("computing respectivly\n");
      printf(
        "                                          all normal forms (AA)\n");
      break;

    case 2:
      printf("computing one resp. all\n");
      printf(
        "                                          normal forms (OA)\n");
      break;

    case 3:
      printf("computing respectivly\n");
      printf(
        "                                          one normal form (OO)\n");
      break;

    case 4:
      printf("all disposable\n");
      printf(
        "                                          norm_strategies (AL)\n");
      break;
   }

   printf("               take_rules (TR):           ");
   switch (take_rules)
   {

    case 1:
      printf("as much as possible (AL(l))\n");
      break;

    case 2:
      printf("as less as possible (NO(ne))\n");
      break;

    case 3:
      printf("one new rule if possible (ON(e))\n");
      break;
   }

   printf("               choose_norms (CN):         ");
   if (choose_norms)
      printf("          +\n");
   else
      printf("          -\n");

   printf("               choose_priority (CP):      ");
   if (choose_priority == 1)
   {
      printf("smallest normal form\n");
      printf("                                          ");
      printf("SF(irst)\n");
   }
   else
   {
      printf("largest normal form\n");
      printf("                                          ");
      printf(" (LF(irst))\n");
   }
   printf("\n               reduction_strategy (RS):   ");

   switch (reduce_strategy)
   {

    case 1:
      printf("brute force (BF)\n");
      break;

    case 2:
      printf("strongest reduction (SR)\n");
      break;

    case 3:
      printf("shortest match (SM)\n");
      break;

    case 5:
      printf("step_by_step (SS)\n");
      break;

    case 6:
      printf("left_most (LM)\n");
      break;

    case 7:
      printf("parallel (PA)\n");
      break;

    case 8:
      printf("all disposable\n");
      printf(
        "                                     reduce_strategies (AL)\n");
      break;
   }

   printf("               pair_strategy (PS):        ");
   switch (pair_strategy)
   {

    case 1:
      printf("first come first served (FC)\n");
      break;

    case 2:
      printf("smallest overlap (SO)\n");
      break;
   }

   printf("               pair_criteria (PC):        ");
   switch (pair_criteria)
   {

    case 1:
      printf("no criterion (NO)\n");
      break;

    case 2:
      printf("criterion of Kapur (KA)\n");
      break;

    case 3:
      printf("criterion of Winkler (WI)\n");
      break;

    case 4:
      printf("criterion of Kuechlin (KU)\n");
      break;

    case 5:
      printf("optimal criterion (OP)\n");
      break;

    case 6:
      printf("criterion of Pottier (PO)\n");
      break;

    case 7:
      printf("all disposable criteria (AL)\n");
      break;
   }

   printf("\n\n\n\n");
   /*
            write  ('                                                   Press <return>');
            readln;
            CLEAR_SCREEN;
   */
}  /**SHOW_STRAT**/







show_fl_bo(LINK)
   struct LOC_scan *LINK;
{  /**SHOW_FL_BO**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/     -glob. : interrupt, reduce_test, protocol_steps               /*/
   /*/              norm_listimg, pair_listing, minimize_statistic       /*/
   /*/              overlap_statistic, maximimum, max_pairs              /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SHOW_FL_BO schreibt eine Beschreibung der aktuellen /*/
   /*/ -----------   Flags und Bounds in 'output'.                       /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   printf("\n");
   
   printf("             *     FLAGS and BOUNDS     *\n");
   
   printf("\n\n                        interrupt (IN):            ");

   if (interrupt)
      printf("          +\n");
   else
      printf("          -\n");

   printf("                        interrupt_steps (IS):      %11d\n\n",
          inter_steps);


   printf("                        reduction_test (RT):       ");
   if (reduce_test)
      printf("          +\n");
   else
      printf("          -\n");

   printf("\n                        protocol (PR):             ");

   if (protocol_steps || diagramm)
      printf("          +");
   else
      printf("          -");
   if (diagramm)
      printf("   (brief)\n");
   else
      printf("\n");

   printf("                        normalform_listing (NL):   ");
   if (norm_listing)
      printf("          +\n");
   else
      printf("          -\n");

   printf("                        pair_listing (PL):         ");
   if (pair_listing)
      printf("          +\n");
   else
      printf("          -\n");

   printf("\n                        minimize_statistic (MS):   ");

   if (minimize_statistic)
      printf("          +\n");
   else
      printf("          -\n");

   printf("                        overlap_statistic (OS):    ");
   if (overlap_statistic)
      printf("          +\n");
   else
      printf("          -\n");

   printf("                        history (HI):    ");
   if (rule_history)
      printf("                    +\n");
   else
      printf("                    -\n");

   printf("\n                        max_new_rules (MN):        %11d\n",
          maximum);


   printf("                        max_pairs (MP):            %11d\n\n\n",
          max_pairs);
   /*
            write  ('                                                   Press <return>');
            readln;
            CLEAR_SCREEN;
   */
}  /**SHOW_FL_BO**/








show_alpha(LINK)
   struct LOC_scan *LINK;
{  /**SHOW_AL**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/     -glob. : interrupt, reduce_test, protocol_steps               /*/
   /*/              norm_listimg, pair_listing, minimize_statistic       /*/
   /*/              overlap_statistic, maximimum, max_pairs              /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SHOW_FL_BO schreibt eine Beschreibung der aktuellen /*/
   /*/ -----------   Flags und Bounds in 'output'.                       /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   integer i;
   integer k;

   printf("\n");
   
   printf("             *         ALPHABET         *\n");
   
   printf("\n\n               Alphabet:\n\n");
   if (alpha == 1)
   {
      printf("                'A' ... 'Z' \n");
      printf("                'a' ... 'z' \n");
      printf("                '1' ... '9' \n");
   }
   else
   {
      printf("                ");
      k = 0;
      for (i = F_CHAR; i <= L_CHAR; i++)
      {
         if (P_inset(i, LINK->LINK->alphabet))
         {
            printf("'%c' , ", i);
            k++;
            if (k == 10)
            {
               k = 0;
               printf("\n                ");
            }
         }
      }
   }


   printf("\n\n\n");
   /*        writeln('               benutzte Buchstaben:');
             writeln;
                write('                ');
                k:=0;
                for i:=ord(f_char) to ord(l_char) do
                    begin
                    if chr(i) in akt_alphabet then
                       begin
                       write('''',chr(i),'''',' , ');
                       k:=k+1;
                       if k=10 then
                          begin
                          k:=0;
                          writeln;
                          write('                ');
                          end;
                       end;
                    end;
   */

   print_ordering(stdout, ord_type, LINK->LINK->alphabet,
                  LINK->LINK->function_g, precedence_string);
   printf("\n\n");
   if ((int)ord_type == 3)
   {
      print_weights(stdout, LINK->LINK->alphabet,
                    LINK->LINK->function_g);
      printf("\n\n\n\n");
   }

   if ((int)ord_type == 5)
   {
      print_weights(stdout, LINK->LINK->alphabet,
                    LINK->LINK->function_g);
      print_ro(stdout, LINK->LINK->alphabet, ro);
      printf("\n\n\n\n");
   }

}  /**SHOW_AL**/








show_wo(LINK)
   struct LOC_scan *LINK;
{  /**SHOW_WO**/
   printf("\n");
   
   printf("             *   WELL-FOUNDED ORDERING  *\n");
   
   printf("\n\n");
   print_ordering(stdout, ord_type, LINK->LINK->alphabet,
                  LINK->LINK->function_g, precedence_string);
   printf("\n\n");
   if ((int)ord_type == 3)
   {
      print_weights(stdout, LINK->LINK->alphabet,
                    LINK->LINK->function_g);
      printf("\n\n\n\n");
   }
   if ((int)ord_type == 4)
   {
      print_rl_status(stdout, LINK->LINK->alphabet, rl_status);
      printf("\n\n\n\n");
   }


   if ((int)ord_type == 5)
   {
      print_weights(stdout, LINK->LINK->alphabet,
                    LINK->LINK->function_g);
      print_ro(stdout, LINK->LINK->alphabet, ro);
      printf("\n\n\n\n");
   }

}  /**SHOW_WO**/

/* Local variables for show_precedence: */
struct LOC_show_precedence {
   struct LOC_scan *LINK;
   integer (*syllable_table)[L_CHAR - F_CHAR + 1];
   integer i;
   boolean gs;
} ;

print_precedence_komm(precedence_string_, LINK)
   field precedence_string_;
   struct LOC_show_precedence *LINK;
{  /**PRINT_PRECEDENCE**/
   field precedence_string;
   integer i;
   integer j;
   integer k;
   field test_string;
   integer test_string_length;
   int forlim;

   memcpy(precedence_string, precedence_string_, sizeof(field));

   LINK->gs = true;
   j = 1;
   test_string_length = 0;
   forlim = prec_str_length;
   for (i = 0; i < forlim; i++)
   {
      if (P_inset(precedence_string[i], LINK->LINK->LINK->alphabet))
      {
         test_string[j - 1] = precedence_string[i];
         test_string_length++;
         j++;
      }
   }

   i = test_string_length;
   k = 1;
   while (i >= 14)
   {
      printf("            *                 ");
      for (j = 1; j <= 13; j++)
      {
         printf("%c.>", test_string[k - 1]);
         k++;
      }
      printf("%c", test_string[k - 1]);
      if (k + 1 > test_string_length)
         printf("  *\n");
      else
         printf(".>*\n");
      k++;
      i -= 14;
   }
   printf("            *                 ");
   forlim = k + i - 3;
   for (j = k - 1; j <= forlim; j++)
      printf("%c.>", test_string[j]);
   if (i > 0)
      printf("%c%*c*\n", test_string[k + i - 2], 44 - i * 3, ' ');
   else
      printf("                                          *\n");
}



boolean forts_x(w, c, LINK)
   wort w;
   char c;
   struct LOC_show_precedence *LINK;
{
   boolean nein;
   char b;
   short temp;

   nein = false;
   if (w.length == 0)
   {
      for (temp = F_CHAR; temp <= L_CHAR; temp++)
      {
         b = temp;
         if (LINK->syllable_table[b - F_CHAR][c - F_CHAR] == 1)
            nein = true;
      }
      if (!nein)
      {
         nein = true;
         for (temp = F_CHAR; temp <= L_CHAR; temp++)
         {
            b = temp;
            if (b != c
                && LINK->syllable_table[b - F_CHAR][c - F_CHAR] == 0)
               nein = false;
         }
      }
   }
   else
   {  /*w.length>0*/
      if (LINK->syllable_table[w.str[w.length - 1] - F_CHAR]
          [c - F_CHAR] != 1)
         nein = true;
      else
      {
         for (temp = F_CHAR; temp <= L_CHAR; temp++)
         {
            b = temp;
            if (LINK->syllable_table[w.str[w.length - 1] - F_CHAR]
                [b - F_CHAR] == 1
                && LINK->syllable_table[b - F_CHAR][c - F_CHAR] == 1)
               nein = true;
         }
      }
   }
   return (!nein);
}



w_prec_x(w, s, LINK)
   wort w;
   boolean s;
   struct LOC_show_precedence *LINK;
{
   wort ww;
   char bu;
   short temp;
   int forlim;

   for (temp = F_CHAR; temp <= L_CHAR; temp++)
   {
      bu = temp;
      if (forts_x(w, bu, LINK))
      {
         s = false;
         ww = w;
         ww.length++;
         ww.str[ww.length - 1] = bu;
         w_prec_x(ww, true, LINK);
      }
   }

   if (w.length > 1 && s)
   {
      forlim = w.length;
      for (LINK->i = 1; LINK->i <= forlim; LINK->i++)
         precedence_string[LINK->i - 1] = w.str[LINK->i - 1];
      prec_str_length = w.length;
      print_precedence_komm(precedence_string, LINK);
   }
}







show_precedence(syllable_table_, LINK)
   table syllable_table_;
   struct LOC_scan *LINK;
{  /**SHOW_PRECEDENCE**/
   struct LOC_show_precedence V;
   wort www;

   V.LINK = LINK;
   /*
            write  ('                                                   Press <return>');
            readln;
            CLEAR_SCREEN;
   */

   V.syllable_table = syllable_table_;
   V.gs = false;
   printf("\n");
   
   printf("             *        PRECEDENCE        *\n");
   
   printf(
     "\n\n            **** PRECEDENCE:  *******************************************\n");

   printf(
     "            *                                                           *\n");
   www.length = 0;
   w_prec_x(www, true, &V);
   if (!V.gs)
      printf(
        "            *                 Empty precedence                          *\n");
   printf(
     "            *                                                           *\n");
   printf(
     "            *************************************************************\n\n\n\n\n");
}  /**SHOW_PRECEDENCE**/



show_rules(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{
   field ini;
   boolean ok;


   memcpy(ini, ini_, sizeof(field));
   scan_slash(ini, pos, length, &ok, LINK);
   if (ok)
   {
      if (ini[*pos - 1] != SLASH)
      {
         print_rules(stdout, *LINK->LINK->set_of_rules,
                     "Current set of rules :", '>', rule_history);
         if (postponing_set != NULL)
            printf(
              "--->>  Some critical pairs are still postponed !!!\n\n\n");
         if (!rules_changed)
         {
            if (*completed_system != NULL)
            {
               print_rules(stdout, *completed_system,
                 "Completed and normed system (ord_type:I):", '>',
                 rule_history);
               printf("\n\n");
            }
            if (completed_system[1] != NULL)
            {
               print_rules(stdout, completed_system[1],
                 "Completed and normed system (ord_type:II):", '>',
                 rule_history);
               printf("\n\n");
            }
            if (completed_system[2] != NULL)
            {
               print_rules(stdout, completed_system[2],
                 "Completed and normed system (ord_type:III) :", '>',
                 rule_history);
               printf("\n\n");
            }
            if (completed_system[3] != NULL)
            {
               print_rules(stdout, completed_system[3],
                 "Completed and normed system (ord_type:IV) :", '>',
                 rule_history);
               printf("\n\n");
            }
         }
      }
      else if (*pos <= length - 2)
      {

         if (ini[*pos] == 'n' && ini[*pos + 1] == 'r')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
               print_rules(stdout, rules_new, "New Rules :", '>',
                           rule_history);
            else
               print_error('s', LINK);
         }
         else if (ini[*pos] == 'p' && ini[*pos + 1] == 'r')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
               print_rules(stdout, postponing_set,
                           "Postponed rules :", '>', false);
            else
               print_error('s', LINK);
         }
         else if (ini[*pos] == 'a' && ini[*pos + 1] == 'l')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
               print_rules(stdout, all_rules, "History :", '>',
                           rule_history);
            else
               print_error('s', LINK);
         }
         else if (ini[*pos] == 'r' && ini[*pos + 1] == 'r')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
               print_rules(stdout, reduced_rules, "Reduced rules :",
                           '>', false);
            else
               print_error('s', LINK);
         }
         else if (ini[*pos] == 'g' && ini[*pos + 1] == 'r')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
               print_rules(stdout, generated_system,
                           "Generated rules :", '>', rule_history);
            else
               print_error('s', LINK);
         }
         else if (ini[*pos] == 'r' && ini[*pos + 1] == 't')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
               print_rules(stdout, rules_to_reduce,
                           "Rules to reduce :", '>', false);
            else
               print_error('s', LINK);
         }
         else if (ini[*pos] == 'c' && ini[*pos + 1] == 'r')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
            {
               print_rules(stdout, *LINK->LINK->set_of_rules,
                           "Current set of rules :", '>',
                           rule_history);
               if (postponing_set != NULL)
                  printf(
                    "--->>  Some critical pairs are still postponed !!!\n\n\n");
               if (!rules_changed)
               {
                  if (*completed_system != NULL)
                  {
                     print_rules(stdout, *completed_system,
                       "Completed and normed system (ord_type:I):",
                       '>', rule_history);
                     printf("\n\n");
                  }
                  if (completed_system[1] != NULL)
                  {
                     print_rules(stdout, completed_system[1],
                       "Completed and normed system (ord_type:II):",
                       '>', rule_history);
                     printf("\n\n");
                  }
                  if (completed_system[2] != NULL)
                  {
                     print_rules(stdout, completed_system[2],
                       "Completed and normed system (ord_type:III) :",
                       '>', rule_history);
                     printf("\n\n");
                  }
                  if (completed_system[3] != NULL)
                  {
                     print_rules(stdout, completed_system[3],
                       "Completed and normed system (ord_type:IV) :",
                       '>', rule_history);
                     printf("\n\n");
                  }
               }
            }
            else
               scan_new(ini, pos, length, 's', LINK);
         }
         else
            scan_new(ini, pos, length, 's', LINK);
      }
      else
         scan_new(ini, pos, length, 's', LINK);
   }
   else
      scan_new(ini, pos, length, 's', LINK);




}








show_family_tree(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{
   field ini;
   boolean ok;


   memcpy(ini, ini_, sizeof(field));
   scan_slash(ini, pos, length, &ok, LINK);
   if (ok)
   {
      if (ini[*pos - 1] != SLASH)
         print_rules(stdout, all_rules, "History :", '>',
                     rule_history);
      else if (*pos <= length - 2)
      {
         if (ini[*pos] == 'g' && ini[*pos + 1] == 'r')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
               print_rules(stdout, all_rules_generated, "History :",
                           '>', rule_history);
            else
               print_error('s', LINK);
         }
         else if (ini[*pos] == 'c' && ini[*pos + 1] == 'r')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
               print_rules(stdout, all_rules, "History :", '>',
                           rule_history);
            else
               scan_new(ini, pos, length, 's', LINK);
         }
         else
            scan_new(ini, pos, length, 's', LINK);
      }
      else
         scan_new(ini, pos, length, 's', LINK);
   }
   else
      scan_new(ini, pos, length, 's', LINK);
}  /*SHOW_FAMILY_TREE*/





show_number_rules(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{
   field ini;
   boolean ok;


   memcpy(ini, ini_, sizeof(field));
   scan_slash(ini, pos, length, &ok, LINK);
   if (ok)
   {
      if (ini[*pos - 1] != SLASH)
      {
         printf("       Number of current rules : %12d\n\n\n",
                zaehle_regeln(*LINK->LINK->set_of_rules));
         if (!rules_changed)
         {
            if (*completed_system != NULL)
               printf(
                 "       Number of rules of completed and normed system (ord_type:I): %12d\n\n\n",
                 zaehle_regeln(*completed_system));
            if (completed_system[1] != NULL)
               printf(
                 "       Number of rules of completed and normed system (ord_type:II): %12d\n\n\n",
                 zaehle_regeln(completed_system[1]));
            if (completed_system[2] != NULL)
               printf(
                 "       Number of rules of completed and normed system (ord_type:III): %12d\n\n\n",
                 zaehle_regeln(completed_system[2]));
            if (completed_system[3] != NULL)
               printf(
                 "       Number of rules of completed and normed system (ord_type:IV): %12d\n\n\n",
                 zaehle_regeln(completed_system[3]));
         }
      }
      else if (*pos <= length - 2)
      {
         if (ini[*pos] == 'r' && ini[*pos + 1] == 'r')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
               printf("       Number of reduced rules: %12d\n\n\n",
                      zaehle_regeln(reduced_rules));
            else
               print_error('s', LINK);
         }
         else if (ini[*pos] == 'g' && ini[*pos + 1] == 'r')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
               printf("       Number of generated rules: %12d\n\n\n",
                      zaehle_regeln(generated_system));
            else
               print_error('s', LINK);
         }
         else if (ini[*pos] == 'n' && ini[*pos + 1] == 'r')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
               printf("       Number of new rules: %12d\n\n\n",
                      zaehle_regeln(rules_new));
            else
               print_error('s', LINK);
         }
         else if (ini[*pos] == 'r' && ini[*pos + 1] == 't')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
               printf("       Number of rules to reduce: %12d\n\n\n",
                      zaehle_regeln(rules_to_reduce));
            else
               print_error('s', LINK);
         }
         else if (ini[*pos] == 'c' && ini[*pos + 1] == 'r')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
            {
               printf("       Number of current rules : %12d\n\n\n",
                      zaehle_regeln(*LINK->LINK->set_of_rules));
               if (!rules_changed)
               {
                  if (*completed_system != NULL)
                     printf(
                       "       Number of rules of completed and normed system (ord_type:I): %12d\n\n\n",
                       zaehle_regeln(*completed_system));
                  if (completed_system[1] != NULL)
                     printf(
                       "       Number of rules of completed and normed system (ord_type:II): %12d\n\n\n",
                       zaehle_regeln(completed_system[1]));
                  if (completed_system[2] != NULL)
                     printf(
                       "       Number of rules of completed and normed system (ord_type:III): %12d\n\n\n",
                       zaehle_regeln(completed_system[2]));
                  if (completed_system[3] != NULL)
                     printf(
                       "       Number of rules of completed and normed system (ord_type:IV): %12d\n\n\n",
                       zaehle_regeln(completed_system[3]));
               }
            }
            else
               scan_new(ini, pos, length, 's', LINK);
         }
         else
            scan_new(ini, pos, length, 's', LINK);
      }
      else
         scan_new(ini, pos, length, 's', LINK);
   }
   else
      scan_new(ini, pos, length, 's', LINK);
}












show_pairs(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{
   field ini;
   boolean ok;
   field left_side;
   field right_side;
   integer length1;
   integer length2;

   memcpy(ini, ini_, sizeof(field));
   scan_slash(ini, pos, length, &ok, LINK);
   if (ok)
   {
      if (ini[*pos - 1] != SLASH)
         print_all_pairs_sorted(stdout, *LINK->LINK->pairs);
      else if (*pos <= length - 2)
      {
         if (ini[*pos] == 'a' && ini[*pos + 1] == 'l')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
               print_all_pairs_sorted(stdout, *LINK->LINK->pairs);
            else
               print_error('s', LINK);
         }
         else if (ini[*pos] == 's' && ini[*pos + 1] == 'p')
         {
            *pos += 2;
            scan_end(ini, pos, length, &ok, true, LINK);
            if (ok)
            {
               printf("       left_side : ");
               P_readlnpaoc(stdin, left_side, sizeof(field));
               cut_blanks(left_side, &length1);
               printf("       right_side: ");
               P_readlnpaoc(stdin, right_side, sizeof(field));
               cut_blanks(right_side, &length2);
               show_special_pairs(stdout, *LINK->LINK->pairs,
                                  *LINK->LINK->set_of_rules,
                                  substr2(left_side, 1, length1),
                                  substr2(right_side, 1, length2));
            }
            else
               print_error('s', LINK);
         }
         else
            scan_new(ini, pos, length, 's', LINK);
      }
      else
         scan_new(ini, pos, length, 's', LINK);
   }
   else
      scan_new(ini, pos, length, 's', LINK);
}

/* Local variables for scan_show: */
struct LOC_scan_show {
   struct LOC_scan *LINK;
} ;

show_short_stat(outfile, stat_par, LINK)
   FILE *outfile;
   statistic_params stat_par;
   struct LOC_scan_show *LINK;
{
   integer a_t;

   if (*LINK->LINK->interrupted)
      a_t = clock_x() - all_time;
   else
      a_t = all_time;
   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n");
   fprintf(outfile,
     "       |   crit.    |   pairs    |   new    |  total    |  norm     |  min      | elim     |\n");
   fprintf(outfile,
     "       |   pairs    |   elim.    |   rules  |  time sec |  time sec |  time sec | time sec |\n");
   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n");

   fprintf(outfile, "       |  %9d |  %9d |  %7d",
           number_pairs, number_elim_pairs, number_rules);
   fprintf(outfile, " |  %8.3f |  %8.3f |  %8.3f | %8.3f |\n",
           a_t / 1000.0, all_norm_time / 1000.0,
           all_min_time / 1000.0, all_elim_time / 1000.0);

   fprintf(outfile,
     "       -------------------------------------------------------------------------------------\n\n");
}





scan_show(ini_, pos, length, LINK)
   field ini_;
   range *pos;
   range length;
   struct LOC_scan *LINK;
{  /**SCAN_SHOW**/

   /*/////////////////////////////////////////////////////////////////////*/
   /*/                                                                   /*/
   /*/ level : 2                   called_by : SCAN                      /*/
   /*/                                                                   /*/
   /*/ parameters :                                                      /*/
   /*/ ----------                                                        /*/
   /*/      -ref. : pos                                                  /*/
   /*/                                                                   /*/
   /*/      -val. : ini, length                                          /*/
   /*/                                                                   /*/
   /*/     -glob. : SCAN_END, SCAN_NEW                                   /*/
   /*/              SHOW_STRAT, PRINT_RULES, PRINT_ERROR                 /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/ description : SCAN_SHOW scanned und interpretiert aus 'ini' ab    /*/
   /*/ -----------   der Position 'pos' die SHOW-Topics.                 /*/
   /*/                                                                   /*/
   /*/                                                                   /*/
   /*/////////////////////////////////////////////////////////////////////*/
   struct LOC_scan_show V;
   field ini;




   V.LINK = LINK;
   memcpy(ini, ini_, sizeof(field));
   (*pos)++;
   if (*pos < length)
   {
      if (ini[*pos - 1] == 's' && ini[*pos] == 't')
      {
         *pos += 2;
         scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
         if (LINK->LINK->ok)
            show_strat(LINK);
         else
            print_error('s', LINK);
      }
      else if (ini[*pos - 1] == 't' && ini[*pos] == 'i')
      {
         *pos += 2;
         scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
         if (LINK->LINK->ok)
            scan_system_cmd( "dummy", 18);
         else
            print_error('s', LINK);
      }
      else if (ini[*pos - 1] == 'u' && ini[*pos] == 's')
      {
         *pos += 2;
         scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
         if (LINK->LINK->ok)
            scan_system_cmd( "dummy", 19);
         else
            print_error('s', LINK);
      }
      else if (ini[*pos - 1] == 'q' && ini[*pos] == 'u')
      {
         *pos += 2;
         scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
         if (LINK->LINK->ok)
            scan_system_cmd( "dummy", 20);
         else
            print_error('s', LINK);
      }
      else if (ini[*pos - 1] == 'f' && ini[*pos] == 'i')
      {
         *pos += 2;
         scan_slash(ini, pos, length, &LINK->LINK->ok, LINK);
         if (LINK->LINK->ok)
         {
            if (ini[*pos - 1] == SLASH)
            {
               (*pos)++;
               if (*pos < length)
               {
                  if (ini[*pos - 1] == 'a' && ini[*pos] == 'l')
                  {
                     *pos += 2;
                     scan_end(ini, pos, length, &LINK->LINK->ok, true,
                              LINK);
                     if (LINK->LINK->ok)
                        scan_system_cmd( "dummy", 1);
                     else
                        print_error('f', LINK);
                  }
                  else
                     print_error('f', LINK);
               }
               else
                  print_error('f', LINK);
            }
            else
               scan_system_cmd( "dummy", 2);
         }
         else
            print_error('f', LINK);
      }
      else if (ini[*pos - 1] == 'f' && ini[*pos] == 'b')
      {
         *pos += 2;
         scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
         if (LINK->LINK->ok)
            show_fl_bo(LINK);
         else
            print_error('s', LINK);
      }
      else if (ini[*pos - 1] == 'f' && ini[*pos] == 't')
      {
         *pos += 2;
         show_family_tree(ini, pos, length, LINK);
      }
      else if (ini[*pos - 1] == 'r' && ini[*pos] == 'u')
      {
         *pos += 2;
         show_rules(ini, pos, length, LINK);
      }
      else if (ini[*pos - 1] == 'a' && ini[*pos] == 'l')
      {
         *pos += 2;
         scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
         if (LINK->LINK->ok)
            show_alpha(LINK);
         else
            print_error('s', LINK);
      }
      else if (ini[*pos - 1] == 'w' && ini[*pos] == 'o')
      {
         *pos += 2;
         scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
         if (LINK->LINK->ok)
            show_wo(LINK);
         else
            print_error('s', LINK);
      }
      else if (ini[*pos - 1] == 'p' && ini[*pos] == 'r')
      {
         *pos += 2;
         scan_end(ini, pos, length, &LINK->LINK->ok, true, LINK);
         if (LINK->LINK->ok)
            show_precedence(LINK->LINK->syllable_table, LINK);
         else
            print_error('s', LINK);
      }
      else if (ini[*pos - 1] == 'p' && ini[*pos] == 'a')
      {
         *pos += 2;
         show_pairs(ini, pos, length, LINK);
      }
      else if (ini[*pos - 1] == 'a' && ini[*pos] == 's')
      {
         *pos += 2;
         switch (strategie)
         {

          case 1:
            show_short_stat(stdout, kbs_statistic, &V);
            break;

          case 2:
            show_short_stat(stdout, kbm_statistic, &V);
            break;

          case 3:
            show_short_stat(stdout, kbm_statistic, &V);
            break;
         }
      }
      else if (ini[*pos - 1] == 'n' && ini[*pos] == 'r')
      {
         *pos += 2;
         printf("\n\n");
         show_number_rules(ini, pos, length, LINK);
         printf("\n\n");
      }
      else if (ini[*pos - 1] == 'h' && ini[*pos] == 'y')
      {
         *pos += 2;
         show_act_hypo();
      }
      else if (ini[*pos - 1] == 'e' && ini[*pos] == 'x')
      {
         *pos += 2;
         show_act_examples();
      }
      else
         scan_new(ini, pos, length, 's', LINK);
   }
   else
      scan_new(ini, pos, length, 's', LINK);
}  /**SCAN_SHOW**/









eliminate_letter(set_of_rules, rule_number, right_side, LINK)
   regelmenge **set_of_rules;
   int rule_number;
   boolean right_side;
   struct LOC_scan *LINK;
{
   regelmenge *ptr;
   integer i;
   boolean ok;
   regelmenge *rule;
   integer dummy_number;
   statistic_params dummy_statistic;

   if (*set_of_rules == NULL)
      print_set_nil();
   else
   {
      ok = false;
      if (rule_number == 0)
         print_rule_not_exists(0);
      else
      {
         if (rule_number == 1)
         {
            ok = ((right_side
                   && (*set_of_rules)->r.rechts.length == 1
                   && index4((*set_of_rules)->r.links,
                             *(*set_of_rules)->r.rechts.str) == 0)
                  || (!right_side
                      && (*set_of_rules)->r.links.length == 1
                      && index4((*set_of_rules)->r.rechts,
                                *(*set_of_rules)->r.links.str) == 0));
            if (ok)
            {
               rule = *set_of_rules;
               *set_of_rules = (*set_of_rules)->next_x;
               rule->next_x = NULL;
            }
            else if (right_side)
            {
               if ((*set_of_rules)->r.rechts.length != 1)
                  printf(
                    "\007--->>  The righthand side is not a letter !!!\n\n");
               else if (index4((*set_of_rules)->r.links,
                               *(*set_of_rules)->r.rechts.str) != 0)
                  printf(
                    "\007--->>  The righthand side and the lefthand side are not disjoined\n\n");
            }
            else if ((*set_of_rules)->r.links.length != 1)
               printf(
                 "\007--->>  The lefthand side is not a letter !!!\n\n");
            else if (index4((*set_of_rules)->r.rechts,
                            *(*set_of_rules)->r.links.str) != 0)
               printf(
                 "\007--->>  The righthand side and the lefthand side are not disjoined\n\n");
         }
         else
         {
            i = 2;
            ptr = *set_of_rules;
            while (i < rule_number && ptr->next_x != NULL)
            {
               i++;
               ptr = ptr->next_x;
            }
            if (ptr->next_x == NULL)
               print_rule_not_exists(rule_number);
            else
            {
               ok = ((right_side && ptr->next_x->r.rechts.length == 1
                      && index4(ptr->next_x->r.links,
                                *ptr->next_x->r.rechts.str) == 0)
                     || (!right_side
                         && ptr->next_x->r.links.length == 1
                         && index4(ptr->next_x->r.rechts,
                                   *ptr->next_x->r.links.str) == 0));
               if (ok)
               {
                  rule = ptr->next_x;
                  ptr->next_x = ptr->next_x->next_x;
                  rule->next_x = NULL;
               }
               else if (right_side)
               {
                  if (ptr->next_x->r.rechts.length != 1)
                     printf(
                       "\007--->>  The righthand side is not a letter !!!\n\n");
                  else if (index4(ptr->next_x->r.links,
                                  *ptr->next_x->r.rechts.str) != 0)
                     printf(
                       "\007--->>  The righthand side and the lefthand side are not disjoined\n\n");
               }
               else if (ptr->next_x->r.links.length != 1)
                  printf(
                    "\007--->>  The lefthand side is not a letter !!!\n\n");
               else if (index4(ptr->next_x->r.rechts,
                               *ptr->next_x->r.links.str) != 0)
                  printf(
                    "\007--->>  The righthand side and the lefthand side are not disjoined\n\n");
            }
         }

         if (ok)
         {
            if (right_side)
            {
               swap_x_x(&rule->r.links, &rule->r.rechts);
               normalize(rule, *set_of_rules, reduce_strategy,
                         ord_type, LINK->LINK->function_g,
                         LINK->LINK->syllable_table,
                         &dummy_statistic);
               if (go_99)
                  return;
               make_rules(set_of_rules, ord_type, &dummy_number, 1);
               if (go_99)
                  return;
               print_rules(stdout, *set_of_rules,
                           "Current set of rules :", '>',
                           rule_history);
            }
            else
            {
               normalize(rule, *set_of_rules, reduce_strategy,
                         ord_type, LINK->LINK->function_g,
                         LINK->LINK->syllable_table,
                         &dummy_statistic);
               if (go_99)
                  return;
               make_rules(set_of_rules, ord_type, &dummy_number, 1);
               if (go_99)
                  return;
               print_rules(stdout, *set_of_rules,
                           "Current set of rules :", '>',
                           rule_history);
            }
         }

      }
   }
}








scan(ini_, pos, length, ready_, exit_, terminal_, interrupted_, LINK)
   field ini_;
   range pos;
   range length;
   boolean *ready_;
   boolean *exit_;
   boolean *terminal_;
   boolean *interrupted_;
   struct LOC_get_command *LINK;
{  /**SCAN zzzzzzzzzzzz**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 0                   called_by :                           #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. :                                                      #*/
   /*#                                                                   #*/
   /*#      -val. :                                                      #*/
   /*#                                                                   #*/
   /*#     -glob. :                                                      #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description :                                                     #*/
   /*# -----------                                                       #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   struct LOC_scan V;
   boolean val;
   range save_pos;
   boolean save_ready;
   statistic_params dummy_statistic;
   number_list *rule_numbers;
   integer erste_zahl;
   integer rule_number;
   char bb;
   kurz_zkette temp;
   long set[3];
   long set1[3];
   long set2[5];
   long longdummy=0;
   f_n_type dummy;
   int i;

   V.LINK = LINK;
   memcpy(V.ini, ini_, sizeof(field));
   V.ready = ready_;
   V.exit = exit_;
   V.terminal = terminal_;
   V.interrupted = interrupted_;
   val = true;
   *V.exit = false;

   if (V.ini[pos - 1] == '-')
   {
      val = false;
      pos++;
   }

   if (pos <= length)
   {

      if (pos > length - 2)
      {
         if (pos == 1
             && (V.ini[pos - 1] == 'h' || V.ini[pos - 1] == '?'))
         {
            put_help();
         }
         else if (V.ini[pos - 1] != ';')
            print_error(V.ini[pos - 1], &V);
      }
      else
      {

         switch (V.ini[pos - 1])
         {

          case 'a':  /*ac,ah*/
            pos++;
            if (V.ini[pos - 1] == 'c')
            {
               pos++;
               scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               if (LINK->ok)
                  scan_add_comment(V.ini, &pos, length, &V);
               else
                  scan_new(V.ini, &pos, length, 'a', &V);
            }
            else if (V.ini[pos - 1] == 'h')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               if (LINK->ok)
               {
                  scan_number(V.ini, &pos, length, &rule_number,
                              &LINK->ok, &V);
                  if (LINK->ok)
                  {
                     rule_numbers = NULL;
                     if (V.ini[pos - 1] == SLASH)
                        scan_all_numbers(V.ini, &pos, length,
                                         &rule_numbers, &erste_zahl,
                                         &LINK->ok, &V);
                     if (LINK->ok)
                        choose_act_hypo(rule_numbers, rule_number);
                     else
                        scan_new(V.ini, &pos, length, 'a', &V);
                  }
                  else
                     scan_new(V.ini, &pos, length, 'a', &V);
               }
               else
                  scan_new(V.ini, &pos, length, 'a', &V);
            }

            break;

          case 'c':  /*cn,cf,cp,cs,co,ch*/
            pos++;
            if (V.ini[pos - 1] == 'n')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
               if (LINK->ok)
                  mod_screen_numb(18, &choose_norms, val);
               else
                  print_error('c', &V);
            }
            else if (V.ini[pos - 1] == 'f')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               if (LINK->ok)
               {
                  scan_all_numbers(V.ini, &pos, length, &rule_numbers,
                                   &erste_zahl, &LINK->ok, &V);
                  if (LINK->ok)
                  {
                     if (V.ini[pos - 1] != SLASH)
                        comp_fakt(*LINK->set_of_rules, rule_numbers,
                                  erste_zahl);
                     else
                     {
                        pos++;
                        if (pos < length)
                        {
                           if (V.ini[pos - 1] == 'r'
                               && V.ini[pos] == 't')
                           {
                              scan_end(V.ini, &pos, length, &LINK->ok,
                                       true, &V);
                              if (LINK->ok)
                                 comp_fakt(rules_to_reduce,
                                           rule_numbers, erste_zahl);
                              else
                                 scan_new(V.ini, &pos, length, 'c',
                                          &V);
                           }
                           else if (V.ini[pos - 1] == 'r'
                                    && V.ini[pos] == 'r')
                           {
                              scan_end(V.ini, &pos, length, &LINK->ok,
                                       true, &V);
                              if (LINK->ok)
                                 comp_fakt(reduced_rules,
                                           rule_numbers, erste_zahl);
                              else
                                 scan_new(V.ini, &pos, length, 'c',
                                          &V);
                           }
                           else if (V.ini[pos - 1] == 'g'
                                    && V.ini[pos] == 'r')
                           {
                              scan_end(V.ini, &pos, length, &LINK->ok,
                                       true, &V);
                              if (LINK->ok)
                                 comp_fakt(generated_system,
                                           rule_numbers, erste_zahl);
                              else
                                 scan_new(V.ini, &pos, length, 'c',
                                          &V);
                           }
                           else if (V.ini[pos - 1] == 'n'
                                    && V.ini[pos] == 'r')
                           {
                              scan_end(V.ini, &pos, length, &LINK->ok,
                                       true, &V);
                              if (LINK->ok)
                                 comp_fakt(rules_new, rule_numbers,
                                           erste_zahl);
                              else
                                 scan_new(V.ini, &pos, length, 'c',
                                          &V);
                           }
                           else if (V.ini[pos - 1] == 'c'
                                    && V.ini[pos] == 'r')
                           {
                              scan_end(V.ini, &pos, length, &LINK->ok,
                                       true, &V);
                              if (LINK->ok)
                                 comp_fakt(*LINK->set_of_rules,
                                           rule_numbers, erste_zahl);
                              else
                                 scan_new(V.ini, &pos, length, 'c',
                                          &V);
                           }
                           else
                              scan_new(V.ini, &pos, length, 'c', &V);
                        }
                        else
                           scan_new(V.ini, &pos, length, 'c', &V);
                     }
                  }
                  else
                     scan_new(V.ini, &pos, length, 'c', &V);
               }
               else
                  scan_new(V.ini, &pos, length, 'c', &V);
            }
            else if (V.ini[pos - 1] == 'p')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               if (LINK->ok)
               {
                  if (pos < length - 1)
                  {
                     pos++;
                     if (V.ini[pos - 1] == 's' && V.ini[pos] == 'f')
                     {
                        pos++;
                        scan_end(V.ini, &pos, length, &LINK->ok, true,
                                 &V);
                        if (LINK->ok)
                        {
                           if (choose_priority != 1)
                           {
                              choose_priority = 1;
                              aendere_status(21, 3,"sf", 2);
                           }
                        }
                        else
                           print_error('c', &V);
                     }
                     else if (V.ini[pos - 1] == 'l'
                              && V.ini[pos] == 'f')
                     {
                        pos++;
                        scan_end(V.ini, &pos, length, &LINK->ok, true,
                                 &V);
                        if (LINK->ok)
                        {
                           if (choose_priority != 2)
                           {
                              choose_priority = 2;
                              aendere_status(21, 3, "lf", 2);
                           }
                        }
                        else
                           print_error('c', &V);
                     }
                     else
                        scan_new(V.ini, &pos, length, 'c', &V);
                  }
                  else
                     scan_new(V.ini, &pos, length, 'c', &V);
               }
               else
                  scan_new(V.ini, &pos, length, 'c', &V);
            }
            else if (V.ini[pos - 1] == 's')
            {
               pos++;
               scan_strat(V.ini, &pos, length, &V);
            }
            else if (V.ini[pos - 1] == 'h')
               scan_check_hypo(V.ini, &pos, length, &V);
            else if (*V.terminal)
            {
               if (V.ini[pos - 1] == 'o')
               {
                  if (*V.interrupted)
                  {
                     scan_end(V.ini, &pos, length, &LINK->ok, true,
                              &V);
                     if (LINK->ok)
                     {
                        *V.ready = true;
                        pos = length;
                     }
                     else
                        scan_new(V.ini, &pos, length, 'c', &V);
                  }
                  else
                     print_no_start(V.ini, &pos, length);
               }
               else
                  scan_new(V.ini, &pos, length, 'c', &V);
            }
            else
               scan_new(V.ini, &pos, length, 'c', &V);

            break;


          /*da,dn,dr,df*/
          case 'd':
            pos++;
            if (V.ini[pos - 1] == 'a')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
               if (LINK->ok)
                  *LINK->set_of_rules = NULL;
               else
                  scan_new(V.ini, &pos, length, 'd', &V);
            }
            else if (V.ini[pos - 1] == 'n')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
               if (LINK->ok)
                  delete_x_x = val;
               else
                  print_error('d', &V);
            }
            else if (V.ini[pos - 1] == 'r')
            {
               if (!*V.interrupted)
               {
                  scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
                  if (LINK->ok)
                  {
                     scan_all_numbers(V.ini, &pos, length,
                                      &rule_numbers, &erste_zahl,
                                      &LINK->ok, &V);
                     if (LINK->ok)
                     {
                        if (V.ini[pos - 1] != SLASH)
                        {
                           delete_rules(LINK->set_of_rules,
                                        rule_numbers);
                           if (!*V.interrupted)
                           {
                              for (V.i = 1; V.i <= 4; V.i++)
                                 completed_system[V.i - 1] = NULL;
                           }
                        }
                        else
                        {
                           pos++;
                           if (pos < length)
                           {
                              if (V.ini[pos - 1] == 'r'
                                  && V.ini[pos] == 't')
                              {
                                 scan_end(V.ini, &pos, length,
                                          &LINK->ok, true, &V);
                                 if (LINK->ok)
                                    delete_rules(&rules_to_reduce,
                                                 rule_numbers);
                                 else
                                    scan_new(V.ini, &pos, length, 'd',
                                             &V);
                              }
                              else if (V.ini[pos - 1] == 'r'
                                       && V.ini[pos] == 'r')
                              {
                                 scan_end(V.ini, &pos, length,
                                          &LINK->ok, true, &V);
                                 if (LINK->ok)
                                    delete_rules(&reduced_rules,
                                                 rule_numbers);
                                 else
                                    scan_new(V.ini, &pos, length, 'd',
                                             &V);
                              }
                              else if (V.ini[pos - 1] == 'g'
                                       && V.ini[pos] == 'r')
                              {
                                 scan_end(V.ini, &pos, length,
                                          &LINK->ok, true, &V);
                                 if (LINK->ok)
                                    delete_rules(&generated_system,
                                                 rule_numbers);
                                 else
                                    scan_new(V.ini, &pos, length, 'd',
                                             &V);
                              }
                              else if (V.ini[pos - 1] == 'n'
                                       && V.ini[pos] == 'r')
                              {
                                 scan_end(V.ini, &pos, length,
                                          &LINK->ok, true, &V);
                                 if (LINK->ok)
                                    delete_rules(&rules_new,
                                                 rule_numbers);
                                 else
                                    scan_new(V.ini, &pos, length, 'd',
                                             &V);
                              }
                              else if (V.ini[pos - 1] == 'c'
                                       && V.ini[pos] == 'r')
                              {
                                 scan_end(V.ini, &pos, length,
                                          &LINK->ok, true, &V);
                                 if (LINK->ok)
                                 {
                                    delete_rules(LINK->set_of_rules,
                                                 rule_numbers);
                                    if (!*V.interrupted)
                                    {
                                       for (V.i = 1; V.i <= 4; V.i++)
                                          completed_system[V.i - 1] = NULL;
                                    }
                                 }
                                 else
                                    scan_new(V.ini, &pos, length, 'd',
                                             &V);
                              }
                              else
                                 scan_new(V.ini, &pos, length, 'd',
                                          &V);
                           }
                           else
                              scan_new(V.ini, &pos, length, 'd', &V);
                        }
                     }
                     else
                        scan_new(V.ini, &pos, length, 'd', &V);
                  }
                  else
                     scan_new(V.ini, &pos, length, 'd', &V);
               }
               else
                  scan_new(V.ini, &pos, length, 'd', &V);
            }
            else if (V.ini[pos - 1] == 'f')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               if (LINK->ok)
               {
                  scan_fname(f_name, V.ini, &pos, length, false, &V);
                  /*f_name:=SUBSTR4(ini,pos+1,length-pos-1);*/
                  if (index2(f_name, '*') != 0)
                  {
                     pos = length + 1;
                     for ( i = 0; f_name[i] != '\0' && f_name[i] != ' '; i++ )
                        dummy[i] = f_name[i];
                     dummy[i] = '\0';
                     scan_system_cmd(dummy, 3);
                  }
                  else
                  {
                     V.context = 0;
                     V.retcode = find_file(f_name, V.file_found, ".rul" );
                     pos = length + 1;
                     if (V.retcode & 1)
                        scan_system_cmd(V.file_found, 3);
                     else if (V.retcode == 98962)
                     {
                        printf("\007--->>  ERROR: ");
                        printf("file %-1s", V.file_found);
                        printf("     does not exist\n\n");
                     }
                     else
                     {
                        printf("\007--->>  ERROR: ");
                        printf("incorrect filename\n\n");
                     }
                  }
               }
               else
                  print_error('d', &V);
            }
            else
               scan_new(V.ini, &pos, length, 'd', &V);

            break;


          case 'e':  /*ec,ep,es,en,el*/
            pos++;
            if (pos < length)
            {

               if (V.ini[pos - 1] == 'c')
               {
                  scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
                  if (LINK->ok)
                     echo_mode = val;
                  else
                     print_error('e', &V);
               }
               else if (V.ini[pos - 1] == 'p')
               {
                  /*if interrupted then */
                  save_status(&undo_list, LINK->alphabet,
                              LINK->function_g, LINK->syllable_table,
                              *LINK->set_of_rules, postponing_set,
                              *LINK->h_ptr1, *LINK->h_ptr2,
                              *LINK->h_ptr3);
                  get_precedence(LINK->alphabet, *V.terminal,
                                 LINK->syllable_table, 0, &V);
                  if (go_99)
                     return;
               }
               else if (V.ini[pos - 1] == 's')
               {
                  /*if interrupted then */
                  save_status(&undo_list, LINK->alphabet,
                              LINK->function_g, LINK->syllable_table,
                              *LINK->set_of_rules, postponing_set,
                              *LINK->h_ptr1, *LINK->h_ptr2,
                              *LINK->h_ptr3);
                  get_rl_status(LINK->alphabet, *V.terminal,
                                rl_status, 0, &V);
                  if (go_99)
                     return;
               }
               else if (V.ini[pos - 1] == 'n')
               {
                  scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
                  if (LINK->ok)
                  {
                     if (!*V.interrupted)
                     {
                        *V.exit = true;
                        pos = length;
                     }
                     else
                        print_interrupt();
                  }
                  else
                     scan_new(V.ini, &pos, length, 'e', &V);
               }
               else if (V.ini[pos - 1] == 'l')
               {
                  scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
                  if (LINK->ok)
                  {
                     scan_number(V.ini, &pos, length, &rule_number,
                                 &LINK->ok, &V);
                     if (LINK->ok)
                     {
                        if (V.ini[pos - 1] != SLASH)
                        {
                           if (*V.interrupted)
                              status_changed = true;
                           eliminate_letter(LINK->set_of_rules,
                                            rule_number, true, &V);
                        }
                        else
                        {
                           pos++;
                           if (pos < length)
                           {
                              if (V.ini[pos - 1] == 'r'
                                  && V.ini[pos] == 'i')
                              {
                                 scan_end(V.ini, &pos, length,
                                          &LINK->ok, true, &V);
                                 if (LINK->ok)
                                 {
                                    if (*V.interrupted)
                                       status_changed = true;
                                    eliminate_letter(LINK->set_of_rules,
                                                     rule_number,
                                                     true, &V);
                                 }
                                 else
                                    scan_new(V.ini, &pos, length, 'n',
                                             &V);
                              }
                              else if (V.ini[pos - 1] == 'l'
                                       && V.ini[pos] == 'e')
                              {
                                 scan_end(V.ini, &pos, length,
                                          &LINK->ok, true, &V);
                                 if (LINK->ok)
                                 {
                                    if (*V.interrupted)
                                       status_changed = true;
                                    eliminate_letter(LINK->set_of_rules,
                                                     rule_number,
                                                     false, &V);
                                 }
                                 else
                                    print_error('e', &V);
                              }
                              else
                                 scan_new(V.ini, &pos, length, 'e',
                                          &V);
                           }
                           else
                              print_error('e', &V);
                        }
                     }
                     else
                        scan_new(V.ini, &pos, length, 'e', &V);
                  }
                  else
                     print_error('e', &V);
               }
               else
                  scan_new(V.ini, &pos, length, 'e', &V);

            }
            else
               scan_new(V.ini, &pos, length, 'e', &V);
            break;


          case 'f':  /*fr*/
            pos++;
            if (pos < length)
            {
               if (V.ini[pos - 1] == 'r')
               {
                  scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
                  if (LINK->ok)
                  {
                     scan_all_numbers(V.ini, &pos, length,
                                      &rule_numbers, &erste_zahl,
                                      &LINK->ok, &V);
                     if (LINK->ok)
                     {
                        if (V.ini[pos - 1] != SLASH)
                           fakt_rules(LINK->set_of_rules,
                                      rule_numbers);
                        else
                        {
                           pos++;
                           if (pos < length)
                           {
                              if (V.ini[pos - 1] == 'r'
                                  && V.ini[pos] == 't')
                              {
                                 scan_end(V.ini, &pos, length,
                                          &LINK->ok, true, &V);
                                 if (LINK->ok)
                                    fakt_rules(&rules_to_reduce,
                                               rule_numbers);
                                 else
                                    scan_new(V.ini, &pos, length, 'f',
                                             &V);
                              }
                              else if (V.ini[pos - 1] == 'r'
                                       && V.ini[pos] == 'r')
                              {
                                 scan_end(V.ini, &pos, length,
                                          &LINK->ok, true, &V);
                                 if (LINK->ok)
                                    fakt_rules(&reduced_rules,
                                               rule_numbers);
                                 else
                                    scan_new(V.ini, &pos, length, 'f',
                                             &V);
                              }
                              else if (V.ini[pos - 1] == 'g'
                                       && V.ini[pos] == 'r')
                              {
                                 scan_end(V.ini, &pos, length,
                                          &LINK->ok, true, &V);
                                 if (LINK->ok)
                                    fakt_rules(&generated_system,
                                               rule_numbers);
                                 else
                                    scan_new(V.ini, &pos, length, 'f',
                                             &V);
                              }
                              else if (V.ini[pos - 1] == 'n'
                                       && V.ini[pos] == 'r')
                              {
                                 scan_end(V.ini, &pos, length,
                                          &LINK->ok, true, &V);
                                 if (LINK->ok)
                                    fakt_rules(&rules_new,
                                               rule_numbers);
                                 else
                                    scan_new(V.ini, &pos, length, 'f',
                                             &V);
                              }
                              else if (V.ini[pos - 1] == 'c'
                                       && V.ini[pos] == 'r')
                              {
                                 scan_end(V.ini, &pos, length,
                                          &LINK->ok, true, &V);
                                 if (LINK->ok)
                                    fakt_rules(LINK->set_of_rules,
                                               rule_numbers);
                                 else
                                    scan_new(V.ini, &pos, length, 'f',
                                             &V);
                              }
                              else
                                 scan_new(V.ini, &pos, length, 'f',
                                          &V);
                           }
                           else
                              scan_new(V.ini, &pos, length, 'f', &V);
                        }
                     }
                     else
                        scan_new(V.ini, &pos, length, 'f', &V);
                  }
                  else
                     scan_new(V.ini, &pos, length, 'f', &V);
               }
               else
                  scan_new(V.ini, &pos, length, 'f', &V);
            }
            else
               scan_new(V.ini, &pos, length, 'f', &V);
            break;

          case 'g':  /*gh*/
            pos++;

            if (V.ini[pos - 1] == 'h')
            {
               pos++;
               scan_generate_hypo(V.ini, &pos, length, &V);
            }
            break;

          case '?':
            put_help();
            break;


          case 'h':  /*hi,hs,h*/
            pos++;

            if (V.ini[pos - 1] == 'i')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
               if (LINK->ok)
                  rule_history = val;
               else
                  print_error('h', &V);
            }
            else if (V.ini[pos - 1] == 's')
            {
               pos++;
               scan_hypo_strat(V.ini, &pos, length, &V);
            }
            else
            {
               while (pos < length && islower(V.ini[pos - 1]))
                  pos++;
               if (V.ini[pos - 1] == ';')
               {
                  put_help();
               }
               else if (V.ini[pos - 1] == SLASH)
               {
                  pos++;
                  if (pos < length)
                  {
                     if (V.ini[pos - 1] == 'b' && V.ini[pos] == 'r')
                     {
                        pos += 2;
                        scan_end(V.ini, &pos, length, &LINK->ok, true,
                                 &V);
                        if (LINK->ok)
                        {
                           put_help_brief();
                        }
                        else
                           print_error('h', &V);
                     }
                     else
                        print_error('h', &V);
                  }
               }
               else if (V.ini[pos - 1] == ':')
               {
                  pos++;
                  scan_help(V.ini, &pos, length, &V);
               }
               else
               {
                  print_error('h', &V);
                  while (pos < length && V.ini[pos - 1] != ';')
                     pos++;
               }
            }

            break;




          case 'i':  /*in,ip,is,ir*/
            pos++;
            if (V.ini[pos - 1] == 'n')
            {
               if (*V.terminal)
               {
                  scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
                  if (LINK->ok)
                     mod_screen_numb(60, &interrupt, val);
                  else
                     print_error('i', &V);
               }
               else
               {

                  scan_new(V.ini, &pos, length, 'i', &V);
               }
            }
            else if (V.ini[pos - 1] == 'p')
            {
               pos++;
               scan_incomp_pairs(V.ini, &pos, length, &V);
            }
            else if (V.ini[pos - 1] == 's')
            {
               pos++;
               scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               if (LINK->ok)
               {
                  scan_number(V.ini, &pos, length, &inter_steps,
                              &LINK->ok, &V);
                  if (LINK->ok)
                  {
                     inttostring(temp, inter_steps, 5);
                     aendere_status(64, 3, temp, 5);
                  }
                  else
                     scan_new(V.ini, &pos, length, 'i', &V);
               }
               else
                  scan_new(V.ini, &pos, length, 'i', &V);
            }
            else if (V.ini[pos - 1] == 'r')
            {
               scan_add_rules(V.ini, &pos, length, &V);
               if (go_99)
                  return;
            }
            break;



          case 'm':  /*ms,mr,mn,mp*/
            pos++;
            if (V.ini[pos - 1] == 's')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
               if (LINK->ok)
                  mod_screen_numb(48, &minimize_statistic, val);
            }
            else if (V.ini[pos - 1] == 'r')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
               if (LINK->ok)
               {
                  if (*V.interrupted && number_elim_pairs > 0
                      && strategie == 1
                      && (pair_criteria == 5 || pair_criteria == 6)
                      && !minimize_rules && val)
                  {
                     printf(
                       "--->>  It is not allowed to change from   -MR   to   MR   \n");
                     printf(
                       "--->>  if the pair_criteria OP or PO are chosen !!!\n");
                  }
                  else
                     mod_screen_numb(12, &minimize_rules, val);
               }
               else
                  print_error('m', &V);
            }
            else if (V.ini[pos - 1] == 'n')
            {
               pos++;
               scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               if (LINK->ok)
               {
                  scan_number(V.ini, &pos, length, &maximum,
                              &LINK->ok, &V);
                  if (LINK->ok)
                  {
                     inttostring(temp, maximum, 6);
                     aendere_status(71, 3, temp, 6);
                  }
                  else
                     scan_new(V.ini, &pos, length, 'm', &V);
               }
               else
                  scan_new(V.ini, &pos, length, 'm', &V);
            }
            else if (V.ini[pos - 1] == 'p')
            {
               pos++;
               scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               if (LINK->ok)
               {
                  scan_number(V.ini, &pos, length, &max_pairs,
                              &LINK->ok, &V);
                  if (LINK->ok)
                  {
                     inttostring(temp, max_pairs, 6);
                     aendere_status(79, 3, temp, 6);
                  }
                  else
                     scan_new(V.ini, &pos, length, 'm', &V);
               }
               else
                  scan_new(V.ini, &pos, length, 'm', &V);
            }
            else
               scan_new(V.ini, &pos, length, 'm', &V);

            break;



          case 'n':  /*nw,no,na,np,nl,nr,ns*/
            pos++;
            if (V.ini[pos - 1] == 'w')
            {
               get_value(LINK->function_g, LINK->alphabet, &V);
               make_rules(LINK->set_of_rules, ord_type, &number_rules,
                          1);
               if (go_99)
                  return;
               weights_defined = true;
            }
            else if (V.ini[pos - 1] == 'o')
            {
               get_ro_value(ro, LINK->alphabet, &V);
               make_rules(LINK->set_of_rules, ord_type, &number_rules,
                          1);
               if (go_99)
                  return;
               ro_defined = true;
            }
            else if (V.ini[pos - 1] == 'a')
            {
               if (ord_type != 2)
                  scan_alp(V.ini, &pos, length, &V);
               else
               {
                  printf(
                    "--->>  Changing the alphabet is impossible : wo=2 !!!\n\n");
                  scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
                  pos += 3;
                  scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
               }
            }
            else if (V.ini[pos - 1] == 'p')
            {
               /*if interrupted then*/
               save_status(&undo_list, LINK->alphabet,
                           LINK->function_g, LINK->syllable_table,
                           *LINK->set_of_rules, postponing_set,
                           *LINK->h_ptr1, *LINK->h_ptr2,
                           *LINK->h_ptr3);
               scan_precedence(V.ini, &pos, length,
                               LINK->syllable_table, &V);
               if (go_99)
                  return;
            }
            else if (V.ini[pos - 1] == 'l')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
               if (LINK->ok)
                  mod_screen_numb(51, &norm_listing, val);
               else
                  print_error('n', &V);
            }
            else if (V.ini[pos - 1] == 'r')
            {
               scan_new_rules(V.ini, &pos, length, &V);
               if (go_99)
                  return;
            }
            else if (V.ini[pos - 1] == 's')
            {
               pos++;
               scan_norm_strat(V.ini, &pos, length, &V);
            }
            else
               scan_new(V.ini, &pos, length, 'n', &V);


            break;



          case 'o':  /*os*/
            pos++;
            if (V.ini[pos - 1] == 's')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
               if (LINK->ok)
                  mod_screen_numb(45, &overlap_statistic, val);
               else
                  print_error('o', &V);
            }
            else
               scan_new(V.ini, &pos, length, 'o', &V);
            break;

          case 'p':  /*pc,pl,pr,pf,pp,ps*/
            pos++;
            if (V.ini[pos - 1] == 'c')
            {
               pos++;
               scan_pair_criteria(V.ini, &pos, length, &V);
            }
            else if (V.ini[pos - 1] == 'l')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
               if (LINK->ok)
                  mod_screen_numb(54, &pair_listing, val);
               else
                  print_error('p', &V);
            }
            else if (V.ini[pos - 1] == 'r')
            {
               pos++;
               scan_slash(V.ini, &pos, length, &LINK->ok, &V);
               if (LINK->ok)
               {
                  if (V.ini[pos - 1] == SLASH)
                  {
                     pos++;
                     if (pos < length)
                     {
                        if (V.ini[pos - 1] == 'b' && V.ini[pos] == 'r')
                        {
                           pos += 2;
                           scan_end(V.ini, &pos, length, &LINK->ok,
                                    true, &V);
                           if (LINK->ok)
                           {
                              mod_screen_numb(57, &diagramm, val);
                              if (val)
                              {
                                 protocol_steps = false;
                                 diagramm = true;
                              }
                              else
                              {
                                 protocol_steps = false;
                                 diagramm = false;
                              }
                           }
                           else
                              print_error('p', &V);
                        }
                        else
                           print_error('p', &V);
                     }
                     else
                        print_error('p', &V);
                  }
                  else
                  {
                     mod_screen_numb(57, &protocol_steps, val);
                     if (val)
                     {
                        protocol_steps = true;
                        diagramm = false;
                     }
                     else
                     {
                        protocol_steps = false;
                        diagramm = false;
                     }
                  }
               }
               else
                  print_error('p', &V);
            }
            else if (V.ini[pos - 1] == 'f')
            {
               pos++;
               scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               if (LINK->ok)
                  print_file(V.ini, &pos, length, &V);
               else
                  scan_new(V.ini, &pos, length, 'p', &V);
            }
            else if (V.ini[pos - 1] == 'p')
            {
               pos++;
               scan_slash(V.ini, &pos, length, &LINK->ok, &V);
               if (LINK->ok)
               {
                  if (!*V.interrupted)
                     print_prot_stat(V.ini, &pos, length, true, &V);
                  else
                     print_not_completed();
               }
               else
                  scan_new(V.ini, &pos, length, 'p', &V);
            }
            else if (V.ini[pos - 1] == 's')
            {
               pos++;
               save_pos = pos;
               scan_slash(V.ini, &pos, length, &LINK->ok, &V);
               if (LINK->ok)
               {
                  if (!*V.interrupted)
                     print_prot_stat(V.ini, &pos, length, false, &V);
                  else
                     print_not_completed();
               }
               else
               {
                  pos = save_pos;
                  scan_pair_strat(V.ini, &pos, length, &V);
               }
            }
            else
               scan_new(V.ini, &pos, length, 'p', &V);


            break;




          case 'r':  /*rs,rt,rf,ru,rr*/
            pos++;
            if (V.ini[pos - 1] == 's')
            {
               pos++;
               scan_red_strat(V.ini, &pos, length, &V);
            }
            else if (V.ini[pos - 1] == 't')
            {
               pos++;
               scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
               if (LINK->ok)
                  mod_screen_numb(30, &reduce_test, val);
               else
                  scan_new(V.ini, &pos, length, 'r', &V);
            }
            else if (V.ini[pos - 1] == 'f' && *V.terminal)
            {
               pos++;
               scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               if (LINK->ok)
               {
                  save_ready = *V.ready;
                  *V.ready = false;
                  scan_read(V.ini, &pos, length, &V);
                  *V.ready = (save_ready || *V.ready);
               }
               else
                  scan_new(V.ini, &pos, length, 'r', &V);
            }
            else if (V.ini[pos - 1] == 'u')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
               if (LINK->ok)
               {
                  if (!*V.interrupted)
                  {
                     pos = length;
                     *V.ready = true;
                     /*if interrupted then*/
                     save_status(&undo_list, LINK->alphabet,
                                 LINK->function_g,
                                 LINK->syllable_table,
                                 *LINK->set_of_rules, postponing_set,
                                 *LINK->h_ptr1, *LINK->h_ptr2,
                                 *LINK->h_ptr3);
                  }
                  else
                     print_interrupt();
               }
               else
                  scan_new(V.ini, &pos, length, 'r', &V);
            }
            else if (V.ini[pos - 1] == 'r')
            {
               scan_slash(V.ini, &pos, length, &LINK->ok, &V);
               if (LINK->ok)
               {
                  if (V.ini[pos - 1] != SLASH)
                  {
                     reduced_rules = copy_of_set(rules_to_reduce);
                     normalize(*LINK->set_of_rules, reduced_rules,
                               reduce_strategy, ord_type,
                               LINK->function_g, LINK->syllable_table,
                               &dummy_statistic);
                     if (go_99)
                        return;
                     make_rules(&reduced_rules, ord_type,
                                &V.dummy_number, 1);
                     if (go_99)
                        return;
                     print_rules(stdout, reduced_rules,
                                 "Reduced rules (by CR) :", '>',
                                 false);
                  }
                  else if (pos <= length - 2)
                  {
                     if (V.ini[pos] == 'c' && V.ini[pos + 1] == 'r')
                     {
                        pos += 2;
                        scan_end(V.ini, &pos, length, &LINK->ok, true,
                                 &V);
                        if (LINK->ok)
                        {
                           reduced_rules = copy_of_set(rules_to_reduce);
                           normalize(*LINK->set_of_rules,
                                     reduced_rules, reduce_strategy,
                                     ord_type, LINK->function_g,
                                     LINK->syllable_table,
                                     &dummy_statistic);
                           if (go_99)
                              return;
                           make_rules(&reduced_rules, ord_type,
                                      &V.dummy_number, 1);
                           if (go_99)
                              return;
                           print_rules(stdout, reduced_rules,
                                       "Reduced rules (by CR) :", '>',
                                       false);
                        }
                        else
                           scan_new(V.ini, &pos, length, 'r', &V);
                     }
                     else if (V.ini[pos] == 'g'
                              && V.ini[pos + 1] == 'r')
                     {
                        pos += 2;
                        scan_end(V.ini, &pos, length, &LINK->ok, true,
                                 &V);
                        if (LINK->ok)
                        {
                           reduced_rules = copy_of_set(rules_to_reduce);
                           normalize(generated_system, reduced_rules,
                                     reduce_strategy, ord_type,
                                     LINK->function_g,
                                     LINK->syllable_table,
                                     &dummy_statistic);
                           if (go_99)
                              return;
                           make_rules(&reduced_rules, ord_type,
                                      &V.dummy_number, 1);
                           if (go_99)
                              return;
                           print_rules(stdout, reduced_rules,
                                       "Reduced rules (by GR) :", '>',
                                       false);
                        }
                        else
                           scan_new(V.ini, &pos, length, 'r', &V);
                     }
                     else
                        scan_new(V.ini, &pos, length, 'r', &V);
                  }
                  else
                     scan_new(V.ini, &pos, length, 'r', &V);
               }
               else
                  scan_new(V.ini, &pos, length, 'r', &V);
            }
            else
               scan_new(V.ini, &pos, length, 'r', &V);
            break;


          case 's':  /*sr,se,sh,sa,st*/
            pos++;
            if (V.ini[pos - 1] == 'r')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, true, &V);
               if (LINK->ok)
                  mod_screen_numb(9, &sort_rules, val);
               else
                  print_error('s', &V);
            }
            else if (V.ini[pos - 1] == 'e')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               if (LINK->ok)
               {
                  scan_all_numbers(V.ini, &pos, length, &rule_numbers,
                                   &erste_zahl, &LINK->ok, &V);
                  if (LINK->ok)
                  {
                     if (V.ini[pos - 1] != SLASH)
                        comp_fakt_strukt(*LINK->set_of_rules,
                                         rule_numbers, erste_zahl);
                     else
                     {
                        pos++;
                        if (pos < length)
                        {
                           if (V.ini[pos - 1] == 'r'
                               && V.ini[pos] == 't')
                           {
                              scan_end(V.ini, &pos, length, &LINK->ok,
                                       true, &V);
                              if (LINK->ok)
                                 comp_fakt_strukt(rules_to_reduce,
                                                  rule_numbers,
                                                  erste_zahl);
                              else
                                 scan_new(V.ini, &pos, length, 's',
                                          &V);
                           }
                           else if (V.ini[pos - 1] == 'r'
                                    && V.ini[pos] == 'r')
                           {
                              scan_end(V.ini, &pos, length, &LINK->ok,
                                       true, &V);
                              if (LINK->ok)
                                 comp_fakt_strukt(reduced_rules,
                                                  rule_numbers,
                                                  erste_zahl);
                              else
                                 scan_new(V.ini, &pos, length, 's',
                                          &V);
                           }
                           else if (V.ini[pos - 1] == 'g'
                                    && V.ini[pos] == 'r')
                           {
                              scan_end(V.ini, &pos, length, &LINK->ok,
                                       true, &V);
                              if (LINK->ok)
                                 comp_fakt_strukt(generated_system,
                                                  rule_numbers,
                                                  erste_zahl);
                              else
                                 scan_new(V.ini, &pos, length, 's',
                                          &V);
                           }
                           else if (V.ini[pos - 1] == 'n'
                                    && V.ini[pos] == 'r')
                           {
                              scan_end(V.ini, &pos, length, &LINK->ok,
                                       true, &V);
                              if (LINK->ok)
                                 comp_fakt_strukt(rules_new,
                                                  rule_numbers,
                                                  erste_zahl);
                              else
                                 scan_new(V.ini, &pos, length, 's',
                                          &V);
                           }
                           else if (V.ini[pos - 1] == 'c'
                                    && V.ini[pos] == 'r')
                           {
                              scan_end(V.ini, &pos, length, &LINK->ok,
                                       true, &V);
                              if (LINK->ok)
                                 comp_fakt_strukt(*LINK->set_of_rules,
                                                  rule_numbers,
                                                  erste_zahl);
                              else
                                 scan_new(V.ini, &pos, length, 's',
                                          &V);
                           }
                           else
                              scan_new(V.ini, &pos, length, 's', &V);
                        }
                        else
                           scan_new(V.ini, &pos, length, 's', &V);
                     }
                  }
                  else
                     scan_new(V.ini, &pos, length, 's', &V);
               }
               else
                  scan_new(V.ini, &pos, length, 's', &V);
            }
            else if (V.ini[pos - 1] == 'h')
            {
               pos++;
               P_addset(P_expset(set1, longdummy), SLASH);
               scan_optional_char(V.ini, &pos, length,
                                  P_addset(P_expset(set, longdummy), ':'),
                                  P_addset(set1, ';'), &bb, &V);
               if (bb == ';')
               {
                  schreibe_auf();
                  print_rules(stdout, *LINK->set_of_rules,
                              "Current set of rules :", '>',
                              rule_history);
               }
               else if (bb == ':')
                  scan_show(V.ini, &pos, length, &V);
               else
                  scan_new(V.ini, &pos, length, 's', &V);
            }
            else if (V.ini[pos - 1] == 'a')
            {
               pos++;
               scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               if (LINK->ok)
                  scan_save(V.ini, &pos, length, &V);
               else
                  scan_new(V.ini, &pos, length, 's', &V);
            }
            else if (V.ini[pos - 1] == 's')
            {
               /*if interrupted then*/
               save_status(&undo_list, LINK->alphabet,
                           LINK->function_g, LINK->syllable_table,
                           *LINK->set_of_rules, postponing_set,
                           *LINK->h_ptr1, *LINK->h_ptr2,
                           *LINK->h_ptr3);
               scan_rl_status(V.ini, &pos, length, rl_status, &V);
               if (go_99)
                  return;
            }
            else if (*V.terminal)
            {
               if (V.ini[pos - 1] == 't')
               {
                  if (*V.interrupted)
                  {
                     scan_end(V.ini, &pos, length, &LINK->ok, true,
                              &V);
                     if (LINK->ok)
                     {
                        *V.exit = true;
                        pos = length;
                     }
                     else
                        scan_new(V.ini, &pos, length, 's', &V);
                  }
                  else
                     print_no_start(V.ini, &pos, length);
               }
               else
                  scan_new(V.ini, &pos, length, 's', &V);
            }
            else
               scan_new(V.ini, &pos, length, 's', &V);


            break;

          case 't':  /*tr,te,th,tt,tf*/
            pos++;
            if (V.ini[pos - 1] == 'r')
            {
               pos++;
               scan_take_rules(V.ini, &pos, length, &V);
            }
            else if (V.ini[pos - 1] == 'e')
               scan_take_example(V.ini, &pos, length, &V);
            else if (V.ini[pos - 1] == 'h')
            {
               pos++;
               scan_tietze_handling(V.ini, &pos, length, &V);
               if (!*V.interrupted)
               {
                  for (V.i = 1; V.i <= 4; V.i++)
                     completed_system[V.i - 1] = NULL;
               }
            }
            else if (V.ini[pos - 1] == 't')
            {
               if (*LINK->set_of_rules == NULL)
               {
                  printf("\007--->>  Current set of rules is empty !!!\n");
                  printf("--->>  Please enter :  NR:<integer>  !!!\n\n");
                  scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               }
               else
               {
                  pos++;
                  /*if interrupted then*/
                  save_status(&undo_list, LINK->alphabet,
                              LINK->function_g, LINK->syllable_table,
                              *LINK->set_of_rules, postponing_set,
                              *LINK->h_ptr1, *LINK->h_ptr2,
                              *LINK->h_ptr3);
                  scan_tietze_transf(V.ini, &pos, length,
                                     LINK->syllable_table, &V);
                  if (go_99)
                     return;
               }
            }
            else if (V.ini[pos - 1] == 'f')
            {
               scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
               if (LINK->ok)
               {
                  scan_fname(f_name, V.ini, &pos, length, false, &V);
                  /*f_name:=SUBSTR4(ini,pos+1,length-pos-1);*/
                  V.context = 0;
                  V.retcode = find_file(f_name, V.file_found, ".rul" );
                  pos = length + 1;
                  if (V.retcode & 1)
                     scan_system_cmd(V.file_found, 4);
                  else if (V.retcode == 98962)
                  {
                     printf("\007--->>  ERROR: ");
                     printf("file %-1s", V.file_found);
                     printf("     does not exist\n\n");
                  }
                  else
                  {
                     printf("\007--->>  ERROR: ");
                     printf("incorrect filename\n\n");
                  }
               }
               else
                  print_error('t', &V);
            }
            else
               scan_new(V.ini, &pos, length, 't', &V);


            break;



          case 'u':  /*un*/
            pos++;
            if (V.ini[pos - 1] == 'n')
            {   /*undo*/
               pos++;
               if (undo_list != NULL)
                  *LINK->undo = true;
               restore_status(&undo_list, LINK->alphabet,
                              LINK->function_g, LINK->syllable_table,
                              LINK->set_of_rules, &postponing_set,
                              LINK->h_ptr1, LINK->h_ptr2,
                              LINK->h_ptr3);
               if (!*V.interrupted)
               {
                  make_rules(LINK->set_of_rules, ord_type,
                             &number_rules, 1);
                  if (go_99)
                     return;
               }
            }
            else
               scan_new(V.ini, &pos, length, 'u', &V);
            break;

          case 'x':  /*xx*/
            pos++;
            if (pos < length - 1)
            {
               if (V.ini[pos - 1] == 'x')
               {
                  pos++;
                  scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
                  if (LINK->ok)
                  {
                     if (pos < length - 2)
                     {
                        if (V.ini[pos] == 'l' && V.ini[pos + 1] == 'r')
                        {
                           if (lex_ord_dir == 2)
                           {
                              if (*V.interrupted)
                                 printf(
                                   "\n\n--->>  Impossible now !!!\n\n\n");
                              else
                              {
                                 lex_ord_dir = 1;
                                 make_rules(LINK->set_of_rules,
                                            ord_type, &number_rules,
                                            1);
                                 if (go_99)
                                    return;
                              }
                           }
                        }
                        else if (V.ini[pos] == 'r'
                                 && V.ini[pos + 1] == 'l')
                        {
                           if (lex_ord_dir == 1)
                           {
                              if (*V.interrupted)
                                 printf(
                                   "\n\n--->>  Impossible now !!!\n\n\n");
                              else
                              {
                                 lex_ord_dir = 2;
                                 make_rules(LINK->set_of_rules,
                                            ord_type, &number_rules,
                                            1);
                                 if (go_99)
                                    return;
                              }
                           }
                        }
                        pos += 3;
                        scan_end(V.ini, &pos, length, &LINK->ok, true,
                                 &V);
                     }
                     else
                        scan_new(V.ini, &pos, length, 'x', &V);
                  }
                  else
                     scan_new(V.ini, &pos, length, 'x', &V);
               }
               else
                  scan_new(V.ini, &pos, length, 'x', &V);
            }
            else
               scan_new(V.ini, &pos, length, 'x', &V);
            break;



          case 'w':  /*wo*/
            pos++;
            if (pos < length - 1)
            {
               if (V.ini[pos - 1] == 'o')
               {
                  pos++;
                  scan_end(V.ini, &pos, length, &LINK->ok, false, &V);
                  if (LINK->ok)
                  {
                     if (pos < length - 1)
                     {
                        if (V.ini[pos] >= '1' && V.ini[pos] <= '5'
                            && V.ini[pos + 1] == ';')
                        {
                           if (V.ini[pos] == 2 + '0'
                               && !P_setequal(LINK->alphabet,
                                 (P_addset(P_expset(set2, longdummy), 'a'),
                                  P_addset(set2, 'b'))))
                           {
                              printf(
                                "--->>  wo=2 is only possible with alphabet={a,b} !!!\n\n");
                              pos += 2;
                           }
                           else
                           {
                              if (ord_type != V.ini[pos] - '0')
                                 ord_type = V.ini[pos] - '0';
                              if ((int)ord_type == 3
                                  && (!*V.terminal
                                      || !weights_defined))
                                 get_value(LINK->function_g,
                                           LINK->alphabet, &V);
                              if ((int)ord_type == 5
                                  && (!*V.terminal
                                      || !weights_defined))
                                 get_value(LINK->function_g,
                                           LINK->alphabet, &V);
                              if ((int)ord_type == 5
                                  && (!*V.terminal || !ro_defined))
                                 get_ro_value(ro, LINK->alphabet, &V);
                              make_rules(LINK->set_of_rules, ord_type,
                                         &number_rules, 1);
                              if (go_99)
                                 return;
                              if (*V.interrupted)
                                 status_changed = true;
                              inttostring(temp, ord_type, 1);
                              aendere_status(6, 3, temp, 1);
                              pos += 2;
                           }
                        }
                        else
                           scan_new(V.ini, &pos, length, 'w', &V);
                     }
                     else
                        scan_new(V.ini, &pos, length, 'w', &V);
                  }
                  else
                     scan_new(V.ini, &pos, length, 'w', &V);
               }
               else
                  scan_new(V.ini, &pos, length, 'w', &V);
            }
            else
               scan_new(V.ini, &pos, length, 'w', &V);
            break;

          default:
            scan_new(V.ini, &pos, length, V.ini[pos - 1], &V);

            break;
         }
         pos++;
         if (!*V.exit)
            scan(V.ini, pos, length, V.ready, V.exit, V.terminal,
                 V.interrupted, LINK);
      }
   }












   /*vorlaeufig*/







   /*begin
     SCAN_END(ini,pos,length,ok,true);
     if ok then
        MOD_SCREEN_NUMB(66,protocol_steps,val)
     else PRINT_ERROR('p');
     end*/


}  /**SCAN zzzzzzzzzzz**/





read_file(ready, exit, terminal, interrupted, LINK)
   boolean *ready;
   boolean *exit;
   boolean *terminal;
   boolean *interrupted;
   struct LOC_get_command *LINK;
{  /**READ_FILE**/
   range j;

   while (!P_eof(infile) && !*ready && !*exit)
   {
      P_readlnpaoc(infile, LINK->ini, sizeof(field));
      standardize_input(LINK->ini, &j, LINK);
      scan(LINK->ini, 1, j - 1, ready, exit, terminal, interrupted,
           LINK);
      if (go_99)
         return;
   }
   if (P_eof(infile))
   {
      *terminal = true;
      if (infile != NULL)
         fclose(infile);
      infile = NULL;
   }
}  /**READ_FILE**/










get_command(ready_, exit, terminal, interrupted_, set_of_rules_,
            pairs_, akt_alphabet_, alphabet_, function_g_,
            syllable_table_, undo_, h_ptr1_, h_ptr2_, h_ptr3_)
   boolean *ready_;
   boolean *exit;
   boolean *terminal;
   boolean *interrupted_;
   regelmenge **set_of_rules_;
   list_of_crit_words **pairs_;
   type_of_sigma akt_alphabet_;
   type_of_sigma alphabet_;
   g_type function_g_;
   table syllable_table_;
   boolean *undo_;
   regelmenge **h_ptr1_;
   regelmenge **h_ptr2_;
   regelmenge **h_ptr3_;
{  /**GET_COMMAND**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : ready, exit, terminal,                               **/
   /**              set_of_rules, akt_alphabet, alphabet, function_g     **/
   /**                                                                   **/
   /**     -glob.:  input, infile                                        **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : GET_COMMAND liest in Abhaengigkeit von 'terminal'   **/
   /** -----------   eine Zeile von 'input' oder 'infile' ein, scanned   **/
   /**               und interpretiert sie.'                             **/
   /**                                                                   **/
   /***********************************************************************/
   struct LOC_get_command V;
   range j;







   V.ready = ready_;
   V.interrupted = interrupted_;
   V.set_of_rules = set_of_rules_;
   V.pairs = pairs_;
   V.akt_alphabet = akt_alphabet_;
   V.alphabet = alphabet_;
   V.function_g = function_g_;
   V.syllable_table = syllable_table_;
   V.undo = undo_;
   V.h_ptr1 = h_ptr1_;
   V.h_ptr2 = h_ptr2_;
   V.h_ptr3 = h_ptr3_;
   *V.ready = false;
   *exit = false;
   if (*terminal)
   {
      printf("CMD>>  ");
      P_readlnpaoc(stdin, V.ini, sizeof(field));
      printf("\n\n");
      standardize_input(V.ini, &j, &V);
      scan(V.ini, 1, j - 1, V.ready, exit, terminal, V.interrupted,
           &V);
      if (go_99)
         return;
   }
   else
   {
      read_file(V.ready, exit, terminal, V.interrupted, &V);
      if (go_99)
         return;
   }

   if (pair_criteria == 6 && !pc_po_marked && *V.interrupted)
   {
      pc_po_marked = true;
      mark_rules_pc_po(*V.set_of_rules);
   }
}  /**GET_COMMAND**/








/* End. */
