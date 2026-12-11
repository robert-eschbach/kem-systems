/* Output from p2c, the Pascal-to-C translator */
/* From input file "service.pas" */


/*
[INHERIT ('DEKL.PEN','ORDERINGS.PEN'),ENVIRONMENT ('SERVICE.PEN')]
*/


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"
#include "orderings.inc"
#include "zkette.inc"


FILE *temp_protocol;   /*von inout.pas*/
boolean temp_prot_open;   /*von inout.pas*/
boolean protocol_steps;   /*von inout.pas*/
boolean no_ip_handling;   /*von inout.pas*/

regelmenge *all_rules;   /*von inout.pas*/
regelmenge *all_rules_last;   /*von inout.pas*/
integer abs_rule_nr;   /*von inout.pas*/






insert_last(first, last, le, ri, pc_po_marke, el1, el2, nummer,
            neue_nr)
   regelmenge **first;
   regelmenge **last;
   wort le;
   wort ri;
   boolean pc_po_marke;
   int el1;
   int el2;
   int nummer;
   boolean neue_nr;
{

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level :  1                  called_by : GET_RULES                 #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : first   | Listenkopf                                 #*/
   /*#              last    | letztes Listenelement                      #*/
   /*#              le,li   | rechte bzw. linke Regelseite               #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : INSERT_LAST erzeugt einen neuen Listenknoten,       #*/
   /*# -----------   belegt die Komponenten r.rechts mit 'ri' bzw.       #*/
   /*# r.links mit 'le' und fuegt den Knoten am Ende der Liste ein.      #*/
   /*# pc_po_mark wird entsprechend pc_po_marke gesetzt                  #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   regelmenge *new_rule;
   regelmenge *with;

   /*writeln('eltern: ',el1:4,el2:4);*/
   new_rule = (regelmenge *)malloc(sizeof(regelmenge));
   with = new_rule;
   with->r.links = le;
   with->r.rechts = ri;
   with->eltern.el1 = el1;
   with->eltern.el2 = el2;
   if (neue_nr)
   {
      abs_rule_nr++;
      with->nr = abs_rule_nr;
   }
   else
      with->nr = nummer;
   with->r.l_maxf = NULL;
   with->r.r_maxf = NULL;
   with->pc_po_mark = pc_po_marke;
   with->next_x = NULL;
   if (*first == NULL)
      *first = new_rule;
   else
      (*last)->next_x = new_rule;
   *last = new_rule;
   if (neue_nr)
   {
      if (all_rules == NULL)
      {
         all_rules = (regelmenge *)malloc(sizeof(regelmenge));
         *all_rules = *new_rule;
         all_rules_last = all_rules;
      }
      else
      {
         all_rules_last->next_x = (regelmenge *)malloc(sizeof(regelmenge));
         all_rules_last = all_rules_last->next_x;
         *all_rules_last = *new_rule;
      }
   }
}


insert_marked(first, last, le, ri, mark, pc_po_marke, el1, el2,
              nummer, neue_nr)
   regelmenge **first;
   regelmenge **last;
   wort le;
   wort ri;
   boolean mark;
   boolean pc_po_marke;
   int el1;
   int el2;
   int nummer;
   boolean neue_nr;
{

   /*#####################################################################*/
   /*#                                                                   #*/
   /*# level :  1                  called_by : GET_RULES                 #*/
   /*#                                                                   #*/
   /*# parameters :                                                      #*/
   /*# ----------                                                        #*/
   /*#      -ref. : first   | Listenkopf                                 #*/
   /*#              last    | letztes Listenelement                      #*/
   /*#              le,li   | rechte bzw. linke Regelseite               #*/
   /*#                                                                   #*/
   /*#                                                                   #*/
   /*# description : INSERT_LAST erzeugt einen neuen Listenknoten,       #*/
   /*# -----------   belegt die Komponenten r.rechts mit 'ri' bzw.       #*/
   /*# r.links mit 'le' und fuegt den Knoten am Ende der Liste ein.      #*/
   /*# pc_po_mark wird entsprechend pc_po_marke gesetzt                  #*/
   /*#                                                                   #*/
   /*#####################################################################*/
   regelmenge *new_rule;
   regelmenge *with;

   /*writeln('eltern: ',el1:4,el2:4);*/
   new_rule = (regelmenge *)malloc(sizeof(regelmenge));
   with = new_rule;
   with->r.links = le;
   with->r.rechts = ri;
   with->eltern.el1 = el1;
   with->eltern.el2 = el2;
   if (neue_nr)
   {
      abs_rule_nr++;
      with->nr = abs_rule_nr;
   }
   else
      with->nr = nummer;
   with->r.l_maxf = NULL;
   with->r.r_maxf = NULL;
   with->marked = mark;
   with->pc_po_mark = pc_po_marke;
   with->next_x = NULL;
   with->crit_words.mark = '*';
   with->crit_words.pt = NULL;
   (*last)->next_x = new_rule;
   *last = new_rule;
   if (neue_nr)
   {
      if (all_rules == NULL)
      {
         all_rules = (regelmenge *)malloc(sizeof(regelmenge));
         *all_rules = *new_rule;
         all_rules_last = all_rules;
      }
      else
      {
         all_rules_last->next_x = (regelmenge *)malloc(sizeof(regelmenge));
         all_rules_last = all_rules_last->next_x;
         *all_rules_last = *new_rule;
      }
   }

}












