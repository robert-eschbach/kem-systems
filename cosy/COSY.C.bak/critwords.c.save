/* Output from p2c, the Pascal-to-C translator */
/* From input file "critwords.pas" */


/*
[INHERIT ('DEKL.PEN','ORDERINGS.PEN','OVERLAP.PEN','INOUT.PEN'),ENVIRONMENT ('CRITWORDS.PEN')]
*/


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"
#include "orderings.inc"
#include "overlap.inc"
#include "inout.inc"
#include "zkette.inc"



take_new_packet(packet, garbage)
   list_of_crit_words **packet;
   list_of_crit_words **garbage;
{  /**TAKE_NEW_PACKET**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : INSERT_CRIT_WORD          **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : packet         |  neu erzeugtes Listenelement        **/
   /**              garbage        |  Liste von zuvor explizit frei-     **/
   /**                                gesetzten Elementen                **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : TAKE_NEW_PACKET erzeugt ein neues Element 'packet': **/
   /** -----------   Falls die 'garbage'-Liste nicht leer ist, wird ihr  **/
   /** erstes Element als 'packet' verwendet. Ansonsten erfolgt die Er-  **/
   /** zeugung von packet mittels 'new'.                                 **/
   /**                                                                   **/
   /***********************************************************************/
   list_of_crit_words *with;

   if (*garbage != NULL)
   {
      *packet = *garbage;
      *garbage = (*garbage)->succ;
   }
   else
      *packet = (list_of_crit_words *)malloc(sizeof(list_of_crit_words));
   with = *packet;


   with->next_left.pt = NULL;
   with->last_left.pt = NULL;
   with->next_right.pt = NULL;
   with->last_right.pt = NULL;
   with->rule_left = NULL;
   with->rule_right = NULL;
   with->pred = NULL;
   with->succ = NULL;
}  /**TAKE_NEW_PACKET**/


/* Local variables for insert_crit_word: */
struct LOC_insert_crit_word {
   three ord_type;
   g_type function_g;
   integer (*syllabl_table)[L_CHAR - F_CHAR + 1];
   regelmenge *set_of_rules;
} ;



