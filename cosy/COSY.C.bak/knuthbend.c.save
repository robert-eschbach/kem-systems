/* Output from p2c, the Pascal-to-C translator */
/* From input file "knuthbend.pas" */


/*
[ INHERIT('DEKL.PEN','ORDERINGS.PEN',
          'ABLEITUNG.PEN','OVERLAP.PEN','NORMALF.PEN',
          'INOUT.PEN','SERVICE.PEN','HELP.PEN','CRITWORDS.PEN')]
*/


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"
#include "orderings.inc"
#include "ableitung.inc"
#include "overlap.inc"
#include "normalf.inc"
#include "inout.inc"
#include "kommando.inc"
#include "service.inc"
#include "help.inc"
#include "critwords.inc"
#include "zkette.inc"
#include "criteria.inc"
#include "speicher.inc"
#include "ip_handling.inc"
#include "oberfl.inc"



regelmenge *set_of_rules;

regelmenge *rules_remembered;
regelmenge *sorted_set;
regelmenge *hilfszeiger;

type_of_sigma cmd;
type_of_sigma method;
type_of_sigma alphabet;
type_of_sigma akt_alphabet;
g_type function_g;
g_type ro;
boolean exit_x;

simple_list *norm_list1;
simple_list *norm_list2;
simple_list *cut_list;

integer length_nlist1;
integer length_nlist2;
integer length_clist;

boolean ready;

boolean save1;
boolean save2;
char save3;

integer norm_time;
integer min_time;
integer elim_time;

boolean made_kbm;
boolean made_kbs;
char last_strat;

boolean protocol_all;

list_of_crit_words *garbage;
list_of_crit_words *overlaps;

regelmenge *new_rule;

regelmenge *global_set;
regelmenge *global_pairs;
integer global_count;
integer global_kind;
integer global_p_c;

boolean go_99;
boolean incomp;
boolean sm_ok;

boolean undo;

regelmenge *g_compare1;
regelmenge *g_compare2;
regelmenge *g_last_element;
boolean prec_changed;

integer iter_count;   /* Zaehler fuer Iterationsschritte bei kbs  */


integer pp_count;





compute_new_rules(rules, ab, rules_new)
   regelmenge *rules;
   int ab;
   regelmenge **rules_new;
{
   regelmenge *r_last;

   r_last = NULL;
   *rules_new = NULL;

   while (rules != NULL)
   {
      if (rules->nr > ab)
         insert_last(rules_new, &r_last, rules->r.links,
                     rules->r.rechts, rules->pc_po_mark,
                     rules->eltern.el1, rules->eltern.el2, rules->nr,
                     false);
      rules = rules->next_x;
   }
}






next_step(word_x, set_of_rules, reduced, ord_type, function_g_,
          modified)
   wort *word_x;
   regelmenge *set_of_rules;
   boolean *reduced;
   int ord_type;
   g_type function_g_;
   boolean *modified;
{  /**NEXT_STEP**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : STEP_BY_STEP              #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : word           |  zu reduzierendes Wort              #*/
   /*#              reduced        |  Indikator fuer Reduktion von word  #*/
   /*#              modified       |  Indikator fuer Reduktion von word  #*/
   /*#                                                                   #*/
   /*#      -val. : set_of_rules   |  Regelmenge                         #*/
   /*#              ord_type       |  Ordnungstyp                        #*/
   /*#              function_g     |  Gewichtsfunktion                   #*/
   /*#                                                                   #*/
   /*#     -glob. :                                                      #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : NEXT_STEP fuehrt, sofern moeglich einen Reduktions- #*/
   /*# -----------   schritt fuer word durch.                            #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   g_type function_g;
   regelmenge *ptr1;
   integer position;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];

   ptr1 = set_of_rules;
   *reduced = false;

   while (ptr1 != NULL && !*reduced)
   {
      position = index1(*word_x, ptr1->r.links);
      if (position > 0)
      {
         *modified = true;
         *reduced = true;
         *word_x = conc1(conc1(substr1(*word_x, 1, position - 1),
                               ptr1->r.rechts), substr1(*word_x,
               position + ptr1->r.links.length,
               word_x->length - ptr1->r.links.length - position + 1));
      }
      else
         ptr1 = ptr1->next_x;
   }

}  /**NEXT_STEP**/




step_by_step(word1, word2, set_of_rules, test, plus_steps,
             normal_steps, ord_type, function_g_, modified1,
             modified2)
   wort *word1;
   wort *word2;
   regelmenge *set_of_rules;
   boolean test;
   int *plus_steps;
   int *normal_steps;
   int ord_type;
   g_type function_g_;
   boolean *modified1;
   boolean *modified2;
{  /**STEP_BY_STEP**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : SELECT_NORMS,             **/
   /**                                         MINIMIZE, MINIMIZE_MOD    **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : word1, word2   |  zu reduzierende Worte              **/
   /**              plus_steps     |  zusaetzliche Reduktionsschritte    **/
   /**              normal_steps   |  notwendige Reduktionsschritte      **/
   /**              modified1      |  Indikator fuer Reduktion von word1 **/
   /**              modified2      |  Indikator fuer Reduktion von word2 **/
   /**                                                                   **/
   /**      -val. : set_of_rules   |  Regelmenge                         **/
   /**              test           |  Indikator fuer reduce_test         **/
   /**              ord_type       |  Ordnungstyp                        **/
   /**              function_g     |  Gewichtsfunktion                   **/
   /**                                                                   **/
   /**     -glob. : SMALLER        from module ORDERINGS                 **/
   /**              EQUAL          from module ORDERINGS                 **/
   /**                                                                   **/
   /** description : STEP_BY_STEP versucht, falls 'word1' und 'word2'    **/
   /** -----------   bzgl. 'set_of_rules' konfluent sind eine bzgl.      **/
   /** der Wohlordnung (s. 'ord_type', 'function_g') moeglichst grossen  **/
   /** Nachfolger zu finden, indem das jeweils groessere Wort (bzgl.     **/
   /** der Wohlordnung) reduziert wird.                                  **/
   /** Trifft man auf keinen gemeinsamen Nachfolger so werden zu-        **/
   /** gehoerige Normalformen berechnet.                                 **/
   /** In Abhaengigkeit des Wertes des Parameter 'test' wird die Anzahl  **/
   /** der eingesparten Reduktionsschritte bei der Nachfolgerbestimmung  **/
   /** im Gegensatz zur Normalformbestimmung gezaehlt ('plus_steps').    **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   boolean met;
   boolean reduced1;
   boolean reduced2;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];

   reduced1 = true;
   reduced2 = true;
   *modified1 = false;
   *modified2 = false;
   met = false;

   incomp = false;

   while (reduced1 && reduced2 && !met && !incomp)
   {
      do
      {
         sm_ok = false;
         incomp = false;
         switch (smaller(ord_type, *word1, *word2, function_g,
                         syllable_table, set_of_rules))
         {

          case 1:
            sm_ok = true;
            next_step(word2, set_of_rules, &reduced2, ord_type,
                      function_g, modified2);
            (*normal_steps)++;
            break;

          case 0:
            sm_ok = true;
            next_step(word1, set_of_rules, &reduced1, ord_type,
                      function_g, modified1);
            (*normal_steps)++;
            break;

          case -1:
            if (incomp_pairs != 2 && incomp_pairs != 3)
               handle_inc_pairs(*word1, *word2, incomp_pairs,
                                function_g, ord_type, syllable_table,
                                set_of_rules, &go_99, &incomp);
            else
               incomp = true;
            break;
         }/*case*/
      } while (!(incomp || sm_ok));
      if (equal(*word1, *word2))
         met = true;
   }

   if (met)
   {
      if (test)
      {
         while (reduced1)
         {
            next_step(word1, set_of_rules, &reduced1, ord_type,
                      function_g, modified1);
            (*plus_steps)++;
         }
         while (reduced2)
         {
            next_step(word2, set_of_rules, &reduced2, ord_type,
                      function_g, modified2);
            (*plus_steps)++;
         }
         *plus_steps -= 2;
      }
   }
   else
   {
      while (reduced1)
      {
         next_step(word1, set_of_rules, &reduced1, ord_type,
                   function_g, modified1);
         (*normal_steps)++;
      }
      while (reduced2)
      {
         next_step(word2, set_of_rules, &reduced2, ord_type,
                   function_g, modified2);
         (*normal_steps)++;
      }
      *normal_steps -= 2;
   }


}  /**STEP_BY_STEP**/












init_files()
{  /**INIT_FILES**/
   char str1[256];
   int status;
   char *chardummy;

   chardummy = NULL;
   new_prot_name(protocol_file);
   new_stat_name(statistic_file);
   new_temp_prot_name(temp_protocol_file);
   new_temp_stat_name(temp_statistic_file);

   if (protocol != NULL)
   {
      sprintf(str1, "%.63s", protocol_file);
      protocol = freopen(str1, "r+", protocol);
   }
   else
   {
      sprintf(str1, "%.63s", protocol_file);
      protocol = fopen(str1, "r+");
   }
   if (protocol == NULL)
   {
      sprintf(str1, "%.63s", protocol_file);
      protocol = fopen(str1, "w+");
   }
   if (protocol == NULL)
      status = _EscIO(FileNotFound);
   if (statistic != NULL)
   {
      sprintf(str1, "%.63s", statistic_file);
      statistic = freopen(str1, "r+", statistic);
   }
   else
   {
      sprintf(str1, "%.63s", statistic_file);
      statistic = fopen(str1, "r+");
   }
   if (statistic == NULL)
   {
      sprintf(str1, "%.63s", statistic_file);
      statistic = fopen(str1, "w+");
   }
   if (statistic == NULL)
      status = _EscIO(FileNotFound);
   if (temp_protocol != NULL)
   {
      sprintf(str1, "%.63s", temp_protocol_file);
      temp_protocol = freopen(str1, "r+", temp_protocol);
   }
   else
   {
      sprintf(str1, "%.63s", temp_protocol_file);
      temp_protocol = fopen(str1, "r+");
   }
   if (temp_protocol == NULL)
   {
      sprintf(str1, "%.63s", temp_protocol_file);
      temp_protocol = fopen(str1, "w+");
   }
   if (temp_protocol == NULL)
      status = _EscIO(FileNotFound);
   if (temp_statistic != NULL)
   {
      sprintf(str1, "%.63s", temp_statistic_file);
      temp_statistic = freopen(str1, "r+", temp_statistic);
   }
   else
   {
      sprintf(str1, "%.63s", temp_statistic_file);
      temp_statistic = fopen(str1, "r+");
   }
   if (temp_statistic == NULL)
   {
      sprintf(str1, "%.63s", temp_statistic_file);
      temp_statistic = fopen(str1, "w+");
   }
   if (temp_statistic == NULL)
      status = _EscIO(FileNotFound);
   if (temp_protocol != NULL)
      fclose(temp_protocol);
   temp_protocol = NULL;
   if (temp_statistic != NULL)
      fclose(temp_statistic);
   temp_statistic = NULL;

   temp_prot_open = false;
   temp_stat_open = false;

   if (protocol != NULL)
      rewind(protocol);
   else
      protocol = fopen(tmpnam(chardummy), "w+");
   if (protocol == NULL)
      status = _EscIO(FileNotFound);
   if (statistic != NULL)
      rewind(statistic);
   else
      statistic = fopen(tmpnam(chardummy), "w+");
   if (statistic == NULL)
      status = _EscIO(FileNotFound);


}  /**INIT_FILES**/








init_strategies()
{  /**INIT_STRATEGIES**/
   long set[4];
   long set1[5];
   long set2[5];
   long set3[3];
   long dummy=0;

   strategie = 2;
   minimize_rules = false;
   sort_rules = false;
   ord_type = 1;
   lex_ord_dir = 1;   /*von links nach rechts*/

   alpha = 1;
   P_setunion(alphabet,
              P_setunion(set2, P_addsetr(P_expset(set, dummy), 'A', 'Z'),
                         P_addsetr(P_expset(set1, dummy), 'a', 'z')),
              P_addsetr(P_expset(set3, dummy), '0', '9'));
   P_expset(akt_alphabet, dummy);

   norm_strategy = 3;
   choose_norms = false;
   choose_priority = 1;
   take_rules = 2;

   pair_criteria = 1;
   last_crit = 1;

   incomp_pairs = 1;
   tietze_handling = 1;
   hypothesis_gen = 1;

   reduce_strategy = 1;

   pair_strategy = 1;
   maximum = 500;
   max_pairs = 2000;

   pp_intervall = 10;

   overlap_statistic = false;
   minimize_statistic = false;
   norm_listing = false;
   pair_listing = false;
   protocol_steps = false;
   diagramm = false;
   echo_mode = false;
   rule_history = false;

   interrupt = true;
   inter_steps = 10;
   init_table(syllable_table, 1);
   init_rl_status(rl_status, 'l');
   memcpy(precedence_string,
     "zyxwvutsrqponmlkjihgfedcbaZYXWVUTSRQPONMLKJIHGFEDCBA9876543210                                                                                                                                                                                                  ",
     sizeof(field));
   prec_str_length = 62;
}  /**INIT_STRATEGIES**/












init_statistic(stat_par)
   statistic_params *stat_par;
{  /**INIT_STATISTIC**/
   statistic_params *with;

   with = stat_par;


   all_norm_time = 0;
   all_min_time = 0;
   all_elim_time = 0;
   all_time = 0;
   number_pairs = 0;
   number_rules = 0;
   number_elim_pairs = 0;
   length_nlist1 = 0;
   length_nlist2 = 0;
   length_greater1 = 0;
   length_greater2 = 0;
   failed = 0;
   nfound = 0;
   plus_steps = 0;
   normal_steps = 0;
   plus_overlap = 0;
   min_normal_steps = 0;
   min_plus_steps = 0;

   mod_rules = 0;
   min_lg1 = 0;
   min_lg2 = 0;
   min_failed = 0;
   min_found = 0;

   times_diagramm = 0;

   no_ip_handling = false;
   pc_po_marked = false;

   /*      postponing_set     := nil;
         last_pp_element    := nil;*/
   pp_count = 0;
   undo = false;

   undo_list = NULL;




}  /**INIT_STATISTIC**/


init_tot_statistic(stat_par)
   statistic_params *stat_par;
{  /**INIT_TOT_STATISTIC**/
   statistic_params *with;

   with = stat_par;


   with->total_npairs = 0;
   with->total_elim_pairs = 0;

   with->total_lg1 = 0;
   with->total_lg2 = 0;
   with->total_failed = 0;
   with->total_found = 0;
   with->tot_plus_overlap = 0;

   with->tot_mrules = 0;
   with->tot_min_lg1 = 0;
   with->tot_min_lg2 = 0;
   with->tot_min_failed = 0;
   with->tot_min_found = 0;

   with->tot_plus_steps = 0;
   with->tot_normal_steps = 0;

   with->tot_mplus_steps = 0;
   with->tot_mnormal_steps = 0;

   with->tot_time = 0;
   with->tot_norm_time = 0;
   with->tot_min_time = 0;
   with->tot_elim_time = 0;

}  /**INIT_TOT_STATISTIC**/


sum_up(stat_par)
   statistic_params *stat_par;
{  /**SUM_UP**/
   statistic_params *with;

   with = stat_par;



   with->total_npairs += number_pairs;
   with->total_elim_pairs += number_elim_pairs;
   with->total_lg1 += length_greater1;
   with->total_lg2 += length_greater2;
   with->total_failed += failed;
   with->total_found += nfound;

   with->tot_plus_steps += plus_steps;
   with->tot_normal_steps += normal_steps;
   with->tot_plus_overlap += plus_overlap;

   with->tot_mrules += mod_rules;
   with->tot_min_lg1 += min_lg1;
   with->tot_min_lg2 += min_lg2;
   with->tot_min_failed += min_failed;
   with->tot_min_found += min_found;

   with->tot_mplus_steps += min_plus_steps;
   with->tot_mnormal_steps += min_normal_steps;

   with->tot_time += all_time;
   with->tot_norm_time += all_norm_time;
   with->tot_min_time += all_min_time;
   with->tot_elim_time += all_elim_time;

}  /**SUM_UP**/



