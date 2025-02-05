/* Output from p2c, the Pascal-to-C translator */
/* From input file "ip_handling.pas" */


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"
#include "inout.inc"
#include "kommando.inc"
#include "orderings.inc"
#include "zkette.inc"
#include "handle_tietze.inc"




regelmenge *g_compare1;
regelmenge *g_compare2;   /*von knuthbend.pas*/
regelmenge *g_last_element;   /*von knuthbend.pas*/
boolean prec_changed;   /*von knuthbend.pas*/
type_of_sigma alphabet;   /*von knuthbend.pas*/




inc_symbols(wort1, wort2, s1, s2, syllable_table)
   wort wort1;
   wort wort2;
   char *s1;
   char *s2;
   table syllable_table;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :  HANDLE_INC_PAIRS         **/
   /**                                                                   **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : s1,s2          | Buchstaben                          **/
   /**              syllable_table | -                                   **/
   /**                                                                   **/
   /**      -val. : wort1,wort2    | Worte, in denen unvergleichbare     **/
   /**                               Buchst. gesucht werden.             **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : inc_symbols sucht in wort1 bzw. wort2 nach dem      **/
   /** -----------   ersten Auftreten von unvergleichbaren Buchstaben    **/
   /**               jeweils an der gleichen Stelle. Diese Buchst. werden**/
   /**               in s1 bzw. s2 zurueckgeliefert.                     **/
   /**                                                                   **/
   /***********************************************************************/
   integer p;

   /*writeln('inc sym of : ',wort1.str:wort1.length,wort2.str:wort2.length);*/
   p = 1;
   while (syllable_table[wort1.str[p - 1] - F_CHAR]
          [wort2.str[p - 1] - F_CHAR] != -1)
      p++;
   *s1 = wort1.str[p - 1];
   *s2 = wort2.str[p - 1];
}



print_inc_pairs(outfile, w1, w2)
   FILE *outfile;
   wort w1;
   wort w2;
{  /**PRINT_INC_PAIRS**/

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
   /** description : PRINT_INC_PAIRS schreibt in die Datei outfile einen **/
   /**               Vermerk ueber unvergleichbare Worte.                **/
   /**                                                                   **/
   /***********************************************************************/
   fprintf(outfile,
     "\n       //////////////////////////////////////////////\n");
   fprintf(outfile, "                     Incomparible pair\n");
   fprintf(outfile,
           "       //////////////////////////////////////////////\n");
   fprintf(outfile, "                        %.*s  %.*s\n",
           w1.length, w1.str, w2.length, w2.str);
   fprintf(outfile,
     "       //////////////////////////////////////////////\n\n");
}  /**PRINT_INC_PAIRS**/