/**/
adapt_left_rule(rule, packet, LINK)
   regelmenge **rule;
   list_of_crit_words **packet;
   struct LOC_insert_crit_word *LINK;
{  /**ADAPT_LEFT_RULE**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : INSERT_CRIT_WORD          #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : packet         |  neu erzeugtes Listenelement        #*/
   /*#              rule           |  Regel, die 'packet' mit bedingt hat#*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : ADAPT_LEFT_RULE fuegt das Element 'packet' in die   #*/
   /*# -----------   Liste der durch 'rule' bedingten kritischen Worte   #*/
   /*# an den Anfang ein. Dabei wird beachtet, dass 'rule' fuer den      #*/
   /*# fuer den 'linken Teil' der Eintraege von 'packet' verantwortlich  #*/
   /*# war.                                                              #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   if ((*rule)->crit_words.mark == '*')
   {
      (*packet)->next_left.mark = '*';
      (*packet)->last_left.mark = 'e';
      (*rule)->crit_words.pt = *packet;
   }
   else
   {
      (*packet)->next_left.mark = (*rule)->crit_words.mark;
      (*packet)->next_left.pt = (*rule)->crit_words.pt;
      (*packet)->last_left.mark = 'e';
      if ((*rule)->crit_words.mark == 'l')
      {
         (*rule)->crit_words.pt->last_left.mark = 'l';
         (*rule)->crit_words.pt->last_left.pt = *packet;
         (*rule)->crit_words.pt = *packet;
      }
      else
      {
         (*rule)->crit_words.pt->last_right.mark = 'l';
         (*rule)->crit_words.pt->last_right.pt = *packet;
         (*rule)->crit_words.pt = *packet;
      }
   }

   (*rule)->crit_words.mark = 'l';
   (*packet)->rule_left = *rule;

}  /**ADAPT_LEFT_RULE**/


/**/
adapt_right_rule(rule, packet, LINK)
   regelmenge **rule;
   list_of_crit_words **packet;
   struct LOC_insert_crit_word *LINK;
{  /**ADAPT_RIGHT_RULE**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : INSERT_CRIT_WORD          #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : packet         |  neu erzeugtes Listenelement        #*/
   /*#              rule           |  Regel, die 'packet' mit bedingt hat#*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : ADAPT_RIGHT_RULE fuegt das Element 'packet' in die  #*/
   /*# -----------   Liste der durch 'rule' bedingten kritischen Worte   #*/
   /*# an den Anfang ein. Dabei wird beachtet, dass 'rule' fuer den      #*/
   /*# 'rechten Teil' der Eintraege von 'packet' verantwortlich war.     #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   if ((*rule)->crit_words.mark == '*')
   {
      (*packet)->next_right.mark = '*';
      (*packet)->last_right.mark = 'e';
      (*rule)->crit_words.pt = *packet;
   }
   else
   {
      (*packet)->next_right.mark = (*rule)->crit_words.mark;
      (*packet)->next_right.pt = (*rule)->crit_words.pt;
      (*packet)->last_right.mark = 'e';
      if ((*rule)->crit_words.mark == 'l')
      {
         (*rule)->crit_words.pt->last_left.mark = 'r';
         (*rule)->crit_words.pt->last_left.pt = *packet;
         (*rule)->crit_words.pt = *packet;
      }
      else
      {
         (*rule)->crit_words.pt->last_right.mark = 'r';
         (*rule)->crit_words.pt->last_right.pt = *packet;
         (*rule)->crit_words.pt = *packet;
      }
   }

   (*rule)->crit_words.mark = 'r';
   (*packet)->rule_right = *rule;

}  /**ADAPT_RIGHT_RULE**/


/**/
search_right_place(crit_words, packet, LINK)
   list_of_crit_words **crit_words;
   list_of_crit_words *packet;
   struct LOC_insert_crit_word *LINK;
{  /**SEARCH_RIGHT_PLACE**/
   list_of_crit_words *ptr1;

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : INSERT_CRIT_WORD          #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : packet         |  neu erzeugtes Listenelement        #*/
   /*#              crit_words     |  Liste der kritischen Worte         #*/
   /*#                                                                   #*/
   /*#     -glob. : ord_type       |  Ordnungstyp                        #*/
   /*#              function_g     |  Gewichtsfunktion                   #*/
   /*#                                                                   #*/
   /*#              SMALLER        from module SERVICE                   #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : SEARCH_RIGHT_PLACE sortiert das Element 'packet' in #*/
   /*# -----------   die Liste der kritischen Worte 'critwords' ein.     #*/
   /*# 'critwords' ist bezueglich der Komponenten 'crit_word' und der    #*/
   /*# Ordnung vom Typ 'ord_type' aufsteigend sortiert.                  #*/
   /*#                                                                   #*/
   /*#####################################################################*/



   no_ip_handling = true;

   if (*crit_words == NULL)
      *crit_words = packet;
   else
   {
      ptr1 = *crit_words;
      while ((smaller(LINK->ord_type, ptr1->crit_word,
                      packet->crit_word, LINK->function_g,
                      LINK->syllabl_table, LINK->set_of_rules) == 1
              || smaller(LINK->ord_type, ptr1->crit_word,
                         packet->crit_word, LINK->function_g,
                         LINK->syllabl_table,
                         LINK->set_of_rules) == -1)
             && ptr1->succ != NULL)
         ptr1 = ptr1->succ;
      if (smaller(LINK->ord_type, ptr1->crit_word, packet->crit_word,
                  LINK->function_g, LINK->syllabl_table,
                  LINK->set_of_rules) != 1
          && smaller(LINK->ord_type, ptr1->crit_word,
                     packet->crit_word, LINK->function_g,
                     LINK->syllabl_table, LINK->set_of_rules) != -1)
      {
         if (ptr1 == *crit_words)
         {
            (*crit_words)->pred = packet;
            packet->succ = *crit_words;
            *crit_words = packet;
         }
         else
         {
            ptr1->pred->succ = packet;
            packet->pred = ptr1->pred;
            packet->succ = ptr1;
            ptr1->pred = packet;
         }
      }
      else
      {
         ptr1->succ = packet;
         packet->pred = ptr1;
      }
   }