boolean element(elem, set_ptr)
   regelmenge elem;
   regelmenge *set_ptr;
{  /**ELEMENT**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : MAKE_RULES                #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -val. : elem           |  Listenelement                      #*/
   /*#              set_ptr        |  Listenkopf                         #*/
   /*#                                                                   #*/
   /*#     -glob. : function_g  |  Gewichtsfunktion                   #*/
   /*#   EQUAL          from module  ORDERINGS                    #*/
   /*#                                                                   #*/
   /*# description : ELEMENT="true" <=> die Regel des Listenelementes    #*/
   /*# -----------                      'elem' ist in den Elementen der  #*/
   /*#                                  Liste set_ptr enthalten.         #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   boolean found;



   found = false;

   while (!found && set_ptr != NULL)
   {
      found = (equal(elem.r.links, set_ptr->r.links)
               && equal(elem.r.rechts, set_ptr->r.rechts));
      set_ptr = set_ptr->next_x;
   }

   return (found);

}  /**ELEMENT**/


/*global*/
make_rules(list_x, o_type, number_rules, wo)
   regelmenge **list_x;
   int o_type;
   int *number_rules;
   int wo;
{  /**MAKE_RULES**/
   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGIE_KB              **/
   /**                                         SCAN     in module INOUT  **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : list           |  Listenkopf der Paarliste           **/
   /**              number_rules   |  Anzahl der Regeln                  **/
   /**                                                                   **/
   /**      -val. : o_type         |  Typ der Wohlordnung                **/
   /**                                                                   **/
   /**     -glob. : SWAP           from module SERVICE                   **/
   /**              EQUAL,SMALLER  from module ORDERINGS                 **/
   /**                                                                   **/
   /** description : MAKE_RULES ordnet die Seiten aller Listenelemente   **/
   /** -----------   in 'list' gemaess der Wohlordnung vom Typ 'o_type'  **/
   /** und entfernt Elemente mit gleichen Seiten und Doppelexemplare     **/
   /** aus der Liste.                                                    **/
   /** Die Anzahl der resultierenen Regeln ('number_rules') wird         **/
   /** bestimmt.                                                         **/
   /** wo=1 zeigt an, dass MAKE_RULES von SCAN aufgerufen wurde          **/
   /**                                                                   **/
   /***********************************************************************/
   regelmenge *pt1;
   regelmenge *pt2;
   boolean head;   /* Indikator '1.Regel gefunden' */
   regelmenge *disp;












   head = false;

   while (*list_x != NULL && !head)
   {
      do
      {
         sm_ok = false;
         incomp = false;
         switch (smaller(o_type, (*list_x)->r.links,
                         (*list_x)->r.rechts, function_g,
                         syllable_table, set_of_rules))
         {

          case 1:
            sm_ok = true;
            swap_x_x(&(*list_x)->r.links, &(*list_x)->r.rechts);
            head = true;
            (*number_rules)++;
            break;

          case 0:
            switch (smaller(o_type, (*list_x)->r.rechts,
                            (*list_x)->r.links, function_g,
                            syllable_table, set_of_rules))
            {

             case 1:
               sm_ok = true;
               head = true;
               (*number_rules)++;
               break;

             case 0:
               sm_ok = true;
               disp = *list_x;
               *list_x = (*list_x)->next_x;
               frei(disp);
               break;
            }/*case*/
            break;

          case -1:
            if (incomp_pairs != 3)
            {
               handle_inc_pairs((*list_x)->r.links,
                                (*list_x)->r.rechts, incomp_pairs,
                                function_g, ord_type, syllable_table,
                                set_of_rules, &go_99, &incomp);
               if (go_99)
               {
                  incomp = true;
                  return;
               }
            }
            else
            {  /*postponing*/
               incomp = true;
               insert_rear_pp((*list_x)->r.links, (*list_x)->r.rechts,
                              &postponing_set, &last_pp_element,
                              false, false);
               disp = *list_x;
               *list_x = (*list_x)->next_x;
               frei(disp);
            }
            break;
         }/*case*/
      } while (!(incomp || sm_ok));
   }
   if (head)
   {
      pt1 = *list_x;
      pt2 = pt1->next_x;
      while (pt2 != NULL)
      {
         if (equal(pt2->r.links, pt2->r.rechts))
         {
            disp = pt2;
            pt2 = pt2->next_x;
            pt1->next_x = pt2;
            frei(disp);
         }
         else
         {
            do
            {
               sm_ok = false;
               incomp = false;
               switch (smaller(o_type, pt2->r.links, pt2->r.rechts,
                               function_g, syllable_table,
                               set_of_rules))
               {

                case 1:
                  sm_ok = true;
                  swap_x_x(&pt2->r.links, &pt2->r.rechts);
                  break;

                case 0:
                  sm_ok = true;
                  break;

                case -1:
                  if (incomp_pairs != 3)
                  {
                     handle_inc_pairs(pt2->r.links, pt2->r.rechts,
                                      incomp_pairs, function_g,
                                      ord_type, syllable_table,
                                      set_of_rules, &go_99, &incomp);
                     if (go_99)
                     {
                        incomp = true;
                        return;
                     }
                  }
                  else
                  {  /*postponing*/
                     incomp = true;
                     insert_rear_pp(pt2->r.links, pt2->r.rechts,
                                    &postponing_set, &last_pp_element,
                                    false, false);
                     disp = pt2;
                     pt2 = pt2->next_x;
                     pt1->next_x = pt2;
                     frei(disp);
                  }
                  break;
               }/*case*/
            } while (!(incomp || sm_ok));
            if (!incomp)
            {
               pt1->next_x = NULL;
               if (element(*pt2, *list_x))
               {
                  disp = pt2;
                  pt2 = pt2->next_x;
                  pt1->next_x = pt2;
                  frei(disp);
               }
               else
               {
                  (*number_rules)++;
                  pt1->next_x = pt2;
                  pt1 = pt2;
                  pt2 = pt2->next_x;
               }
            }  /** not incomp **/
         }  /** else **/
      }  /** while **/
   }  /** if **/

}  /* MAKE_RULES */











all_norms1(links, rechts, list_x, norm_list1, norm_list2, cut_list,
           ord_type, function_g_, syllable_table)
   wort links;
   wort rechts;
   regelmenge *list_x;
   simple_list **norm_list1;
   simple_list **norm_list2;
   simple_list **cut_list;
   int ord_type;
   g_type function_g_;
   table syllable_table;
{  /**ALL_NORMS1**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : SELECT_NORMS,             **/
   /**                                         MINIMIZE, MINIMIZE_MOD    **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : norm_list1     | Liste der Normalformen zu           **/
   /**                                                   pairs^.r.links  **/
   /**              norm_list2     | Liste der Normalformen zu           **/
   /**                                                   pairs^.r.rechts **/
   /**              cut_list       | Liste der Elemente der Schnittmenge **/
   /**                               von 'norm_list1' und 'norm_list2'   **/
   /**                                                                   **/
   /**      -val. : list           | Regelmenge                          **/
   /**              pairs          | Liste, deren 1. Element ein krit.   **/
   /**                               Paar darstellt                      **/
   /**              ord_type       | Ordnungstyp                         **/
   /**              function_g     | Gewichtsfunktion                    **/
   /**                                                                   **/
   /**     -glob. : norm_time      | Zeitmessvariable fuer Normalform-   **/
   /**                               bestimmung                          **/
   /**              all_norm_time  | Zeitmessvariable fuer Gesamtzeit    **/
   /**                               der Normalformbestimmung            **/
   /**              NORMALFORM     from module NORMALF                   **/
   /**              SCHNITT        from module NORMALF                   **/
   /**                                                                   **/
   /** description : ALL_NORMS1 bestimmt zu pairs^.r.links und           **/
   /** -----------   pairs^.r.rechts die Mengen der zugehoerigen Normal- **/
   /** formen (norm_list1 bzw. norm_list1) , sowie die Schnittmenge der  **/
   /** beiden Normalformmengen.                                          **/
   /**                                                                   **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];

   norm_time = clock_x();

   normalform(links, list_x, ord_type, function_g, syllable_table,
              norm_list1);
   normalform(rechts, list_x, ord_type, function_g, syllable_table,
              norm_list2);

   *cut_list = schnitt(*norm_list1, *norm_list2, ord_type, function_g,
                       syllable_table);

   norm_time = clock_x() - norm_time;
   all_norm_time += norm_time;

}  /**ALL_NORMS1**/




test_length(length, l_greater1, l_greater2)
   int length;
   int *l_greater1;
   int *l_greater2;
{  /**TEST_LENGTH**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : SELECT_NORMS,             **/
   /**                                         MINIMIZE, MINIMIZE_MOD    **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : l_greater1     | Zaehler fuer Zahlen, die groesser   **/
   /**                               als 1 sind                          **/
   /**              l_greater2     | Zaehler fuer Zahlen, die groesser   **/
   /**                               als 2 sind                          **/
   /**                                                                   **/
   /**      -val. : length         | Laenge einer Liste                  **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : TEST_LENGTH erhoeht in Abhaengigkeit der Zahl       **/
   /** -----------   'length'  'l_greater1' und/ oder 'l_greater2' um 1. **/
   /**                                                                   **/
   /**                                                                   **/
   /***********************************************************************/
   if (length > 1)
   {
      (*l_greater1)++;
      if (length > 2)
         (*l_greater2)++;
   }

}  /**TEST_LENGTH**/


read_norm(norm, number)
   wort *norm;
   int number;
{  /**READ_NORM**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : NORM_METH1,               **/
   /**                                         NORM_METH2                **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : norm           | einzulesende Normalform             **/
   /**                                                                   **/
   /**      -val. : number         | auszugebende Ziffer                 **/
   /**                                                                   **/
   /**     -glob. : CUT_BLANKS     from module INOUT                     **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : READ_NORM liest Normalform 'norm' ein.              **/
   /** -----------   Eventuelle Blanks werden dabei geloescht.           **/
   /**                                                                   **/
   /**                                                                   **/
   /***********************************************************************/
   field ini;
   integer length;



   printf("%8d. ", number);
   printf("Normalform: ");
   P_readlnpaoc(stdin, ini, sizeof(field));
   cut_blanks(ini, &length);
   *norm = substr2(ini, 1, length);
   printf("       \"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\n\n");

}  /**READ_NORM**/











minimize(list_x, o_type, shortened, last_element, split, stat_par)
   regelmenge **list_x;
   int o_type;
   boolean *shortened;
   regelmenge **last_element;
   regelmenge **split;
   statistic_params *stat_par;
{  /**MINIMIZE**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGIE_KB,             **/
   /**                                         STRATEGIE_MOD,            **/
   /**                                         NEW_RULES                 **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : list           |  Regelmenge                         **/
   /**              last_element   |  Zeiger auf letztes Element der     **/
   /**                                Regelmenge                         **/
   /**              shortened      |  Indikator fuer Veraenderung der    **/
   /**                                Regelmenge                         **/
   /**              split          |  Zeiger auf letzte unveraenderte    **/
   /**                                Regel                              **/
   /**                                                                   **/
   /**      -val. : o_type         |  Ordnungstyp                        **/
   /**                                                                   **/
   /**     -glob. : stat_par       |  Statistik-Parameter                **/
   /**              minimize_statistic                                   **/
   /**                             |  Indikator fuer Erstellung einer    **/
   /**                                Statistik ueber die Minimierung    **/
   /**              norm_time      |  Zeitmessvariable fuer Normalform-  **/
   /**                                bestimmung                         **/
   /**              all_norm_time  |  Zeitmessvariable fuer Gesamtzeit   **/
   /**                                der Normalformbestimmung           **/
   /**              STEP_BY_STEP                                         **/
   /**              ALL_NORMS1                                           **/
   /**              TEST_LENGTH                                          **/
   /**              SMALLER        from module ORDERINGS                 **/
   /**              EQUAL          from module ORDERINGS                 **/
   /**              ABLEITEN       from module ABLEITUNG                 **/
   /**              SORTIEREN      from module ABLEITUNG                 **/
   /**              SWAP           from module SERVICE                   **/
   /**              INSERT_REAR    from module SERVICE                   **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : MINIMIZE ueberfuehrt die Regelmenge 'list'          **/
   /** -----------   in ein aequivalentes System, bei dem die linken     **/
   /** und rechten Seiten aller Regeln Normalformen sind.                **/
   /** 'split' zeigt auf die letzte unveraenderte Regel.                 **/
   /**                                                                   **/
   /***********************************************************************/
   boolean modified1;
   boolean modified2;
   boolean minimized;
   regelmenge *pt1;
   regelmenge *pt2;
   wort norm1;
   wort norm2;
   regelmenge *pt5;
   regelmenge *pt6;
   boolean marked;
   statistic_params *with;

   with = stat_par;

   marked = false;
   *shortened = false;
   pt2 = *list_x;

   if (*list_x != NULL)
   {

      do
      {
         pt2 = *list_x;
         minimized = false;

         while ((*list_x)->next_x != NULL && pt2 == *list_x)
         {
            pt2 = (*list_x)->next_x;

            if (reduce_strategy == 5)
            {
               step_by_step(&(*list_x)->r.links, &(*list_x)->r.rechts,
                            pt2, reduce_test, &min_plus_steps,
                            &min_normal_steps, ord_type, function_g,
                            &modified1, &modified2);
               if (go_99)
                  return;
               norm1 = (*list_x)->r.links;
               norm2 = (*list_x)->r.rechts;
            }
            else
            {
               switch (reduce_strategy)
               {

                case 1:
                case 6:
                case 7:
                  ableiten(pt2, (*list_x)->r.links, &norm1,
                           reduce_strategy, &modified1);
                  ableiten(pt2, (*list_x)->r.rechts, &norm2,
                           reduce_strategy, &modified2);
                  break;

                case 2:
                case 3:
                  sortieren(pt2, &sorted_set, reduce_strategy);
                  ableiten(sorted_set, (*list_x)->r.links, &norm1,
                           reduce_strategy, &modified1);
                  ableiten(sorted_set, (*list_x)->r.rechts, &norm2,
                           reduce_strategy, &modified2);
                  break;
               }/** case **/
            }  /** else **/



            if (modified1 || modified2)
            {

               if (minimize_statistic)
               {
                  all_norms1((*list_x)->r.links, (*list_x)->r.rechts,
                             pt2, &norm_list1, &norm_list2, &cut_list,
                             ord_type, function_g, syllable_table);
                  length_nlist1 = anzahl(norm_list1);
                  test_length(length_nlist1, &min_lg1, &min_lg2);
                  length_nlist2 = anzahl(norm_list2);
                  test_length(length_nlist2, &min_lg1, &min_lg2);
                  mod_rules++;
               }

               if (*list_x == *split)
                  *split = NULL;
               *shortened = true;

               if (minimize_statistic)
                  length_clist = anzahl(cut_list);

               if (!equal(norm1, norm2))
               {
                  if (minimize_statistic)
                  {
                     if (length_clist > 0)
                        min_failed++;
                  }
                  do
                  {
                     sm_ok = false;
                     incomp = false;
                     switch (smaller(o_type, norm1, norm2, function_g,
                                     syllable_table, set_of_rules))
                     {

                      case 1:
                        sm_ok = true;
                        swap_x_x(&norm1, &norm2);
                        break;

                      case 0:
                        sm_ok = true;
                        break;

                      case -1:
                        if (incomp_pairs != 3)
                        {
                           handle_inc_pairs(norm1, norm2,
                             incomp_pairs, function_g, ord_type,
                             syllable_table, set_of_rules, &go_99,
                             &incomp);
                           if (go_99)
                           {
                              incomp = true;
                              return;
                           }
                        }
                        else
                        {  /*postponing*/
                           incomp = true;
                           insert_rear_pp(norm1, norm2,
                                          &postponing_set,
                                          &last_pp_element, marked,
                                          true);
                        }
                        break;
                     }/*case*/
                  } while (!(incomp || sm_ok));
                  if (!incomp)
                  {
                     if ((*list_x)->eltern.el1 == -3)
                            /*bereits durch Interred. veraendert*/
                               insert_rear(norm1, norm2, last_element,
                                           marked, true,
                                           (*list_x)->eltern.el1,
                                           (*list_x)->eltern.el2, 0,
                                           true);
                     else
                        insert_rear(norm1, norm2, last_element,
                                    marked, true, -3, (*list_x)->nr,
                                    0, true);
                     minimized = true;
                  }
               }
               else if (minimize_statistic)
               {
                  if (length_nlist1 > length_clist
                      || length_nlist2 > length_clist)
                     min_found++;
               }

               *list_x = pt2;
            }  /** if (modified1) or ... **/

         }  /** while **/







         if ((*list_x)->next_x != NULL)
         {
            pt1 = *list_x;

            while (pt2 != NULL)
            {
               pt1->next_x = pt2->next_x;

               if (reduce_strategy == 5)
               {
                  step_by_step(&pt2->r.links, &pt2->r.rechts, *list_x,
                               reduce_test, &min_plus_steps,
                               &min_normal_steps, ord_type,
                               function_g, &modified1, &modified2);
                  if (go_99)
                     return;
                  norm1 = pt2->r.links;
                  norm2 = pt2->r.rechts;
               }
               else
               {
                  switch (reduce_strategy)
                  {

                   case 1:
                   case 6:
                   case 7:
                     ableiten(*list_x, pt2->r.links, &norm1,
                              reduce_strategy, &modified1);
                     ableiten(*list_x, pt2->r.rechts, &norm2,
                              reduce_strategy, &modified2);
                     break;

                   case 2:
                   case 3:
                     sortieren(*list_x, &sorted_set, reduce_strategy);
                     ableiten(sorted_set, pt2->r.links, &norm1,
                              reduce_strategy, &modified1);
                     ableiten(sorted_set, pt2->r.rechts, &norm2,
                              reduce_strategy, &modified2);
                     break;
                  }/** case **/
               }  /** else **/


               if (modified1 || modified2)
               {

                  pt6 = pt2;

                  if (minimize_statistic)
                  {
                     all_norms1(pt2->r.links, pt2->r.rechts, *list_x,
                                &norm_list1, &norm_list2, &cut_list,
                                ord_type, function_g, syllable_table);
                     length_nlist1 = anzahl(norm_list1);
                     test_length(length_nlist1, &min_lg1, &min_lg2);
                     length_nlist2 = anzahl(norm_list2);
                     test_length(length_nlist2, &min_lg1, &min_lg2);
                     mod_rules++;
                  }

                  if (pt2 == *split)
                  {
                     pt1->next_x = pt2;
                     pt5 = *list_x;
                     while (pt5->next_x != *split)
                        pt5 = pt5->next_x;
                     if (*split == *last_element)
                        *last_element = pt5;
                     *split = pt5;
                     pt1->next_x = pt2->next_x;
                  }

                  *shortened = true;

                  if (minimize_statistic)
                     length_clist = anzahl(cut_list);

                  if (!equal(norm1, norm2))
                  {
                     if (minimize_statistic)
                     {
                        if (length_clist > 0)
                           min_failed++;
                     }
                     do
                     {
                        sm_ok = false;
                        incomp = false;
                        switch (smaller(o_type, norm1, norm2,
                                        function_g, syllable_table,
                                        set_of_rules))
                        {

                         case 1:
                           sm_ok = true;
                           swap_x_x(&norm1, &norm2);
                           break;

                         case 0:
                           sm_ok = true;
                           break;

                         case -1:
                           if (incomp_pairs != 3)
                           {
                              handle_inc_pairs(norm1, norm2,
                                incomp_pairs, function_g, ord_type,
                                syllable_table, set_of_rules, &go_99,
                                &incomp);
                              if (go_99)
                              {
                                 incomp = true;
                                 return;
                              }
                           }
                           else
                           {  /*postponing*/
                              incomp = true;
                              insert_rear_pp(norm1, norm2,
                                             &postponing_set,
                                             &last_pp_element, marked,
                                             true);
                           }
                           break;
                        }/*case*/
                     } while (!(incomp || sm_ok));
                     if (!incomp)
                     {
                        if (pt6->eltern.el1 == -3)
                               /*bereits durch Interred. veraendert*/
                                  insert_rear(norm1, norm2,
                                              last_element, marked,
                                              true, pt6->eltern.el1,
                                              pt6->eltern.el2, 0,
                                              true);
                        else
                           insert_rear(norm1, norm2, last_element,
                                       marked, true, -3, pt6->nr, 0,
                                       true);
                        minimized = true;
                     }
                  }
                  else if (minimize_statistic)
                  {
                     if (length_nlist1 > length_clist
                         || length_nlist2 > length_clist)
                        min_found++;
                  }

               }  /** if (modified1) or ... **/
               else
               {

                  pt1->next_x = pt2;
                  pt1 = pt1->next_x;
               }


               pt2 = pt2->next_x;

            }  /** while **/

         }  /** if **/


      } while (minimized);   /** with **/
   }
}  /**MINIMIZE**/


take_all_rules(pairs, norm_list1, norm_list2)
   regelmenge **pairs;
   simple_list *norm_list1;
   simple_list *norm_list2;
{  /**TAKE_ALL_RULES**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : NORM_METH1,               **/
   /**                                         NORM_METH2                **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : pairs          |  Liste fuer neue Regeln             **/
   /**                                                                   **/
   /**      -val. : norm_list1,                                          **/
   /**              norm_list2     |  Listen von Normalformen            **/
   /**                                                                   **/
   /**                                                                   **/
   /**     -glob. : strategie      |  Vervollstaendigungsstrategie       **/
   /**              minimize_rules |  Indikator fuer 'Minimierung'       **/
   /**              MINIMIZE                                             **/
   /**              MAKE_RULES                                           **/
   /**              EQUAL             from module ORDERINGS              **/
   /**              SMALLER           from module SERVICE                **/
   /**                                                                   **/
   /** description : TAKE_ALL_RULES erzeugt eine Menge von Regeln        **/
   /** -----------   ('pairs'), indem das Kreuzprodukt der beiden        **/
   /** Normalformmengen gebildet wird.                                   **/
   /** Die daraus resultierende Regelmenge wird in Abhaegigkeit von der  **/
   /** Vervollstaendigungsstrategie ('strategie', 'minimize_rules')      **/
   /** minimiert.                                                        **/
   /**                                                                   **/
   /***********************************************************************/
   regelmenge *rule;
   simple_list *pt1;
   simple_list *pt2;
   regelmenge *last_element;
   regelmenge *split;
   boolean bool_dummy;
   integer int_dummy;

   pt1 = norm_list1;
   pt2 = norm_list2;
   *pairs = NULL;
   split = NULL;

   while (pt1 != NULL)
   {

      while (pt2 != NULL)
      {

         if (!equal(pt1->word, pt2->word))
         {
            rule = (regelmenge *)malloc(sizeof(regelmenge));
            rule->r.links = pt2->word;
            rule->r.rechts = pt1->word;
            rule->r.l_maxf = NULL;
            rule->r.r_maxf = NULL;
            rule->next_x = *pairs;
            *pairs = rule;
         }

         pt2 = pt2->next_x;
      }  /** while **/

      pt1 = pt1->next_x;
      pt2 = norm_list2;
   }  /** while **/

   make_rules(pairs, ord_type, &int_dummy, 0);
   if (go_99)
      return;

   if (strategie == 2 || minimize_rules)
   {

      if (*pairs != NULL)
      {

         if ((*pairs)->next_x != NULL)
         {
            rule = *pairs;
            while (rule->next_x != NULL)
               rule = rule->next_x;
            last_element = rule;

            if (strategie == 2)
            {
               min_time = clock_x();
               minimize(pairs, ord_type, &bool_dummy, &last_element,
                        &split, &kbm_statistic);
               if (go_99)
                  return;

               min_time = clock_x() - min_time;
               all_min_time += min_time;
            }
            else if (minimize_rules)
            {
               min_time = clock_x();
               minimize(&set_of_rules, ord_type, &bool_dummy,
                        &last_element, &split, &kbs_statistic);
               if (go_99)
                  return;

               min_time = clock_x() - min_time;
               all_min_time += min_time;
            }
         }
      }
   }

}  /**TAKE_ALL_RULES**/


/* Local variables for select_norms: */
struct LOC_select_norms {
   integer (*syllable_table)[L_CHAR - F_CHAR + 1];
   int *length_nlist1;
   int *length_nlist2;
} ;

/* Local variables for norm_meth1: */
struct LOC_norm_meth1 {
   struct LOC_select_norms *LINK;
   int ord_type;
   g_type function_g;
} ;


smallest_norms(links, rechts, norm_list1, norm_list2, cut_list,
               length_nlist1, length_nlist2, length_clist, LINK)
   wort *links;
   wort *rechts;
   simple_list *norm_list1;
   simple_list *norm_list2;
   simple_list *cut_list;
   int length_nlist1;
   int length_nlist2;
   int length_clist;
   struct LOC_norm_meth1 *LINK;
{  /**SMALLEST_NORMS**/


   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   /*'                                                                   '*/
   /*' level : 2                   called_by : NORM_METH1                '*/
   /*'                                                                   '*/
   /*' parameters :                                                      '*/
   /*' ----------                                                        '*/
   /*'      -ref. : pairs          |  zu bestimmendes Normalformpaar     '*/
   /*'                                                                   '*/
   /*'      -val. : norm_list1,                                          '*/
   /*'              norm_list2     |  Mengen von Normalformen            '*/
   /*'              cut_list       |  Schnittmenge der Normalformmengen  '*/
   /*'              length_nlist1,                                       '*/
   /*'              length_nlist2  |  Anzahl der Elemente der Normalform-'*/
   /*'                                mengen                             '*/
   /*'              length_clist   |  Anzahl der Elemente der Schnitt-   '*/
   /*'                                menge                              '*/
   /*'                                                                   '*/
   /*'     -glob. : ord_type       |  Ordnungstyp                        '*/
   /*'              function_g     |  Gewichtsfunktion                   '*/
   /*'              SMALLER           from module ORDERINGS              '*/
   /*'              EQUAL             from module ORDERINGS              '*/
   /*'              SMALLEST1         from module SERVICE                '*/
   /*'              SMALLEST2         from module SERVICE                '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*' description : SMALLEST_NORMS bestimmt aus den Normalfmengen       '*/
   /*' -----------   'norm_list1' und 'norm_list2' je eine Normalform,   '*/
   /*' so dass, sofern moeglich , folgende Bedingung erfuellt ist:       '*/
   /*' Die beiden Normalformen sind verschieden und sie sind die ( bzgl. '*/
   /*' der Wohlordung) beiden kleinsten Normalformen mit dieser          '*/
   /*' Eigenschaft.                                                      '*/
   /*'                                                                   '*/
   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   simple_list *dummy;
   wort hilf_links;
   wort hilf_rechts;





   if (length_nlist1 == length_clist && length_nlist2 == length_clist)
   {
      if (length_clist > 1)
      {
         if (length_clist == 2)
         {
            *links = cut_list->word;
            *rechts = cut_list->next_x->word;
         }
         else
         {
            smallest1(links, norm_list1, LINK->ord_type,
                      LINK->function_g, LINK->LINK->syllable_table);
            dummy = (simple_list *)malloc(sizeof(simple_list));
            dummy->word = *links;
            dummy->next_x = NULL;
            smallest2(rechts, norm_list2, dummy, LINK->ord_type,
                      LINK->function_g, LINK->LINK->syllable_table);
         }
      }
      else
      {
         *links = cut_list->word;
         *rechts = cut_list->word;
      }
   }
   else if (length_nlist1 == length_clist
            && length_nlist2 > length_clist)
   {
      smallest1(links, norm_list1, LINK->ord_type, LINK->function_g,
                LINK->LINK->syllable_table);
      dummy = (simple_list *)malloc(sizeof(simple_list));
      dummy->word = *links;
      dummy->next_x = NULL;
      smallest2(rechts, norm_list2, dummy, LINK->ord_type,
                LINK->function_g, LINK->LINK->syllable_table);
   }
   else if (length_nlist1 > length_clist
            && length_nlist2 == length_clist)
   {
      smallest1(rechts, norm_list2, LINK->ord_type, LINK->function_g,
                LINK->LINK->syllable_table);
      dummy = (simple_list *)malloc(sizeof(simple_list));
      dummy->word = *rechts;
      dummy->next_x = NULL;
      smallest2(links, norm_list1, dummy, LINK->ord_type,
                LINK->function_g, LINK->LINK->syllable_table);
   }
   else
   {
      smallest1(links, norm_list1, LINK->ord_type, LINK->function_g,
                LINK->LINK->syllable_table);
      smallest1(rechts, norm_list2, LINK->ord_type, LINK->function_g,
                LINK->LINK->syllable_table);
      if (equal(*links, *rechts))
      {
         dummy = (simple_list *)malloc(sizeof(simple_list));
         dummy->next_x = NULL;
         dummy->word = *links;
         smallest2(&hilf_rechts, norm_list2, dummy, LINK->ord_type,
                   LINK->function_g, LINK->LINK->syllable_table);
         smallest2(&hilf_links, norm_list1, dummy, LINK->ord_type,
                   LINK->function_g, LINK->LINK->syllable_table);

         do
         {
            sm_ok = false;
            incomp = false;
            switch (smaller(LINK->ord_type, hilf_rechts, hilf_links,
                            LINK->function_g,
                            LINK->LINK->syllable_table, set_of_rules))
            {

             case 1:
               sm_ok = true;
               *rechts = hilf_rechts;
               break;

             case 0:
             case -1:
               sm_ok = true;
               *links = hilf_links;
               break;
            }/*case*/
         } while (!(incomp || sm_ok));

      }
   }

}  /**SMALLEST_NORMS**/




largest_norms(links, rechts, norm_list1, norm_list2, cut_list,
              length_nlist1, length_nlist2, length_clist, LINK)
   wort *links;
   wort *rechts;
   simple_list *norm_list1;
   simple_list *norm_list2;
   simple_list *cut_list;
   int length_nlist1;
   int length_nlist2;
   int length_clist;
   struct LOC_norm_meth1 *LINK;
{  /**LARGEST_NORMS**/


   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   /*'                                                                   '*/
   /*' level : 2                   called_by : NORM_METH1                '*/
   /*'                                                                   '*/
   /*' parameters :                                                      '*/
   /*' ----------                                                        '*/
   /*'      -ref. : pairs          |  zu bestimmendes Normalformpaar     '*/
   /*'                                                                   '*/
   /*'      -val. : norm_list1,                                          '*/
   /*'              norm_list2     |  Mengen von Normalformen            '*/
   /*'              cut_list       |  Schnittmenge der Normalformmengen  '*/
   /*'              length_nlist1,                                       '*/
   /*'              length_nlist2  |  Anzahl der Elemente der Normalform-'*/
   /*'                                mengen                             '*/
   /*'              length_clist   |  Anzahl der Elemente der Schnitt-   '*/
   /*'                                menge                              '*/
   /*'                                                                   '*/
   /*'     -glob. : ord_type       |  Ordnungstyp                        '*/
   /*'              function_g     |  Gewichtsfunktion                   '*/
   /*'              SMALLER           from module ORDERINGS              '*/
   /*'              EQUAL             from module ORDERINGS              '*/
   /*'              SMALLEST1         from module SERVICE                '*/
   /*'              SMALLEST2         from module SERVICE                '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*' description : LARGEST_NORMS bestimmt aus den Normalfmengen        '*/
   /*' -----------   'norm_list1' und 'norm_list2' je eine Normalform,   '*/
   /*' so dass, sofern moeglich , folgende Bedingung erfuellt ist:       '*/
   /*' Die beiden Normalformen sind verschieden und sie sind die ( bzgl. '*/
   /*' der Wohlordung) beiden groessten Normalformen mit dieser          '*/
   /*' Eigenschaft.                                                      '*/
   /*'                                                                   '*/
   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   simple_list *dummy;
   wort hilf_links;
   wort hilf_rechts;





   if (length_nlist1 == length_clist && length_nlist2 == length_clist)
   {
      if (length_clist > 1)
      {
         if (length_clist == 2)
         {
            *links = cut_list->word;
            *rechts = cut_list->next_x->word;
         }
         else
         {
            largest1(links, norm_list1, LINK->ord_type,
                     LINK->function_g, LINK->LINK->syllable_table);
            dummy = (simple_list *)malloc(sizeof(simple_list));
            dummy->word = *links;
            dummy->next_x = NULL;
            largest2(rechts, norm_list2, dummy, LINK->ord_type,
                     LINK->function_g, LINK->LINK->syllable_table);
         }
      }
      else
      {
         *links = cut_list->word;
         *rechts = cut_list->word;
      }
   }
   else if (length_nlist1 == length_clist
            && length_nlist2 > length_clist)
   {
      largest1(links, norm_list1, LINK->ord_type, LINK->function_g,
               LINK->LINK->syllable_table);
      dummy = (simple_list *)malloc(sizeof(simple_list));
      dummy->word = *links;
      dummy->next_x = NULL;
      largest2(rechts, norm_list2, dummy, LINK->ord_type,
               LINK->function_g, LINK->LINK->syllable_table);
   }
   else if (length_nlist1 > length_clist
            && length_nlist2 == length_clist)
   {
      largest1(rechts, norm_list2, LINK->ord_type, LINK->function_g,
               LINK->LINK->syllable_table);
      dummy = (simple_list *)malloc(sizeof(simple_list));
      dummy->word = *rechts;
      dummy->next_x = NULL;
      largest2(links, norm_list1, dummy, LINK->ord_type,
               LINK->function_g, LINK->LINK->syllable_table);
   }
   else
   {
      largest1(links, norm_list1, LINK->ord_type, LINK->function_g,
               LINK->LINK->syllable_table);
      largest1(rechts, norm_list2, LINK->ord_type, LINK->function_g,
               LINK->LINK->syllable_table);
      if (equal(*links, *rechts))
      {
         dummy = (simple_list *)malloc(sizeof(simple_list));
         dummy->next_x = NULL;
         dummy->word = *links;
         largest2(&hilf_rechts, norm_list2, dummy, LINK->ord_type,
                  LINK->function_g, LINK->LINK->syllable_table);
         largest2(&hilf_links, norm_list1, dummy, LINK->ord_type,
                  LINK->function_g, LINK->LINK->syllable_table);

         do
         {
            sm_ok = false;
            incomp = false;
            switch (smaller(LINK->ord_type, hilf_links, hilf_rechts,
                            LINK->function_g,
                            LINK->LINK->syllable_table, set_of_rules))
            {

             case 1:
               sm_ok = true;
               *rechts = hilf_rechts;
               break;

             case 0:
             case -1:
               sm_ok = true;
               *links = hilf_links;
               break;
            }/*case*/
         } while (!(incomp || sm_ok));

      }
   }

}  /**LARGEST_NORMS**/







norm_meth1(links, rechts, norm_list1, norm_list2, cut_list, rules,
           ord_type_, function_g_, LINK)
   wort *links;
   wort *rechts;
   simple_list *norm_list1;
   simple_list *norm_list2;
   simple_list **cut_list;
   regelmenge **rules;
   int ord_type_;
   g_type function_g_;
   struct LOC_select_norms *LINK;
{  /**NORM_METH1**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : SELECT_NORMS              #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : pairs          |  Liste, deren 1.Element ein         #*/
   /*#                                kritisches Paar darstellt          #*/
   /*#              new_rules      |  Liste fuer neu erzeugten Regeln    #*/
   /*#                                                                   #*/
   /*#      -val. : cut_list       |  Liste der Schnittmenge der Normal- #*/
   /*#                                formen                             #*/
   /*#              norm_list1,                                          #*/
   /*#              norm_list2     |  Mengen der Normalformen zu         #*/
   /*#                                'pairs^.r.links' und               #*/
   /*#                                'pairs^.r.rechts'                  #*/
   /*#              ord_type       |  Ordnungstyp                        #*/
   /*#              function_g     |  Gewichtsfunktion                   #*/
   /*#                                                                   #*/
   /*#     -glob. : reduce_strategy|  Reduktionsstrategie                #*/
   /*#              norm_strategy  |  Normalformstrategie                #*/
   /*#              choose_norms   |  Indikator fuer Wahl der Normal-    #*/
   /*#                                formen durch den Benutzer          #*/
   /*#              take_rules     |  Indikator fuer die Erzeugung von   #*/
   /*#                                moeglichst vielen, einer oder      #*/
   /*#                                keiner Regel(n)                    #*/
   /*#              choose_priority|  Indikator fuer die Bevorzugung von,#*/
   /*#                                bzgl. der Wohlordnung, kleinen bzw.#*/
   /*#                                grossen Normalformen               #*/
   /*#              TAKE_ALL_RULES                                       #*/
   /*#              PRINT_LIST     from module INOUT                     #*/
   /*#              READ_NORM      from module INOUT                     #*/
   /*#              SMALLEST1      from module SERVICE                   #*/
   /*#              SMALLEST2      from module SERVICE                   #*/
   /*#              LARGEST1       from module SERVICE                   #*/
   /*#              LARGEST2       from module SERVICE                   #*/
   /*#                                                                   #*/
   /*# description : NORM_METH1 bestimmt, falls die zu 'pairs' gehoeren- #*/
   /*# -----------   den Normlformen niicht vom Benutzer gewaehlt werden #*/
   /*# (not 'choose_norms') diese anhand der Normalformmengen derart,    #*/
   /*# dass moeglichst viele, genau eine oder keine neue Regel(n) erzeugt#*/
   /*# werden (s. 'take_rules').
   {# Falls der Parameter 'take_rules' die zu waehlenden Normalformen   #*/
   /*# nicht eindeutig spezifiziert, werden von den in Frage kommenden   #*/
   /*# Normalformen in Abhaengigkeit von 'choose_priority' bzgl. der     #*/
   /*# Wohlordnung moeglichst kleine bzw. grosse Normalformen bestimmt.  #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   struct LOC_norm_meth1 V;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      V.function_g[alpha] = function_g_[alpha];

   V.LINK = LINK;
   V.ord_type = ord_type_;

   if (choose_norms
       && (norm_list1->next_x != NULL || norm_list2->next_x != NULL))
   {
      print_list(stdout, "Normalformen:", norm_list1);
      print_list(stdout, "Normalformen:", norm_list2);
      if (norm_list1->next_x != NULL)
      {
         printf(
           "       \"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\n");
         read_norm(links, 1);
      }
      if (norm_list2->next_x != NULL)
      {
         read_norm(rechts, 2);
         printf(
           "       \"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\n");
      }
   }
   else if (take_rules == 1)
   {
      take_all_rules(rules, norm_list1, norm_list2);
      if (go_99)
         return;

      if (*rules == NULL)
      {
         *rules = (regelmenge *)malloc(sizeof(regelmenge));
         memcpy((*rules)->r.links.str,
           "a                                                                                                                                                                                                                                                              ",
           sizeof(zkette));
         (*rules)->r.links.length = 1;
         memcpy((*rules)->r.rechts.str,
           "a                                                                                                                                                                                                                                                              ",
           sizeof(zkette));
         (*rules)->r.rechts.length = 1;
         (*rules)->r.l_maxf = NULL;
         (*rules)->r.r_maxf = NULL;
      }
   }
   else if (*cut_list == NULL || take_rules == 3)
   {
      if (*cut_list == NULL)
      {
         if (choose_priority == 1)
         {
            smallest1(links, norm_list1, V.ord_type, V.function_g,
                      LINK->syllable_table);
            smallest1(rechts, norm_list2, V.ord_type, V.function_g,
                      LINK->syllable_table);
         }
         else
         {
            largest1(links, norm_list1, V.ord_type, V.function_g,
                     LINK->syllable_table);
            largest1(rechts, norm_list2, V.ord_type, V.function_g,
                     LINK->syllable_table);
         }
      }
      else
      {
         length_clist = anzahl(*cut_list);
         if (*LINK->length_nlist1 > length_clist
             || *LINK->length_nlist2 > length_clist
             || length_clist > 1)
         {
            if (choose_priority == 1)
               smallest_norms(links, rechts, norm_list1, norm_list2,
                              *cut_list, *LINK->length_nlist1,
                              *LINK->length_nlist2, length_clist, &V);
            else
               largest_norms(links, rechts, norm_list1, norm_list2,
                             *cut_list, *LINK->length_nlist1,
                             *LINK->length_nlist2, length_clist, &V);
         }
         else
         {
            *links = (*cut_list)->word;
            *rechts = (*cut_list)->word;
         }
      }
   }
   else
   {
      *links = (*cut_list)->word;
      *rechts = (*cut_list)->word;
   }




}  /**NORM_METH1**/



norm_meth2(word1, word2, list_x, norm_list1, cut_list, rules,
           ord_type, function_g_, syllable_table, LINK)
   wort *word1;
   wort *word2;
   regelmenge *list_x;
   simple_list *norm_list1;
   simple_list **cut_list;
   regelmenge *rules;
   int ord_type;
   g_type function_g_;
   table syllable_table;
   struct LOC_select_norms *LINK;
{  /**NORM_METH2**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : SELECT_NORMS              #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : pairs          |  Liste, deren 1.Element ein         #*/
   /*#                                kritisches Paar darstellt          #*/
   /*#              new_rules      |  Liste fuer neu erzeugten Regeln    #*/
   /*#                                                                   #*/
   /*#      -val. : list           |  Regelmenge                         #*/
   /*#              cut_list       |  Liste der Schnittmenge der Normal- #*/
   /*#                                formen                             #*/
   /*#              norm_list1     |  Menge der Normalformen zu          #*/
   /*#                                'pairs^.r.links'                   #*/
   /*#              ord_type       |  Ordnungstyp                        #*/
   /*#              function_g     |  Gewichtsfunktion                   #*/
   /*#                                                                   #*/
   /*#     -glob. : overlap_statistic                                    #*/
   /*#                             |  Indikator fuer Erstellung einer    #*/
   /*#                                Statistik ueber die betrachteten   #*/
   /*#                                kritischen Paare                   #*/
   /*#              norm_time      |  Zeitmessvariable fuer Normalform-  #*/
   /*#                                bestimmung                         #*/
   /*#              all_norm_time  |  Zeitmessvariable fuer Gesamtzeit   #*/
   /*#                                der Normalformbestimmung           #*/
   /*#              reduce_strategy|  Reduktionsstrategie                #*/
   /*#              choose_norms   |  Indikator fuer Wahl der Normal-    #*/
   /*#                                formen durch den Benutzer          #*/
   /*#              take_rules     |  Indikator fuer die Erzeugung von   #*/
   /*#                                moeglichst vielen, einer oder      #*/
   /*#                                keiner Regel(n)                    #*/
   /*#              choose_priority|  Indikator fuer die Bevorzugung von,#*/
   /*#                                bzgl. der Wohlordnung, kleinen bzw.#*/
   /*#                                grossen Normalformen               #*/
   /*#              TAKE_ALL_RULES                                       #*/
   /*#              PRINT_LIST     from module INOUT                     #*/
   /*#              READ_NORM      from module INOUT                     #*/
   /*#              SMALLEST1      from module SERVICE                   #*/
   /*#              SMALLEST2      from module SERVICE                   #*/
   /*#              LARGEST1       from module SERVICE                   #*/
   /*#              LARGEST2       from module SERVICE                   #*/
   /*#              DRIN           from module NORMALF                   #*/
   /*#                                                                   #*/
   /*# description : NORM_METH2 bestimmt zu 'pairs^.r.links' die Menge   #*/
   /*# -----------   aller Normalformen (sofern diese noch nicht be-     #*/
   /*# rechnet wurde), wogegen zu 'pairs^.r.rechts' genau eine Normalform#*/
   /*# mit Hilfe der Reduktionsstrategie 'reduce_strategy' berechnet     #*/
   /*# wird.                                                             #*/
   /*# Die Auswahl der Normalform(en) zu dem kritischen Wort 'pairs^.r.  #*/
   /*# links' erfolgt durch den Benutzer oder aber analog zu NORM_METH1  #*/
   /*# in Abhaendigkeit von den Parametern 'take_rules' und 'choose_     #*/
   /*# priority'.                                                        #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   g_type function_g;
   boolean modified;
   simple_list *norm_list2;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];

   *cut_list = NULL;

   if (!overlap_statistic)
   {
      norm_time = clock_x();
      normalform(*word1, list_x, ord_type, function_g, syllable_table,
                 &norm_list1);
      norm_time = clock_x() - norm_time;
      all_norm_time += norm_time;
   }


   norm_time = clock_x();
   switch (reduce_strategy)
   {

    case 1:
    case 6:
    case 7:
      ableiten(list_x, *word2, word2, reduce_strategy, &modified);
      break;

    case 2:
    case 3:
      sortieren(list_x, &sorted_set, reduce_strategy);
      ableiten(sorted_set, *word2, word2, reduce_strategy, &modified);
      break;
   }/** case **/

   norm_time = clock_x() - norm_time;
   all_norm_time += norm_time;

   if (choose_norms && norm_list1->next_x != NULL)
   {
      print_list(stdout, "Normalformen:", norm_list1);
      printf(
        "       \"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\n");
      read_norm(word1, 3);
      printf(
        "       \"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\"\n");
   }
   else
   {
      if (drin(*word2, norm_list1, ord_type, function_g,
               syllable_table))
      {
         *cut_list = (simple_list *)malloc(sizeof(simple_list));
         (*cut_list)->word = *word1;
      }

      if (*cut_list != NULL && take_rules == 2)
         *word1 = *word2;
      else if (take_rules == 1)
      {
         if (*cut_list == NULL
             || *cut_list != NULL && norm_list1->next_x != NULL)
         {
            norm_list2 = (simple_list *)malloc(sizeof(simple_list));
            norm_list2->word = *word2;
            norm_list2->next_x = NULL;
            take_all_rules(&rules, norm_list1, norm_list2);
            if (go_99)
               return;

            if (rules == NULL)
            {
               rules = (regelmenge *)malloc(sizeof(regelmenge));
               memcpy(rules->r.links.str,
                 "a                                                                                                                                                                                                                                                              ",
                 sizeof(zkette));
               rules->r.links.length = 1;
               memcpy(rules->r.rechts.str,
                 "a                                                                                                                                                                                                                                                              ",
                 sizeof(zkette));
               rules->r.rechts.length = 1;
               rules->r.l_maxf = NULL;
               rules->r.r_maxf = NULL;
            }
         }
         else
         {
            rules = (regelmenge *)malloc(sizeof(regelmenge));
            rules->next_x = NULL;
            rules->r.links = *word1;
            rules->r.rechts = *word1;
            rules->r.l_maxf = NULL;
            rules->r.r_maxf = NULL;
         }
      }
      else if (drin(*word2, norm_list1, ord_type, function_g,
                    syllable_table))
      {
         if (choose_priority == 1)
            smallest2(word1, norm_list1, *cut_list, ord_type,
                      function_g, syllable_table);
         else
            largest2(word1, norm_list1, *cut_list, ord_type,
                     function_g, syllable_table);
      }
      else if (choose_priority == 1)
         smallest1(word1, norm_list1, ord_type, function_g,
                   syllable_table);
      else
         largest1(word1, norm_list1, ord_type, function_g,
                  syllable_table);
   }

}  /**NORM_METH2**/










select_norms(links, rechts, rules, list_x, cut_list, ord_type,
             function_g_, syllable_table_, stat_par, length_nlist1_,
             length_nlist2_)
   wort *links;
   wort *rechts;
   regelmenge **rules;
   regelmenge *list_x;
   simple_list **cut_list;
   int ord_type;
   g_type function_g_;
   table syllable_table_;
   statistic_params *stat_par;
   int *length_nlist1_;
   int *length_nlist2_;
{  /**SELECT_NORMS**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : NORMALIZE,                **/
   /**                                         NORMALIZE_MOD,            **/
   /**                                         NEW_RULES                 **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : pairs          |  Liste, deren 1. Element ein        **/
   /**                                kritisches Paar darstellt          **/
   /**              new_rules      |  Liste fuer neu erzeugten Regeln    **/
   /**              list           |  Regelmenge                         **/
   /**              cut_list       |  Liste der Schnittmenge der Normal- **/
   /**                                formen                             **/
   /**              stat_par       |  Paramter der zu verwenden Statistik**/
   /**              length_nlist1,                                       **/
   /**              length_nlist2  |  Laenge der Normalformmengen zu     **/
   /**                                'pairs^.r.links' und
{*                                                'pairs^.r.rechts'  **/
   /**                                                                   **/
   /**      -val. : list           |  Regelmenge                         **/
   /**              ord_type       |  Ordnungstyp                        **/
   /**              function_g     |  Gewichtsfunktion                   **/
   /**                                                                   **/
   /**     -glob. : norm_time      |  Zeitmessvariable fuer Normalform-  **/
   /**                                bestimmung                         **/
   /**              all_norm_time  |  Zeitmessvariable fuer Gesamtzeit   **/
   /**                                der Normalformbestimmung           **/
   /**              stat_par       |  Statistik-Parameter                **/
   /**              reduce_strategy|  Reduktionsstrategie                **/
   /**              norm_strategy  |  Normalformstrategie                **/
   /**              reduce_test    |  Indikator fuer Durchfuehrung des   **/
   /**                                'Reduktionstest'                   **/
   /**              made_test      |  Indikator fuer 'Reduktionstest     **/
   /**                                waehrend dem aktuellen Lauf von    **/
   /**                                COSY bereits einmal durchgefuehrt  **/
   /**              overlap_statistic                                    **/
   /**                             |  Indikator fuer Erstellung einer    **/
   /**                                Statistik ueber die betrachteten   **/
   /**                                kritischen Paare                   **/
   /**              ALL_NORMS1                                           **/
   /**              STEP_BY_STEP                                         **/
   /**              TEST_LENGTH                                          **/
   /**              PRINT_NORMS    from module INOUT                     **/
   /**              SMALLER        from module SERVICE                   **/
   /**              SWAP           from module SERVICE                   **/
   /**              ABLEITEN       from module ABLEITUNG                 **/
   /**              SORTIEREN      from module ABLEITUNG                 **/
   /**                                                                   **/
   /** description : SELECT_NORMS bestimmt in Abhaengigkeit von          **/
   /** -----------   'norm_strategy' eine oder mehrere Normalformen zu   **/
   /** 'pairs^.r.links' und 'pairs^.r.rechts'.                           **/
   /** Im ersteren Fall wird das Normalformpaar wieder in 'pairs^'       **/
   /** abgespeichert in letzterem Fall wird 'new_rules' als Menge der    **/
   /** daraus resultierenden Regeln erzeugt.                             **/
   /**                                                                   **/
   /***********************************************************************/
   struct LOC_select_norms V;
   g_type function_g;
   boolean modified;
   statistic_params *with;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];
   V.syllable_table = syllable_table_;
   V.length_nlist1 = length_nlist1_;
   V.length_nlist2 = length_nlist2_;
   with = stat_par;


   *cut_list = NULL;
   if (reduce_strategy == 5)
   {
      norm_time = clock_x();
      step_by_step(links, rechts, list_x, reduce_test, &plus_steps,
                   &normal_steps, ord_type, function_g, &modified,
                   &modified);
      if (go_99)
         return;
      norm_time = clock_x() - norm_time;
      all_norm_time += norm_time;
      if (reduce_test)
         made_test = true;
   }
   else
   {

      if (norm_strategy == 1 || overlap_statistic || norm_listing)
      {
         all_norms1(*links, *rechts, list_x, &norm_list1, &norm_list2,
                    cut_list, ord_type, function_g, V.syllable_table);

         if (overlap_statistic || norm_strategy <= 2)
         {
            *V.length_nlist1 = anzahl(norm_list1);
            test_length(*V.length_nlist1, &length_greater1,
                        &length_greater2);
            *V.length_nlist2 = anzahl(norm_list2);
            test_length(*V.length_nlist2, &length_greater1,
                        &length_greater2);
         }

         if (norm_listing)
         {
            print_norms(stdout, *links, *rechts, norm_list1,
                        norm_list2, *cut_list);
            print_norms(temp_protocol, *links, *rechts, norm_list1,
                        norm_list2, *cut_list);
         }

      }  /** if **/


      if (norm_strategy == 1)
         norm_meth1(links, rechts, norm_list1, norm_list2, cut_list,
                    rules, ord_type, function_g, &V);
      else if (norm_strategy == 2)
      {
         do
         {
            sm_ok = false;
            incomp = false;
            switch (smaller(ord_type, *rechts, *links, function_g,
                            V.syllable_table, set_of_rules))
            {

             case 1:
               sm_ok = true;
               norm_meth2(links, rechts, list_x, norm_list1, cut_list,
                          *rules, ord_type, function_g,
                          V.syllable_table, &V);
               if (go_99)
                  return;
               break;

             case 0:
             case -1:
               sm_ok = true;
               swap_x_x(links, rechts);
               norm_meth2(rechts, links, list_x, norm_list2, cut_list,
                          *rules, ord_type, function_g,
                          V.syllable_table, &V);
               if (go_99)
                  return;
               break;
            }/*case*/













         } while (!(incomp || sm_ok));
      }
      else if (norm_strategy == 3)
      {
         norm_time = clock_x();

         switch (reduce_strategy)
         {

          case 1:
          case 6:
          case 7:
            ableiten(list_x, *links, links, reduce_strategy,
                     &modified);
            ableiten(list_x, *rechts, rechts, reduce_strategy,
                     &modified);
            break;

          case 2:
          case 3:
            sortieren(list_x, &sorted_set, reduce_strategy);
            ableiten(sorted_set, *links, links, reduce_strategy,
                     &modified);
            ableiten(sorted_set, *rechts, rechts, reduce_strategy,
                     &modified);
            break;
         }/** case **/

         norm_time = clock_x() - norm_time;
         all_norm_time += norm_time;
      }

   }

}  /**SELECT_NORMS**/




/*global*/
normalize(rules, pairs, method, ord_type, function_g_,
          syllable_table_, stat_par)
   regelmenge *rules;
   regelmenge *pairs;
   int method;
   int ord_type;
   g_type function_g_;
   table syllable_table_;
   statistic_params *stat_par;
{  /**NORMALIZE**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGIE_KB              **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : stat_par      | Statistik-Parameter                  **/
   /**                                                                   **/
   /**      -val. : rules         | Regelmenge                           **/
   /**              pairs         | Liste kritischer Paare               **/
   /**              method        | Ableitungsmethode                    **/
   /**                                                                   **/
   /**     -glob. : norm_strategy | Normalformstrategie                  **/
   /**              overlap_statistic                                    **/
   /**                            | Indikator fuer Erstellung einer      **/
   /**                              Statistik ueber die betrachteten     **/
   /**                              kritischen Paare                     **/
   /**              norm_listing  | Indikator fuer Auflistung der Normal-**/
   /**                              formen                               **/
   /**              SELECT_NORMS                                         **/
   /**              PRINT_FAIL    from module INOUT                      **/
   /**              PRINT_HIT     from module INOUT                      **/
   /**              ANZAHL        from module NORMALF                    **/
   /**              EQUAL         from module ORDERINGS                  **/
   /**              ABLEITEN      from module ABLEITUNG                  **/
   /**                                                                   **/
   /** description : NORMALIZE bringt linke und rechte Seiten aller      **/
   /** -----------   Listenelemente von 'pairs' auf Normalform bzgl.     **/
   /** der Regelmenge 'rules' ; Elemente mit gleichen Seiten werden      **/
   /** nicht behandelt !                                                 **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   table syllable_table;
   simple_list *cut_list;
   statistic_params *with;
   int alpha1, alpha2;
   int omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      function_g[alpha1] = function_g_[alpha1];

   omega = sizeof( *syllable_table_ ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      for ( alpha2 = 0; alpha2 < omega; alpha2++ )
         syllable_table[alpha1][alpha2] = syllable_table_[alpha1][alpha2];

   with = stat_par;   /** with **/

   global_pairs = pairs;
   global_count = 0;
   global_kind = 1;   /*fuer normalize*/

   while (pairs != NULL)
   {

      if (!equal(pairs->r.links, pairs->r.rechts))
      {
         select_norms(&pairs->r.links, &pairs->r.rechts, &new_rule,
                      rules, &cut_list, ord_type, function_g,
                      syllable_table, &kbs_statistic, &length_nlist1,
                      &length_nlist2);
         if (go_99)
            return;
      }

      if (!equal(pairs->r.links, pairs->r.rechts))
      {

         if (norm_listing && norm_strategy <= 2 || overlap_statistic)
         {
            if (cut_list != NULL)
            {
               if (overlap_statistic)
                  failed++;
               if (norm_listing)
               {
                  print_fail(stdout);
                  print_fail(temp_protocol);
               }
            }
         }

         if (overlap_statistic && cut_list != NULL)
            pairs->marked = true;
         else
            pairs->marked = false;
      }
      else if (overlap_statistic || norm_listing)
      {
         length_clist = anzahl(cut_list);
         if (length_nlist1 > length_clist
             || length_nlist2 > length_clist)
         {
            nfound++;
            print_hit(stdout);
            print_hit(temp_protocol);
         }
      }


      pairs = pairs->next_x;
      global_count++;
   }  /** while **/


   global_kind = 0;



}  /**NORMALIZE**/


normalize_mod(rules, pairs, method, ord_type, function_g_,
              syllable_table, stat_par)
   regelmenge *rules;
   regelmenge **pairs;
   int method;
   int ord_type;
   g_type function_g_;
   table syllable_table;
   statistic_params *stat_par;
{  /**NORMALIZE_MOD**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGIE_KB              **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : stat_par      | Statistik-Parameter                  **/
   /**                                                                   **/
   /**      -val. : rules         | Regelmenge                           **/
   /**              pairs         | Liste kritischer Paare               **/
   /**              method        | Ableitungsmethode                    **/
   /**                                                                   **/
   /**     -glob. : norm_strategy | Normalformstrategie                  **/
   /**              overlap_statistic                                    **/
   /**                            | Indikator fuer Erstellung einer      **/
   /**                              Statistik ueber die betrachteten     **/
   /**                              kritischen Paare                     **/
   /**              norm_listing  | Indikator fuer Auflistung der Normal-**/
   /**                              formen                               **/
   /**              SELECT_NORMS                                         **/
   /**              PRINT_FAIL    from module INOUT                      **/
   /**              PRINT_HIT     from module INOUT                      **/
   /**              CONCAT        from module SERVICE                    **/
   /**              ANZAHL        from module NORMALF                    **/
   /**              EQUAL         from module ORDERINGS                  **/
   /**              ABLEITEN      from module ABLEITUNG                  **/
   /**                                                                   **/
   /** description : NORMALIZE_MOD bestimmt mit Hilfe von SELECT_NORMS   **/
   /** -----------   eine Menge von Normalformpaaren zu der Menge der    **/
   /** kritischen Paare.                                                 **/
   /** (Es koennen durchaus mehrere Normalformpaare zu einem kritischen  **/
   /**  Paar gehoeren!)                                                  **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   simple_list *cut_list;
   regelmenge *new_rules;
   regelmenge *all_new_rules;
   regelmenge *ptr1;
   regelmenge *split;
   statistic_params *with;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];

   global_pairs = NULL;
   global_count = 0;
   global_kind = 2;   /*fuer normalize_mod*/


   all_new_rules = NULL;
   split = NULL;
   new_rules = NULL;
   with = stat_par;

   while (*pairs != NULL)
   {
      if (!equal((*pairs)->r.links, (*pairs)->r.rechts))
      {
         select_norms(&(*pairs)->r.links, &(*pairs)->r.rechts,
                      &new_rules, rules, &cut_list, ord_type,
                      function_g, syllable_table, &kbs_statistic,
                      &length_nlist1, &length_nlist2);
         if (go_99)
            return;
         ptr1 = new_rules;

         while (ptr1 != NULL)
         {
            if (!equal(ptr1->r.links, ptr1->r.rechts))
            {
               if (norm_listing && norm_strategy <= 2
                   || overlap_statistic)
               {
                  if (cut_list != NULL)
                  {
                     if (overlap_statistic)
                        failed++;
                     if (norm_listing)
                     {
                        print_fail(stdout);
                        print_fail(temp_protocol);
                     }
                  }
               }
               if (overlap_statistic && cut_list != NULL)
                  ptr1->marked = true;
               else
                  ptr1->marked = false;
            }
            else if (overlap_statistic || norm_listing)
            {
               length_clist = anzahl(cut_list);
               if (length_nlist1 > length_clist
                   || length_nlist2 > length_clist)
               {
                  nfound++;
                  print_hit(stdout);
                  print_hit(temp_protocol);
               }
            }
            ptr1 = ptr1->next_x;
         }  /* while */

         concat(&all_new_rules, new_rules, &split);
         global_pairs = all_new_rules;
      }  /* if    */

      *pairs = (*pairs)->next_x;
      global_count++;
   }
   *pairs = all_new_rules;

   global_kind = 0;

}  /**NORMALIZE_MOD**/












remove_knuth(ptr, net)
   regelmenge **ptr;
   regelmenge **net;
{  /**REMOVE**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : NORM                      #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : ptr, net                                             #*/
   /*#                                                                   #*/
   /*# description :                                                     #*/
   /*# -----------                                                       #*/
   /*# Entfernt 'ptr^' aus 'net'. 'ptr' wird auf ptr^.next gesetzt.      #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   regelmenge *kpl;



   kpl = *net;

   if (*net == *ptr)
   {
      *ptr = (*ptr)->next_x;
      *net = *ptr;
   }
   else
   {
      while (kpl->next_x != *ptr)
         kpl = kpl->next_x;
      kpl->next_x = (*ptr)->next_x;
      *ptr = (*ptr)->next_x;
   }

}  /**REMOVE**/











norm(net, method)
   regelmenge **net;
   int method;
{  /**NORM**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : main program              **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : net                                                  **/
   /**                                                                   **/
   /**      -val. : method                                               **/
   /**                                                                   **/
   /**     -glob. : ABLEITEN      from module ABLEITUNG                  **/
   /**                                                                   **/
   /** description : Normiert Regelsystem 'net'.                         **/
   /** -----------                                                       **/
   /**                                                                   **/
   /***********************************************************************/
   regelmenge *keep;
   regelmenge *run;
   boolean dummy;












   keep = *net;

   do
   {
      run = keep->next_x;
      while (run != NULL)
      {
         if (index1(keep->r.links, run->r.links) != 0)
         {
            remove_knuth(&keep, net);
            run = keep->next_x;
         }
         else
         {
            if (index1(run->r.links, keep->r.links) != 0)
               remove_knuth(&run, net);
            else
               run = run->next_x;
            if (run == NULL)
            {
               if (keep->next_x != NULL)
                  keep = keep->next_x;
            }
         }  /** else **/
      }
   } while (keep->next_x != NULL);

   keep = *net;

   while (keep != NULL)
   {
      norm_time = clock_x();
      ableiten(*net, keep->r.rechts, &keep->r.rechts, method, &dummy);
      norm_time = clock_x() - norm_time;
      all_norm_time += norm_time;
      keep = keep->next_x;
   }

}  /*NORM*/


/* Local variables for strategie_mod: */
struct LOC_strategie_mod {
   regelmenge *set_of_rules;
   jmp_buf _jl99;
   integer clock_on;
   /*last_element          : rmzeiger;*/
   regelmenge *new_element;
   integer count;
} ;



/*Bemerkung: compare1,compare2 und last_element wurden global gemacht,
            um ein Undo zu ermoeglichen*/







insert_rules(set_of_rules, last_element, LINK)
   regelmenge **set_of_rules;
   regelmenge **last_element;
   struct LOC_strategie_mod *LINK;
{  /**INSERT_RULES**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : ENDE                      #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : set_of_rules   |  Regelmenge                         #*/
   /*#              last_element   |  letztes Element der Regelmenge     #*/
   /*#                                                                   #*/
   /*#      -val. :                                                      #*/
   /*#                                                                   #*/
   /*#     -glob. : add_rules      |  hinzuzufuegende Regeln             #*/
   /*#              SORTIEREN         from module ABLEITUNG              #*/
   /*#              ABLEITEN          from module ABLEITUNG              #*/
   /*#              EQUAL             from module ORDERINGS              #*/
   /*#              SMALLER           from module ORDERINGS              #*/
   /*#              INSERT_MARKED     from module SERVICE                #*/
   /*#              SWAP              from module SERVICE                #*/
   /*#                                                                   #*/
   /*# description : INSERT_RULES fuegt die neuen Regeln 'add_rules',    #*/
   /*# -----------   nachdem sie bzgl. der Regelmenge 'minimiert' wurden #*/
   /*# zu dieser hinzu.                                                  #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   boolean modified;






   while (add_rules != NULL)
   {
      norm_time = clock_x();
      switch (reduce_strategy)
      {

       case 1:
       case 6:
       case 7:
         ableiten(*set_of_rules, add_rules->r.links,
                  &add_rules->r.links, reduce_strategy, &modified);
         ableiten(*set_of_rules, add_rules->r.rechts,
                  &add_rules->r.rechts, reduce_strategy, &modified);
         break;

       case 2:
       case 3:
         sortieren(*set_of_rules, &sorted_set, reduce_strategy);
         ableiten(sorted_set, add_rules->r.links, &add_rules->r.links,
                  reduce_strategy, &modified);
         ableiten(sorted_set, add_rules->r.rechts,
                  &add_rules->r.rechts, reduce_strategy, &modified);
         break;
      }/** case **/

      norm_time = clock_x() - norm_time;
      all_norm_time += norm_time;

      if (!equal(add_rules->r.links, add_rules->r.rechts))
      {
         do
         {
            sm_ok = false;
            incomp = false;
            switch (smaller(ord_type, add_rules->r.links,
                            add_rules->r.rechts, function_g,
                            syllable_table, *set_of_rules))
            {

             case 1:
               sm_ok = true;
               swap_x_x(&add_rules->r.links, &add_rules->r.rechts);
               break;

             case 0:
               sm_ok = true;
               break;

             case -1:
               if (incomp_pairs != 3)
               {
                  handle_inc_pairs(add_rules->r.links,
                    add_rules->r.rechts, incomp_pairs, function_g,
                    ord_type, syllable_table, *set_of_rules, &go_99,
                    &incomp);
                  if (go_99)
                     longjmp(LINK->_jl99, 1);
               }
               else
               {  /*postponing*/
                  incomp = true;
                  insert_rear_pp(add_rules->r.links,
                                 add_rules->r.rechts, &postponing_set,
                                 &last_pp_element, false,
                                 add_rules->pc_po_mark);
               }
               break;
            }/*case*/
         } while (!(incomp || sm_ok));

         if (pair_criteria == 6)
            mark_rule_pc_po(add_rules);
         if (!incomp)
         {
            insert_marked(set_of_rules, last_element,
                          add_rules->r.links, add_rules->r.rechts,
                          false, add_rules->pc_po_mark, -2, -2,
                          add_rules->nr, false);
                /*-2:add. rules*/
         }  /*neue nummer wurde schon gegeben*/
      }

      add_rules = add_rules->next_x;
   }  /** while **/

   insert_x_x = false;

}  /**INSERT_RULES**/








ende_fkt(count, set_of_rules, overlaps, last_element, LINK)
   int *count;
   regelmenge **set_of_rules;
   list_of_crit_words **overlaps;
   regelmenge **last_element;
   struct LOC_strategie_mod *LINK;
{  /**ENDE**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : NEW_RULES                 #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : set_of_rules   |  Regelmenge                         #*/
   /*#              last_element   |  Zeiger auf das letzte Element der  #*/
   /*#                                Regelmenge                         #*/
   /*#              count          |  Zaehler fuer die Anzahl der neu    #*/
   /*#                                erzeugten Regeln                   #*/
   /*#                                                                   #*/
   /*#     -glob. : interrupt      |  Indikator fuer Benutzereingriff    #*/
   /*#              inter_steps    |  Schrittweite zwischen zwei         #*/
   /*#                                Unterbrechungen                    #*/
   /*#              status_changed |  Indikator fuer Veraenderung des    #*/
   /*#                                Zustandsvektors                    #*/
   /*#              exit           |  Indikator fuer Abbruch des Ver-    #*/
   /*#                                vollstaendigungslaufs              #*/
   /*#              insert         |  Indikator fuer aktuelle Er-        #*/
   /*#                                weiterung der Regelmenge           #*/
   /*#              extended       |  Indikator fuer Erweiterung der     #*/
   /*#                                Regelmenge                         #*/
   /*#              ready          |  Indikator fuer Fortsetzung des     #*/
   /*#                                Vervollstaendigungslaufs           #*/
   /*#              rules_remembered                                     #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : ENDE unterbricht in Abhaengigkeit von 'interrupt'   #*/
   /*# -----------   und 'inter_steps' einen Vervollstaendigungslauf.    #*/
   /*# Ein Benutzereingriff ist moeglich, falls das Interrupt-Flag       #*/
   /*# gesetzt ist und zusaetzlich 'count' >= 'inter_steps' , d.h. die   #*/
   /*# Anzahl der neu erzeugten Regeln groesser als die Schrittweite     #*/
   /*# ist.                                                              #*/
   /*# In einem solchen Fall wird die Eingabe gelesen und interpretiert, #*/
   /*# was eine Aenderung der globalen Parameter, wie z.B. Veraenderung  #*/
   /*# des Zustandsvektors ('status_changed'), Stop des Vervollstaen-    #*/
   /*# digungslaufes ('exit'), Hinzufuegen von Regeln ('insert',         #*/
   /*# 'extended') zur Folge haben kann.                                 #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   kurz_zkette temp;

   if (interrupt)
   {
      if (*count >= inter_steps)
      {
         if (quit_pressed)
         {
            quit_pressed = false;
            inter_steps = is_remember;
            interrupt = ir_remember;
            quit_count = 0;
            inttostring(temp, inter_steps, 5);
            aendere_status(64, 3, temp, 5);
            if (!interrupt)
               mod_screen_numb(60, &interrupt, false);
         }

         exit_x = false;
         ready = false;
         interrupted = true;
         print_interrupt();

         compute_new_rules(*set_of_rules, abs_rule_nr_interr,
                           &rules_new);

         while (!exit_x && !ready)
         {
            get_command(&ready, &exit_x, &terminal, &interrupted,
                        set_of_rules, overlaps, akt_alphabet,
                        alphabet, function_g, syllable_table, &undo,
                        &g_compare1, &g_compare2, &g_last_element);

            if (go_99)
               longjmp(LINK->_jl99, 1);
            if (illegal_letters && ready)
            {
               print_illegal_letters();
               ready = false;
            }
         }  /** while **/

         abs_rule_nr_interr = abs_rule_nr;

         if (status_changed)
         {
            exit_x = true;
            rules_remembered = *set_of_rules;
         }

         *count = 0;

         if (exit_x)
         {
            if (!status_changed)
            {
               print_stop(stdout, 'u');
               print_stop(temp_protocol, 'u');
               print_stop(temp_statistic, 'u');
            }
            longjmp(LINK->_jl99, 1);
         }
         else if (insert_x_x)
         {
            extended_x = true;
            print_rules_added(temp_protocol);
            print_rules_added(temp_statistic);
            print_rules(temp_protocol, add_rules,
                        "Additional rules : ", '>', rule_history);
            print_rules(temp_statistic, add_rules,
                        "Additional rules : ", '>', rule_history);
            insert_rules(set_of_rules, last_element, LINK);
         }

      }  /** if count... **/

   }  /** if interrupt... **/

}  /**ENDE**/