insert_rear(left, right, last_element, marked, pc_po_marke, el1, el2,
            nummer, neue_nr)
   wort left;
   wort right;
   regelmenge **last_element;
   boolean marked;
   boolean pc_po_marke;
   int el1;
   int el2;
   int nummer;
   boolean neue_nr;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : MINIMIZE,                 **/
   /**                                         MINIMIZE_MOD              **/
   /**                                         NEW_RULES                 **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : last_element                                         **/
   /**                                                                   **/
   /**      -val. : left, right           ( Seiten der einzufuegenden    **/
   /**                                      Regel                        **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /** description : INSERT_REAR fuegt neue Regel, mit den Seiten        **/
   /** -----------   'left' and 'right' an die Stelle last_element^.next **/
   /**               ein.                                                **/
   /*#               pc_po_mark wird entsprechend pc_po_marke gesetzt    #*/
   /**                                                                   **/
   /***********************************************************************/
   /*writeln('eltern: ',el1:4,el2:4);*/
   (*last_element)->next_x = (regelmenge *)malloc(sizeof(regelmenge));
   *last_element = (*last_element)->next_x;
   (*last_element)->marked = marked;
   (*last_element)->pc_po_mark = pc_po_marke;
   (*last_element)->r.links = left;
   (*last_element)->r.rechts = right;
   (*last_element)->eltern.el1 = el1;
   (*last_element)->eltern.el2 = el2;
   if (neue_nr)
   {
      abs_rule_nr++;
      (*last_element)->nr = abs_rule_nr;
   }
   else
      (*last_element)->nr = nummer;
   (*last_element)->r.l_maxf = NULL;
   (*last_element)->r.r_maxf = NULL;
   (*last_element)->next_x = NULL;
   (*last_element)->crit_words.mark = '*';
   (*last_element)->crit_words.pt = NULL;
   if (neue_nr)
   {
      if (all_rules == NULL)
      {
         all_rules = (regelmenge *)malloc(sizeof(regelmenge));
         *all_rules = **last_element;
         all_rules_last = all_rules;
      }
      else
      {
         all_rules_last->next_x = (regelmenge *)malloc(sizeof(regelmenge));
         all_rules_last = all_rules_last->next_x;
         *all_rules_last = **last_element;
      }
   }
}




print_rule_postponed(outfile, w1, w2)
   FILE *outfile;
   wort w1;
   wort w2;
{  /**PRINT_RULE_POSTPONED**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : w1, w2                                               **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : PRINT_RULE_POSTPONED schreibt in die Datei outfile  **/
   /**               einen Vermerk ueber eine zurueckgestellte Regel.    **/
   /**                                                                   **/
   /***********************************************************************/
   fprintf(outfile,
     "\n       //////////////////////////////////////////////\n");
   fprintf(outfile, "                     New rule postponed\n");
   fprintf(outfile,
           "       //////////////////////////////////////////////\n");
   fprintf(outfile, "                         %.*s  %.*s\n",
           w1.length, w1.str, w2.length, w2.str);
   fprintf(outfile,
     "       //////////////////////////////////////////////\n\n");
}  /**PRINT_RULE_POSTPONED**/






