/* Output from p2c, the Pascal-to-C translator */
/* From input file "handle_tietze.pas" */


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"
#include "orderings.inc"
#include "inout.inc"
#include "kommando.inc"


regelmenge *g_compare1;
regelmenge *g_compare2;   /*von knuthbend.pas*/
regelmenge *g_last_element;   /*von knuthbend.pas*/
boolean prec_changed;   /*von knuthbend.pas*/
type_of_sigma alphabet;   /*von knuthbend.pas*/



int min_gew(w, function_g_)
   wort w;
   g_type function_g_;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : HANDLE_TIETZE             **/
   /**                                                                   **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                |                                     **/
   /**                                                                   **/
   /**      -val. : w              | wort                                **/
   /**              function_g     | Gewichtsfunktion                    **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : min_gew bestimmt das minimale Gewicht der Buch-     **/
   /** -----------   staben in w.                                        **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   integer min;
   integer i;
   int forlim;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];
   min = MAXINT;
   forlim = w.length;
   for (i = 0; i < forlim; i++)
   {
      if (function_g[w.str[i] - 1] < min)
         min = function_g[w.str[i] - 1];
   }
   return (min);
}  /*min_gew*/



int gew(w, function_g_)
   wort w;
   g_type function_g_;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :  HANDLE_TIETZE            **/
   /**                                                                   **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                |                                     **/
   /**                                                                   **/
   /**      -val. : w              | wort                                **/
   /**              function_g     | Gewichtsfunktion                    **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : gew bestimmt die Summe der Gewichte der Buchstaben  **/
   /** -----------   in w.                                               **/
   /**                                                                   **/
   /***********************************************************************/
   g_type function_g;
   integer g;
   integer i;
   int forlim;
   int alpha, omega;

   omega = sizeof( g_type ) / sizeof( integer );
   for ( alpha = 0; alpha < omega; alpha++ )
      function_g[alpha] = function_g_[alpha];

   g = 0;
   forlim = w.length;
   for (i = 0; i < forlim; i++)
      g += function_g[w.str[i] - 1];
   return (g);
}  /*gew*/




char max_elem(w, syllable_table)
   wort w;
   table syllable_table;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : HANDLE_TIETZE             **/
   /**                                                                   **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : syllable_table | -                                   **/
   /**                                                                   **/
   /**      -val. : w              | wort                                **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : max_elem bestimmt einen(!) Buchstaben maximalen     **/
   /** -----------   Gewichtes in w. Gibt es mehrere, liefert max_elem   **/
   /**               den ersten.                                         **/
   /**                                                                   **/
   /***********************************************************************/
   integer i;
   integer l;
   char max;
   boolean gef;
   int forlim;

   l = 1;
   max = w.str[l - 1];
   do
   {
      gef = true;
      forlim = w.length;
      for (i = l; i < forlim; i++)
      {
         if (syllable_table[w.str[i] - F_CHAR][max - F_CHAR] == 1)
         {
            l++;
            max = w.str[l - 1];
            gef = false;
            break;
         }
      }
   } while (!gef);
   return (max);
}  /*max_elem*/





max_elems(w, buchst, m_el, anz, syllable_table)
   wort w;
   type_of_sigma buchst;
   char *m_el;
   int *anz;
   table syllable_table;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :  HANDLE_TIETZE            **/
   /**                                                                   **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : buchst         | Ergebnismenge                       **/
   /**              m_el           | Ergebnisbuchstabe                   **/
   /**              anz            | Groesse der Ergebnismenge           **/
   /**              syllable_table | -                                   **/
   /**                                                                   **/
   /**      -val. : w              | wort                                **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : max_elems liefert in buchst die maximalen Buch-     **/
   /** -----------   staben in w, in anz deren Anzahl und in m_el        **/
   /**               einen beliebigen dieser Buchstaben.                 **/
   /**                                                                   **/
   /***********************************************************************/
   integer i;
   integer j;
   type_of_sigma set;
   int forlim;
   long dummy=0;

   *anz = 0;
   P_expset(buchst, dummy);
   if (w.length == 1)
   {
      *anz = 1;
      *m_el = *w.str;
      P_addset(P_expset(buchst, dummy), *w.str);
   }
   else
   {
      forlim = w.length;
      for (i = 0; i < forlim; i++)
      {
         j = 1;
         while (i + 1 == j
                || (syllable_table[w.str[j - 1] - F_CHAR]
                    [w.str[i] - F_CHAR] != 1 && j <= w.length))
            j++;
         if (j > w.length)
         {
            if (!P_inset(w.str[i], buchst))
            {
               (*anz)++;
               P_addset(buchst, w.str[i]);
            }
            if (*anz == 1)
               *m_el = w.str[i];
         }
      }

   }
}  /*max_elems*/