   no_ip_handling = false;

}  /**SEARCH_RIGHT_PLACE**/


/**/
insert_crit_word(crit_words, left_rule, right_rule, garbage, cword,
                 cpair1, cpair2, ord_type_, function_g_,
                 syllabl_table_, set_of_rules_)
   list_of_crit_words **crit_words;
   regelmenge **left_rule;
   regelmenge **right_rule;
   list_of_crit_words **garbage;
   wort cword;
   wort cpair1;
   wort cpair2;
   three ord_type_;
   g_type function_g_;
   table syllabl_table_;
   regelmenge *set_of_rules_;
{  /**INSERT_CRIT_WORD**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : GENERATE_ALL_OVERLAP      **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :  crit_words    |  Liste der kritischen Worte         **/
   /**               left_rule,                                          **/
   /**               right_rule    |  Regeln, die das kritische Wort     **/
   /**                                'cword' erzeugten                  **/
   /**               garbage       |  Liste von zuvor explizit frei-     **/
   /**                                gesetzten Elementen                **/
   /**                                                                   **/
   /**      -val. :  cword         |  kritisches Wort                    **/
   /**               cpair1,                                             **/
   /**               cpair2        |  zugehoeriges kritisches Paar       **/
   /**               ord_type      |  Ordnungstyp                        **/
   /**               function_g    |  Gewichtsfunktion                   **/
   /**                                                                   **/
   /**     -glob. :  TAKE_NEW_PACKET                                     **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : INSERT_CRIT_WORD baut aus den Informationen 'cword',**/
   /** -----------   'cpair1','cpair2','left_rule' und 'right_rule' ein  **/
   /** neues Listenelement auf und fuegt dieses in die Liste aller       **/
   /** kritischen Worte 'crit_words' ein.                                **/
   /**                                                                   **/
   /***********************************************************************/
   struct LOC_insert_crit_word V;
   list_of_crit_words *packet;
   int alpha, omega;


   /**/
   V.ord_type = ord_type_;
   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      V.function_g[alpha] = function_g_[alpha];

   V.syllabl_table = syllabl_table_;
   V.set_of_rules = set_of_rules_;
   printf("enter insert\n");
   take_new_packet(&packet, garbage);

   packet->crit_word = cword;
   packet->crit_pair1 = cpair1;
   packet->crit_pair2 = cpair2;
   printf("enter adapt_left\n");
   if (*left_rule != *right_rule)
   {
      adapt_left_rule(left_rule, &packet, &V);
      fprintf(temp_protocol, "left:%.*s:%c\n",
              (*left_rule)->r.links.length, (*left_rule)->r.links.str,
              (*left_rule)->crit_words.mark);
   }
   else
   {
      packet->last_left.mark = 'e';
      packet->next_left.mark = '*';
      packet->rule_left = *left_rule;
   }
   printf("enter adapt right\n");
   adapt_right_rule(right_rule, &packet, &V);
   printf("leave adapt_right\n");
   fprintf(temp_protocol, "next_left: %c\n", packet->next_left.mark);
   fprintf(temp_protocol, "next_right: %c\n", packet->next_right.mark);

   fprintf(temp_protocol, "right:%.*s:%c\n",
           (*right_rule)->r.links.length, (*right_rule)->r.links.str,
           (*right_rule)->crit_words.mark);
   printf("enter search\n");
   search_right_place(crit_words, packet, &V);

   fprintf(temp_protocol, "next_left: %c\n", packet->next_left.mark);
   fprintf(temp_protocol, "next_right: %c\n", packet->next_right.mark);

}  /**INSERT_CRIT_WORD**/


/**/
delete_left_part(crit_words, rule)
   list_of_crit_words **crit_words;
   regelmenge **rule;
{  /**DELETE_LEFT_PART**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : DELETE_CRIT_WORD          #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : crit_words     |  Liste der kritischen Worte         #*/
   /*#              rule           |  Regel, die das zu 'loeschende'     #*/
   /*#                                Element bestimmt                   #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : DELETE_LEFT_PART fuegt das erste Element der Liste  #*/
   /*# -----------   aller durch 'rule' bedingten kritischen Worte aus   #*/
   /*# dieser Liste aus. Dabei wird beachtet, dass 'rule' fuer den       #*/
   /*# 'linken Teil' der Eintraege dieses Elements verantwortlich war.   #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   switch ((*rule)->crit_words.pt->last_right.mark)
   {

    case 'e':
      (*rule)->crit_words.pt->rule_right->crit_words.mark =
        (*rule)->crit_words.pt->next_right.mark;
      (*rule)->crit_words.pt->rule_right->crit_words.pt =
        (*rule)->crit_words.pt->next_right.pt;
      break;

    case 'l':
      (*rule)->crit_words.pt->last_right.pt->next_left.mark =
        (*rule)->crit_words.pt->next_right.mark;
      (*rule)->crit_words.pt->last_right.pt->next_left.pt =
        (*rule)->crit_words.pt->next_right.pt;
      break;

    case 'r':
      (*rule)->crit_words.pt->last_right.pt->next_right.mark =
        (*rule)->crit_words.pt->next_right.mark;
      (*rule)->crit_words.pt->last_right.pt->next_right.pt =
        (*rule)->crit_words.pt->next_right.pt;
      break;

   }


   switch ((*rule)->crit_words.pt->next_right.mark)
   {

    case 'l':
      (*rule)->crit_words.pt->next_right.pt->last_left.mark =
        (*rule)->crit_words.pt->last_right.mark;
      (*rule)->crit_words.pt->next_right.pt->last_left.pt =
        (*rule)->crit_words.pt->last_right.pt;
      break;

    case 'r':
      (*rule)->crit_words.pt->next_right.pt->last_right.mark =
        (*rule)->crit_words.pt->last_right.mark;
      (*rule)->crit_words.pt->next_right.pt->last_right.pt =
        (*rule)->crit_words.pt->last_right.pt;
      break;

   }

   (*rule)->crit_words.mark = (*rule)->crit_words.pt->next_left.mark;
   (*rule)->crit_words.pt = (*rule)->crit_words.pt->next_left.pt;

}  /**DELETE_LEFT_PART**/


/**/
delete_right_part(crit_words, rule)
   list_of_crit_words **crit_words;
   regelmenge **rule;
{  /**DELETE_RIGHT_PART**/

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level : 1                   called_by : DELETE_CRIT_WORD          #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : crit_words     |  Liste der kritischen Worte         #*/
   /*#              rule           |  Regel, die das zu 'loeschende'     #*/
   /*#                                Element bestimmt                   #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : DELETE_RIGHT_PART fuegt das erste Element der Liste #*/
   /*# -----------   aller durch 'rule' bedingten kritischen Worte aus   #*/
   /*# dieser Liste aus. Dabei wird beachtet, dass 'rule' fuer den       #*/
   /*# 'rechten Teil' der Eintraege dieses Elements verantwortlich war.  #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   switch ((*rule)->crit_words.pt->last_left.mark)
   {

    case 'e':
      if (*rule != (*rule)->crit_words.pt->rule_left)
      {
         (*rule)->crit_words.pt->rule_left->crit_words.mark =
           (*rule)->crit_words.pt->next_left.mark;
         (*rule)->crit_words.pt->rule_left->crit_words.pt =
           (*rule)->crit_words.pt->next_left.pt;
      }
      break;

    case 'l':
      (*rule)->crit_words.pt->last_left.pt->next_left.mark =
        (*rule)->crit_words.pt->next_left.mark;
      (*rule)->crit_words.pt->last_left.pt->next_left.pt =
        (*rule)->crit_words.pt->next_left.pt;
      break;

    case 'r':
      (*rule)->crit_words.pt->last_left.pt->next_right.mark =
        (*rule)->crit_words.pt->next_left.mark;
      (*rule)->crit_words.pt->last_left.pt->next_right.pt =
        (*rule)->crit_words.pt->next_left.pt;
      break;

   }


   switch ((*rule)->crit_words.pt->next_left.mark)
   {

    case 'l':
      (*rule)->crit_words.pt->next_left.pt->last_left.mark =
        (*rule)->crit_words.pt->last_left.mark;
      (*rule)->crit_words.pt->next_left.pt->last_left.pt =
        (*rule)->crit_words.pt->last_left.pt;
      break;

    case 'r':
      (*rule)->crit_words.pt->next_left.pt->last_right.mark =
        (*rule)->crit_words.pt->last_left.mark;
      (*rule)->crit_words.pt->next_left.pt->last_right.pt =
        (*rule)->crit_words.pt->last_left.pt;
      break;

   }

   (*rule)->crit_words.mark = (*rule)->crit_words.pt->next_right.mark;
   (*rule)->crit_words.pt = (*rule)->crit_words.pt->next_right.pt;

}  /**DELETE_RIGHT_PART**/


/**/
delete_crit_word(crit_words, rule, garbage)
   list_of_crit_words **crit_words;
   regelmenge **rule;
   list_of_crit_words **garbage;
{  /**DELETE_CRIT_WORD**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called by : MINIMIZE_MOD from main    **/
   /**                                                      module       **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : crit_words     |  Liste der kritischen Worte         **/
   /**              rule           |  Regel; die durch diese Regel be-   **/
   /**                                dingten Eintraege sollen geloescht **/
   /**                                werden                             **/
   /**              garbage        |  Liste von zuvor explizit frei-     **/
   /**                                gesetzten Elementen                **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : DELETE_CRIT_WORD loescht alle von 'rule' bedingten  **/
   /** -----------   Eintraege aus der Liste 'crit_words'.               **/
   /**                                                                   **/
   /***********************************************************************/
   list_of_crit_words *ptr1;


   /**/

   while ((*rule)->crit_words.pt != NULL)
   {
      fprintf(temp_protocol, "hier\n");
      fprintf(temp_protocol, "regel: %.*s\n",
              (*rule)->r.links.length, (*rule)->r.links.str);
      if ((*rule)->crit_words.pt->pred != NULL)
      {
         (*rule)->crit_words.pt->pred->succ = (*rule)->crit_words.pt->succ;
         if ((*rule)->crit_words.pt->succ != NULL)
            (*rule)->crit_words.pt->succ->pred =
              (*rule)->crit_words.pt->pred;

         ptr1 = *garbage;
         *garbage = (*rule)->crit_words.pt;
         (*garbage)->succ = ptr1;

      }
      else
      {
         ptr1 = *garbage;
         *garbage = *crit_words;
         *crit_words = (*crit_words)->succ;
         (*crit_words)->pred = NULL;
         (*garbage)->succ = ptr1;
      }

      if ((*rule)->crit_words.mark == 'l')
         delete_left_part(crit_words, rule);
      else
         delete_right_part(crit_words, rule);

   }


   (*rule)->crit_words.mark = '*';

}  /**DELETE_CRIT_WORD**/



/**/
generate_all_overlap(set_of_rules, new_element, pairs, garbage, count,
                     equal, ord_type, function_g_, syllabl_table,
                     plus_overlap)
   regelmenge *set_of_rules;
   regelmenge *new_element;
   list_of_crit_words **pairs;
   list_of_crit_words **garbage;
   int *count;
   boolean equal;
   three ord_type;
   g_type function_g_;
   table syllabl_table;
   int *plus_overlap;
{  /**GENERATE_ALL_OVERLAP**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGY_SMALLEST_OVERLAP **/
   /**                                                  from main module **/
   /**                                                                   **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : pairs          |                                     **/
   /**              garbage        |  Liste der zuvor explizit frei-     **/
   /**                                gesetzten Elemente                 **/
   /**              count          |  **/
   /**              plus_overlap   |  **/
   /**                                                                   **/
   /**      -val. : set_of_rules   |  **/
   /**              new_element    |  **/
   /**              equal          |  **/
   /**              ord_type       |  Ordnungstyp                        **/
   /**              function_g     |  Gewichtsfunktion                   **/
   /**                                                                   **/
   /**              INSERT_CRIT_WORD                                     **/
   /**                                                                   **/
   /**              DS_N_REST,                                           **/
   /**              MOST_LEFT_POSITION,                                  **/
   /**              GENERATE_CRITICAL_PAIR_OVERLAP,                      **/
   /**              MATCH_CH                        from module OVERLAP  **/
   /**                                                                   **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   wort w1;
   wort w2;
   wort w3;
   integer lw1;
   integer lw3;
   regelmenge *pt1;
   regelmenge *pt2;
   regelmenge *new_pair;
   integer times;
   wort subwort;
   regelmenge *compare;
   list_of_crit_words *compare1;
   char direction;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];

   compare = set_of_rules;
   while (compare != NULL)
   {
      fprintf(temp_protocol, "regelmarkierung: %c\n",
              compare->crit_words.mark);
      compare = compare->next_x;
   }

   pt1 = set_of_rules;
   pt2 = new_element;

   while (pt1 != NULL)
   {
      while (pt2 != NULL)
      {

         times = 0;
         w1 = pt1->r.links;
         w2 = pt2->r.links;
         lw1 = w1.length;
         w3 = ds_n_rest(w1, most_left_position(w1, w2));


         while (w3.length > 0)
         {
            new_pair = NULL;
            w3 = match_ch(w3, *w2.str);
            lw3 = w3.length;

            printf("w3: %.*s\n", w3.length, w3.str);
            if (lw3 != 0)
            {
               subwort = substr1( w2, 1, lw3 );
               if ( memcmp( w3.str, subwort.str, sizeof(kurz_zkette) ) == 0)
               {
                  new_pair = generate_critical_pair_overlap(pt1, pt2,
                      lw1 - lw3 + 1, lw3);

                  if (new_pair != NULL)
                     insert_crit_word(pairs, &pt1, &pt2, garbage,
                       conc1(w1, ds_n_rest(w2, lw3 + 1)),
                       new_pair->r.links, new_pair->r.rechts,
                       ord_type, function_g, syllabl_table,
                       set_of_rules);

                  if (pair_listing)
                  {

                     print_all_pairs_sorted(temp_protocol, *pairs);
                     print_all_pairs_sorted(stdout, *pairs);

                     compare = set_of_rules;
                     while (compare != NULL)
                     {
                        fprintf(temp_protocol,
                                "regelmarkierung: %c\n",
                                compare->crit_words.mark);
                        compare = compare->next_x;
                     }


                     compare = set_of_rules;
                     while (compare != NULL)
                     {
                        fprintf(temp_protocol, "regel%.*s\n",
                                compare->r.links.length,
                                compare->r.links.str);
                        fprintf(temp_protocol, "marke%c\n",
                                compare->crit_words.mark);
                        if (compare->crit_words.mark != '*')
                           compare1 = compare->crit_words.pt;
                        direction = compare->crit_words.mark;
                        while (compare1 != NULL)
                        {
                           if (direction == 'l')
                           {
                              fprintf(temp_protocol, "inhalt%.*s\n",
                                      compare1->crit_word.length,
                                      compare1->crit_word.str);
                              fprintf(temp_protocol, "marke%c\n",
                                      compare1->next_left.mark);
                              direction = compare1->next_left.mark;
                              compare1 = compare1->next_left.pt;
                           }
                           else
                           {
                              fprintf(temp_protocol, "inhalt%.*s\n",
                                      compare1->crit_word.length,
                                      compare1->crit_word.str);
                              fprintf(temp_protocol, "marke%c\n",
                                      compare1->next_right.mark);
                              direction = compare1->next_right.mark;
                              compare1 = compare1->next_right.pt;
                           }
                        }

                        compare = compare->next_x;
                     }





                     compare = set_of_rules;
                     while (compare != NULL)
                     {
                        show_special_pairs(temp_protocol, *pairs,
                                           set_of_rules,
                                           compare->r.links,
                                           compare->r.rechts);
                        compare = compare->next_x;
                     }
                  }


               }

               w3 = substr1(w3, 2, lw3 - 1);

            }

         }  /* while w3.length... */

         if (pt1 != pt2)
         {
            w1 = pt2->r.links;
            w2 = pt1->r.links;
            lw1 = w1.length;
            w3 = ds_n_rest(w1, most_left_position(w1, w2));

            while (w3.length > 0)
            {
               new_pair = NULL;
               w3 = match_ch(w3, *w2.str);
               lw3 = w3.length;


               printf("w3: %.*s\n", w3.length, w3.str);

               printf("w1: %.*s\n", w1.length, w1.str);

               printf("w2: %.*s\n", w2.length, w2.str);

               if (lw3 != 0)
               {
                  subwort = substr1( w2, 1, lw3 );
                  if ( memcmp( w3.str, subwort.str, sizeof(kurz_zkette) ) == 0)
                  {
                     printf("enter generate\n");
                     new_pair = generate_critical_pair_overlap(pt2,
                         pt1, lw1 - lw3 + 1, lw3);
                     printf("leave generate\n");
                     if (new_pair != NULL)
                        insert_crit_word(pairs, &pt1, &pt2, garbage,
                          conc1(w1, ds_n_rest(w2, lw3 + 1)),
                          new_pair->r.links, new_pair->r.rechts,
                          ord_type, function_g, syllabl_table,
                          set_of_rules);
                     printf("leave insert\n");
                     if (pair_listing)
                     {

                        print_all_pairs_sorted(temp_protocol, *pairs);
                        print_all_pairs_sorted(stdout, *pairs);


                        compare = set_of_rules;
                        while (compare != NULL)
                        {
                           fprintf(temp_protocol,
                                   "regelmarkierung: %c\n",
                                   compare->crit_words.mark);
                           compare = compare->next_x;
                        }

                        compare = set_of_rules;
                        while (compare != NULL)
                        {
                           fprintf(temp_protocol, "regel%.*s\n",
                                   compare->r.links.length,
                                   compare->r.links.str);
                           fprintf(temp_protocol, "marke%c\n",
                                   compare->crit_words.mark);
                           if (compare->crit_words.mark != '*')
                              compare1 = compare->crit_words.pt;
                           direction = compare->crit_words.mark;
                           while (compare1 != NULL)
                           {
                              if (direction == 'l')
                              {
                                 fprintf(temp_protocol,
                                         "inhalt%.*s\n",
                                         compare1->crit_word.length,
                                         compare1->crit_word.str);
                                 fprintf(temp_protocol, "marke%c\n",
                                         compare1->next_left.mark);
                                 direction = compare1->next_left.mark;
                                 compare1 = compare1->next_left.pt;
                              }
                              else
                              {
                                 fprintf(temp_protocol,
                                         "inhalt%.*s\n",
                                         compare1->crit_word.length,
                                         compare1->crit_word.str);
                                 fprintf(temp_protocol, "marke%c\n",
                                         compare1->next_right.mark);
                                 direction = compare1->next_right.mark;
                                 compare1 = compare1->next_right.pt;
                              }
                           }

                           compare = compare->next_x;
                        }


                        compare = set_of_rules;
                        while (compare != NULL)
                        {
                           show_special_pairs(temp_protocol, *pairs,
                                              set_of_rules,
                                              compare->r.links,
                                              compare->r.rechts);
                           compare = compare->next_x;
                        }
                     }



                  }

                  w3 = substr1(w3, 2, lw3 - 1);

               }

            }  /* while w3.length... */
         }


         pt2 = pt2->next_x;
      }  /* while pt2 ... */

      if (pt1 == new_element)
         new_element = pt1->next_x;

      pt2 = new_element;
      pt1 = pt1->next_x;
   }  /* while pt1 ... */

}  /**GENERATE_ALL_OVERLAP**/




/* End. */