insert_rear_pp(left, right, first_element, last_element, marked,
               pc_po_marke)
   wort left;
   wort right;
   regelmenge **first_element;
   regelmenge **last_element;
   boolean marked;
   boolean pc_po_marke;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : MINIMIZE,                 **/
   /**                                         MINIMIZE_MOD              **/
   /**                                         NEW_RULES                 **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : last_element, first_element                          **/
   /**                                                                   **/
   /**      -val. : left, right           ( Seiten der einzufuegenden    **/
   /**                                      Regel                        **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /** description : INSERT_REAR_PP fuegt neue Regel, mit den Seiten     **/
   /** -----------   'left' and 'right' an die Stelle last_element^.next **/
   /**               ein, falls first_element<>nil.                      **/
   /*#               pc_po_mark wird entsprechend pc_po_marke gesetzt    **/
   /**               (Buchheit 31.5.89 fuer postponing)                  **/
   /***********************************************************************/
   regelmenge *neu;


   if (protocol_steps)
   {
      print_rule_postponed(stdout, left, right);
      if (temp_prot_open)
         print_rule_postponed(temp_protocol, left, right);
   }

   neu = (regelmenge *)malloc(sizeof(regelmenge));
   neu->marked = marked;
   neu->pc_po_mark = pc_po_marke;
   neu->r.links = left;
   neu->r.rechts = right;
   neu->r.l_maxf = NULL;
   neu->r.r_maxf = NULL;

   neu->next_x = NULL;
   neu->crit_words.mark = '*';
   neu->crit_words.pt = NULL;

   if (*first_element == NULL)
   {
      *first_element = neu;
      *last_element = neu;
   }
   else
   {
      (*last_element)->next_x = neu;
      *last_element = neu;
   }
}















regelmenge *append(x, y)
   regelmenge *x;
   regelmenge *y;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGIE_KB              **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : x,y  | Listenkoepfe                                  **/
   /**                                                                   **/
   /** description : APPEND liefert die Konkatenation                    **/
   /** -----------   der Listen 'x' und 'y'.                             **/
   /**                                                                   **/
   /***********************************************************************/
   regelmenge *ptr;

   if (x == NULL)
      ptr = y;
   else
   {
      ptr = x;
      while (x->next_x != NULL)
         x = x->next_x;
      x->next_x = y;
   }
   return (ptr);
}


concat(x, y, s)
   regelmenge **x;
   regelmenge *y;
   regelmenge **s;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGIE_KB              **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : s     | Zeiger auf letztes Element von 'x'           **/
   /**                                                                   **/
   /**      -val. : x,y   | Listenkoepfe                                 **/
   /**                                                                   **/
   /** description : CONCAT konkateniert die Listen 'x' und 'y' und lie- **/
   /** -----------   fert einen Zeiger auf das letzte Element von 'x'.   **/
   /**                                                                   **/
   /***********************************************************************/
   regelmenge *ptr;

   if (*x == NULL)
   {
      *x = y;
      *s = NULL;
   }
   else
   {
      ptr = *x;
      while (ptr->next_x != NULL)
         ptr = ptr->next_x;
      ptr->next_x = y;
      *s = ptr;
   }
}


swap_x_x(a, b)
   wort *a;
   wort *b;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : MAKE_RULES,               **/
   /**                                         INSERT_RULES,             **/
   /** parameters :                            NEW_RULES                 **/
   /** ----------                                                        **/
   /**      -ref. : a,b     | Worte     **/
   /**                                                                   **/
   /** description : SWAP vertauscht 'a' und 'b'.                        **/
   /** -----------                                                       **/
   /***********************************************************************/
   wort buffer;

   buffer = *a;
   *a = *b;
   *b = buffer;
}


set_numbers(ptr)
   regelmenge *ptr;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGIE_KB              **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : ptr   | Listenkopf                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : SET_NUMBERS numeriert die Elemente der Liste 'ptr'  **/
   /** -----------   in der record-Komponente 'ptr.nr'.                  **/
   /**                                                                   **/
   /***********************************************************************/
   integer number;

   number = 1;
   while (ptr != NULL)
   {
      ptr->nr = number;
      number++;
      ptr = ptr->next_x;
   }
}