handle_inc_pairs(wort1, wort2, incomp_pairs, function_g, ord_type,
                 syllable_table, set_of_rules, go_99, incomp)
   wort wort1;
   wort wort2;
   int incomp_pairs;
   g_type function_g;
   int ord_type;
   table syllable_table;
   regelmenge *set_of_rules;
   boolean *go_99;
   boolean *incomp;
{  /**HANDLE_INC_PAIRS**/


   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by :  KNUTHBEND, ......        **/
   /**                                                                   **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. : function_g     |  Gewichtsfunktion                   **/
   /**              syllable_table |  -                                  **/
   /**              go_99          |  zeigt stop an                      **/
   /**              incomp         |  zeigt an, dass Worte weiterhin     **/
   /**                                unvergleichbar                     **/
   /**                                                                   **/
   /**      -val. : wort1,wort2    |  unvergleichbare Worte              **/
   /**              incomp_pairs   |  Anzeige fuer Vorgehensweise        **/
   /**                                (pe,st,pp,us)                      **/
   /**              ord_type       |  -                                  **/
   /**              set_of_rules   |  -                                  **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description : HANDLE_INC_PAIRS fuehrt die bei Unvergl. von Worten **/
   /** -----------   notwendigen Aenderungen an der Ordnung in Abhaengig-**/
   /**               keit von incomp_pairs und ord_type durch.           **/
   /**                                                                   **/
   /***********************************************************************/
   char b;
   char s1;
   char s2;
   boolean ok;
   field h_field;
   integer anz;
   integer m;
   type_of_sigma greatest_sym;




   *go_99 = false;
   *incomp = false;

   if (protocol_steps)
   {
      print_inc_pairs(stdout, wort1, wort2);
      if (temp_prot_open)
         print_inc_pairs(temp_protocol, wort1, wort2);
   }

   switch (incomp_pairs)
   {

    case 1:  /*pe*/
      if (ord_type == 4)
      {   /*Silben-Ordnung*/
         max_elems(conc1(wort1, wort2), greatest_sym, &b, &anz,
                   syllable_table);
         if (anz == 1)
         {
            printf("fehler in handle_inc_pairs %.*s %.*s\n",
                   wort1.length, wort1.str, wort2.length, wort2.str);
            s_buchst(greatest_sym);
         }
         else
         {

            if (strategie == 1)
               prec_changed = true;
            if (strategie == 2)
               save_status(&undo_list, alphabet, function_g,
                           syllable_table, set_of_rules,
                           postponing_set, g_compare1, g_compare2,
                           g_last_element);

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
      else
      {  /*ord_type<>4*/

         if (strategie == 1)
            prec_changed = true;
         if (strategie == 2)
            save_status(&undo_list, alphabet, function_g,
                        syllable_table, set_of_rules, postponing_set,
                        g_compare1, g_compare2, g_last_element);

         inc_symbols(wort1, wort2, &s1, &s2, syllable_table);
         *h_field = s1;
         h_field[1] = s2;
         ok = true;
         change_table(syllable_table, h_field, 2, &ok);
         if (ok)
         {
            print_precedence_extended(stdout, s1, s2);
            if (temp_prot_open)
               print_precedence_extended(temp_protocol, s1, s2);
         }
         else
         {
            *h_field = s2;
            h_field[1] = s1;
            ok = true;
            change_table(syllable_table, h_field, 2, &ok);
            if (ok)
            {
               print_precedence_extended(stdout, s2, s1);
               if (temp_prot_open)
                  print_precedence_extended(temp_protocol, s2, s1);
            }
            else
            {
               printf(
                 "\n--->>  Precedence Extension impossible: ST(OP) or UN(DO) \n");
               scanf("%*[^\n]");
               getchar();
               printf("\n");
            }
         }
      }
      break;
      /*1*/

    case 2:  /*st*/
      print_stop(stdout, 'i');
      printf("                              %.*s  %.*s\n",
             wort1.length, wort1.str, wort2.length, wort2.str);
      if (temp_prot_open)
      {
         print_stop(temp_protocol, 'i');
         fprintf(temp_protocol,
                 "                              %.*s  %.*s\n",
                 wort1.length, wort1.str, wort2.length, wort2.str);
      }
      if (temp_stat_open)
      {
         fprintf(temp_statistic,
                 "                              %.*s  %.*s\n",
                 wort1.length, wort1.str, wort2.length, wort2.str);
         print_stop(temp_statistic, 'i');
      }
      *go_99 = true;
      break;
      /*2*/

    case 3:  /*pp*/
      *incomp = true;
      break;
      /*3*/

    case 4:  /*us*/
      if (ord_type == 4)
      {   /*Silben-Ordnung*/
         /*           writeln('max elems mit : ',wort1.str:wort1.length,'  ',wort2.str:wort2.length);*/
         max_elems(conc1(wort1, wort2), greatest_sym, &b, &anz,
                   syllable_table);
         if (anz == 1)
         {
            printf("fehler in handle_inc_pairs%.*s %.*s\n",
                   wort1.length, wort1.str, wort2.length, wort2.str);
            s_buchst(greatest_sym);
         }
         else
         {
            printf("\n                Greatest symbol of ( ");
            s_buchst(greatest_sym);
            printf(") :?   ");
            lese_buchst(&b);
            printf("\n");
            do
            {
               ok = true;
               if (!P_inset(b, greatest_sym))
               {
                  ok = false;
                  printf(
                    "\n--->>  Please one of the greatest symbols !!!\n\n");
                  printf("                Greatest symbol of ( ");
                  s_buchst(greatest_sym);
                  printf(") :?   ");
                  lese_buchst(&b);
                  printf("\n");
               }
            } while (!ok);

            if (strategie == 1)
               prec_changed = true;
            if (strategie == 2)
               save_status(&undo_list, alphabet, function_g,
                           syllable_table, set_of_rules,
                           postponing_set, g_compare1, g_compare2,
                           g_last_element);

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
      else
      {  /*ord_type<>4*/
         inc_symbols(wort1, wort2, &s1, &s2, syllable_table);
         printf("\n                Greater symbol of ( %c  %c ):?   ",
                s1, s2);
         lese_buchst(&b);
         printf("\n");
         do
         {
            ok = true;
            if (b != s1 && b != s2)
            {
               ok = false;
               printf("\n--->>  Please one of these two symbols !!!\n\n");
               printf("                Greater symbol of ( %c  %c ):?   ",
                      s1, s2);
               lese_buchst(&b);
               printf("\n");
            }
         } while (!ok);

         if (strategie == 1)
            prec_changed = true;
         if (strategie == 2)
            save_status(&undo_list, alphabet, function_g,
                        syllable_table, set_of_rules, postponing_set,
                        g_compare1, g_compare2, g_last_element);

         if (b == s2)
         {
            s2 = s1;
            s1 = b;
         }
         *h_field = s1;
         h_field[1] = s2;
         ok = true;
         change_table(syllable_table, h_field, 2, &ok);
         if (ok)
         {
            print_precedence_extended(stdout, s1, s2);
            if (temp_prot_open)
               print_precedence_extended(temp_protocol, s1, s2);
         }
         else
         {
            printf("\n--->>  This Precedence Extension is impossible\n\n");
            *h_field = s2;
            h_field[1] = s1;
            ok = true;
            change_table(syllable_table, h_field, 2, &ok);
            if (ok)
            {
               print_precedence_extended(stdout, s2, s1);
               if (temp_prot_open)
                  print_precedence_extended(temp_protocol, s2, s1);
            }
            else
            {
               printf(
                 "\n--->>  Precedence Extension impossible: ST(OP) or UN(DO) \n");
               scanf("%*[^\n]");
               getchar();
               printf("\n");
            }
         }
      }
      break;
      /*4*/


   }/*case*/

}  /**HANDLE_INC_PAIRS**/






print_status_extended(outfile, b1, b2)
   FILE *outfile;
   char b1;
   char b2;
{  /**PRINT_STATUS_EXTENDED**/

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
   /** description : PRINT_STATUS_EXTENDED schreibt in die Datei         **/
   /**               outfile einen Vermerk ueber die Erweiterung des     **/
   /**               Status' eines Buchstabens.                          **/
   /**                                                                   **/
   /***********************************************************************/
   fprintf(outfile,
     "\n       //////////////////////////////////////////////\n");
   if (b2 == 'l')
      fprintf(outfile, "               Status extended : %c: left\n",
              b1);
   else
      fprintf(outfile, "               Status extended : %c: right\n",
              b1);
   fprintf(outfile,
     "       //////////////////////////////////////////////\n\n");
}  /**PRINT_STATUS_EXTENDED**/




handle_no_status(rl_status, bst, incomp_pairs, function_g, ord_type,
                 syllable_table, set_of_rules, go_99, incomp)
   rl_status_typ rl_status;
   char bst;
   int incomp_pairs;
   g_type function_g;
   int ord_type;
   table syllable_table;
   regelmenge *set_of_rules;
   boolean *go_99;
   boolean *incomp;
{
   char b;
   boolean ok;


   *go_99 = false;
   *incomp = false;


   switch (incomp_pairs)
   {

    case 1:  /*pe*/

      if (strategie == 1)
         prec_changed = true;
      if (strategie == 2)
         save_status(&undo_list, alphabet, function_g, syllable_table,
                     set_of_rules, postponing_set, g_compare1,
                     g_compare2, g_last_element);

      rl_status[bst - F_CHAR] = 'l';
      print_status_extended(stdout, bst, 'l');
      if (temp_prot_open)
         print_status_extended(temp_protocol, bst, 'l');

      break;
      /*1*/

    case 2:  /*st*/
      print_stop(stdout, 'i');
      if (temp_prot_open)
      {
         print_stop(temp_protocol, 'i');
         fprintf(temp_protocol,
                 "                              %c has no status\n",
                 bst);
      }
      if (temp_stat_open)
      {
         fprintf(temp_statistic,
                 "                              %c has no status\n",
                 bst);
         print_stop(temp_statistic, 'i');
      }
      *go_99 = true;
      break;
      /*2*/

    case 3:  /*pp*/
      *incomp = true;
      break;
      /*3*/

    case 4:  /*us*/

      if (strategie == 1)
         prec_changed = true;
      if (strategie == 2)
         save_status(&undo_list, alphabet, function_g, syllable_table,
                     set_of_rules, postponing_set, g_compare1,
                     g_compare2, g_last_element);

      printf("\n                Status of %c  (l)eft or (r)ight:? \n",
             bst);
      scanf("%c%*[^\n]", &b);
      getchar();
      if (b == '\n')
         b = ' ';
      printf("\n");
      do
      {
         ok = true;
         if (b != 'l' && b != 'r')
         {
            ok = false;
            printf("\n--->>  Please type l or r !!!\n");
            scanf("%c%*[^\n]", &b);
            getchar();
            if (b == '\n')
               b = ' ';
            printf("\n\n");
         }
      } while (!ok);
      rl_status[bst - F_CHAR] = b;

      break;
      /*4*/


   }/*case*/


}





/* End. */