print_precedence_extended(outfile, b1, b2)
   FILE *outfile;
   char b1;
   char b2;
{  /**PRINT_PRECEDENCE_EXTENDED**/

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -val. : b1, b2                                               **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : PRINT_PRECEDENCE_EXTENDED schreibt in die Datei     **/
   /**               outfile einen Vermerk ueber die Erweiterung der     **/
   /**               Vorordnung.                                         **/
   /**                                                                   **/
   /***********************************************************************/
   fprintf(outfile,
     "\n       //////////////////////////////////////////////\n");
   fprintf(outfile, "               Precedence extended : %c .> %c\n",
           b1, b2);
   fprintf(outfile,
     "       //////////////////////////////////////////////\n\n");
}  /**PRINT_PRECEDENCE_EXTENDED**/





s_buchst(buchst_)
   type_of_sigma buchst_;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : HANDLE_TIETZE             **/
   /**                                                                   **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                |                                     **/
   /**                                                                   **/
   /**      -val. : buchst         | zu schreibende Buchstaben           **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : s_buchst schreibt die Buchstaben aus buchst         **/
   /** -----------   auf den Bildschirm. Dabei werden zur Zeit noch      **/
   /**               keine Formattierungen vorgenommen.                  **/
   /**                                                                   **/
   /***********************************************************************/
   type_of_sigma buchst;
   integer i;

   P_setcpy(buchst, buchst_);
   for (i = F_CHAR; i <= L_CHAR; i++)
   {
      if (P_inset(i, buchst))
         printf("%c  ", i);
   }
}  /*s_buchst*/


lese_buchst(b)
   char *b;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : HANDLE_TIETZE             **/
   /**                                                                   **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : b              | zu lesender Buchstabe               **/
   /**                                                                   **/
   /**      -val. :                |                                     **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : lese_buchst gibt das erste nicht-blank zurueck.     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /***********************************************************************/
   field hilf;
   integer i;
   boolean gut;

   do
   {
      gut = false;
      P_readlnpaoc(stdin, hilf, sizeof(field));
      i = 1;
      while (hilf[i - 1] == ' ' && i <= MAXLENG)
         i++;
      if (hilf[i - 1] != ' ')
         gut = true;
      else
         printf(" --->>  a symbol please   !!!\n");
   } while (!gut);
   *b = hilf[i - 1];
}  /*lese_buchst*/



lese_zahl(n)
   int *n;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : HANDLE_TIETZE             **/
   /**                                                                   **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : n              | zu lesende Zahl                     **/
   /**                                                                   **/
   /**      -val. :                |                                     **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : lese_zahl gibt eine integer Zahl zurueck.           **/
   /** -----------                                                       **/
   /**                                                                   **/
   /***********************************************************************/
   field hilf;
   integer i;
   boolean gut;

   do
   {
      gut = false;
      P_readlnpaoc(stdin, hilf, sizeof(field));
      i = 1;
      *n = 0;
      while ((hilf[i - 1] == ' ' || isdigit(hilf[i - 1]))
             && i <= MAXLENG)
      {
         if (hilf[i - 1] != ' ')
            *n = *n * 10 + hilf[i - 1] - '0';
         i++;
      }
      if (hilf[i - 1] == ' ' || isdigit(hilf[i - 1]))
         gut = true;
      else
         printf("--->> This is no good number  !!!\n");
   } while (!gut);
}  /*lese_zahl*/