regelmenge *copy_of_set(set1)
   regelmenge *set1;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : main program              **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : -                                                    **/
   /**                                                                   **/
   /**      -val. : set1                                                 **/
   /**                                                                   **/
   /**     -glob. : -                                                    **/
   /**                                                                   **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /** COPY_OF_SET liefert eine Kopie von 'set1.r' und 'set1.next'.      **/
   /**                                                                   **/
   /***********************************************************************/
   regelmenge *result;
   regelmenge *cre;

   cre = NULL;
   if (set1 != NULL)
   {
      cre = (regelmenge *)malloc(sizeof(regelmenge));
      cre->r = set1->r;
      cre->nr = set1->nr;
      cre->eltern = set1->eltern;
      cre->r.l_maxf = NULL;
      cre->r.r_maxf = NULL;
      cre->pc_po_mark = set1->pc_po_mark;
      set1 = set1->next_x;
      result = cre;
   }
   else
      result = NULL;
   while (set1 != NULL)
   {
      cre->next_x = (regelmenge *)malloc(sizeof(regelmenge));
      cre = cre->next_x;
      cre->r = set1->r;
      cre->nr = set1->nr;
      cre->eltern = set1->eltern;
      cre->r.l_maxf = NULL;
      cre->r.r_maxf = NULL;
      cre->pc_po_mark = set1->pc_po_mark;
      set1 = set1->next_x;
   }
   if (cre != NULL)
      cre->next_x = NULL;
   return (result);
}









boolean drin(word_x, list_x, ord_type, function_g_, syllabl_table_)
   wort word_x;
   simple_list *list_x;
   int ord_type;
   g_type function_g_;
   table syllabl_table_;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : word, list                                           **/
   /**              ord_type, function_g                                 **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description :  DRIN = true  <==>  Wort 'word' ist in Liste 'list' **/
   /** -----------                       enthalten                       **/
   /**                                                                   **/
   /***********************************************************************/
   boolean result;
   g_type function_g;
   table syllabl_table;
   simple_list *search_ptr;
   int alpha1, alpha2;
   int omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      function_g[alpha1] = function_g_[alpha1];
   omega = sizeof( *syllabl_table_ ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      for ( alpha2 = 0; alpha2 < omega; alpha2++ )
         syllabl_table[alpha1][alpha2] = syllabl_table_[alpha1][alpha2];

   no_ip_handling = true;
   if (list_x == NULL)
   {
      result = false;
      /*  else begin
               search_ptr:=list;
               while (search_ptr^.next<>nil) and ((SMALLER(ord_type,search_ptr^.word,word,function_g,syllabl_table,nil)=1)
                                               or (SMALLER(ord_type,word,search_ptr^.word,function_g,syllabl_table,nil)=1)) do
                  search_ptr:=search_ptr^.next;
               if ((not (SMALLER(ord_type,search_ptr^.word,word,function_g,syllabl_table,nil)=1))
                    and (not (SMALLER(ord_type,word,search_ptr^.word,function_g,syllabl_table,nil)=1))) then drin:=true
               else drin:=false
             end
      */
   }
   else
   {
      search_ptr = list_x;
      while (search_ptr->next_x != NULL
             && !equal(search_ptr->word, word_x))
         search_ptr = search_ptr->next_x;

      if (equal(search_ptr->word, word_x))
         result = true;
      else
         result = false;
   }
   no_ip_handling = false;

   return (result);
}