search(new, LINK)
   regelmenge **new;
   struct LOC_strategie_mod *LINK;
{  /**SEARCH**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : SRATEGIE_MOD              #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : new                                                  #*/
   /*#                                                                   #*/
   /*#      -val. :                                                      #*/
   /*#                                                                   #*/
   /*#     -glob. : set_of_rules                                         #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : SEARCH sucht in 'set_of_rules' von 'new' ausgehend, #*/
   /*# -----------   die naechste unveraenderte Regel.                   #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   boolean exit;
   regelmenge *pt1;



   *new = (*new)->next_x;
   pt1 = LINK->set_of_rules;
   exit = (*new == NULL);

   while (!exit)
   {
      while (pt1 != NULL && pt1 != *new)
         pt1 = pt1->next_x;

      if (pt1 == NULL)
      {
         *new = (*new)->next_x;
         pt1 = LINK->set_of_rules;
         if (*new == NULL)
            exit = true;
         else
            exit = false;
      }
      else
         exit = true;

   }  /** while **/

}  /**SEARCH**/






minimize_mod(list_x, o_type, last_element, LINK)
   regelmenge **list_x;
   int o_type;
   regelmenge **last_element;
   struct LOC_strategie_mod *LINK;
{  /**MINIMIZE_MOD**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : STRATEGIE_KB,             #*/
   /*#                                         STRATEGIE_MOD,            #*/
   /*#                                         NEW_RULES                 #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : list           |  Regelmenge                         #*/
   /*#              last_element   |  Zeiger auf letztes Element der     #*/
   /*#                                Regelmenge                         #*/
   /*#              shortened      |  Indikator fuer Veraenderung der    #*/
   /*#                                Regelmenge                         #*/
   /*#              split          |  Zeiger auf letzte unveraenderte    #*/
   /*#                                Regel                              #*/
   /*#                                                                   #*/
   /*#      -val. : o_type         |  Ordnungstyp                        #*/
   /*#                                                                   #*/
   /*#     -glob. : stat_par       |  Statistik-Parameter                #*/
   /*#              minimize_statistic                                   #*/
   /*#                             |  Indikator fuer Erstellung einer    #*/
   /*#                                Statistik ueber die Minimierung    #*/
   /*#              norm_time      |  Zeitmessvariable fuer Normalform-  #*/
   /*#                                bestimmung                         #*/
   /*#              all_norm_time  |  Zeitmessvariable fuer Gesamtzeit   #*/
   /*#                                der Normalformbestimmung           #*/
   /*#              STEP_BY_STEP                                         #*/
   /*#              ALL_NORMS1                                           #*/
   /*#              TEST_LENGTH                                          #*/
   /*#              SMALLER        from module ORDERINGS                 #*/
   /*#              EQUAL          from module ORDERINGS                 #*/
   /*#              ABLEITEN       from module ABLEITUNG                 #*/
   /*#              SORTIEREN      from module ABLEITUNG                 #*/
   /*#              SWAP           from module SERVICE                   #*/
   /*#              INSERT_REAR    from module SERVICE                   #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : MINIMIZE_MOD ueberfuehrt die Regelmenge 'list'      #*/
   /*# -----------   in ein aequivalentes System, bei dem die linken     #*/
   /*# und rechten Seiten aller Regeln Normalformen sind.                #*/
   /*# 'split' zeigt auf die letzte unveraenderte Regel.                 #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   boolean modified1;
   boolean modified2;
   boolean minimized;
   regelmenge *pt1;
   regelmenge *pt2;
   wort norm1;
   wort norm2;
   regelmenge *pt3;
   boolean marked;



   marked = false;
   pt2 = *list_x;

   if (*list_x != NULL)
   {
      do
      {
         pt3 = LINK->new_element;
         pt2 = *list_x;
         minimized = false;

         while ((*list_x)->next_x != NULL && pt2 == *list_x)
         {
            pt2 = (*list_x)->next_x;
            if (pt3 == *list_x)
               pt3 = pt3->next_x;

            if (reduce_strategy == 5)
            {
               step_by_step(&(*list_x)->r.links, &(*list_x)->r.rechts,
                            pt3, reduce_test, &min_plus_steps,
                            &min_normal_steps, ord_type, function_g,
                            &modified1, &modified2);
               if (go_99)
                  longjmp(LINK->_jl99, 1);

               norm1 = (*list_x)->r.links;
               norm2 = (*list_x)->r.rechts;
            }
            else
            {
               switch (reduce_strategy)
               {

                case 1:
                case 6:
                case 7:
                  ableiten(pt3, (*list_x)->r.links, &norm1,
                           reduce_strategy, &modified1);
                  ableiten(pt3, (*list_x)->r.rechts, &norm2,
                           reduce_strategy, &modified2);
                  break;

                case 2:
                case 3:
                  sortieren(pt3, &sorted_set, reduce_strategy);
                  ableiten(sorted_set, (*list_x)->r.links, &norm1,
                           reduce_strategy, &modified1);
                  ableiten(sorted_set, (*list_x)->r.rechts, &norm2,
                           reduce_strategy, &modified2);
                  break;
               }/** case **/
            }









            if (modified1 || modified2)
            {

               if (minimize_statistic)
               {
                  all_norms1((*list_x)->r.links, (*list_x)->r.rechts,
                             pt2, &norm_list1, &norm_list2, &cut_list,
                             ord_type, function_g, syllable_table);
                  length_nlist1 = anzahl(norm_list1);
                  test_length(length_nlist1, &min_lg1, &min_lg2);
                  length_nlist2 = anzahl(norm_list2);
                  test_length(length_nlist2, &min_lg1, &min_lg2);
                  mod_rules++;
               }

               if (!equal(norm1, norm2))
               {

                  if (reduce_strategy == 5)
                  {
                     step_by_step(&norm1, &norm2, pt2, reduce_test,
                                  &min_plus_steps, &min_normal_steps,
                                  ord_type, function_g, &modified1,
                                  &modified2);
                     if (go_99)
                        longjmp(LINK->_jl99, 1);
                  }
                  else
                  {

                     if (modified1)
                     {
                        switch (reduce_strategy)
                        {

                         case 1:
                         case 6:
                         case 7:
                           ableiten(pt2, norm1, &norm1,
                                    reduce_strategy, &modified1);
                           break;

                         case 2:
                         case 3:
                           sortieren(pt2, &sorted_set,
                                     reduce_strategy);
                           ableiten(sorted_set, norm1, &norm1,
                                    reduce_strategy, &modified1);
                           break;
                        }/** case **/
                     }

                     if (modified2)
                     {
                        switch (reduce_strategy)
                        {

                         case 1:
                         case 6:
                         case 7:
                           ableiten(pt2, norm2, &norm2,
                                    reduce_strategy, &modified2);
                           break;

                         case 2:
                         case 3:
                           sortieren(pt2, &sorted_set,
                                     reduce_strategy);
                           ableiten(sorted_set, norm2, &norm2,
                                    reduce_strategy, &modified2);
                           break;
                        }/** case **/
                     }
                  }  /** else **/
               }  /** if not EQUAL... **/


               if (minimize_statistic)
                  length_clist = anzahl(cut_list);

               if (!equal(norm1, norm2))
               {
                  if (minimize_statistic)
                  {
                     if (length_clist > 1)
                        min_failed++;
                  }

                  do
                  {
                     sm_ok = false;
                     incomp = false;
                     switch (smaller(o_type, norm1, norm2, function_g,
                                     syllable_table,
                                     LINK->set_of_rules))
                     {

                      case 1:
                        sm_ok = true;
                        swap_x_x(&norm1, &norm2);
                        break;

                      case 0:
                        sm_ok = true;
                        break;

                      case -1:
                        if (incomp_pairs != 3)
                        {
                           handle_inc_pairs(norm1, norm2,
                             incomp_pairs, function_g, ord_type,
                             syllable_table, LINK->set_of_rules,
                             &go_99, &incomp);
                           if (go_99)
                              longjmp(LINK->_jl99, 1);
                        }
                        else
                        {  /*postponing*/
                           incomp = true;
                           insert_rear_pp(norm1, norm2,
                                          &postponing_set,
                                          &last_pp_element, marked,
                                          true);
                        }
                        break;
                     }/*case*/
                  } while (!(incomp || sm_ok));

                  if (!incomp)
                  {
                     if ((*list_x)->eltern.el1 == -3)
                            /*bereits durch Interred. veraendert*/
                               insert_rear(norm1, norm2, last_element,
                                           marked, true,
                                           (*list_x)->eltern.el1,
                                           (*list_x)->eltern.el2, 0,
                                           true);
                     else
                        insert_rear(norm1, norm2, last_element,
                                    marked, true, -3, (*list_x)->nr,
                                    0, true);
                     minimized = true;
                  }
               }
               else if (minimize_statistic)
               {
                  if (length_nlist1 > length_clist
                      || length_nlist2 > length_clist)
                     min_found++;
               }

               *list_x = pt2;

            }  /** if (modified1) or ... **/

         }  /** while **/









         if ((*list_x)->next_x != NULL)
         {

            pt1 = *list_x;

            while (pt2 != NULL)
            {
               pt1->next_x = pt2->next_x;
               if (pt3 == pt2)
                  pt3 = pt3->next_x;

               if (reduce_strategy == 5)
               {
                  step_by_step(&pt2->r.links, &pt2->r.rechts, pt3,
                               reduce_test, &min_plus_steps,
                               &min_normal_steps, ord_type,
                               function_g, &modified1, &modified2);
                  if (go_99)
                     longjmp(LINK->_jl99, 1);

                  norm1 = pt2->r.links;
                  norm2 = pt2->r.rechts;
               }
               else
               {
                  switch (reduce_strategy)
                  {

                   case 1:
                   case 6:
                   case 7:
                     ableiten(pt3, pt2->r.links, &norm1,
                              reduce_strategy, &modified1);
                     ableiten(pt3, pt2->r.rechts, &norm2,
                              reduce_strategy, &modified2);
                     break;

                   case 2:
                   case 3:
                     sortieren(pt3, &sorted_set, reduce_strategy);
                     ableiten(sorted_set, pt2->r.links, &norm1,
                              reduce_strategy, &modified1);
                     ableiten(sorted_set, pt2->r.rechts, &norm2,
                              reduce_strategy, &modified2);
                     break;
                  }/** case **/
               }  /** else **/










               if (modified1 || modified2)
               {

                  if (minimize_statistic)
                  {
                     all_norms1(pt2->r.links, pt2->r.rechts, *list_x,
                                &norm_list1, &norm_list2, &cut_list,
                                ord_type, function_g, syllable_table);
                     length_nlist1 = anzahl(norm_list1);
                     test_length(length_nlist1, &min_lg1, &min_lg2);
                     length_nlist2 = anzahl(norm_list2);
                     test_length(length_nlist2, &min_lg1, &min_lg2);
                     mod_rules++;
                  }

                  if (!equal(norm1, norm2))
                  {

                     if (reduce_strategy == 5)
                     {
                        step_by_step(&norm1, &norm2, *list_x,
                                     reduce_test, &min_plus_steps,
                                     &min_normal_steps, ord_type,
                                     function_g, &modified1,
                                     &modified2);
                        if (go_99)
                           longjmp(LINK->_jl99, 1);

                     }
                     else
                     {

                        if (modified1)
                        {
                           switch (reduce_strategy)
                           {

                            case 1:
                            case 6:
                            case 7:
                              ableiten(*list_x, norm1, &norm1,
                                       reduce_strategy, &modified1);
                              break;

                            case 2:
                            case 3:
                              sortieren(*list_x, &sorted_set,
                                        reduce_strategy);
                              ableiten(sorted_set, norm1, &norm1,
                                       reduce_strategy, &modified1);
                              break;
                           }/** case **/
                        }

                        if (modified2)
                        {
                           switch (reduce_strategy)
                           {

                            case 1:
                            case 6:
                            case 7:
                              ableiten(*list_x, norm2, &norm2,
                                       reduce_strategy, &modified2);
                              break;

                            case 2:
                            case 3:
                              sortieren(*list_x, &sorted_set,
                                        reduce_strategy);
                              ableiten(sorted_set, norm2, &norm2,
                                       reduce_strategy, &modified2);
                              break;
                           }/** case **/
                        }
                     }  /** else **/
                  }  /** if not EQUAL... **/


                  if (minimize_statistic)
                     length_clist = anzahl(cut_list);

                  if (!equal(norm1, norm2))
                  {
                     if (minimize_statistic)
                     {
                        if (length_clist > 0)
                           min_failed++;
                     }
                     do
                     {
                        sm_ok = false;
                        incomp = false;
                        switch (smaller(o_type, norm1, norm2,
                                        function_g, syllable_table,
                                        LINK->set_of_rules))
                        {

                         case 1:
                           sm_ok = true;
                           swap_x_x(&norm1, &norm2);
                           break;

                         case 0:
                           sm_ok = true;
                           break;

                         case -1:
                           if (incomp_pairs != 3)
                           {
                              handle_inc_pairs(norm1, norm2,
                                incomp_pairs, function_g, ord_type,
                                syllable_table, LINK->set_of_rules,
                                &go_99, &incomp);
                              if (go_99)
                                 longjmp(LINK->_jl99, 1);
                           }
                           else
                           {  /*postponing*/
                              incomp = true;
                              insert_rear_pp(norm1, norm2,
                                             &postponing_set,
                                             &last_pp_element, marked,
                                             true);
                           }
                           break;
                        }/*case*/
                     } while (!(incomp || sm_ok));
                     if (!incomp)
                     {
                        if (pt2->eltern.el1 == -3)
                               /*bereits durch Interred. veraendert*/
                                  insert_rear(norm1, norm2,
                                              last_element, marked,
                                              true, pt2->eltern.el1,
                                              pt2->eltern.el2, 0,
                                              true);
                        else
                           insert_rear(norm1, norm2, last_element,
                                       marked, true, -3, pt2->nr, 0,
                                       true);
                        minimized = true;
                     }
                  }
                  else if (minimize_statistic)
                  {
                     if (length_nlist1 > length_clist
                         || length_nlist2 > length_clist)
                     {
                        min_found++;

                     }
                  }
               }  /** if (modified1) or ... **/
               else
               {

                  pt1->next_x = pt2;
                  pt1 = pt1->next_x;
               }


               pt2 = pt2->next_x;

            }  /** while **/

         }  /** if list^.next ... **/

         search(&LINK->new_element, LINK);


      } while (minimized);   /** with **/
   }

}  /**MINIMIZE_MOD**/