handle_tietze(wort1, wort2, tietze_handling, function_g, ord_type,
              syllable_table, set_of_rules)
   wort wort1;
   wort wort2;
   int tietze_handling;
   g_type function_g;
   int ord_type;
   table syllable_table;
   regelmenge *set_of_rules;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :                           **/
   /**                                                                   **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : function_g     | Gewichtsfunktion                    **/
   /**              syllable_table | -                                   **/
   /**                                                                   **/
   /**      -val. : wort1          | neues Symbol                        **/
   /**              wort2          | zu ersetzendes Wort                 **/
   /**              ord_type       | -                                   **/
   /**              set_of_rules   | -                                   **/
   /**                                                                   **/
   /**     -glob. : tietze_handling                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : HANDLE_TIETZE fuehrt die bei einer Tietze-Transf.   **/
   /** -----------   notwendigen Aenderungen an der Ordnung in Abhaengig-**/
   /**               keit von tietze_handling (au,us) und ord_type durch.**/
   /**               Bei ord_type 1 muss nichts geaendert werden.        **/
   /**               ord_type 2 wird nicht beruecksichtigt.              **/
   /**                                                                   **/
   /***********************************************************************/
   integer m;
   integer n;
   integer anz;
   char b;
   boolean ok;
   type_of_sigma greatest_sym;



   switch (tietze_handling)
   {

    case 1:  /*au*/
      if (ord_type == 3)
      {   /*Knuth-Bendix-Ordnung*/

         if (strategie == 1)
            prec_changed = true;
         if (strategie == 2)
            save_status(&undo_list, alphabet, function_g,
                        syllable_table, set_of_rules, postponing_set,
                        g_compare1, g_compare2, g_last_element);

         m = gew(wort2, function_g);
         if (m > 1)
            function_g[*wort1.str - 1] = m - 1;
         else
         {
            function_g[*wort1.str - 1] = m;
            syllable_table[*wort2.str - F_CHAR]
              [*wort1.str - F_CHAR] = 1;
            syllable_table[*wort1.str - F_CHAR]
              [*wort2.str - F_CHAR] = 0;
            print_precedence_extended(stdout, *wort2.str, *wort1.str);
            if (temp_prot_open)
               print_precedence_extended(temp_protocol, *wort2.str,
                                         *wort1.str);
            trans_huelle(syllable_table, &ok);
         }
      }

      if (ord_type == 4)
      {   /*Silben-Ordnung*/

         if (strategie == 1)
            prec_changed = true;
         if (strategie == 2)
            save_status(&undo_list, alphabet, function_g,
                        syllable_table, set_of_rules, postponing_set,
                        g_compare1, g_compare2, g_last_element);

         max_elems(wort2, greatest_sym, &b, &anz, syllable_table);
         if (anz == 1)
         {
            syllable_table[b - F_CHAR][*wort1.str - F_CHAR] = 1;
            syllable_table[*wort1.str - F_CHAR][b - F_CHAR] = 0;
            print_precedence_extended(stdout, b, *wort1.str);
            if (temp_prot_open)
               print_precedence_extended(temp_protocol, b, *wort1.str);
            trans_huelle(syllable_table, &ok);
         }
         else
         {
            syllable_table[b - F_CHAR][*wort1.str - F_CHAR] = 1;
            syllable_table[*wort1.str - F_CHAR][b - F_CHAR] = 0;
            print_precedence_extended(stdout, b, *wort1.str);
            if (temp_prot_open)
               print_precedence_extended(temp_protocol, b, *wort1.str);
            for (m = F_CHAR; m <= L_CHAR; m++)
            {
               if (P_inset(m, greatest_sym) && m != b)
               {
                  syllable_table[b - F_CHAR][m - F_CHAR] = 1;
                  syllable_table[m - F_CHAR][b - F_CHAR] = 0;
                  print_precedence_extended(stdout, b, m);
                  if (temp_prot_open)
                     print_precedence_extended(temp_protocol, b, m);
               }
            }
            trans_huelle(syllable_table, &ok);
         }
      }


      break;


    case 2:  /*us*/
      if (ord_type == 3)
      {   /*Knuth-Bendix-Ordnung*/

         if (strategie == 1)
            prec_changed = true;
         if (strategie == 2)
            save_status(&undo_list, alphabet, function_g,
                        syllable_table, set_of_rules, postponing_set,
                        g_compare1, g_compare2, g_last_element);

         m = gew(wort2, function_g);
         if (m == 1)
            n = 1;
         else
         {
            do
            {
               ok = true;
               printf(
                 "\n                Weight of the new symbol ( smaller then %3d ) :?   ",
                 m + 1);
               lese_zahl(&n);
               printf("\n");
               if (n > m)
               {
                  ok = false;
                  printf(
                    "\n--->>  Weight of new symbol should be smaller then %3d   !!!\n\n",
                    m + 1);
               }
               if (n < 1)
               {
                  ok = false;
                  printf(
                    "\n--->>  Weight of new symbol should be greater then 0   !!!\n\n");
               }
            } while (!ok);
         }
         function_g[*wort1.str - 1] = n;
         if (n == m)
         {
            syllable_table[*wort2.str - F_CHAR]
              [*wort1.str - F_CHAR] = 1;
            syllable_table[*wort1.str - F_CHAR]
              [*wort2.str - F_CHAR] = 0;
            print_precedence_extended(stdout, *wort2.str, *wort1.str);
            if (temp_prot_open)
               print_precedence_extended(temp_protocol, *wort2.str,
                                         *wort1.str);
            trans_huelle(syllable_table, &ok);
         }
      }

      if (ord_type == 4)
      {   /*Silben-Ordnung*/

         if (strategie == 1)
            prec_changed = true;
         if (strategie == 2)
            save_status(&undo_list, alphabet, function_g,
                        syllable_table, set_of_rules, postponing_set,
                        g_compare1, g_compare2, g_last_element);

         max_elems(wort2, greatest_sym, &b, &anz, syllable_table);
         if (anz == 1)
         {
            syllable_table[b - F_CHAR][*wort1.str - F_CHAR] = 1;
            syllable_table[*wort1.str - F_CHAR][b - F_CHAR] = 0;
            print_precedence_extended(stdout, b, *wort1.str);
            if (temp_prot_open)
               print_precedence_extended(temp_protocol, b, *wort1.str);
            trans_huelle(syllable_table, &ok);
         }
         else
         {
            do
            {
               ok = true;
               printf("\n                Greatest symbol of ( ");
               s_buchst(greatest_sym);
               printf(") :?   ");
               lese_buchst(&b);
               printf("\n");
               if (!P_inset(b, greatest_sym))
               {
                  ok = false;
                  printf(
                    "\n--->>  Please one of the greatest symbols !!!\n\n");
               }
            } while (!ok);
            syllable_table[b - F_CHAR][*wort1.str - F_CHAR] = 1;
            syllable_table[*wort1.str - F_CHAR][b - F_CHAR] = 0;
            print_precedence_extended(stdout, b, *wort1.str);
            if (temp_prot_open)
               print_precedence_extended(temp_protocol, b, *wort1.str);
            for (m = F_CHAR; m <= L_CHAR; m++)
            {
               if (P_inset(m, greatest_sym) && m != b)
               {
                  syllable_table[b - F_CHAR][m - F_CHAR] = 1;
                  syllable_table[m - F_CHAR][b - F_CHAR] = 0;
                  print_precedence_extended(stdout, b, m);
                  if (temp_prot_open)
                     print_precedence_extended(temp_protocol, b, m);
               }
            }
            trans_huelle(syllable_table, &ok);
         }
      }

      break;
   }/*case*/
}  /*HANDLE_TIETZE*/



/* End. */