smallest1(element, list_x, o_type, function_g_, syllabl_table_)
   wort *element;
   simple_list *list_x;
   int o_type;
   g_type function_g_;
   table syllabl_table_;
{  /**SMALLEST1**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : main program              **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : element                                              **/
   /**                                                                   **/
   /**      -val. : list, o_type, function_g                             **/
   /**                                                                   **/
   /**     -glob. : -                                                    **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : SMALLEST1 sucht das kleinste 'element' von 'list'.  **/
   /** -----------                                                       **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   table syllabl_table;
   simple_list *ptr;
   regelmenge *dummy;
   int alpha1, alpha2;
   int omega;

   dummy = NULL;
   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      function_g[alpha1] = function_g_[alpha1];
   omega = sizeof( *syllabl_table_ ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      for ( alpha2 = 0; alpha2 < omega; alpha2++ )
         syllabl_table[alpha1][alpha2] = syllabl_table_[alpha1][alpha2];

   no_ip_handling = true;
   ptr = list_x;
   *element = list_x->word;
   while (ptr->next_x != NULL)
   {
      if (smaller(o_type, ptr->next_x->word, *element, function_g,
                  syllabl_table, dummy) != 0)
         *element = ptr->next_x->word;
      ptr = ptr->next_x;
   }
   no_ip_handling = false;
}  /**SMALLEST1**/



smallest2(element, list_x, not_list, o_type, function_g_,
          syllabl_table_)
   wort *element;
   simple_list *list_x;
   simple_list *not_list;
   int o_type;
   g_type function_g_;
   table syllabl_table_;
{  /**SMALLEST2**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : main program              **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : element                                              **/
   /**                                                                   **/
   /**      -val. : list, not_list,                                      **/
   /**              o_type, function_g                                   **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : SMALLEST2 sucht das kleinste 'element' von 'list',  **/
   /** -----------   das nicht in 'not_list' ist.                        **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   table syllabl_table;
   simple_list *ptr;
   boolean found;
   regelmenge *dummy;
   int alpha1, alpha2;
   int omega;

   dummy = NULL;
   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      function_g[alpha1] = function_g_[alpha1];
   omega = sizeof( *syllabl_table_ ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      for ( alpha2 = 0; alpha2 < omega; alpha2++ )
         syllabl_table[alpha1][alpha2] = syllabl_table_[alpha1][alpha2];

   no_ip_handling = true;
   ptr = list_x;
   found = false;

   while (ptr != NULL && !found)
   {
      if (!drin(ptr->word, not_list, o_type, function_g,
                syllabl_table))
      {
         *element = ptr->word;
         found = true;
      }
      ptr = ptr->next_x;
   }

   while (ptr != NULL)
   {
      if (smaller(o_type, ptr->word, *element, function_g,
                  syllabl_table, dummy) != 0
          && !drin(ptr->word, not_list, o_type, function_g,
                   syllabl_table))
         *element = ptr->word;
      ptr = ptr->next_x;
   }
   no_ip_handling = false;

}  /**SMALLEST2**/























largest1(element, list_x, o_type, function_g_, syllabl_table_)
   wort *element;
   simple_list *list_x;
   int o_type;
   g_type function_g_;
   table syllabl_table_;
{  /**LARGEST1**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : main program              **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : element                                              **/
   /**                                                                   **/
   /**      -val. : list, o_type, function_g                             **/
   /**                                                                   **/
   /**     -glob. : -                                                    **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : LARGEST1 sucht das groesste 'element' von 'list'.   **/
   /** -----------                                                       **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   table syllabl_table;
   simple_list *ptr;
   regelmenge *dummy;
   int alpha1, alpha2;
   int omega;

   dummy = NULL;
   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      function_g[alpha1] = function_g_[alpha1];
   omega = sizeof( *syllabl_table_ ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      for ( alpha2 = 0; alpha2 < omega; alpha2++ )
         syllabl_table[alpha1][alpha2] = syllabl_table_[alpha1][alpha2];

   no_ip_handling = true;
   ptr = list_x;
   *element = list_x->word;
   while (ptr->next_x != NULL)
   {
      if (smaller(o_type, *element, ptr->next_x->word, function_g,
                  syllabl_table, dummy) != 0)
         *element = ptr->next_x->word;
      ptr = ptr->next_x;
   }
   no_ip_handling = false;
}  /**LARGEST1**/



largest2(element, list_x, not_list, o_type, function_g_,
         syllabl_table_)
   wort *element;
   simple_list *list_x;
   simple_list *not_list;
   int o_type;
   g_type function_g_;
   table syllabl_table_;
{  /**LARGEST2**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : main program              **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : element                                              **/
   /**                                                                   **/
   /**      -val. : list, not_list,                                      **/
   /**              o_type, function_g                                   **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : LARGEST2 sucht das groesste 'element' von 'list',   **/
   /** -----------   das nicht in 'not_list' ist.                        **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   table syllabl_table;
   simple_list *ptr;
   boolean found;
   regelmenge *dummy;
   int alpha1, alpha2;
   int omega;

   dummy = NULL;
   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      function_g[alpha1] = function_g_[alpha1];
   omega = sizeof( *syllabl_table_ ) / sizeof( integer );
   for ( alpha1 = 0; alpha1 < omega; alpha1++ )
      for ( alpha2 = 0; alpha2 < omega; alpha2++ )
         syllabl_table[alpha1][alpha2] = syllabl_table_[alpha1][alpha2];

   no_ip_handling = true;
   ptr = list_x;
   found = false;

   while (ptr != NULL && !found)
   {
      if (!drin(ptr->word, not_list, o_type, function_g,
                syllabl_table))
      {
         *element = ptr->word;
         found = true;
      }
      ptr = ptr->next_x;
   }

   while (ptr != NULL)
   {
      if (smaller(o_type, *element, ptr->word, function_g,
                  syllabl_table, dummy) != 0
          && !drin(ptr->word, not_list, o_type, function_g,
                   syllabl_table))
         *element = ptr->word;
      ptr = ptr->next_x;
   }
   no_ip_handling = false;

}  /**LARGEST2**/




/* End. */