/* Local variables for new_rules_x: */
struct LOC_new_rules_x {
   struct LOC_strategie_mod *LINK;
   regelmenge **list_x;
   g_type function_g;
   integer (*syllable_table)[L_CHAR - F_CHAR + 1];
   integer number;
   regelmenge *ptr2;
} ;




anpassen(set_of_rules, last_element, LINK)
   regelmenge **set_of_rules;
   regelmenge **last_element;
   struct LOC_new_rules_x *LINK;
{

   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   /*'                                                                   '*/
   /*' level : 2                   called_by :                           '*/
   /*'                                                                   '*/
   /*' parameters :                                                      '*/
   /*' ----------                                                        '*/
   /*'      -ref. :                                                      '*/
   /*'                                                                   '*/
   /*'      -val. :                                                      '*/
   /*'                                                                   '*/
   /*'     -glob. :                                                      '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*' description :                                                     '*/
   /*' -----------                                                       '*/
   /*'                                                                   '*/
   /*'                                                                   '*/
   /*'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''*/
   regelmenge *ptr1;
   regelmenge *ptr2;
   boolean swapped;
   boolean modified1;
   boolean modified2;
   regelmenge *old_last_element;

   do
   {
      sm_ok = false;
      incomp = false;
      switch (smaller(ord_type, (*last_element)->r.links,
                      (*last_element)->r.rechts, LINK->function_g,
                      LINK->syllable_table, *set_of_rules))
      {

       case 1:
         sm_ok = true;
         swap_x_x(&(*last_element)->r.links,
                  &(*last_element)->r.rechts);
         break;

       case 0:
         sm_ok = true;
         break;

       case -1:
             /*anpassen wird nicht benutzt. Deshalb nicht korrigiert fuer postponing*/
             handle_inc_pairs((*last_element)->r.links,
               (*last_element)->r.rechts, incomp_pairs,
               LINK->function_g, ord_type, LINK->syllable_table,
               *set_of_rules, &go_99, &incomp);
         if (go_99)
            longjmp(LINK->LINK->_jl99, 1);
         if (incomp)
            printf("incomp\n");
         break;
      }/*case*/
   } while (!(incomp || sm_ok));

   ptr2 = *set_of_rules;
   old_last_element = *last_element;

   while (*set_of_rules != old_last_element && ptr2 == *set_of_rules)
   {
      ptr2 = (*set_of_rules)->next_x;

      do
      {
         sm_ok = false;
         incomp = false;
         switch (smaller(ord_type, (*set_of_rules)->r.links,
                         (*set_of_rules)->r.rechts, LINK->function_g,
                         LINK->syllable_table, *set_of_rules))
         {

          case 1:
            sm_ok = true;
            swap_x_x(&(*set_of_rules)->r.links,
                     &(*set_of_rules)->r.rechts);
            swapped = true;
            break;

          case 0:
            sm_ok = true;
            swapped = false;
            break;

          case -1:
            handle_inc_pairs((*set_of_rules)->r.links,
              (*set_of_rules)->r.rechts, incomp_pairs,
              LINK->function_g, ord_type, LINK->syllable_table,
              *set_of_rules, &go_99, &incomp);
            if (go_99)
               longjmp(LINK->LINK->_jl99, 1);
            if (incomp)
               printf("incomp\n");
            break;
         }/*case*/
      } while (!(incomp || sm_ok));

      norm_time = clock_x();
      ableiten(ptr2, (*set_of_rules)->r.links,
               &(*set_of_rules)->r.links, 1, &modified1);
      ableiten(ptr2, (*set_of_rules)->r.rechts,
               &(*set_of_rules)->r.rechts, 1, &modified2);
      norm_time = clock_x() - norm_time;
      all_norm_time += norm_time;

      if (modified1 || modified2 || swapped)
      {
         if (!equal((*set_of_rules)->r.links,
                    (*set_of_rules)->r.rechts))
         {
            do
            {
               sm_ok = false;
               incomp = false;
               switch (smaller(ord_type, (*set_of_rules)->r.links,
                               (*set_of_rules)->r.rechts,
                               LINK->function_g, LINK->syllable_table,
                               *set_of_rules))
               {

                case 1:
                  sm_ok = true;
                  swap_x_x(&(*set_of_rules)->r.links,
                           &(*set_of_rules)->r.rechts);
                  break;

                case 0:
                  sm_ok = true;
                  break;

                case -1:
                  handle_inc_pairs((*set_of_rules)->r.links,
                    (*set_of_rules)->r.rechts, incomp_pairs,
                    LINK->function_g, ord_type, LINK->syllable_table,
                    *set_of_rules, &go_99, &incomp);
                  if (go_99)
                     longjmp(LINK->LINK->_jl99, 1);
                  if (incomp)
                     printf("incomp\n");
                  break;
               }/*case*/
            } while (!(incomp || sm_ok));
            insert_rear((*set_of_rules)->r.links,
                        (*set_of_rules)->r.rechts, last_element,
                        false, (*set_of_rules)->pc_po_mark, -9, -9, 0,
                        false);
                /*??????*/
         }
         *set_of_rules = ptr2;
      }
   }

   if (*set_of_rules != old_last_element)
   {
      ptr1 = *set_of_rules;
      while (ptr2 != old_last_element)
      {
         ptr1->next_x = ptr2->next_x;

         do
         {
            sm_ok = false;
            incomp = false;
            switch (smaller(ord_type, ptr2->r.links, ptr2->r.rechts,
                            LINK->function_g, LINK->syllable_table,
                            *set_of_rules))
            {

             case 1:
               sm_ok = true;
               swap_x_x(&ptr2->r.links, &ptr2->r.rechts);
               swapped = true;
               break;

             case 0:
               sm_ok = true;
               swapped = false;
               break;

             case -1:
               handle_inc_pairs(ptr2->r.links, ptr2->r.rechts,
                                incomp_pairs, LINK->function_g,
                                ord_type, LINK->syllable_table,
                                *set_of_rules, &go_99, &incomp);
               if (go_99)
                  longjmp(LINK->LINK->_jl99, 1);
               if (incomp)
                  printf("incomp\n");
               break;
            }/*case*/
         } while (!(incomp || sm_ok));

         norm_time = clock_x();
         ableiten(*set_of_rules, ptr2->r.links, &ptr2->r.links, 1,
                  &modified1);
         ableiten(*set_of_rules, ptr2->r.rechts, &ptr2->r.rechts, 1,
                  &modified2);
         norm_time = clock_x() - norm_time;
         all_norm_time += norm_time;

         if (modified1 || modified2 || swapped)
         {
            if (!equal(ptr2->r.links, ptr2->r.rechts))
            {
               do
               {   /*?????*/
                  sm_ok = false;
                  incomp = false;
                  switch (smaller(ord_type, ptr2->r.links,
                                  ptr2->r.rechts, LINK->function_g,
                                  LINK->syllable_table,
                                  *set_of_rules))
                  {

                   case 1:
                     sm_ok = true;
                     swap_x_x(&ptr2->r.links, &ptr2->r.rechts);
                     break;

                   case 0:
                     sm_ok = true;
                     break;

                   case -1:
                     handle_inc_pairs(ptr2->r.links, ptr2->r.rechts,
                                      incomp_pairs, LINK->function_g,
                                      ord_type, LINK->syllable_table,
                                      *set_of_rules, &go_99, &incomp);
                     if (go_99)
                        longjmp(LINK->LINK->_jl99, 1);
                     if (incomp)
                        printf("incomp\n");
                     break;
                  }/*case*/
               } while (!(incomp || sm_ok));
               insert_rear(ptr2->r.links, ptr2->r.rechts,
                           last_element, false, ptr2->pc_po_mark, -9,
                           -9, 0, false);
            }
         }
         else
         {
            ptr1->next_x = ptr2;
            ptr1 = ptr1->next_x;
         }

         ptr2 = ptr2->next_x;
      }
   }
}












test_bound(current_number, bound, letter, LINK)
   int current_number;
   int bound;
   char letter;
   struct LOC_new_rules_x *LINK;
{
   if (current_number > bound)
   {
      print_stop(stdout, letter);
      print_stop(temp_protocol, letter);
      print_stop(temp_statistic, letter);
      longjmp(LINK->LINK->_jl99, 1);
   }
}


test_numb(LINK)
   struct LOC_new_rules_x *LINK;
{
   LINK->ptr2 = *LINK->list_x;
   LINK->number = 0;
   while (LINK->ptr2 != NULL)
   {
      LINK->number++;
      LINK->ptr2 = LINK->ptr2->next_x;
   }
   if (LINK->number >= maximum)
   {
      print_stop(stdout, 'r');
      print_stop(temp_protocol, 'r');
      print_stop(temp_statistic, 'r');
      longjmp(LINK->LINK->_jl99, 1);
   }

}






new_rules_x(list_x_, function_g_, syllable_table_, compare1, compare2,
            ready1, ready2, change, last_element, LINK)
   regelmenge **list_x_;
   g_type function_g_;
   table syllable_table_;
   regelmenge *compare1;
   regelmenge *compare2;
   boolean *ready1;
   boolean *ready2;
   boolean change;
   regelmenge **last_element;
   struct LOC_strategie_mod *LINK;
{   /*1*/
   /**NEW_RULES**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by :STRATEGIE_MOD              #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : list, last_element,                                  #*/
   /*#              ready1, ready2                                       #*/
   /*#                                                                   #*/
   /*#      -val. : o_type,                                              #*/
   /*#              change,                                              #*/
   /*#              compare1, compare2     ( Zeiger auf die zu           #*/
   /*#                                       vergleichenden Regeln )     #*/
   /*#     -glob. : kbm_statistic  |  Statistik fuer Vervollstaendigung  #*/
   /*#                                mit Strategie KB_MOD               #*/
   /*#              norm_strategy  |  Normalformstrategie                #*/
   /*#              norm_listing   |  Indikator fuer Auflistung der      #*/
   /*#                                Normalformen                       #*/
   /*#              pair_listing   |  Indikator fuer Auflistung der      #*/
   /*#                                kritischen Paare                   #*/
   /*#              protocol_steps |  Indikator fuer Protokollierung     #*/
   /*#                                des Vervollstaendigungslaufs       #*/
   /*#              overlap_statistic                                    #*/
   /*#                             |  Indikator fuer Erstellung einer    #*/
   /*#                                Statistik ueber die betrachteten   #*/
   /*#                                kritischen Paare                   #*/
   /*#              SELECT_NORMS                                         #*/
   /*#              ENDE                                                 #*/
   /*#              ENTER, LEAVE   from module INOUT                     #*/
   /*#              PRINT_RULES    from module INOUT                     #*/
   /*#              PRINT_OVERLAP  from module INOUT                     #*/
   /*#              PRINT_PAIRS    from module INOUT                     #*/
   /*#              PRINT_FAIL     from module INOUT                     #*/
   /*#              PRINT_HIT      from module INOUT                     #*/
   /*#              EQUAL, SMALLER from module ORDERINGS                 #*/
   /*#              SWAP           from module SERVICE                   #*/
   /*#              INSERT_REAR    from module SERVICE                   #*/
   /*#              DS_N_REST      from module OVERLAP                   #*/
   /*#              MATCH_CH       from module OVERLAP                   #*/
   /*#              GENERATE_CRITICAL_PAIR_OVERLAP                       #*/
   /*#                             from module OVERLAP                   #*/
   /*#              ANZAHL         from module NORMALF                   #*/
   /*#                                                                   #*/
   /*# description : NEW_RULES untersucht auf kritische Paare;           #*/
   /*#               falls dadurch eine neue Regel notwendig wird,       #*/
   /*#               die sich noch nicht in 'list' befindet,             #*/
   /*#               so wird sie eingefuegt und die Regelmenge 'list'    #*/
   /*#               wird 'minimiert'.                                   #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   struct LOC_new_rules_x V;
   regelmenge *pt5;
   regelmenge *pairs;
   regelmenge *pairs2;
   regelmenge *h_pairs;
   boolean stop;
   wort w1;
   wort w2;
   wort w3;
   integer lw1;
   integer lw3;
   boolean useless;
   wort old_pair_left;
   wort old_pair_right;
   wort subwort;
   integer anz_regeln;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      V.function_g[alpha] = function_g_[alpha];

   V.LINK = LINK;
   V.list_x = list_x_;
   V.syllable_table = syllable_table_;
   useless = false;
   if (!change)
   {
      w1 = compare1->r.links;
      w2 = compare2->r.links;
   }
   else
   {
      w1 = compare2->r.links;
      w2 = compare1->r.links;
   }

   lw1 = w1.length;
   w3 = ds_n_rest(w1, most_left_position(w1, w2));



   *ready1 = false;
   *ready2 = false;
   stop = false;

   /*da die Regelmenge 'minimal' ist, muss nur noch auf 'echte'
     Ueberlappungen hin untersucht werden*/

   while (w3.length > 0 && !stop)   /*1*/
   {  /*2*/
      h_pairs = NULL;
      w3 = match_ch(w3, *w2.str);
      lw3 = w3.length;

      if (w3.length != 0)
      {  /*3*/
         subwort = substr1( w2, 1, lw3 );
         if (memcmp( &w3.str, &subwort.str, sizeof( kurz_zkette ) ) == 0)
             /* OVERLAP */
             {  /*4*/
            if (pair_criteria != 1)
            {
               elim_time = clock_x();
               if (criteria_mod(change, pair_criteria, compare1,
                                compare2, *V.list_x, lw1 - lw3 + 1,
                                lw3))
               {
                  elim_time = clock_x() - elim_time;
                  all_elim_time += elim_time;
                  h_pairs = NULL;
                  number_elim_pairs++;
               }
               else
               {
                  elim_time = clock_x() - elim_time;
                  all_elim_time += elim_time;
                  if (!change)
                     h_pairs = generate_critical_pair_overlap(compare1,
                         compare2, lw1 - lw3 + 1, lw3);
                  else
                     h_pairs = generate_critical_pair_overlap(compare2,
                         compare1, lw1 - lw3 + 1, lw3);
               }
            }
            else if (!change)
               h_pairs = generate_critical_pair_overlap(compare1,
                   compare2, lw1 - lw3 + 1, lw3);
            else
               h_pairs = generate_critical_pair_overlap(compare2,
                   compare1, lw1 - lw3 + 1, lw3);
         }  /*4*/

         if (lw3 > 1)
            w3 = substr1(w3, 2, lw3 - 1);
         else
         {
            memcpy(w3.str,
              "                                                                                                                                                                                                                                                               ",
              sizeof(zkette));
            w3.length = 0;
         }
      }  /*3*/



      if (incomp_pairs == 3)
      {   /*pp*/
         if (pp_count >= pp_intervall)
         {
            pp_count = 0;

            h_pairs = append(h_pairs, postponing_set);
            postponing_set = NULL;
            last_pp_element = NULL;
         }
      }

      while (h_pairs != NULL)
      {  /*5*/
         pairs = (regelmenge *)malloc(sizeof(regelmenge));
         *pairs = *h_pairs;
         pairs->next_x = NULL;

         if (!equal(pairs->r.links, pairs->r.rechts))
         {  /*6*/
            old_pair_left = pairs->r.links;
            old_pair_right = pairs->r.rechts;
            number_pairs++;
            test_bound(number_pairs, max_pairs, 'p', &V);

            if (norm_listing)
            {
               if (!change)
               {
                  print_overlap(stdout, compare1, compare2);
                  print_overlap(temp_protocol, compare1, compare2);
               }
               else
               {
                  print_overlap(stdout, compare2, compare1);
                  print_overlap(temp_protocol, compare2, compare1);
               }
               printf("\n\n");
               fprintf(temp_protocol, "\n\n");
            }

            select_norms(&pairs->r.links, &pairs->r.rechts, &new_rule,
                         *V.list_x, &cut_list, ord_type, V.function_g,
                         V.syllable_table, &kbm_statistic,
                         &length_nlist1, &length_nlist2);
            if (go_99)
               longjmp(LINK->_jl99, 1);
         }  /** if not EQUAL  6 **/




         do
         {
            sm_ok = false;
            incomp = false;
            switch (smaller(ord_type, pairs->r.links, pairs->r.rechts,
                            V.function_g, V.syllable_table,
                            LINK->set_of_rules))
            {

             case 1:
               sm_ok = true;
               swap_x_x(&pairs->r.links, &pairs->r.rechts);
               break;

             case 0:
               sm_ok = true;
               break;

             case -1:
               if (incomp_pairs != 3)
               {
                  handle_inc_pairs(pairs->r.links, pairs->r.rechts,
                    incomp_pairs, V.function_g, ord_type,
                    V.syllable_table, LINK->set_of_rules, &go_99,
                    &incomp);
                  if (go_99)
                     longjmp(LINK->_jl99, 1);
               }
               else
               {  /*postponing*/
                  incomp = true;
                  insert_rear_pp(pairs->r.links, pairs->r.rechts,
                                 &postponing_set, &last_pp_element,
                                 useless, pairs->pc_po_mark);
               }
               break;
            }/*case*/
         } while (!(incomp || sm_ok));




         if (!equal(pairs->r.links, pairs->r.rechts) && !incomp)
         {  /*8*/

            if (norm_listing && norm_strategy <= 2
                || overlap_statistic)
            {
               if (cut_list != NULL)
               {
                  if (overlap_statistic)
                     failed++;
                  if (norm_listing)
                     print_fail(stdout);
                  print_fail(temp_protocol);
               }
            }

            if (overlap_statistic)
            {
               if (cut_list != NULL)
                  useless = true;
            }

            if (pair_criteria == 6)
               mark_rule_pc_po(pairs);

            insert_rear(pairs->r.links, pairs->r.rechts, last_element,
                        useless, pairs->pc_po_mark, compare1->nr,
                        compare2->nr, 0, true);
            number_rules++;
            pairs2 = pairs;
            pairs = pairs->next_x;
            LINK->count++;
            pp_count++;
            LINK->new_element = *last_element;

            while (pairs != NULL)
            {   /*9*/

               if (pair_criteria == 6)
                  mark_rule_pc_po(pairs);

               insert_rear(pairs->r.links, pairs->r.rechts,
                           last_element, useless, pairs->pc_po_mark,
                           compare1->nr, compare2->nr, 0, true);
               number_rules++;
               pairs = pairs->next_x;
               LINK->count++;
               pp_count++;
               if (cut_list != NULL && overlap_statistic)
                  failed++;
            }

            ende_fkt(&LINK->count, V.list_x, &overlaps, last_element,
                 LINK);
            if (!undo)   /*9.1*/
            {  /*9.1*/

               if (ord_changed)
               {
                  anpassen(V.list_x, last_element, &V);
                  ord_changed = false;
                  print_rules(stdout, *V.list_x,
                              "Changed set of rules :", '>',
                              rule_history);
               }

               if (!norm_listing)
               {

                  if (protocol_steps)
                  {
                     if (!change)
                     {
                        print_overlap(stdout, compare1, compare2);
                        print_overlap(temp_protocol, compare1,
                                      compare2);
                     }
                     else
                     {
                        print_overlap(stdout, compare2, compare1);
                        print_overlap(temp_protocol, compare2,
                                      compare1);
                     }
                  }

                  if (pair_listing)
                  {
                     print_pairs(stdout, old_pair_left,
                                 old_pair_right);
                     print_pairs(temp_protocol, old_pair_left,
                                 old_pair_right);
                  }
               }

               if (norm_listing || protocol_steps)
               {
                  if (take_rules == 1)
                  {
                     print_rules(stdout, pairs2, "New rules :", '>',
                                 rule_history);
                     print_rules(temp_protocol, pairs2, "New rules :",
                                 '>', rule_history);
                  }
                  else
                  {
                     print_rules(stdout, pairs2, "New rule :", '>',
                                 rule_history);
                     print_rules(temp_protocol, pairs2, "New rule :",
                                 '>', rule_history);
                  }
               }

               enter("MINIMIZE", &LINK->clock_on);

               if (!protocol_steps)
                  LINK->clock_on = clock_x();

               if (*V.list_x == LINK->new_element)
               {
                  LINK->new_element = LINK->new_element->next_x;
                  if (LINK->new_element != NULL)
                     minimize_mod(V.list_x, ord_type, last_element,
                                  LINK);
               }
               else
                  minimize_mod(V.list_x, ord_type, last_element, LINK);

               test_bound(number_rules, maximum, 'r', &V);

               min_time = clock_x() - LINK->clock_on;
               all_min_time += min_time;

               if (protocol_steps)
               {
                  leave("MINIMIZE", min_time);
                  print_rules(stdout, *V.list_x,
                              "Minimized set of rules :", '>',
                              rule_history);
                  print_rules(temp_protocol, *V.list_x,
                              "Minimized set of rules :", '>',
                              rule_history);
               }

               if (diagramm && !(protocol_steps || norm_listing))
               {
                  anz_regeln = zaehle_regeln(*V.list_x);
                  print_diagramm(stdout, anz_regeln, 1);
                  print_diagramm(temp_protocol, anz_regeln, 2);
               }


               /*falls bei der 'Minimierung' die gerade behandelte Regel modifiziert
               wurde, werden die 'uebrigen' kritische Paare nicht mehr weiter unter-
               sucht*/
               pt5 = *V.list_x;
               while (pt5 != NULL && compare2 != pt5
                      && compare1 != pt5)
                  pt5 = pt5->next_x;
               if (pt5 == compare2)
               {
                  while (pt5 != NULL && pt5 != compare1)
                     pt5 = pt5->next_x;
                  if (pt5 == NULL)
                  {
                     *ready2 = false;
                     *ready1 = true;
                  }
               }
               else
               {
                  *ready2 = true;
                  *ready1 = (pt5 == NULL);
               }
            }  /*9*/
         }  /*8*/
         else
         {
            frei(pairs);
            if (overlap_statistic || norm_listing)
            {
               length_clist = anzahl(cut_list);
               if (length_nlist1 > length_clist
                   || length_nlist2 > length_clist)
               {
                  nfound++;
                  if (norm_listing)
                     print_hit(stdout);
                  print_hit(temp_protocol);
               }
            }
         }
         /*                   wenn hinter pairs mehrere Paare haengen, dann sind diese schon gerichtet (links > rechts)
                              und damit i.sp. richtbar
         */

         stop = (*ready1 || *ready2);
         h_pairs = h_pairs->next_x;
      }  /*5*/

   }  /*2*/
}  /*NEW_RULES*/

/* Local variables for new_rules_pp: */
struct LOC_new_rules_pp {
   struct LOC_strategie_mod *LINK;
} ;




test_bound_x(current_number, bound, letter, LINK)
   int current_number;
   int bound;
   char letter;
   struct LOC_new_rules_pp *LINK;
{
   if (current_number > bound)
   {
      print_stop(stdout, letter);
      print_stop(temp_protocol, letter);
      print_stop(temp_statistic, letter);
      longjmp(LINK->LINK->_jl99, 1);
   }
}








new_rules_pp(list_x, last_element, pp_list, function_g_,
             syllable_table, compare1, compare2, ready1, ready2,
             change, LINK)
   regelmenge **list_x;
   regelmenge **last_element;
   regelmenge **pp_list;
   g_type function_g_;
   table syllable_table;
   regelmenge *compare1;
   regelmenge *compare2;
   boolean *ready1;
   boolean *ready2;
   boolean change;
   struct LOC_strategie_mod *LINK;
{
   struct LOC_new_rules_pp V;
   g_type function_g;
   regelmenge *hilf;
   regelmenge *pairs;
   regelmenge *pairs2;
   boolean useless;
   wort old_pair_left;
   wort old_pair_right;
   integer anz_regeln;
   int alpha, omega;

   V.LINK = LINK;
   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];

   useless = false;
   hilf = *pp_list;

   while (hilf != NULL)
   {  /*1*/
      pairs = (regelmenge *)malloc(sizeof(regelmenge));
      *pairs = *hilf;

      select_norms(&pairs->r.links, &pairs->r.rechts, &new_rule,
                   *list_x, &cut_list, ord_type, function_g,
                   syllable_table, &kbm_statistic, &length_nlist1,
                   &length_nlist2);
      if (go_99)
         longjmp(LINK->_jl99, 1);

      do
      {
         sm_ok = false;
         incomp = false;
         switch (smaller(ord_type, pairs->r.links, pairs->r.rechts,
                         function_g, syllable_table,
                         LINK->set_of_rules))
         {

          case 1:
            sm_ok = true;
            swap_x_x(&pairs->r.links, &pairs->r.rechts);
            break;

          case 0:
            sm_ok = true;
            break;

          case -1:
            if (incomp_pairs != 3)
            {
               handle_inc_pairs(pairs->r.links, pairs->r.rechts,
                                incomp_pairs, function_g, ord_type,
                                syllable_table, LINK->set_of_rules,
                                &go_99, &incomp);
               if (go_99)
                  longjmp(LINK->_jl99, 1);
            }
            else
            {  /*postponing*/
               incomp = true;
               insert_rear_pp(pairs->r.links, pairs->r.rechts,
                              &postponing_set, &last_pp_element,
                              useless, pairs->pc_po_mark);
            }
            break;
         }/*case*/
      } while (!(incomp || sm_ok));




      if (!equal(pairs->r.links, pairs->r.rechts) && !incomp)
      {  /*2*/

         if (norm_listing && norm_strategy <= 2 || overlap_statistic)
         {
            if (cut_list != NULL)
            {
               if (overlap_statistic)
                  failed++;
               if (norm_listing)
                  print_fail(stdout);
               print_fail(temp_protocol);
            }
         }

         if (overlap_statistic)
         {
            if (cut_list != NULL)
               useless = true;
         }

         if (pair_criteria == 6)
            mark_rule_pc_po(pairs);

         insert_rear(pairs->r.links, pairs->r.rechts, last_element,
                     useless, pairs->pc_po_mark, compare1->nr,
                     compare2->nr, 0, true);
         number_rules++;
         pairs2 = pairs;
         pairs = pairs->next_x;
         LINK->count++;
         pp_count++;
         LINK->new_element = *last_element;

         while (pairs != NULL)
         {

            if (pair_criteria == 6)
               mark_rule_pc_po(pairs);

            insert_rear(pairs->r.links, pairs->r.rechts, last_element,
                        useless, pairs->pc_po_mark, compare1->nr,
                        compare2->nr, 0, true);
            number_rules++;
            pairs = pairs->next_x;
            LINK->count++;
            pp_count++;
            if (cut_list != NULL && overlap_statistic)
               failed++;
         }

         ende_fkt(&LINK->count, list_x, &overlaps, last_element, LINK);
         if (!undo)
         {  /*3*/

            if (ord_changed)
            {
               /*ANPASSEN(list,last_element);*/
               ord_changed = false;
               print_rules(stdout, *list_x, "Changed set of rules :",
                           '>', rule_history);
            }

            if (!norm_listing)
            {

               if (protocol_steps)
               {
                  /*                     if not change then
                                          begin
                                          PRINT_OVERLAP(output,compare1,compare2);
                                          PRINT_OVERLAP(temp_protocol,compare1,compare2);
                                          end
                                       else
                                          begin
                                          PRINT_OVERLAP(output,compare2,compare1);
                                          PRINT_OVERLAP(temp_protocol,compare2,compare1);
                                          end;
                  */
                  if (pair_listing)
                  {
                     print_pairs(stdout, old_pair_left,
                                 old_pair_right);
                     print_pairs(temp_protocol, old_pair_left,
                                 old_pair_right);
                  }
               }
            }

            if (norm_listing || protocol_steps)
            {
               if (take_rules == 1)
               {
                  print_rules(stdout, pairs2, "New rules :", '>',
                              rule_history);
                  print_rules(temp_protocol, pairs2, "New rules :",
                              '>', rule_history);
               }
               else
               {
                  print_rules(stdout, pairs2, "New rule :", '>',
                              rule_history);
                  print_rules(temp_protocol, pairs2, "New rule :",
                              '>', rule_history);
               }
            }

            enter("MINIMIZE", &LINK->clock_on);

            if (!protocol_steps)
               LINK->clock_on = clock_x();

            if (*list_x == LINK->new_element)
            {
               LINK->new_element = LINK->new_element->next_x;
               if (LINK->new_element != NULL)
                  minimize_mod(list_x, ord_type, last_element, LINK);
            }
            else
               minimize_mod(list_x, ord_type, last_element, LINK);

            test_bound_x(number_rules, maximum, 'r', &V);

            min_time = clock_x() - LINK->clock_on;
            all_min_time += min_time;

            if (protocol_steps)
            {
               leave("MINIMIZE", min_time);
               print_rules(stdout, *list_x,
                           "Minimized set of rules :", '>',
                           rule_history);
               print_rules(temp_protocol, *list_x,
                           "Minimized set of rules :", '>',
                           rule_history);
            }

            if (diagramm && !(protocol_steps || norm_listing))
            {
               anz_regeln = zaehle_regeln(*list_x);
               print_diagramm(stdout, anz_regeln, 1);
               print_diagramm(temp_protocol, anz_regeln, 2);
            }

         }  /*3*/
      }  /*2*/
      else
      {  /*IF NOT EQUAL*/
         frei(pairs);
         if (overlap_statistic || norm_listing)
         {
            length_clist = anzahl(cut_list);
            if (length_nlist1 > length_clist
                || length_nlist2 > length_clist)
            {
               nfound++;
               if (norm_listing)
                  print_hit(stdout);
               print_hit(temp_protocol);
            }
         }
      }


      hilf = hilf->next_x;

   }  /*1*/

}  /*NEW_RULES_PP*/












/*#############################################################################*/
/*####################### MODIFIZIERTE STRATEGIE ##############################*/
/*#############################################################################*/

strategie_mod(set_of_rules_)
   regelmenge *set_of_rules_;
{  /**STRATEGIE_MOD**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : RUN_KB                    **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : set_of_rules  |  Regelmenge                          **/
   /**                                                                   **/
   /**     -glob. : all_time      |  Zeitmessvariable fuer die Gesamt-   **/
   /**                               zeit eines Vervollstaengigungslaufs **/
   /**              norm_listing  |  Indikator fuer Auflistung der       **/
   /**                               Normalformen                        **/
   /**              pair_listing  |  Indikator fuer Auflisting der       **/
   /**                               kritischen Paare                    **/
   /**              status_changed|  Indikator fuer Veraenderung des     **/
   /**                               Zustandsvektors                     **/
   /**              rules_changed |  Indikator fuer Veraenderung der     **/
   /**                               Regelmenge                          **/
   /**              sort_rules    |  Indikator fuer Vorsortieren der     **/
   /**                               Regelmenge                          **/
   /**              protocol_all  |                                      **/
   /**              varied        |                                      **/
   /**              once_changed  |                                      **/
   /**              completed_system                                     **/
   /**                            |  bereits berechnete endl. vervollst. **/
   /**                               Systeme (bzgl. der aktuellen Regel- **/
   /**                               menge                               **/
   /**              INIT_STATISTIC                                       **/
   /**              MINIMIZE                                             **/
   /**              MAKE_RULES                                           **/
   /**              NEW_RULES                                            **/
   /**              SORTIEREN        from module ABLEITUNG               **/
   /**              ABLEITEN         from module ABLEITUNG               **/
   /**              ENTER,LEAVE      from module INOUT                   **/
   /**              PUT_ORDERING     from module INOUT                   **/
   /**              PRINT_RULES      from module INOUT                   **/
   /**              PRINT_STATISTIC  from module INOUT                   **/
   /**                                                                   **/
   /** description : Die Regeln werden paarweise auf kritische Paare     **/
   /** -----------   hin untersucht, nachdem jeweils zuvor die linken    **/
   /** und rechten Seiten aller Regeln auf Normalformen gebracht werden. **/
   /**                                                                   **/
   /***********************************************************************/
   struct LOC_strategie_mod V;
   /*compare1,compare2,*/
   /* zu vergleichende Regeln */
   regelmenge *pt1;
   regelmenge *vorerst;
   boolean ready1;
   boolean ready2;
   /* Indikator fuer Veraenderung von
                                         compare1^.r bzw. compare2^.r */
   boolean modified;
   boolean shortened;
   regelmenge *split;
   regelmenge *hilf_pp;


   V.set_of_rules = set_of_rules_;
   if (setjmp(V._jl99))
      goto _L99;


   /*MB*/
   if (pair_criteria == 6)
   {
      pc_po_marked = true;
      mark_rules_pc_po(V.set_of_rules);
   }



   protocol_all = (!varied || protocol_steps || norm_listing
                   || pair_listing);

   if (protocol_all)
   {
      print_start(V.set_of_rules, alphabet, function_g, ro);
   }

   /*MB*/
   add_rules = NULL;
   /*MB*/
   rules_new = NULL;
   insert_x_x = false;

   /*######################### 'Minimierung' #########################*/
   if (V.set_of_rules != NULL)
   {

      if (!once_changed)
         init_statistic(&kbm_statistic);

      all_time = clock_x();

      /*MB*/
      if (pair_criteria == 6 && !pc_po_marked)
         pc_po_marked = true;


      g_compare1 = V.set_of_rules;
      while (g_compare1->next_x != NULL)
         g_compare1 = g_compare1->next_x;
      g_last_element = g_compare1;
      split = NULL;

      enter("MINIMIZE", &V.clock_on);
      if (!protocol_steps)
         V.clock_on = clock_x();
      minimize(&V.set_of_rules, ord_type, &shortened, &g_last_element,
               &split, &kbm_statistic);
      if (go_99)
         goto _L99;

      min_time = clock_x() - V.clock_on;
      all_min_time += min_time;

      leave("MINIMIZE", min_time);

      if (protocol_all)
      {
         print_rules(temp_protocol, V.set_of_rules,
                     "Minimized set of rules :", '>', rule_history);
         print_rules(stdout, V.set_of_rules,
                     "Minimized set of rules :", '>', rule_history);
         print_rules(temp_statistic, V.set_of_rules,
                     "Minimized set of rules :", '>', rule_history);
      }

      if (sort_rules)
      {
         sortieren(V.set_of_rules, &V.set_of_rules, 3);
         if (protocol_all)
         {
            print_rules(temp_protocol, V.set_of_rules,
                        "Sorted set of rules :", '>', rule_history);
            print_rules(stdout, V.set_of_rules,
                        "Sorted set of rules :", '>', rule_history);
            print_rules(temp_statistic, V.set_of_rules,
                        "Sorted set of rules :", '>', rule_history);
         }
      }

      g_compare1 = V.set_of_rules;
      while (g_compare1->next_x != NULL)
      {
         g_compare1 = g_compare1->next_x;
         g_compare1->marked = false;
      }
      g_compare1->marked = false;
      g_last_element = g_compare1;
      V.count = 0;








      /*################## kritische Paare #############################*/

      g_compare1 = V.set_of_rules;
      g_compare2 = V.set_of_rules;
      ready1 = false;
      ready2 = false;

      /*die kritischen Paare werden gebildet, indem jede Regel mit ihren
        'Vorgaengern' verglichen wird*/

      while (g_compare1 != NULL)
      {  /*while1*/
         undo = false;
         if (g_compare1->r.links.length > 1)
         {  /*if1*/
            while (g_compare2 != g_compare1 && !undo)
            {  /*while2*/
               if (g_compare2->r.links.length > 1)
               {

                  if (g_compare1->marked || g_compare2->marked)
                     plus_overlap++;

                  new_rules_x(&V.set_of_rules, function_g,
                              syllable_table, g_compare1, g_compare2,
                              &ready1, &ready2, false,
                              &g_last_element, &V);
                  if (!ready1 && !ready2 && !undo)
                     new_rules_x(&V.set_of_rules, function_g,
                                 syllable_table, g_compare1,
                                 g_compare2, &ready1, &ready2, true,
                                 &g_last_element, &V);
                  if (ready1 && !undo)
                     g_compare2 = g_compare1;
                  else if (ready2 && !undo)
                     search(&g_compare2, &V);
                  else if (!undo)
                     g_compare2 = g_compare2->next_x;
               }
               else
                  g_compare2 = g_compare2->next_x;
            }  /*while2*/

            if (!ready1 && !undo)
            {
               if (g_compare1->r.links.length > 1 && !undo)
                  new_rules_x(&V.set_of_rules, function_g,
                              syllable_table, g_compare1, g_compare2,
                              &ready1, &ready2, false,
                              &g_last_element, &V);
            }

            /*falls die gerade behandelte Regel modifiziert wurde,
            wird mit der ersten nachfolgenden Regel, die nicht veraendert
            wurde, fortgefahren*/

            if (ready1 && !undo)
            {
               vorerst = g_compare1;
               search(&vorerst, &V);
               if (vorerst == NULL && postponing_set != NULL
                   && incomp_pairs == 3)
               {
                  /*               writeln('postponing_set wird am ende betrachtet');*/
                  hilf_pp = postponing_set;
                  postponing_set = NULL;
                  last_pp_element = NULL;
                  new_rules_pp(&V.set_of_rules, &g_last_element,
                               &hilf_pp, function_g, syllable_table,
                               g_compare1, g_compare2, &ready1,
                               &ready2, true, &V);
               }
               if (ready1 && !undo)
                  search(&g_compare1, &V);
               else if (!undo)
                  g_compare1 = g_compare1->next_x;
            }
            else
            {
               if (g_compare1->next_x == NULL
                   && postponing_set != NULL && incomp_pairs == 3
                   && !undo)
               {
                  /*               writeln('postponing_set wird am ende betrachtet');*/
                  hilf_pp = postponing_set;
                  postponing_set = NULL;
                  last_pp_element = NULL;
                  new_rules_pp(&V.set_of_rules, &g_last_element,
                               &hilf_pp, function_g, syllable_table,
                               g_compare1, g_compare2, &ready1,
                               &ready2, true, &V);
               }

               if (!undo)
                  g_compare1 = g_compare1->next_x;
            }
         }  /*if1*/
         else
         {
            if (g_compare1->next_x == NULL && postponing_set != NULL
                && incomp_pairs == 3)
            {
               /*      writeln('postponing_set wird am ende betrachtet');*/
               hilf_pp = postponing_set;
               postponing_set = NULL;
               last_pp_element = NULL;
               new_rules_pp(&V.set_of_rules, &g_last_element,
                            &hilf_pp, function_g, syllable_table,
                            g_compare1, g_compare2, &ready1, &ready2,
                            true, &V);
            }
            g_compare1 = g_compare1->next_x;
         }
         if (!undo)
            g_compare2 = V.set_of_rules;
         ready1 = false;
         ready2 = false;
      }  /*while1*/



      if (protocol_all || once_changed)
      {
         if (postponing_set == NULL)
         {
            print_rules(temp_protocol, V.set_of_rules,
                        "Completed and normed system :", '>',
                        rule_history);
            print_rules(stdout, V.set_of_rules,
                        "Completed and normed system :", '>',
                        rule_history);
            print_rules(temp_statistic, V.set_of_rules,
                        "Completed and normed system :", '>',
                        rule_history);
         }
         else
         {
            print_rules(temp_protocol, V.set_of_rules,
                        "Generated rules :", '>', rule_history);
            print_rules(stdout, V.set_of_rules, "Generated rules :",
                        '>', rule_history);
            print_rules(temp_statistic, V.set_of_rules,
                        "Generated rules :", '>', rule_history);
         }
      }

      if (!rules_changed && postponing_set == NULL)
      {
         if (ord_type == 3 || ord_type == 4)
            completed_system[ord_type - 1] = V.set_of_rules;
         else if (completed_system[ord_type - 1] == NULL)
            completed_system[ord_type - 1] = V.set_of_rules;
      }

      goto _L98;
   }

_L99:

   go_99 = false;
   if (protocol_all && !status_changed)
   {
      print_rules(temp_statistic, V.set_of_rules, "Set of rules :",
                  '>', rule_history);
      print_rules(stdout, V.set_of_rules, "Set of rules :", '>',
                  rule_history);
      print_rules(temp_protocol, V.set_of_rules, "Set of rules :",
                  '>', rule_history);
   }


_L98:
   all_time = clock_x() - all_time;
   generated_system = V.set_of_rules;
   all_rules_generated = all_rules;
   undo_list = NULL;

   if (postponing_set != NULL)
   {
      print_rules(stdout, postponing_set, "Postponing Set :", '>',
                  false);
      postponing_set = NULL;
   }

   if (!status_changed)
   {
      print_statistic(kbs_statistic);
   }

}  /**STRATEGIE_MOD**/













mod_rules1(set_of_rules, modified_rules)
   regelmenge **set_of_rules;
   regelmenge **modified_rules;
{
   regelmenge *ptr1;
   regelmenge *ptr2;
   boolean swapped;
   regelmenge *last_element;

   *modified_rules = NULL;
   last_element = NULL;

   ptr2 = *set_of_rules;

   while (*set_of_rules != NULL && ptr2 == *set_of_rules)
   {
      ptr2 = (*set_of_rules)->next_x;

      do
      {
             /*wird nicht benutzt.Deshalb keine Korrektur fuer postponing*/
                sm_ok = false;
         incomp = false;
         switch (smaller(ord_type, (*set_of_rules)->r.links,
                         (*set_of_rules)->r.rechts, function_g,
                         syllable_table, *set_of_rules))
         {

          case 1:
            sm_ok = true;
            swap_x_x(&(*set_of_rules)->r.links,
                     &(*set_of_rules)->r.rechts);
            swapped = true;
            break;

          case 0:
            sm_ok = true;
            swapped = false;
            break;

          case -1:
            handle_inc_pairs((*set_of_rules)->r.links,
                             (*set_of_rules)->r.rechts, incomp_pairs,
                             function_g, ord_type, syllable_table,
                             *set_of_rules, &go_99, &incomp);
            if (go_99)
               return;
            if (incomp)
               printf("incomp\n");
            break;
         }/*case*/
      } while (!(incomp || sm_ok));

      if (swapped)
      {
         insert_rear((*set_of_rules)->r.links,
                     (*set_of_rules)->r.rechts, &last_element, false,
                     (*set_of_rules)->pc_po_mark,
                     (*set_of_rules)->eltern.el1,
                     (*set_of_rules)->eltern.el2, 0, true);
         *set_of_rules = ptr2;
      }

   }

   print_rules(stdout, *set_of_rules, "erste anpassung :", '>',
               rule_history);

   if (*set_of_rules != NULL)
   {
      if ((*set_of_rules)->next_x != NULL)
      {
         ptr1 = *set_of_rules;
         while (ptr2 != NULL)
         {
            ptr1->next_x = ptr2->next_x;

            do
            {
               sm_ok = false;
               incomp = false;
               switch (smaller(ord_type, ptr2->r.links,
                               ptr2->r.rechts, function_g,
                               syllable_table, *set_of_rules))
               {

                case 1:
                  sm_ok = true;
                  swap_x_x(&ptr2->r.links, &ptr2->r.rechts);
                  swapped = true;
                  break;

                case 0:
                  sm_ok = true;
                  swapped = false;
                  break;

                case -1:
                  handle_inc_pairs(ptr2->r.links, ptr2->r.rechts,
                                   incomp_pairs, function_g, ord_type,
                                   syllable_table, *set_of_rules,
                                   &go_99, &incomp);
                  if (go_99)
                     return;
                  if (incomp)
                     printf("incomp\n");
                  break;
               }/*case*/
            } while (!(incomp || sm_ok));

            if (swapped)
               insert_rear(ptr2->r.links, ptr2->r.rechts,
                           &last_element, false, ptr2->pc_po_mark,
                           ptr2->eltern.el1, ptr2->eltern.el2, 0,
                           true);
            else
            {
               ptr1->next_x = ptr2;
               ptr1 = ptr1->next_x;
            }

            ptr2 = ptr2->next_x;
         }
      }
   }
}  /*MOD_RULES1*/


/* Local variables for strategy_smallest_overlap: */
struct LOC_strategy_smallest_overlap {
   regelmenge *set_of_rules;
   jmp_buf _jl99;
   regelmenge *new_element;
   regelmenge *compare1;
   integer length_nlist1;
   integer length_nlist2;
} ;




search_x(new, LINK)
   regelmenge **new;
   struct LOC_strategy_smallest_overlap *LINK;
{

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : SRATEGIE_MOD              #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : new                                                  #*/
   /*#                                                                   #*/
   /*#      -val. :                                                      #*/
   /*#                                                                   #*/
   /*#     -glob. : set_of_rules                                         #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : SEARCH sucht in 'set_of_rules' von 'new' ausgehend, #*/
   /*# -----------   die naechste unveraenderte Regel.                   #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   boolean exit;
   regelmenge *pt1;

   *new = (*new)->next_x;
   pt1 = LINK->set_of_rules;
   exit = (*new == NULL);
   while (!exit)
   {
      while (pt1 != NULL && pt1 != *new)
         pt1 = pt1->next_x;
      if (pt1 == NULL)
      {
         *new = (*new)->next_x;
         pt1 = LINK->set_of_rules;
         if (*new == NULL)
            exit = true;
         else
            exit = false;
      }
      else
         exit = true;
   }
}






minimize_mod_x(list_x, o_type, last_element, new_element, LINK)
   regelmenge **list_x;
   int o_type;
   regelmenge **last_element;
   regelmenge *new_element;
   struct LOC_strategy_smallest_overlap *LINK;
{

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : STRATEGIE_KB,             #*/
   /*#                                         STRATEGIE_MOD,            #*/
   /*#                                         NEW_RULES                 #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : list, last_element,                                  #*/
   /*#                                                                   #*/
   /*#      -val. : o_type,                                              #*/
   /*#              new_element                                          #*/
   /*#                                                                   #*/
   /*#     -glob. : EQUAL,                                               #*/
   /*#              ABLEITEN,                                            #*/
   /*#              INSERT_REAR                                          #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : MINIMIZE_MOD ueberfuehrt die Regelmenge 'list'      #*/
   /*# -----------   in ein aequivalentes System, bei dem die linken     #*/
   /*#               und rechten Seiten aller Regeln Normalformen sind.  #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   boolean modified1;
   boolean modified2;
   boolean minimized;
   regelmenge *pt1;
   regelmenge *pt2;
   wort norm1;
   wort norm2;
   regelmenge *pt3;
   boolean marked;
   regelmenge *compare1;

   marked = false;
   pt2 = *list_x;

   if (*list_x != NULL)
   {
      do
      {
         pt3 = new_element;
         pt2 = *list_x;
         minimized = false;







         while ((*list_x)->next_x != NULL && pt2 == *list_x)
         {
            pt2 = (*list_x)->next_x;
            if (pt3 == *list_x)
               pt3 = pt3->next_x;

            printf("huhu\n");

            if (reduce_strategy == 5)
            {
               norm_time = clock_x();
               step_by_step(&(*list_x)->r.links, &(*list_x)->r.rechts,
                            pt3, reduce_test, &min_plus_steps,
                            &min_normal_steps, ord_type, function_g,
                            &modified1, &modified2);
               if (go_99)
                  longjmp(LINK->_jl99, 1);

               norm_time = clock_x() - norm_time;
               kbm_statistic.tot_norm_time += norm_time;

               norm1 = (*list_x)->r.links;
               norm2 = (*list_x)->r.rechts;
            }
            else
            {
               norm_time = clock_x();
               switch (reduce_strategy)
               {

                case 1:
                case 6:
                case 7:
                  ableiten(pt3, (*list_x)->r.links, &norm1,
                           reduce_strategy, &modified1);
                  ableiten(pt3, (*list_x)->r.rechts, &norm2,
                           reduce_strategy, &modified2);
                  break;

                case 2:
                case 3:
                  sortieren(pt3, &sorted_set, reduce_strategy);

                  ableiten(sorted_set, (*list_x)->r.links, &norm1,
                           reduce_strategy, &modified1);
                  ableiten(sorted_set, (*list_x)->r.rechts, &norm2,
                           reduce_strategy, &modified2);
                  break;
               }
               norm_time = clock_x() - norm_time;
               kbm_statistic.tot_norm_time += norm_time;
            }


            if (modified1 || modified2)
            {
               if (minimize_statistic)
               {
                  all_norms1((*list_x)->r.links, (*list_x)->r.rechts,
                             pt2, &norm_list1, &norm_list2, &cut_list,
                             ord_type, function_g, syllable_table);
                  LINK->length_nlist1 = anzahl(norm_list1);
                  test_length(LINK->length_nlist1, &min_lg1, &min_lg2);
                  LINK->length_nlist2 = anzahl(norm_list2);
                  test_length(LINK->length_nlist2, &min_lg1, &min_lg2);
                  mod_rules++;
               }

               if (!equal(norm1, norm2))
               {
                  if (reduce_strategy == 5)
                  {
                     norm_time = clock_x();
                     step_by_step(&norm1, &norm2, pt2, reduce_test,
                                  &min_plus_steps, &min_normal_steps,
                                  ord_type, function_g, &modified1,
                                  &modified2);
                     if (go_99)
                        longjmp(LINK->_jl99, 1);

                     norm_time = clock_x() - norm_time;
                     kbm_statistic.tot_norm_time += norm_time;
                  }
                  else
                  {
                     if (modified1)
                     {
                        norm_time = clock_x();
                        switch (reduce_strategy)
                        {

                         case 1:
                         case 6:
                         case 7:
                           ableiten(pt2, norm1, &norm1,
                                    reduce_strategy, &modified1);
                           break;

                         case 2:
                         case 3:
                           sortieren(pt2, &sorted_set,
                                     reduce_strategy);
                           ableiten(sorted_set, norm1, &norm1,
                                    reduce_strategy, &modified1);
                           break;
                        }
                        norm_time = clock_x() - norm_time;
                        kbm_statistic.tot_norm_time += norm_time;
                     }

                     if (modified2)
                     {
                        norm_time = clock_x();
                        switch (reduce_strategy)
                        {

                         case 1:
                         case 6:
                         case 7:
                           ableiten(pt2, norm2, &norm2,
                                    reduce_strategy, &modified2);
                           break;

                         case 2:
                         case 3:
                           sortieren(pt2, &sorted_set,
                                     reduce_strategy);
                           ableiten(sorted_set, norm2, &norm2,
                                    reduce_strategy, &modified2);
                           break;
                        }/*case*/
                        norm_time = clock_x() - norm_time;
                        kbm_statistic.tot_norm_time += norm_time;
                     }

                  }  /*else*/

               }  /*if not EQUAL*/


               if (minimize_statistic)
                  length_clist = anzahl(cut_list);

               if (!equal(norm1, norm2))
               {
                  if (minimize_statistic)
                  {
                     if (length_clist > 1)
                        min_failed++;
                  }

                  do
                  {
                     sm_ok = false;
                     incomp = false;
                     switch (smaller(o_type, norm1, norm2, function_g,
                                     syllable_table,
                                     LINK->set_of_rules))
                     {

                      case 1:
                        sm_ok = true;
                        swap_x_x(&norm1, &norm2);
                        break;

                      case 0:
                        sm_ok = true;
                        break;

                      case -1:
                        if (incomp_pairs != 3)
                        {
                           handle_inc_pairs(norm1, norm2,
                             incomp_pairs, function_g, ord_type,
                             syllable_table, LINK->set_of_rules,
                             &go_99, &incomp);
                           if (go_99)
                              longjmp(LINK->_jl99, 1);
                        }
                        else
                        {  /*postponing*/
                           incomp = true;
                           insert_rear_pp(norm1, norm2,
                                          &postponing_set,
                                          &last_pp_element, marked,
                                          true);
                        }
                        break;
                     }/*case*/
                  } while (!(incomp || sm_ok));

                  if (!incomp)
                  {
                     if ((*list_x)->eltern.el1 == -3)
                            /*bereits durch Interred. veraendert*/
                               insert_rear(norm1, norm2, last_element,
                                           marked, true,
                                           (*list_x)->eltern.el1,
                                           (*list_x)->eltern.el2, 0,
                                           true);
                     else
                        insert_rear(norm1, norm2, last_element,
                                    marked, true, -3, (*list_x)->nr,
                                    0, true);
                     minimized = true;
                  }
               }
               else if (minimize_statistic)
               {
                  if (LINK->length_nlist1 > length_clist
                      || LINK->length_nlist2 > length_clist)
                     min_found++;
               }

               *list_x = pt2;



               printf("enter delete\n");
               delete_crit_word(&overlaps, list_x, &garbage);
               printf("leave delete\n");
               if (pair_listing)
               {
                  print_rules(temp_protocol, LINK->set_of_rules,
                              "Minimized set of rules :", '>',
                              rule_history);
                  print_rules(stdout, LINK->set_of_rules,
                              "Minimized set of rules :", '>',
                              rule_history);
                  print_all_pairs_sorted(stdout, overlaps);
                  print_all_pairs_sorted(temp_protocol, overlaps);

                  compare1 = LINK->set_of_rules;
                  while (compare1 != NULL)
                  {
                     show_special_pairs(temp_protocol, overlaps,
                                        LINK->set_of_rules,
                                        compare1->r.links,
                                        compare1->r.rechts);
                     compare1 = compare1->next_x;
                  }
               }




            }  /*if modified1 or*/
         }  /*while*/

         if ((*list_x)->next_x != NULL)
         {
            pt1 = *list_x;
            while (pt2 != NULL)
            {
               pt1->next_x = pt2->next_x;
               if (pt3 == pt2)
                  pt3 = pt3->next_x;

               printf("haha\n");
               if (reduce_strategy == 5)
               {
                  norm_time = clock_x();
                  step_by_step(&pt2->r.links, &pt2->r.rechts, pt3,
                               reduce_test, &min_plus_steps,
                               &min_normal_steps, ord_type,
                               function_g, &modified1, &modified2);
                  if (go_99)
                     longjmp(LINK->_jl99, 1);

                  norm_time = clock_x() - norm_time;
                  kbm_statistic.tot_norm_time += norm_time;
                  norm1 = pt2->r.links;

                  norm2 = pt2->r.rechts;
               }
               else
               {
                  norm_time = clock_x();
                  norm_time = clock_x() - norm_time;
                  kbm_statistic.tot_norm_time += norm_time;
                  switch (reduce_strategy)
                  {

                   case 1:
                   case 6:
                   case 7:
                     ableiten(pt3, pt2->r.links, &norm1,
                              reduce_strategy, &modified1);
                     ableiten(pt3, pt2->r.rechts, &norm2,
                              reduce_strategy, &modified2);
                     break;

                   case 2:
                   case 3:
                     sortieren(pt3, &sorted_set, reduce_strategy);
                     ableiten(sorted_set, pt2->r.links, &norm1,
                              reduce_strategy, &modified1);
                     ableiten(sorted_set, pt2->r.rechts, &norm2,
                              reduce_strategy, &modified2);
                     break;
                  }/*case*/
               }  /*else*/


               if (modified1 || modified2)
               {

                  if (minimize_statistic)
                  {
                     all_norms1(pt2->r.links, pt2->r.rechts, *list_x,
                                &norm_list1, &norm_list2, &cut_list,
                                ord_type, function_g, syllable_table);
                     LINK->length_nlist1 = anzahl(norm_list1);
                     test_length(LINK->length_nlist1, &min_lg1,
                                 &min_lg2);
                     LINK->length_nlist2 = anzahl(norm_list2);
                     test_length(LINK->length_nlist2, &min_lg1,
                                 &min_lg2);
                     mod_rules++;
                  }

                  if (!equal(norm1, norm2))
                  {

                     if (reduce_strategy == 5)
                     {
                        norm_time = clock_x();
                        step_by_step(&norm1, &norm2, *list_x,
                                     reduce_test, &min_plus_steps,
                                     &min_normal_steps, ord_type,
                                     function_g, &modified1,
                                     &modified2);
                        if (go_99)
                           longjmp(LINK->_jl99, 1);

                        norm_time = clock_x() - norm_time;
                        kbm_statistic.tot_norm_time += norm_time;
                     }
                     else
                     {

                        if (modified1)
                        {
                           norm_time = clock_x();
                           switch (reduce_strategy)
                           {

                            case 1:
                            case 6:
                            case 7:
                              ableiten(*list_x, norm1, &norm1,
                                       reduce_strategy, &modified1);
                              break;

                            case 2:
                            case 3:
                              sortieren(*list_x, &sorted_set,
                                        reduce_strategy);
                              ableiten(sorted_set, norm1, &norm1,
                                       reduce_strategy, &modified1);
                              break;
                           }/*case*/
                           norm_time = clock_x() - norm_time;
                           kbm_statistic.tot_norm_time += norm_time;
                        }

                        if (modified2)
                        {
                           norm_time = clock_x();
                           switch (reduce_strategy)
                           {

                            case 1:
                            case 6:
                            case 7:
                              ableiten(*list_x, norm2, &norm2,
                                       reduce_strategy, &modified2);
                              break;

                            case 2:
                            case 3:
                              sortieren(*list_x, &sorted_set,
                                        reduce_strategy);
                              ableiten(sorted_set, norm2, &norm2,
                                       reduce_strategy, &modified2);
                              break;
                           }/*case*/
                           norm_time = clock_x() - norm_time;
                           kbm_statistic.tot_norm_time += norm_time;
                        }

                     }  /*else*/

                  }  /*if not EQUAL*/

                  if (minimize_statistic)
                     length_clist = anzahl(cut_list);

                  if (!equal(norm1, norm2))
                  {

                     if (minimize_statistic)
                     {
                        if (length_clist > 0)
                           min_failed++;
                     }
                     do
                     {
                        sm_ok = false;
                        incomp = false;
                        switch (smaller(o_type, norm1, norm2,
                                        function_g, syllable_table,
                                        LINK->set_of_rules))
                        {

                         case 1:
                           sm_ok = true;
                           swap_x_x(&norm1, &norm2);
                           break;

                         case 0:
                           sm_ok = true;
                           break;

                         case -1:
                           if (incomp_pairs != 3)
                           {
                              handle_inc_pairs(norm1, norm2,
                                incomp_pairs, function_g, ord_type,
                                syllable_table, LINK->set_of_rules,
                                &go_99, &incomp);
                              if (go_99)
                                 longjmp(LINK->_jl99, 1);
                           }
                           else
                           {  /*postponing*/
                              incomp = true;
                              insert_rear_pp(norm1, norm2,
                                             &postponing_set,
                                             &last_pp_element, marked,
                                             true);
                           }
                           break;
                        }/*case*/
                     } while (!(incomp || sm_ok));

                     if (!incomp)
                     {
                        if (pt2->eltern.el1 == -3)
                               /*bereits durch Interred. veraendert*/
                                  insert_rear(norm1, norm2,
                                              last_element, marked,
                                              true, pt2->eltern.el1,
                                              pt2->eltern.el2, 0,
                                              true);
                        else
                           insert_rear(norm1, norm2, last_element,
                                       marked, true, -3, pt2->nr, 0,
                                       true);
                        minimized = true;
                     }
                  }
                  else if (minimize_statistic)
                  {
                     if (LINK->length_nlist1 > length_clist
                         || LINK->length_nlist2 > length_clist)
                        min_found++;
                  }


                  printf("enter delete\n");

                  delete_crit_word(&overlaps, &pt2, &garbage);

                  printf("leave delete\n");




                  if (pair_listing)
                  {

                     print_rules(temp_protocol, LINK->set_of_rules,
                                 "Minimized set of rules :", '>',
                                 rule_history);
                     print_rules(stdout, LINK->set_of_rules,
                                 "Minimized set of rules :", '>',
                                 rule_history);
                     print_all_pairs_sorted(stdout, overlaps);
                     print_all_pairs_sorted(temp_protocol, overlaps);

                     compare1 = LINK->set_of_rules;
                     while (compare1 != NULL)
                     {
                        show_special_pairs(temp_protocol, overlaps,
                                           LINK->set_of_rules,
                                           compare1->r.links,
                                           compare1->r.rechts);
                        compare1 = compare1->next_x;
                     }

                  }




               }  /*if modified1 or*/
               else
               {

                  pt1->next_x = pt2;
                  pt1 = pt1->next_x;
               }


               pt2 = pt2->next_x;
            }  /*while*/
         }  /*if list^.next<>nil*/

         search_x(&new_element, LINK);
      } while (minimized);
   }
}


insert_rules_x(set_of_rules, last_element, LINK)
   regelmenge **set_of_rules;
   regelmenge **last_element;
   struct LOC_strategy_smallest_overlap *LINK;
{
   boolean modified;


   while (add_rules != NULL)
   {
      norm_time = clock_x();
      switch (reduce_strategy)
      {

       case 1:
       case 6:
       case 7:
         ableiten(*set_of_rules, add_rules->r.links,
                  &add_rules->r.links, reduce_strategy, &modified);
         ableiten(*set_of_rules, add_rules->r.rechts,
                  &add_rules->r.rechts, reduce_strategy, &modified);
         break;

       case 2:
       case 3:
         sortieren(*set_of_rules, &sorted_set, reduce_strategy);
         ableiten(sorted_set, add_rules->r.links, &add_rules->r.links,
                  reduce_strategy, &modified);
         ableiten(sorted_set, add_rules->r.rechts,
                  &add_rules->r.rechts, reduce_strategy, &modified);
         break;
      }
      norm_time = clock_x() - norm_time;
      all_norm_time += norm_time;
      if (!equal(add_rules->r.links, add_rules->r.rechts))
      {
         do
         {
            sm_ok = false;
            incomp = false;
            switch (smaller(ord_type, add_rules->r.links,
                            add_rules->r.rechts, function_g,
                            syllable_table, *set_of_rules))
            {

             case 1:
               sm_ok = true;
               swap_x_x(&add_rules->r.links, &add_rules->r.rechts);
               break;

             case 0:
               sm_ok = true;
               break;

             case -1:
               if (incomp_pairs != 3)
               {
                  handle_inc_pairs(add_rules->r.links,
                    add_rules->r.rechts, incomp_pairs, function_g,
                    ord_type, syllable_table, *set_of_rules, &go_99,
                    &incomp);
                  if (go_99)
                     longjmp(LINK->_jl99, 1);
               }
               else
               {  /*postponing*/
                  incomp = true;
                  insert_rear_pp(add_rules->r.links,
                                 add_rules->r.rechts, &postponing_set,
                                 &last_pp_element, false,
                                 add_rules->pc_po_mark);
               }
               break;
            }/*case*/
         } while (!(incomp || sm_ok));

         if (pair_criteria == 6)
            mark_rule_pc_po(add_rules);

         if (!incomp)
         {
            insert_marked(set_of_rules, last_element,
                          add_rules->r.links, add_rules->r.rechts,
                          false, add_rules->pc_po_mark, -2, -2,
                          add_rules->nr, false);
                /*-2:add. rules*/
         }  /*neue nummer schon gegeben*/
      }

      add_rules = add_rules->next_x;
   }
   insert_x_x = false;
}









ende_x(count, set_of_rules, overlaps, last_element, LINK)
   int *count;
   regelmenge **set_of_rules;
   list_of_crit_words **overlaps;
   regelmenge **last_element;
   struct LOC_strategy_smallest_overlap *LINK;
{

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : NEW_RULES                 #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. :                                                      #*/
   /*#                                                                   #*/
   /*#      -val. : count                                                #*/
   /*#                                                                   #*/
   /*#     -glob. :                                                      #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : ENDE setzt count:=count+1;                          #*/
   /*#               falls count=is wird die Moeglichkeit des Abbruchs   #*/
   /*#               gegeben.                                            #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   kurz_zkette temp;

   if (interrupt)
   {
      if (*count >= inter_steps)
      {

         if (quit_pressed)
         {
            quit_pressed = false;
            inter_steps = is_remember;
            interrupt = ir_remember;
            quit_count = 0;
            inttostring(temp, inter_steps, 5);
            aendere_status(64, 3, temp, 5);
            if (!interrupt)
               mod_screen_numb(60, &interrupt, false);
         }

         exit_x = false;
         ready = false;
         interrupted = true;
         print_interrupt();

         compute_new_rules(*set_of_rules, abs_rule_nr_interr,
                           &rules_new);

         while (!exit_x && !ready)
         {
            get_command(&ready, &exit_x, &terminal, &interrupted,
                        set_of_rules, overlaps, akt_alphabet,
                        alphabet, function_g, syllable_table, &undo,
                        &LINK->compare1, &LINK->new_element,
                        last_element);

            if (go_99)
               longjmp(LINK->_jl99, 1);
            if (illegal_letters && ready)
            {
               print_illegal_letters();
               ready = false;
            }
         }
         abs_rule_nr_interr = abs_rule_nr;
         if (status_changed)
         {
            exit_x = true;
            rules_remembered = *set_of_rules;
         }
         *count = 0;
         if (exit_x)
         {
            if (!status_changed)
            {
               print_stop(stdout, 'u');
               print_stop(temp_protocol, 'u');
               print_stop(temp_statistic, 'u');
            }
            longjmp(LINK->_jl99, 1);
         }
         else if (insert_x_x)
         {
            extended_x = true;
            print_rules_added(temp_protocol);
            print_rules_added(temp_statistic);
            print_rules(temp_protocol, add_rules,
                        "Additional rules : ", '>', rule_history);
            print_rules(temp_statistic, add_rules,
                        "Additional rules : ", '>', rule_history);
            insert_rules_x(set_of_rules, last_element, LINK);
         }
      }
   }
}




test_bound_x_x(current_number, bound, letter, LINK)
   int current_number;
   int bound;
   char letter;
   struct LOC_strategy_smallest_overlap *LINK;
{
   if (current_number > bound)
   {
      print_stop(stdout, letter);
      print_stop(temp_protocol, letter);
      print_stop(temp_statistic, letter);
      longjmp(LINK->_jl99, 1);
   }
}







strategy_smallest_overlap(set_of_rules_)
   regelmenge *set_of_rules_;
{
   struct LOC_strategy_smallest_overlap V;

   integer clock_on;
   boolean shortened;
   regelmenge *last_element;
   regelmenge *old_last_element;
   integer count;
   integer count1;
   integer count2;
   regelmenge *split;
   boolean useless;
   list_of_crit_words *ptr1;


   V.set_of_rules = set_of_rules_;
   if (setjmp(V._jl99))
      goto _L99;


   useless = false;
   protocol_all = (!varied || protocol_steps || norm_listing
                   || pair_listing);

   if (protocol_all)
   {
      print_start(V.set_of_rules, alphabet, function_g, ro);
   }

   /*MB*/
   add_rules = NULL;
   /*MB*/
   rules_new = NULL;
   insert_x_x = false;

   /*######################### 'Minimierung' #########################*/
   if (V.set_of_rules != NULL)
   {


      if (!once_changed)
         init_statistic(&kbm_statistic);

      garbage = NULL;
      all_time = clock_x();


      V.compare1 = V.set_of_rules;
      while (V.compare1->next_x != NULL)
      {
         V.compare1->crit_words.pt = NULL;
         V.compare1->crit_words.mark = '*';
         V.compare1 = V.compare1->next_x;
      }

      V.compare1->crit_words.pt = NULL;
      V.compare1->crit_words.mark = '*';
      last_element = V.compare1;

      split = NULL;

      enter("MINIMIZE", &clock_on);
      minimize(&V.set_of_rules, ord_type, &shortened, &last_element,
               &split, &kbm_statistic);
      if (go_99)
         goto _L99;

      leave("MINIMIZE", clock_x() - clock_on);

      if (protocol_all)
      {
         print_rules(temp_protocol, V.set_of_rules,
                     "Minimized set of rules :", '>', rule_history);
         print_rules(stdout, V.set_of_rules,
                     "Minimized set of rules :", '>', rule_history);
         print_rules(temp_statistic, V.set_of_rules,
                     "Minimized set of rules :", '>', rule_history);
      }

      if (sort_rules)
      {
         sortieren(V.set_of_rules, &V.set_of_rules, 3);
         if (protocol_all)
         {
            print_rules(temp_protocol, V.set_of_rules,
                        "Sorted set of rules :", '>', rule_history);
            print_rules(stdout, V.set_of_rules,
                        "Sorted set of rules :", '>', rule_history);
            print_rules(temp_statistic, V.set_of_rules,
                        "Sorted set of rules :", '>', rule_history);
         }
      }

      V.compare1 = V.set_of_rules;
      while (V.compare1->next_x != NULL)
      {
         V.compare1 = V.compare1->next_x;
         V.compare1->marked = false;
      }
      V.compare1->marked = false;
      last_element = V.compare1;

      count = 0;








      enter("GENERATE_ALL_OVERLAP", &clock_on);
      generate_all_overlap(V.set_of_rules, V.set_of_rules, &overlaps,
                           &garbage, &count1, true, ord_type,
                           function_g, syllable_table, &plus_overlap);
      leave("GENERATE_ALL_OVERLAP", clock_x() - clock_on);

      while (overlaps != NULL)
      {
         number_pairs += count1;
         if (pair_listing)
         {
            V.compare1 = V.set_of_rules;
            while (V.compare1 != NULL)
            {
               show_special_pairs(temp_protocol, overlaps,
                                  V.set_of_rules, V.compare1->r.links,
                                  V.compare1->r.rechts);
               V.compare1 = V.compare1->next_x;
            }
         }

         if (pair_listing)
         {
            print_all_pairs_sorted(stdout, overlaps);
            print_all_pairs_sorted(temp_protocol, overlaps);
            V.compare1 = V.set_of_rules;
            while (V.compare1 != NULL)
            {
               show_special_pairs(temp_protocol, overlaps,
                                  V.set_of_rules, V.compare1->r.links,
                                  V.compare1->r.rechts);
               V.compare1 = V.compare1->next_x;
            }
         }

         select_norms(&overlaps->crit_pair1, &overlaps->crit_pair2,
                      &new_rule, V.set_of_rules, &cut_list, ord_type,
                      function_g, syllable_table, &kbm_statistic,
                      &V.length_nlist1, &V.length_nlist2);
         if (go_99)
            goto _L99;



         do
         {
            sm_ok = false;
            incomp = false;
            switch (smaller(ord_type, overlaps->crit_pair1,
                            overlaps->crit_pair2, function_g,
                            syllable_table, V.set_of_rules))
            {

             case 1:
               sm_ok = true;
               swap_x_x(&overlaps->crit_pair1, &overlaps->crit_pair2);
               break;

             case 0:
               sm_ok = true;
               break;

             case -1:
               if (incomp_pairs != 3)
               {
                  handle_inc_pairs(overlaps->crit_pair1,
                    overlaps->crit_pair2, incomp_pairs, function_g,
                    ord_type, syllable_table, V.set_of_rules, &go_99,
                    &incomp);
                  if (go_99)
                     goto _L99;
               }
               else
               {  /*postponing*/
                  incomp = true;
                  insert_rear_pp(overlaps->crit_pair1,
                                 overlaps->crit_pair2,
                                 &postponing_set, &last_pp_element,
                                 useless, true);
               }
               break;
            }/*case*/
         } while (!(incomp || sm_ok));


         if (!equal(overlaps->crit_pair1, overlaps->crit_pair2)
             && !incomp)
         {


            if (norm_listing && norm_strategy <= 2
                || overlap_statistic)
            {
               if (cut_list != NULL)
               {
                  if (overlap_statistic)
                     failed++;
                  if (norm_listing)
                  {
                     print_fail(stdout);
                     print_fail(temp_protocol);
                  }
               }
            }


            if (overlap_statistic)
            {
               if (cut_list != NULL)
                  useless = true;
            }

            old_last_element = last_element;
            insert_rear(overlaps->crit_pair1, overlaps->crit_pair2,
                        &last_element, useless, true, -9, -9, 0,
                        false);
                /*?????*/
            V.new_element = last_element;
            number_rules++;
            count++;
            pp_count++;

            printf("count: \n");
            scanf("%d%*[^\n]", &count);
            getchar();
            if (count >= 10)
               pair_listing = true;

            ende_x(&count, &V.set_of_rules, &overlaps, &last_element,
                   &V);
            if (!undo)
            {

               enter("MINIMIZE", &clock_on);
               minimize_mod_x(&V.set_of_rules, ord_type,
                              &last_element, V.new_element, &V);
               leave("MINIMIZE", clock_x() - clock_on);

               if (protocol_steps)
               {
                  print_rules(temp_protocol, V.set_of_rules,
                              "Minimized set of rules :", '>',
                              rule_history);
                  print_rules(stdout, V.set_of_rules,
                              "Minimized set of rules :", '>',
                              rule_history);
               }


               search_x(&old_last_element, &V);

               if (overlaps->last_left.mark == 'e'
                   && overlaps->rule_left != overlaps->rule_right)
               {
                  overlaps->rule_left->crit_words.mark =
                    overlaps->next_left.mark;
                  overlaps->rule_left->crit_words.pt = overlaps->
                                                       next_left.pt;
               }
               else if (overlaps->last_left.mark == 'l')
               {
                  overlaps->last_left.pt->next_left.mark =
                    overlaps->next_left.mark;
                  overlaps->last_left.pt->next_left.pt = overlaps->
                                                         next_left.pt;
               }
               else
               {
                  overlaps->last_left.pt->next_right.mark =
                    overlaps->next_left.mark;
                  overlaps->last_left.pt->next_right.pt =
                    overlaps->next_left.pt;
               }


               if (overlaps->last_right.mark == 'e')
               {
                  overlaps->rule_right->crit_words.mark =
                    overlaps->next_right.mark;
                  overlaps->rule_right->crit_words.pt = overlaps->
                                                        next_right.pt;
               }
               else if (overlaps->last_right.mark == 'r')
               {
                  overlaps->last_right.pt->next_right.mark =
                    overlaps->next_right.mark;
                  overlaps->last_right.pt->next_right.pt =
                    overlaps->next_right.pt;
               }
               else
               {
                  overlaps->last_right.pt->next_left.mark =
                    overlaps->next_right.mark;
                  overlaps->last_right.pt->next_left.pt =
                    overlaps->next_right.pt;
               }


               ptr1 = garbage;
               garbage = overlaps;
               overlaps = overlaps->succ;
               overlaps->pred = NULL;
               garbage->succ = ptr1;

               printf("new_element%.*s\n",
                      old_last_element->r.links.length,
                      old_last_element->r.links.str);

               enter("GENERATE_ALL_OVERLAP", &clock_on);
               generate_all_overlap(V.set_of_rules, old_last_element,
                                    &overlaps, &garbage, &count1,
                                    false, ord_type, function_g,
                                    syllable_table, &plus_overlap);
               leave("GENERATE_ALL_OVERLAP", clock_x() - clock_on);

               /* da ich sonst kein count2 finden kann wird das hier */
               /* count1 += count2; rauskommentiert */

            }  /*if not undo*/
         }  /*if not EQUAL*/
         else
         {
            if (overlaps->last_left.mark == 'e'
                && overlaps->rule_left != overlaps->rule_right)
            {
               overlaps->rule_left->crit_words.mark = overlaps->
                                                      next_left.mark;
               overlaps->rule_left->crit_words.pt = overlaps->next_left.pt;
            }
            else if (overlaps->last_left.mark == 'l')
            {
               overlaps->last_left.pt->next_left.mark =
                 overlaps->next_left.mark;
               overlaps->last_left.pt->next_left.pt = overlaps->
                                                      next_left.pt;
            }
            else
            {
               overlaps->last_left.pt->next_right.mark =
                 overlaps->next_left.mark;
               overlaps->last_left.pt->next_right.pt = overlaps->
                                                       next_left.pt;
            }


            if (overlaps->last_right.mark == 'e')
            {
               overlaps->rule_right->crit_words.mark =
                 overlaps->next_right.mark;
               overlaps->rule_right->crit_words.pt = overlaps->
                                                     next_right.pt;
            }
            else if (overlaps->last_right.mark == 'r')
            {
               overlaps->last_right.pt->next_right.mark =
                 overlaps->next_right.mark;
               overlaps->last_right.pt->next_right.pt = overlaps->
                                                        next_right.pt;
            }
            else
            {
               overlaps->last_right.pt->next_left.mark =
                 overlaps->next_right.mark;
               overlaps->last_right.pt->next_left.pt = overlaps->
                                                       next_right.pt;
            }

            ptr1 = garbage;
            garbage = overlaps;
            overlaps = overlaps->succ;
            overlaps->pred = NULL;
            garbage->succ = ptr1;

         }


      }  /*while*/

      if (protocol_all || once_changed)
      {
         if (postponing_set == NULL)
         {
            print_rules(temp_protocol, V.set_of_rules,
                        "Completed and normed system :", '>',
                        rule_history);
            print_rules(stdout, V.set_of_rules,
                        "Completed and normed system :", '>',
                        rule_history);
            print_rules(temp_statistic, V.set_of_rules,
                        "Completed and normed system :", '>',
                        rule_history);
         }
         else
         {
            print_rules(temp_protocol, V.set_of_rules,
                        "Generated rules :", '>', rule_history);
            print_rules(stdout, V.set_of_rules, "Generated rules :",
                        '>', rule_history);
            print_rules(temp_statistic, V.set_of_rules,
                        "Generated rules :", '>', rule_history);
         }
      }

      if (!rules_changed && postponing_set == NULL)
      {
         if (ord_type == 3 || ord_type == 4)
            completed_system[ord_type - 1] = V.set_of_rules;
         else if (completed_system[ord_type - 1] == NULL)
            completed_system[ord_type - 1] = V.set_of_rules;
      }


      goto _L98;
   }
_L99:
   go_99 = false;
   if (protocol_all && !status_changed)
   {
      print_rules(temp_statistic, V.set_of_rules, "Set of rules :",
                  '>', rule_history);
      print_rules(stdout, V.set_of_rules, "Set of rules :", '>',
                  rule_history);
      print_rules(temp_protocol, V.set_of_rules, "Set of rules :",
                  '>', rule_history);
   }


_L98:
   all_time = clock_x() - all_time;
   undo_list = NULL;

   if (postponing_set != NULL)
   {
      print_rules(stdout, postponing_set, "Postponing Set :", '>',
                  false);
      postponing_set = NULL;
   }

   if (!status_changed)
   {
      print_statistic(kbm_statistic);
   }

}


/* Local variables for strategie_kb: */
struct LOC_strategie_kb {
   jmp_buf _jl99;
} ;


test_bound_x_x_x(current_number, bound, letter, LINK)
   int current_number;
   int bound;
   char letter;
   struct LOC_strategie_kb *LINK;
{
   if (current_number > bound)
   {
      print_stop(stdout, letter);
      print_stop(temp_protocol, letter);
      print_stop(temp_statistic, letter);
      longjmp(LINK->_jl99, 1);
   }
}






/*#####################################################################*/
/*############# Knuth-Bendix (standard)  ##############################*/
/*#####################################################################*/

strategie_kb(set_of_rules, method)
   regelmenge *set_of_rules;
   int method;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : RUN_KB                    **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : set_of_rules  |  Regelmenge                          **/
   /**              ord_type      |  Typ der Wohlordnung                 **/
   /**              method        |  Ableitungsmethode                   **/
   /**                                                                   **/
   /**     -glob. : output,temp_protocol                                 **/
   /**              alphabet      |  Alphabet                            **/
   /**              function_g    |  Gewichtsfunktion                    **/
   /**              max_pairs     |  max. Anzahl krit. Paare             **/
   /**              kbs_statistic |  Statistik ueber Vervollstaendigungs-**/
   /**                               laeufe mit 'Strategie_KB'           **/
   /**              all_time      |  Zeitmessvariable fuer die Gesamt-   **/
   /**                               zeit eines Vervollstaengigungslaufs **/
   /**              norm_listing  |  Indikator fuer Auflistung der       **/
   /**                               Normalformen                        **/
   /**              pair_listing  |  Indikator fuer Auflisting der       **/
   /**                               kritischen Paare                    **/
   /**              interrupt     |  Indikator fuer Benutzereingriff     **/
   /**              ready         |  Indikator fuer Fortsetzung des      **/
   /**                               Vervollstaendigungslaufs            **/
   /**              exit          |  Indikator fuer Stop des Vervoll-    **/
   /**                               staendigungslaufs                   **/
   /**              insert        |  Indikator fuer Erweiterung der      **/
   /**                               Regelmenge                          **/
   /**              illegal_letters                                      **/
   /**                            |  Indikator fuer Inkonsistenz zwischen**/
   /**                               Alphabet und verwendeten Buchstaben **/
   /**              rules_remembered                                     **/
   /**              status_changed|  Indikator fuer Veraenderung des     **/
   /**                               Zustandsvektors                     **/
   /**              rules_changed |  Indikator fuer Veraenderung der     **/
   /**                               Regelmenge                          **/
   /**              sort_rules    |  Indikator fuer Vorsortieren der     **/
   /**                               Regelmenge                          **/
   /**              minimize_rules|  Indikator fuer Minimierung der      **/
   /**                               Regelmenge                          **/
   /**              protocol_all  |                                      **/
   /**              varied        |                                      **/
   /**              once_changed  |                                      **/
   /**              completed_system                                     **/
   /**                            |  bereits berechnete endl. vervollst. **/
   /**                               Systeme (bzgl. der aktuellen Regel- **/
   /**                               menge                               **/
   /**              INIT_STATISTIC                                       **/
   /**              MINIMIZE                                             **/
   /**              NORMALIZE                                            **/
   /**              NORMALIZE_MOD                                        **/
   /**              MAKE_RULES                                           **/
   /**              NORM                                                 **/
   /**              GET_COMMAND      from module INOUT                   **/
   /**              ENTER,LEAVE      from module INOUT                   **/
   /**              PRINT_ILLEGAL_LETTERS                                **/
   /**                               from module INOUT                   **/
   /**              PRINT_INTERRUPT  from module INOUT                   **/
   /**              PRINT_ITER_END   from module INOUT                   **/
   /**              PRINT_ITER_NUMB  from module INOUT                   **/
   /**              PRINT_PAIRS_NUMBER                                   **/
   /**                               from module INOUT                   **/
   /**              PRINT_RULES      from module INOUT                   **/
   /**              PRINT_RULES_ADDED                                    **/
   /**                               from module INOUT                   **/
   /**              PRINT_STOP       from module INOUT                   **/
   /**              PRINT_STATISTIC  from module INOUT                   **/
   /**              APPEND           from module SERVICE                 **/
   /**              CONCAT           from module SERVICE                 **/
   /**              SET_NUMBERS      from module SERVICE                 **/
   /**              SORTIEREN        from module ABLEITUNG               **/
   /**              EINFUEGEN        from module ABLEITUNG               **/
   /**              PREPROC_FUER_ABLEITEN                                **/
   /**                               from module ABLEITUNG               **/
   /**              GENERATE_ALL_CRITICAL_PAIRS                          **/
   /**                               from module OVERLAP                 **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : STRATEGIE_KB fuehrt den KNUTH-BENDIX Vervollstaen-  **/
   /** -----------   digungsalgorithmus durch. (s. Dokumentation)        **/
   /**                                                                   **/
   /***********************************************************************/
   struct LOC_strategie_kb V;
   /* Sprungziel fuer Schleifenabbruch  */

   regelmenge *new_rules;   /* Listenkopf fuer neue Regeln    */
   regelmenge *last_element;   /* letztes Element der Regelliste    */
   regelmenge *split;   /* Zeiger zum Aufspalten von Listen  */
   regelmenge *pairs;
   regelmenge *pairs2;   /* Listenkoepfe fuer kritische Paare */
   char answer;   /* Benutzerantwort    */
   boolean ende;   /* Indikator 'Iterationsende'    */
   boolean shortened;   /* Indikator 'Minimierung erfolgt'   */
   boolean rules_changed;   /* Indikator 'Regelmenge veraendert' */
   integer clock_on;
   integer count1;
   integer count2;   /* Zaehler fuer kritische Paare    */

   integer anz_regeln;

   regelmenge *dummy;


   new_rules = NULL;
   dummy = NULL;

   if (setjmp(V._jl99))
      goto _L99;

   /*MB*/
   global_set = set_of_rules;
   if (pair_criteria == 6)
   {
      pc_po_marked = true;
      mark_rules_pc_po(set_of_rules);
   }

   /*MB*/
   add_rules = NULL;
   /*MB*/
   rules_new = NULL;
   insert_x_x = false;

   /*+++++++++++++ (1) Protokollierung +++++++++++++++++++++++++++++++*/

   protocol_all = (!varied || protocol_steps || norm_listing
                   || pair_listing);

   if (protocol_all)
   {
      print_start(set_of_rules, alphabet, function_g, ro);
   }

   if (!once_changed)
      init_statistic(&kbs_statistic);


   /*save_status(undo_list,alphabet,function_g,syllable_table,set_of_rules,
               postponing_set,nil,nil,nil);*/

   save_status(&undo_list, alphabet, function_g, syllable_table, dummy,
               postponing_set, set_of_rules, dummy, dummy);
   prec_changed = false;


   all_time = clock_x();


   /*MB*/
   if (pair_criteria == 6 && !pc_po_marked)
      pc_po_marked = true;


   /*+++++++++++++ (3) Regelmenge vereinfachen +++++++++++++++++++++++*/
   if (minimize_rules)
   {
      concat(&set_of_rules, dummy, &split);
      last_element = split;
      enter("MINIMIZE", &clock_on);
      if (!protocol_steps)
         clock_on = clock_x();
      minimize(&set_of_rules, ord_type, &shortened, &last_element,
               &split, &kbs_statistic);
      if (go_99)
         goto _L99;

      min_time = clock_x() - clock_on;
      all_min_time += min_time;
      leave("MINIMIZE", min_time);
      if (protocol_all)
      {
         print_rules(stdout, set_of_rules, "Minimized set of rules :",
                     '>', rule_history);
         print_rules(temp_protocol, set_of_rules,
                     "Minimized set of rules :", '>', rule_history);
         print_rules(temp_statistic, set_of_rules,
                     "Minimized set of rules :", '>', rule_history);
      }
   }
   /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/





   /*+++++++++++++ (4) Preprocessing fuer ABLEITEN  ++++++++++++++++++*/
   enter("PREPROCESSING", &clock_on);
   preproc_fuer_ableiten(method, &set_of_rules);
   leave("PREPROCESSING", clock_x() - clock_on);
   if (protocol_all)
   {
      if (method == 2 || method == 3)
      {
         print_rules(stdout, set_of_rules, "Sorted set of rules :",
                     '>', rule_history);
         print_rules(temp_protocol, set_of_rules,
                     "Sorted set of rules :", '>', rule_history);
         print_rules(temp_statistic, set_of_rules,
                     "Sorted set of rules :", '>', rule_history);
      }
   }
   /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/


   iter_count = 1;
   ende = false;
   rules_changed = true;

   /*########################### Iteration ###########################*/

   do
   {

      if (protocol_all)
      {
         print_iter_numb(stdout, iter_count);
         print_iter_numb(temp_protocol, iter_count);
      }





      /*+++++++++++++ (5) Kritische Paare generieren ++++++++++++++++++++*/
      /*SET_NUMBERS(set_of_rules);*/
      if (rules_changed)
      {
         enter("GENERATE_ALL_CRITICAL_PAIRS", &clock_on);
         generate_all_critical_pairs(set_of_rules, set_of_rules,
           set_of_rules, &count1, max_pairs - number_pairs + 100,
           true, &pairs, &plus_overlap);
         leave("GENERATE_ALL_CRITICAL_PAIRS", clock_x() - clock_on);
      }
      else
      {
         enter("GENERATE_ALL_CRITICAL_PAIRS", &clock_on);
         generate_all_critical_pairs(new_rules, set_of_rules,
           set_of_rules, &count1, max_pairs - number_pairs + 100,
           false, &pairs, &plus_overlap);
         leave("GENERATE_ALL_CRITICAL_PAIRS", clock_x() - clock_on);
      }

      test_bound_x_x_x(count1, max_pairs - number_pairs, 'p', &V);

      number_pairs += count1;
      if (protocol_all)
      {
         print_pairs_number(stdout, count1);
         print_pairs_number(temp_protocol, count1);
         global_p_c = count1;
      }
      if (pair_listing)
      {
         print_all_pairs(stdout, pairs);
         print_all_pairs(temp_protocol, pairs);
      }
      /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

      /*+++++++++++++ (5.5) Evt. Postponing-Menge hinzufuegen +++++++++++++++*/


      if (incomp_pairs == 3)
      {   /*pp*/
         if (pp_count >= pp_intervall)
         {
            /*      writeln('postponing_set wird im lauf betrachtet');*/
            pp_count = 0;
            pairs = append(pairs, postponing_set);
            postponing_set = NULL;
            last_pp_element = NULL;
         }
      }


      /*+++++++++++++ (6) Kritische Paare normalisieren +++++++++++++++*/
      enter("NORMALIZE", &clock_on);
      if (norm_strategy <= 2 && take_rules == 1 && !choose_norms)
      {
         normalize_mod(set_of_rules, &pairs, method, ord_type,
                       function_g, syllable_table, &kbs_statistic);
         if (go_99)
            goto _L99;
      }
      else
      {
         normalize(set_of_rules, pairs, method, ord_type, function_g,
                   syllable_table, &kbs_statistic);
         if (go_99)
            goto _L99;
      }
      leave("NORMALIZE", clock_x() - clock_on);
      /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

      /*+++++++++++++ (7) Neue Regeln bilden ++++++++++++++++++++++++++*/
      enter("MAKE_RULES", &clock_on);
      make_rules(&pairs, ord_type, &number_rules, 0);
      if (go_99)
         goto _L99;

      leave("MAKE_RULES", clock_x() - clock_on);
      test_bound_x_x_x(number_rules, maximum, 'r', &V);
      if (protocol_steps)
      {
         print_rules(temp_protocol, pairs, "New rules :", '>',
                     rule_history);
         print_rules(stdout, pairs, "New rules :", '>', rule_history);
      }
      new_rules = pairs;

      if (pair_criteria == 6)
         mark_rules_pc_po(new_rules);

      /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/


      /*+++++++++++++ (7.5) Evt. Postponing-Menge normalisieren +++++++++++++++*/


      if (new_rules == NULL && postponing_set != NULL
          && incomp_pairs == 3)
      {   /*pp*/
         /*   writeln('postponing_set wird am ende betrachtet');*/
         pairs = postponing_set;
         postponing_set = NULL;
         last_pp_element = NULL;

         enter("NORMALIZE", &clock_on);
         if (norm_strategy <= 2 && take_rules == 1 && !choose_norms)
         {
            normalize_mod(set_of_rules, &pairs, method, ord_type,
                          function_g, syllable_table, &kbs_statistic);
            if (go_99)
               goto _L99;
         }
         else
         {
            normalize(set_of_rules, pairs, method, ord_type,
                      function_g, syllable_table, &kbs_statistic);
            if (go_99)
               goto _L99;
         }
         leave("NORMALIZE", clock_x() - clock_on);
         /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

         /*+++++++++++++ (7.6) Neue Regeln aus Postponing-Menge bilden ++++++++++++++++++++++++++*/
         enter("MAKE_RULES", &clock_on);
         make_rules(&pairs, ord_type, &number_rules, 0);
         if (go_99)
            goto _L99;

         leave("MAKE_RULES", clock_x() - clock_on);
         test_bound_x_x_x(number_rules, maximum, 'r', &V);
         if (protocol_steps)
         {
            print_rules(temp_protocol, pairs, "New rules :", '>',
                        rule_history);
            print_rules(stdout, pairs, "New rules :", '>',
                        rule_history);
         }
         new_rules = pairs;

         if (pair_criteria == 6)
            mark_rules_pc_po(new_rules);

         /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/


      }



      if (new_rules == NULL)
      {

         ende = true;

      }
      else
      {
         /*+++++++++++++++ Benutzereingriff ++++++++++++++++++++++++++++++*/
         if (interrupt)
         {

            if (!prec_changed && undo_list != NULL)
               undo_list = undo_list->next_x;
            prec_changed = false;

            ready = false;
            exit_x = false;
            interrupted = true;
            print_interrupt();

            compute_new_rules(set_of_rules, abs_rule_nr_interr,
                              &rules_new);

            while (!exit_x && !ready)
            {
               get_command(&ready, &exit_x, &terminal, &interrupted,
                           &set_of_rules, &overlaps, akt_alphabet,
                           alphabet, function_g, syllable_table,
                           &undo, &new_rules, &split, &last_element);

               if (go_99)
                  goto _L99;

               undo = false;

               if (illegal_letters && ready)
               {
                  print_illegal_letters();
                  ready = false;
               }
            }
            abs_rule_nr_interr = abs_rule_nr;
            if (status_changed)
            {
               exit_x = true;
               rules_remembered = set_of_rules;
            }
            if (exit_x)
            {
               if (!status_changed)
               {
                  print_stop(stdout, 'u');
                  print_stop(temp_protocol, 'u');
                  print_stop(temp_statistic, 'u');
               }
               goto _L99;
            }
            if (insert_x_x)
            {
               print_rules_added(temp_protocol);
               print_rules_added(temp_statistic);

               normalize(set_of_rules, add_rules, method, ord_type,
                         function_g, syllable_table, &kbs_statistic);
               if (go_99)
                  goto _L99;

               make_rules(&add_rules, ord_type, &number_rules, 0);
               if (go_99)
                  goto _L99;
               concat(&add_rules, dummy, &last_element);
               concat(&new_rules, add_rules, &dummy);

               print_rules(temp_protocol, add_rules,
                           "Additional rules : ", '>', rule_history);
               print_rules(temp_statistic, add_rules,
                           "Additional rules : ", '>', rule_history);
               extended_x = true;
               insert_x_x = false;
            }
            if (ord_changed)
            {
               mod_rules1(&set_of_rules, &add_rules);
               if (go_99)
                  goto _L99;
               normalize(set_of_rules, add_rules, method, ord_type,
                         function_g, syllable_table, &kbs_statistic);
               if (go_99)
                  goto _L99;
               make_rules(&add_rules, ord_type, &number_rules, 0);
               if (go_99)
                  goto _L99;
               concat(&add_rules, dummy, &last_element);
               concat(&new_rules, add_rules, &dummy);
               extended_x = true;
               insert_x_x = false;
            }
         }

         save_status(&undo_list, alphabet, function_g, syllable_table,
                     set_of_rules, postponing_set, new_rules, split,
                     last_element);
         /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/



         /*+++++++++++++ (8) Neue Regelmenge bilden ++++++++++++++++++++++*/
         if (minimize_rules)
         {
            concat(&new_rules, dummy, &last_element);
            concat(&set_of_rules, new_rules, &split);
            enter("MINIMIZE", &clock_on);
            if (!protocol_steps)
               clock_on = clock_x();
            minimize(&set_of_rules, ord_type, &shortened,
                     &last_element, &split, &kbs_statistic);
            if (go_99)
               goto _L99;

            min_time = clock_x() - clock_on;
            all_min_time += min_time;
            leave("MINIMIZE", min_time);
            if (shortened)
            {
               switch (method)
               {

                case 1:
                case 6:
                case 7:
                case 5:
                  if (split == NULL)
                     rules_changed = true;
                  else
                  {
                     rules_changed = false;
                     new_rules = split->next_x;
                  }
                  break;

                case 2:
                case 3:
                  rules_changed = true;
                  if (split == NULL)
                  {
                     enter("SORTIEREN", &clock_on);
                     sortieren(set_of_rules, &set_of_rules, method);
                     leave("SORTIEREN", clock_x() - clock_on);
                  }
                  else
                  {
                     new_rules = split->next_x;
                     split->next_x = NULL;
                     enter("SORTIEREN", &clock_on);
                     einfuegen(new_rules, &set_of_rules, method);
                     leave("SORTIEREN", clock_x() - clock_on);
                  }
                  break;
               }/*case*/
            }
            else
            {
               switch (method)
               {

                case 1:
                case 6:
                case 7:
                case 5:
                  rules_changed = false;
                  break;

                case 2:
                case 3:
                  split->next_x = NULL;
                  einfuegen(new_rules, &set_of_rules, method);
                  rules_changed = true;
                  break;
               }/*case*/
            }






         }
         else
         {
            switch (method)
            {

             case 1:
             case 6:
             case 7:
             case 5:
               concat(&set_of_rules, new_rules, &split);
               rules_changed = false;
               break;

             case 2:
             case 3:
               einfuegen(new_rules, &set_of_rules, method);
               rules_changed = true;
               break;
            }/*case*/
         }

         if (protocol_steps)
         {
            print_rules(temp_protocol, set_of_rules,
                        "Set of rules : ", '>', rule_history);
            print_rules(stdout, set_of_rules, "Set of rules : ", '>',
                        rule_history);
         }

         if (diagramm && !protocol_all)
         {
            anz_regeln = zaehle_regeln(set_of_rules);
            print_diagramm(stdout, anz_regeln, 1);
            print_diagramm(temp_protocol, anz_regeln, 2);
         }

         /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/

         iter_count++;
      }
   } while (!ende);

   /*##############   Ende Iteration   ###############################*/

   if (protocol_all)
   {
      print_iter_end(stdout, iter_count);
      print_iter_end(temp_protocol, iter_count);
      print_iter_end(temp_statistic, iter_count);
   }








   /*+++++++++++++ (9) Regelsystem normieren +++++++++++++++++++++++*/

   if (protocol_all && !status_changed)
   {
      if (postponing_set == NULL)
      {
         print_rules(temp_protocol, set_of_rules,
                     "Completed system :", '>', rule_history);
         print_rules(temp_statistic, set_of_rules,
                     "Completed system :", '>', rule_history);
         print_rules(stdout, set_of_rules, "Completed system :", '>',
                     rule_history);
      }
      else
      {
         print_rules(temp_protocol, set_of_rules, "Generated rules :",
                     '>', rule_history);
         print_rules(temp_statistic, set_of_rules,
                     "Generated rules :", '>', rule_history);
         print_rules(stdout, set_of_rules, "Generated rules :", '>',
                     rule_history);
      }
   }

   norm(&set_of_rules, method);

   if (protocol_all || once_changed)
   {
      if (postponing_set == NULL)
      {
         print_rules(temp_protocol, set_of_rules,
                     "Completed and normed system :", '>',
                     rule_history);
         print_rules(temp_statistic, set_of_rules,
                     "Completed and normed system :", '>',
                     rule_history);
         print_rules(stdout, set_of_rules,
                     "Completed and normed system :", '>',
                     rule_history);
      }
      else
      {
         print_rules(temp_protocol, set_of_rules,
                     "Generated and normed rules :", '>',
                     rule_history);
         print_rules(temp_statistic, set_of_rules,
                     "Generated and normed rules :", '>',
                     rule_history);
         print_rules(stdout, set_of_rules,
                     "Generated and normed rules :", '>',
                     rule_history);
      }
   }

   if (!rules_changed && postponing_set == NULL)
   {
      if (ord_type == 3 || ord_type == 4)
         completed_system[ord_type - 1] = set_of_rules;
      else if (completed_system[ord_type - 1] == NULL)
         completed_system[ord_type - 1] = set_of_rules;
   }
   goto _L98;

   /*+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/


_L99:   /* Sprungziel fuer Schleifenabbruch */
   /*  CONCAT(set_of_rules,new_rules,split);*/
   go_99 = false;
   if (protocol_all && !status_changed)
   {
      print_rules(temp_statistic, set_of_rules, "Set of rules :", '>',
                  rule_history);
      print_rules(stdout, set_of_rules, "Set of rules :", '>',
                  rule_history);
      print_rules(temp_protocol, set_of_rules, "Set of rules :", '>',
                  rule_history);
   }

_L98:
   all_time = clock_x() - all_time;
   generated_system = set_of_rules;
   all_rules_generated = all_rules;

   undo_list = NULL;

   if (postponing_set != NULL)
   {
      print_rules(stdout, postponing_set, "Postponing Set :", '>',
                  false);
      postponing_set = NULL;
   }

   if (!status_changed)
   {
      print_statistic(kbs_statistic);
   }


}







run_kb()
{  /**RUN_KB**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : VARY_RED_STRAT,           **/
   /**                                         VARY_NORM_STRAT           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**                                                                   **/
   /**     -glob. : set_of_rules   |  Regelmenge                         **/
   /**              strategie      |  Vervollstaendigungsstrategie       **/
   /**              last_strategie |  zuletzt durchgefuehrte Vervoll-    **/
   /**                                staendigungsstrategie              **/
   /**              made_kbs,                                            **/
   /**              made_kbm       |  Indikator fuer Durchfuehrung der   **/
   /**                                Vervollstaendigungsstrategie 'KBS' **/
   /**                                bzw. 'KBM' waehrend dem aktuellen  **/
   /**                                Lauf von COSY                      **/
   /**              status_changed |  Indikator fuer Veraenderung des    **/
   /**                                Zustandsvektors waehrend eines     **/
   /**                                Vervollstaendigungslaufs           **/
   /**              extended       |  Indikator fuer Erweiterung der     **/
   /**                                Regelmenge                         **/
   /**              delete         |  Indikator fuer Nicht_Aufnahme einer**/
   /**                                Statistik in die Gesamtstatistik   **/
   /**              STRATEGIE_KB                                         **/
   /**              STRATEGIE_MOD                                        **/
   /**              SUM_UP                                               **/
   /**              PRINT_SET_NIL  |  from module INOUT                  **/
   /**              PRINT_DELETED  |  from module INOUT                  **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : RUN_KB aktualisiert falls noetig die Gesamtstatistik**/
   /** -----------   und fuehrt in Abhaengigkeit von der Vervollstaen-   **/
   /** digungsstrategie 'strategie' 'STRATEGIE_KB' oder 'STRATEGIE_MOD'  **/
   /** durch.                                                            **/
   /**                                                                   **/
   /***********************************************************************/
   table save_syll_tab;
   regelmenge *save_all_rules;
   integer save_abs_rule_nr;
   int alpha1, alpha2;
   int omega;
   regelmenge *dummy;


   dummy = NULL;


   if (set_of_rules == NULL)
      print_set_nil();
   else
   {
      omega = sizeof( *syllable_table ) / sizeof( integer );
      for ( alpha1 = 0; alpha1 < omega; alpha1++ )
         for ( alpha2 = 0; alpha2 < omega; alpha2++ )
            save_syll_tab[alpha1][alpha2] = syllable_table[alpha1][alpha2];
      save_all_rules = copy_of_set(all_rules);
      save_abs_rule_nr = abs_rule_nr;

      if (strategie == 1)
      {
         if (!delete_x_x)
         {
            if (last_strat == 1)
               sum_up(&kbs_statistic);
            else
               sum_up(&kbm_statistic);
         }
         else if (made_kbs || made_kbm)
         {
            delete_x_x = false;
            /**PRINT_DELETED(protocol);
              PRINT_DELETED(statistic);**/
         }
         if (status_changed)
         {
            status_changed = false;
            strategie_kb(rules_remembered, reduce_strategy);
         }
         else
            strategie_kb(copy_of_set(set_of_rules), reduce_strategy);
         made_run = true;
         made_kbs = true;
         last_strat = 1;
      }
      else
      {
         if (!delete_x_x)
         {
            if (last_strat == 1)
               sum_up(&kbs_statistic);
            else
               sum_up(&kbm_statistic);
         }
         else if (made_kbs || made_kbm)
         {
            delete_x_x = false;
            /**PRINT_DELETED(protocol);
            PRINT_DELETED(statistic);**/
         }
         if (status_changed)
         {
            status_changed = false;
            if (pair_strategy == 1)
               strategie_mod(rules_remembered);
            else
               strategy_smallest_overlap(rules_remembered);
         }
         else if (pair_strategy == 1)
            strategie_mod(copy_of_set(set_of_rules));
         else
            strategy_smallest_overlap(copy_of_set(set_of_rules));
         made_run = true;
         made_kbm = true;
         last_strat = 2;
      }
      extended_x = false;
      ord_changed = false;

      omega = sizeof( *save_syll_tab ) / sizeof( integer );
      for ( alpha1 = 0; alpha1 < omega; alpha1++ )
         for ( alpha2 = 0; alpha2 < omega; alpha2++ )
            syllable_table[alpha1][alpha2] = save_syll_tab[alpha1][alpha2];

      all_rules = save_all_rules;
      concat(&all_rules, dummy, &all_rules_last);
          /*setzt all_rules_last auf letzte Regel von all_rules*/
      abs_rule_nr = save_abs_rule_nr;
   }
}



vary_criteria()
{  /**VARY_CRITERIA**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : VARY_RED_STRAT            **/
   /**                                         VARY_NORM_STRAT           **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. :                                                      **/
   /**                                                                   **/
   /**     -glob. : pair_criteria    |  Anzeige Elim.-Kriterium          **/
   /**              first            |  Indikator fuer den ersten von    **/
   /**                                  mehreren Vervollstaendigungs-    **/
   /**                                  laeufen                          **/
   /**              varied           |  Indikator fuer die Durchfuehrung **/
   /**                                  eines von mehreren Verv.-laeufen **/
   /**              exit             |  Indikator zum Abbruch eines      **/
   /**                                  Vervollstaendigungslaufes        **/
   /**              RUN_KB                                               **/
   /**                                                                   **/
   /** description : VARY_CRITERIA  ruft RUN_KB, falls 'pair_criteria'   **/
   /** -----------   = 7 ('al') nach und nach mit allen zur Verfuegung   **/
   /** stehenden Eliminationskriterien auf.                              **/
   /** Ist keine Variation der Kriterien noetig, wird die Vervoll-       **/
   /** staendigung mit dem aktuellen Kriterium durchgefuehrt.            **/
   /**                                                                   **/
   /***********************************************************************/
   if (pair_criteria == 7)
   {
      pair_criteria = 1;
      first = true;
      run_kb();
      varied = true;

      if (strategie == 2 || strategie == 1 && minimize_rules)
         pair_criteria = 4;   /*Kapur hat keinen Zweck, WI=KU*/
      else
         pair_criteria = 2;

      while (pair_criteria < 7 && !exit_x)
      {
         run_kb();
         pair_criteria++;
      }

      pair_criteria = 7;
   }
   else
      run_kb();

}  /**VARY_CRITERIA**/












vary_red_strat()
{  /**VARY_RED_STRAT**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : VARY_NORM_STRAT           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. :                                                      **/
   /**                                                                   **/
   /**     -glob. : reduce_strategy  |  Reduktionsstrategie              **/
   /**              first            |  Indikator fuer den ersten von    **/
   /**                                  mehreren Vervollstaendigungs-    **/
   /**                                  laeufen                          **/
   /**              varied           |  Indikator fuer die Durchfuehrung **/
   /**                                  eines von mehreren Verv.-laeufen **/
   /**              exit             |  Indikator zum Abbruch eines      **/
   /**                                  Vervollstaendigungslaufes        **/
   /**              VARY_CRITERIA                                        **/
   /**                                                                   **/
   /** description : VARY_RED_STRAT ruft VARY_CRITERIA, falls            **/
   /** -----------   'reduce_strategy'= 8 ('al') nach und nach mit allen **/
   /**  zur Verfuegung stehenden Reduktionsstrategien auf.               **/
   /** Ist keine Variation der Reduktionsstrategie noetig, wird          **/
   /** VARY_CRITERIA mit der aktuellen Reduktionsstrategie aufgerufen.   **/
   /**                                                                   **/
   /***********************************************************************/
   if (reduce_strategy == 8)
   {
      reduce_strategy = 1;
      first = true;
      vary_criteria();
      varied = true;
      reduce_strategy = 2;

      while (reduce_strategy < 8 && !exit_x)
      {
         if (reduce_strategy != 4)
            vary_criteria();
         reduce_strategy++;
      }

      reduce_strategy = 8;
   }
   else
      vary_criteria();

}  /**VARY_RED_STRAT**/



vary_norm_strat()
{   /**VARY_NORM_STRAT**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : VARY_STRAT                **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. :                                                      **/
   /**                                                                   **/
   /**     -glob. : norm_strategy   |  Normalformstrategie               **/
   /**              choose_norms    |  Indikator fuer Wahl der Normal-   **/
   /**                                 formen durch den Benutzer         **/
   /**              choose_priority |  Indikator fuer die Bevorzugung    **/
   /**                                 von, bzgl. der Wohlordung, kleinen**/
   /**                                 bzw. grossen Normalformen         **/
   /**              take_rules      |  Indikator fuer die Erzeugung von  **/
   /**                                 moeglichst vielen, einer oder     **/
   /**                                 keiner Regel(n)                   **/
   /**              first           |  Indikator fuer den ersten von     **/
   /**                                 mehreren Vervollstaendigungs-     **/
   /**                                 laeufen                           **/
   /**              varied          |  Indikator fuer die Durchfuehrung  **/
   /**                                 eines von mehreren Verv.-laeufen  **/
   /**              exit            |  Indikator zum Abbruch eines       **/
   /**                                 Vervollstaendigungslaufes         **/
   /**              RUN_KB                                               **/
   /**              VARY_RED_STRAT                                       **/
   /**                                                                   **/
   /** description : VARY_NORM_STRAT spielt, falls 'norm_strategie' = 4  **/
   /** -----------   ('al'), alle zur Verfuegung stehenden Normalform-   **/
   /** strategien durch und ruft damit jeweils 'RUN_KB' oder 'VARY_RED_  **/
   /** STRAT' zur Vervollstaendigung auf.                                **/
   /** Falls keine Variation der Normalformstrategie noetig ist, erfolgt **/
   /** die Vervollstaendigung mit der aktuellen Normalformstrategie und  **/
   /** eventueller Variation der Reduktionsstrategie.                    **/
   /**                                                                   **/
   /***********************************************************************/
   boolean save_cn;
   char save_tr;
   integer save_cp;
   integer save_rs;


   /*RUN_KB durch VARY_CRITERIA ersetzt 6.9.88*/

   if (norm_strategy == 4)
   {

      save_cn = choose_norms;
      save_tr = take_rules;
      save_cp = choose_priority;
      save_rs = reduce_strategy;
      choose_norms = false;
      take_rules = 2;
      choose_priority = 1;
      norm_strategy = 1;
      first = true;

      if (reduce_strategy == 8)
         reduce_strategy = 1;

      vary_criteria();
      varied = true;
      if (!exit_x)
      {
         choose_priority = 2;
         vary_criteria();
         /*         if not exit then
                     begin
                     choose_priority := 1;
                     norm_strategy   := 2;
                     VARY_CRITERIA;
                     if not exit then
                        begin
                        choose_priority := 2;
                        VARY_CRITERIA;
         */
         if (!exit_x)
         {
            take_rules = 3;
            choose_priority = 1;
            norm_strategy = 1;
            vary_criteria();
            if (!exit_x)
            {
               choose_priority = 2;
               vary_criteria();
               /*                    if not exit then
                                      begin
                                      choose_priority := 1;
                                      norm_strategy   := 2;
                                      VARY_CRITERIA;
                                      if not exit then
                                         begin
                                         choose_priority := 2;
                                         VARY_CRITERIA;
                */
               if (!exit_x)
               {
                  take_rules = 1;
                  norm_strategy = 1;
                  vary_criteria();

                  if (!exit_x)
                  {
                     norm_strategy = 3;
                     reduce_strategy = save_rs;
                     vary_red_strat();
                  }
               }
            }
            /*                        end;
                                 end;
                              end;
                           end;
             */
         }
      }

      norm_strategy = 4;
      choose_norms = save_cn;
      take_rules = save_tr;
      choose_priority = save_cp;
   }
   else if (norm_strategy == 3)
      vary_red_strat();
   else if (reduce_strategy == 8)
   {
      reduce_strategy = 1;
      vary_criteria();
      reduce_strategy = 8;
   }
   else
      vary_criteria();

}  /**VAR_NORM_STRAT**/








vary_strat(opened)
   boolean opened;
{  /**VARY_STRAT**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : main program              **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**                                                                   **/
   /**     -glob. : strategie      |  Vervollstaendigungsstrategie       **/
   /**              minimize_rules |  Indikator fuer 'Minimierung' der   **/
   /**                                Regelmenge                         **/
   /**              first          |  Indikator fuer den ersten von      **/
   /**                                mehreren Vervollstaendigungs-      **/
   /**                                laeufen                            **/
   /**              exit           |  Indikator zum Abbruch eines        **/
   /**                                Vervollstaendigungslaufes          **/
   /**                                                                   **/
   /** description : VARY_STRAT ruft VARY_NORM_STRAT mit der aktuellen   **/
   /** -----------   bzw. allen zur Verfuegung stehenden Vervollstaen-   **/
   /** digungsstrategien auf.                                            **/
   /**                                                                   **/
   /***********************************************************************/
   boolean save_mr;
   char str1[256];
   char *chardummy;

   chardummy = NULL;
   if (!delete_x_x && !opened)
   {
      if (temp_protocol != NULL)
      {
         sprintf(str1, "%.63s", temp_protocol_file);
         temp_protocol = freopen(str1, "r+", temp_protocol);
      }
      else
      {
         sprintf(str1, "%.63s", temp_protocol_file);
         temp_protocol = fopen(str1, "r+");
      }
      if (temp_protocol == NULL)
      {
         sprintf(str1, "%.63s", temp_protocol_file);
         temp_protocol = fopen(str1, "w+");
      }
      if (temp_protocol == NULL)
         errstatus = _EscIO(FileNotFound);
      temp_prot_open = true;
      if (temp_statistic != NULL)
      {
         sprintf(str1, "%.63s", temp_statistic_file);
         temp_statistic = freopen(str1, "r+", temp_statistic);
      }
      else
      {
         sprintf(str1, "%.63s", temp_statistic_file);
         temp_statistic = fopen(str1, "r+");
      }
      if (temp_statistic == NULL)
      {
         sprintf(str1, "%.63s", temp_statistic_file);
         temp_statistic = fopen(str1, "w+");
      }
      if (temp_statistic == NULL)
         errstatus = _EscIO(FileNotFound);
      temp_stat_open = true;
      copy_file(protocol, temp_protocol);
      copy_file(statistic, temp_statistic);
      if (temp_protocol != NULL)
         fclose(temp_protocol);
      temp_protocol = NULL;
      temp_prot_open = false;
      if (temp_statistic != NULL)
         fclose(temp_statistic);
      temp_statistic = NULL;
      temp_stat_open = false;

      new_temp_prot_name(temp_protocol_file);
      new_temp_stat_name(temp_statistic_file);

      if (temp_protocol != NULL)
      {
         sprintf(str1, "%.63s", temp_protocol_file);
         temp_protocol = freopen(str1, "r+", temp_protocol);
      }
      else
      {
         sprintf(str1, "%.63s", temp_protocol_file);
         temp_protocol = fopen(str1, "r+");
      }
      if (temp_protocol == NULL)
      {
         sprintf(str1, "%.63s", temp_protocol_file);
         temp_protocol = fopen(str1, "w+");
      }
      if (temp_protocol == NULL)
         errstatus = _EscIO(FileNotFound);
      temp_prot_open = true;
      if (temp_statistic != NULL)
      {
         sprintf(str1, "%.63s", temp_statistic_file);
         temp_statistic = freopen(str1, "r+", temp_statistic);
      }
      else
      {
         sprintf(str1, "%.63s", temp_statistic_file);
         temp_statistic = fopen(str1, "r+");
      }
      if (temp_statistic == NULL)
      {
         sprintf(str1, "%.63s", temp_statistic_file);
         temp_statistic = fopen(str1, "w+");
      }
      if (temp_statistic == NULL)
         errstatus = _EscIO(FileNotFound);
      temp_stat_open = true;
   }

   if (temp_protocol != NULL)
      rewind(temp_protocol);
   else
      temp_protocol = fopen(tmpnam(chardummy), "w+");
   if (temp_protocol == NULL)
      errstatus = _EscIO(FileNotFound);
   if (temp_statistic != NULL)
      rewind(temp_statistic);
   else
      temp_statistic = fopen(tmpnam(chardummy), "w+");
   if (temp_statistic == NULL)
      errstatus = _EscIO(FileNotFound);

   if (strategie == 3)
   {
      save_mr = minimize_rules;
      strategie = 1;
      minimize_rules = false;
      first = true;
      vary_norm_strat();

      if (!exit_x)
      {
         minimize_rules = true;
         varied = true;
         vary_norm_strat();
         if (!exit_x)
         {
            strategie = 2;
            vary_norm_strat();
         }
      }

      strategie = 3;
      minimize_rules = save_mr;
   }
   else
      vary_norm_strat();



}  /**VARY_STRAT**/



hauptprogramm()
{
   char str1[256];

   /*############# Initialisierungen #############*/

   init_strategies();

   init_files();

   init_tot_statistic(&kbs_statistic);
   init_tot_statistic(&kbm_statistic);

   set_of_rules = NULL;
   overlaps = NULL;
   garbage = NULL;

   *completed_system = NULL;
   completed_system[1] = NULL;
   completed_system[2] = NULL;
   completed_system[3] = NULL;

   generated_system = NULL;
   rules_to_reduce = NULL;
   reduced_rules = NULL;
   rules_new = NULL;

   add_rules = NULL;
   all_rules = NULL;
   all_rules_last = NULL;
   all_rules_generated = NULL;
   abs_rule_nr = 0;
   abs_rule_nr_interr = 0;

   delete_x_x = false;
   made_test = false;
   made_kbs = false;
   made_kbm = false;
   made_run = false;
   plus_steps = 0;
   plus_overlap = 0;
   all_norms = false;
   ord_changed = false;
   insert_x_x = false;
   extended_x = false;
   varied = false;
   status_changed = false;
   ro_defined = false;
   weights_defined = false;
   illegal_letters = false;
   prec_total = true;
   header();



   /*#############################################*/


   ready = false;
   exit_x = false;
   terminal = true;
   interrupted = false;
   last_crit = 1;
   hilfszeiger = NULL;


   while (!exit_x && !ready)
   {
      get_command(&ready, &exit_x, &terminal, &interrupted,
                  &set_of_rules, &overlaps, akt_alphabet, alphabet,
                  function_g, syllable_table, &undo, &hilfszeiger,
                  &hilfszeiger, &hilfszeiger);


      if (go_99)
         go_99 = false;
      else if (ready)
      {
         abs_rule_nr_interr = abs_rule_nr;
         if (set_of_rules != NULL)
         {
            if (!weights_defined && (ord_type == 3 || ord_type == 5))
            {
               print_weights_not_def();
               ready = false;
            }
            else if (!ro_defined && ord_type == 5)
            {
               print_ro_not_def();
               ready = false;
            }
            else if (illegal_letters)
            {
               print_illegal_letters();
               ready = false;
            }
            else if (!prec_total)
            {
               print_precedence_not_total();
               ready = false;
            }
            else
            {
               varied = false;
               rules_changed = false;
               once_changed = false;
               vary_strat(false);
               if (protocol_all && !status_changed)
               {
                  print_end(stdout);
                  print_end(temp_protocol);
                  print_end(temp_statistic);
               }
               ready = false;
               exit_x = false;
               interrupted = false;
               last_crit = 1;
               varied = false;
               if (!status_changed)
               {
                  if (temp_protocol != NULL)
                     fclose(temp_protocol);
                  temp_protocol = NULL;
                  temp_prot_open = false;
                  if (temp_statistic != NULL)
                     fclose(temp_statistic);
                  temp_statistic = NULL;
                  temp_stat_open = false;
               }
               else
               {
                  once_changed = true;
                  while (status_changed && !go_99)
                  {
                     print_status_changed(temp_protocol);
                     print_status_changed(temp_statistic);
                     varied = true;
                     first = false;
                     make_rules(&set_of_rules, ord_type,
                                &number_rules, 0);
                     if (!go_99)
                     {
                        vary_strat(true);
                        ready = false;
                        exit_x = false;
                        interrupted = false;
                        last_crit = 1;
                     }
                  }
                  if (!go_99)
                  {
                     if (protocol_all)
                     {
                        print_end(stdout);
                        print_end(temp_protocol);
                        print_end(temp_statistic);
                     }
                     if (temp_protocol != NULL)
                        fclose(temp_protocol);
                     temp_protocol = NULL;
                     temp_prot_open = false;
                     if (temp_statistic != NULL)
                        fclose(temp_statistic);
                     temp_statistic = NULL;
                     temp_stat_open = false;
                  }
               }
            }
         }
         else
         {
            print_set_nil();
            ready = false;
         }
      }
   }




   if (!delete_x_x)
   {
      if (last_strat == 1)
         sum_up(&kbs_statistic);
      else
         sum_up(&kbm_statistic);
      if (temp_protocol != NULL)
      {
         sprintf(str1, "%.63s", temp_protocol_file);
         temp_protocol = freopen(str1, "r+", temp_protocol);
      }
      else
      {
         sprintf(str1, "%.63s", temp_protocol_file);
         temp_protocol = fopen(str1, "r+");
      }
      if (temp_protocol == NULL)
      {
         sprintf(str1, "%.63s", temp_protocol_file);
         temp_protocol = fopen(str1, "w+");
      }
      if (temp_protocol == NULL)
         errstatus = _EscIO(FileNotFound);
      temp_prot_open = true;
      if (temp_statistic != NULL)
      {
         sprintf(str1, "%.63s", temp_statistic_file);
         temp_statistic = freopen(str1, "r+", temp_statistic);
      }
      else
      {
         sprintf(str1, "%.63s", temp_statistic_file);
         temp_statistic = fopen(str1, "r+");
      }
      if (temp_statistic == NULL)
      {
         sprintf(str1, "%.63s", temp_statistic_file);
         temp_statistic = fopen(str1, "w+");
      }
      if (temp_statistic == NULL)
         errstatus = _EscIO(FileNotFound);
      temp_stat_open = true;
      copy_file(protocol, temp_protocol);
      copy_file(statistic, temp_statistic);
   }
   else if (made_kbs || made_kbm)
   {
      delete_x_x = false;
      /**PRINT_DELETED(protocol);
      PRINT_DELETED(statistic);**/
   }

   if (made_kbs)
   {
      summary(statistic, kbs_statistic, 'S');
      summary(stdout, kbs_statistic, 'S');
      if (made_test)
      {
         rtest_lis(stdout, kbs_statistic, 'S');
         rtest_lis(protocol, kbs_statistic, 'S');
         rtest_lis(statistic, kbs_statistic, 'S');
      }
   }

   if (made_kbm)
   {
      summary(statistic, kbm_statistic, 'M');
      summary(stdout, kbm_statistic, 'M');
      if (made_test)
      {
         rtest_lis(stdout, kbm_statistic, 'M');
         rtest_lis(protocol, kbm_statistic, 'M');
         rtest_lis(statistic, kbm_statistic, 'M');
      }
   }


   good_bye();

   scan_system_cmd( "dummy", 16);
   scan_system_cmd( "dummy", 17);

   if (temp_protocol != NULL)
      fclose(temp_protocol);
   temp_protocol = NULL;
   temp_prot_open = false;
   if (temp_statistic != NULL)
      fclose(temp_statistic);
   temp_statistic = NULL;
   temp_stat_open = false;

}  /*Hauptprogramm*/




/* End. */
