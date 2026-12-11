/* Output from p2c, the Pascal-to-C translator */
/* From input file "criteria.pas" */


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"
#include "orderings.inc"
#include "zkette.inc"


extern print_overlap();


/* von inout.pas */

integer number_elim_pairs;   /* von inout.pas */
boolean norm_listing;   /* von inout.pas */
boolean protocol_steps;   /* von inout.pas */
FILE *temp_protocol;   /* von inout.pas */
char ord_type;   /* von inout.pas */
table syllable_table;   /* von inout.pas */
boolean no_ip_handling;   /* von inout.pas */

integer haeufigkeit;   /* von inout.pas vorlaeufig */

g_type function_g;   /* von knuthbend.pas */

integer mark_zaehler;



print_crit(outfile)
   FILE *outfile;
{
   fprintf(outfile,
           "       //////////////////////////////////////////////\n");
   fprintf(outfile,
           "                          ELIMINATED                 \n");
   fprintf(outfile,
           "       //////////////////////////////////////////////\n");
}  /** PRINT_CRIT **/


print_treffer(over, r1, r2, r3)
   wort over;
   regelmenge *r1;
   regelmenge *r2;
   regelmenge *r3;
{
   if (protocol_steps)
   {
      print_overlap(stdout, r1, r2);
      printf("\n");
      print_crit(stdout);
      print_overlap(temp_protocol, r1, r2);
      fprintf(temp_protocol, "\n");
      print_crit(temp_protocol);
   }
   if (norm_listing && protocol_steps)
   {
      printf("              %.*s\n", over.length, over.str);
      printf("              is reducible by\n");
      printf("              %.*s --> %.*s\n",
             r3->r.links.length, r3->r.links.str, r3->r.rechts.length,
             r3->r.rechts.str);
      printf("       //////////////////////////////////////////////\n");
      fprintf(temp_protocol, "              %.*s\n",
              over.length, over.str);
      fprintf(temp_protocol, "              is reducible by\n");
      fprintf(temp_protocol, "              %.*s --> %.*s\n",
              r3->r.links.length, r3->r.links.str,
              r3->r.rechts.length, r3->r.rechts.str);
      fprintf(temp_protocol,
        "       //////////////////////////////////////////////\n");
   }
   if (protocol_steps)
   {
      fprintf(temp_protocol, "\n\n");
      printf("\n\n");
   }

}  /** PRINT_TREFFER **/



mark_rule_pc_po(regel_x)
   regelmenge *regel_x;
{
   if (regel_x->r.links.length < 2)
      regel_x->pc_po_mark = true;
   else if (mark_zaehler % haeufigkeit == 0)
   {
      mark_zaehler = 1;
      regel_x->pc_po_mark = true;
      /*            writeln(regel^.r.links.str:regel^.r.links.length,'-->',regel^.r.rechts.str:regel^.r.rechts.length);*/
   }
   else
   {
      mark_zaehler++;
      regel_x->pc_po_mark = false;
   }
   /*

writeln('Soll Regel : ');
writeln(regel^.r.links.str:regel^.r.links.length,'-->',regel^.r.rechts.str:regel^.r.rechts.length);
writeln('markiert werden  j/n ?');
readln(jn);

if jn='j' then
      begin
      regel^.pc_po_mark := true;
      writeln('true');
      end
else
      begin
      regel^.pc_po_mark := false;
      writeln('false');
      end;
   */
}  /*mark_rule_pc_po*/


mark_rules_pc_po(regelmenge_x)
   regelmenge *regelmenge_x;
{
   regelmenge *hilf;

   hilf = regelmenge_x;
   while (hilf != NULL)
   {
      mark_rule_pc_po(hilf);
      hilf = hilf->next_x;
   }
   printf("rules marked\n");
}  /*mark_rules_pc_po*/





boolean criteria_mod(change, criteria, compare1, compare2,
                     menge_der_regeln, pos, len)
   boolean change;
   int criteria;
   regelmenge *compare1;
   regelmenge *compare2;
   regelmenge *menge_der_regeln;
   int pos;
   int len;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : STRATEGIE_MOD             **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : change           | Anzeige, ob compare1 mit compare2 **/
   /**                               | oder umgekehrt ueberlappt wird    **/
   /**              criteria         | 1:no 2:ka 3:wi 4:ku 5:op 6:po     **/
   /**              compare1         | Zeiger auf zu ueberlappende Regel **/
   /**                               | aeussere Schleife                 **/
   /**              compare2         | Zeiger auf zu ueberlappende Regel **/
   /**                               | innere Schleife                   **/
   /**              menge_der_regeln | Zeiger auf die gesamte Regelmenge **/
   /**              pos              | Ueberlappung: uv,vw -> uvw        **/
   /**                               | dann gibt pos die Pos. von v an   **/
   /**              len              | len = |v|                         **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /***********************************************************************/
   boolean result;
   boolean redbar;
   wort w1;
   wort w2;
   wort ov;
   regelmenge *zeiger;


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

   ov = conc1(substr1(w1, 1, pos - 1), w2);
   zeiger = menge_der_regeln;
   redbar = false;

   switch (criteria)
   {

    case 1:  /*no*/
      result = false;
      break;
      /*1*/

    case 2:  /*ka*/
      result = false;
      break;
      /*2*/

    case 3:
    case 4:  /*wi,ku*/
      while (zeiger != compare2 && !redbar)
      {
         redbar = (index1(ov, zeiger->r.links) != 0);
         if (!redbar)
            zeiger = zeiger->next_x;
      }
      if (redbar)
      {
         result = true;
         if (!change)
            print_treffer(ov, compare1, compare2, zeiger);
         else
            print_treffer(ov, compare2, compare1, zeiger);
      }
      else
      {  /* Sonderfall compare1,compare2 anwendbar */
         if (index1_s(ov, compare2->r.links, 2, pos - 1) != 0)
         {
            result = true;
            if (!change)
               print_treffer(ov, compare1, compare2, compare2);
            else
               print_treffer(ov, compare2, compare1, compare2);
         }
         else
            result = false;
      }
      break;
      /*3,4*/

    case 5:  /*op*/
      do
      {
         while (zeiger != NULL && !redbar)
         {
            redbar = (index1(ov, zeiger->r.links) != 0);
            if (!redbar)
               zeiger = zeiger->next_x;
         }
         if (zeiger == compare1 || zeiger == compare2)
         {
            redbar = false;
            zeiger = zeiger->next_x;
         }
      } while (!(redbar || zeiger == NULL));
      if (redbar)
      {
         result = true;
         if (!change)
            print_treffer(ov, compare1, compare2, zeiger);
         else
            print_treffer(ov, compare2, compare1, zeiger);
      }
      else
      {  /* Sonderfall compare1,compare2 anwendbar */
         if (compare1 != compare2)
         {  /*w1*/
            if (index1_s(ov, w1, 2, pos - 1) == 0)
            {  /*w2*/
               if (index1_s(ov, w2, 1, pos - 1) != 0)
               {
                  result = true;
                  if (!change)
                     print_treffer(ov, compare1, compare2, compare2);
                  else
                     print_treffer(ov, compare2, compare1, compare1);
               }
               else
                  result = false;
            }
            else
            {
               result = true;
               if (!change)
                  print_treffer(ov, compare1, compare2, compare1);
               else
               {

                  print_treffer(ov, compare2, compare1, compare2);
               }
            }
         }
         else
         {  /*w1=w2*/
            if (index1_s(ov, w1, 2, pos - 1) != 0)
            {
               result = true;
               if (!change)
                  print_treffer(ov, compare1, compare2, compare1);
               else
               {

                  print_treffer(ov, compare2, compare1, compare1);
               }
            }
            else
               result = false;
         }
      }
      break;
      /*5*/

    case 6:  /*po*/
      if (compare1->pc_po_mark || compare2->pc_po_mark)
         result = false;
      else
      {
         while (zeiger != NULL && !redbar)
         {
            if (zeiger->pc_po_mark)
               redbar = (index1(ov, zeiger->r.links) != 0);
            if (!redbar)
               zeiger = zeiger->next_x;
         }
         if (redbar)
         {
            result = true;
            print_treffer(ov, compare2, compare1, zeiger);
         }
         else
            result = false;
      }

      break;
      /*6*/



   }/*case*/



   return (result);
}  /*CRITERIA_MOD*/





boolean criteria_kb_overlap(change, criteria, compare1, compare2,
                            menge_der_regeln, pos, len)
   boolean change;
   int criteria;
   regelmenge *compare1;
   regelmenge *compare2;
   regelmenge *menge_der_regeln;
   int pos;
   int len;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : check_only_overlap        **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : change           | true: compare1 innere schleife    **/
   /**                               | false:compare1 aeussere schleife  **/
   /**              criteria         | 1:no 2:ka 3:wi 4:ku 5:op 6:po     **/
   /**              compare1         | Zeiger auf zu ueberl. Regel links **/
   /**              compare2         | Zeiger auf zu ueberl. Regel rechts**/
   /**              menge_der_regeln | Zeiger auf set_of_rules           **/
   /**              pos              | Ueberlappung: uv,vw -> uvw        **/
   /**                               | dann gibt pos die Pos. von v an   **/
   /**              len              | len = |v|                         **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /***********************************************************************/
   boolean result;
   boolean redbar;
   wort u;
   wort v;
   wort ru;
   wort rv;
   wort ov;
   integer q;
   regelmenge *zeiger;


   ov = conc1(substr1(compare1->r.links, 1, pos - 1),
              compare2->r.links);
   zeiger = menge_der_regeln;
   redbar = false;

   switch (criteria)
   {

    case 1:  /*no*/
      result = false;
      break;
      /*1*/

    case 2:  /*ka*/
      while (zeiger != NULL && !redbar)
      {
         redbar = (index1_s(ov, zeiger->r.links, pos + 1, ov.length)
                   != 0);
         if (!redbar)
            zeiger = zeiger->next_x;
      }
      if (redbar)
      {
         result = true;
         print_treffer(ov, compare1, compare2, zeiger);
      }
      else
         result = false;
      break;
      /*2*/

    case 3:  /*wi*/
      if (!change)
      {
         while (zeiger != compare2 && !redbar)
         {
            redbar = (index1_s(ov, zeiger->r.links,
                               pos - zeiger->r.links.length + 1,
                               pos) != 0);
            if (!redbar)
               zeiger = zeiger->next_x;
         }
      }
      else
      {
         while (zeiger != compare1 && !redbar)
         {
            redbar = (index1_s(ov, zeiger->r.links,
                               pos - zeiger->r.links.length + 1,
                               pos) != 0);
            if (!redbar)
               zeiger = zeiger->next_x;
         }
      }
      if (redbar)
      {
         result = true;
         print_treffer(ov, compare1, compare2, zeiger);
      }
      else if (compare1 == compare2)
      {
         if (index1_s(ov, compare1->r.links,
                      pos - compare1->r.links.length + 1,
                      pos - 1) > 1)
         {
            result = true;
            print_treffer(ov, compare1, compare2, compare1);
         }
         else
            result = false;
      }
      else
         result = false;
      break;
      /*3*/

    case 4:  /*ku*/
      if (compare1 == compare2)
      {
         if (index1_s(ov, compare1->r.links, 2, pos - 1) != 0)
         {
            result = true;
            print_treffer(ov, compare1, compare2, compare1);
         }
         else
            result = false;
      }
      else if (!change)
      {
         while (zeiger != compare2 && !redbar)
         {
            redbar = (index1(ov, zeiger->r.links) != 0);
            if (!redbar)
               zeiger = zeiger->next_x;
         }
         if (redbar)
         {
            result = true;
            print_treffer(ov, compare1, compare2, zeiger);
         }
         else
         {
            zeiger = zeiger->next_x;
            while (zeiger != compare1 && !redbar)
            {
               redbar = (index1_s(ov, zeiger->r.links,
                                  compare1->r.links.length + 1,
                                  ov.length) != 0);
               if (!redbar)
                  zeiger = zeiger->next_x;
            }
            if (redbar)
            {
               result = true;
               print_treffer(ov, compare1, compare2, zeiger);
            }
            else if (index1_s(ov, compare2->r.links, 2, pos - 1) != 0)
            {
               result = true;
               print_treffer(ov, compare1, compare2, zeiger);
            }
            else
               result = false;
         }
      }
      else
      {
         while (zeiger != compare1 && !redbar)
         {
            redbar = (index1(ov, zeiger->r.links) != 0);
            if (!redbar)
               zeiger = zeiger->next_x;
         }
         if (redbar)
         {
            result = true;
            print_treffer(ov, compare1, compare2, zeiger);
         }
         else
         {
            zeiger = zeiger->next_x;
            while (zeiger != compare2->next_x && !redbar)
            {
               redbar = (index1_s(ov, zeiger->r.links, 1,
                                  pos - zeiger->r.links.length) != 0);
               if (!redbar)
                  zeiger = zeiger->next_x;
            }
            if (redbar)
            {
               result = true;
               print_treffer(ov, compare1, compare2, zeiger);
            }
            else if (index1_s(ov, compare1->r.links, 2, pos - 1) != 0)
            {
               result = true;
               print_treffer(ov, compare1, compare2, zeiger);
            }
            else
               result = false;
         }
      }
      break;
      /*4*/

    case 5:  /*op*/

      u = compare1->r.links;
      ru = compare1->r.rechts;
      v = compare2->r.links;
      rv = compare2->r.rechts;

      no_ip_handling = true;

      while (zeiger != NULL && !redbar)
      {
         q = index1(ov, zeiger->r.links);
         while (q != 0 && !redbar)
         {
            redbar = ((q != 1 
               || memcmp(u.str, zeiger->r.links.str, sizeof(kurz_zkette)) != 0 
               || smaller(ord_type, zeiger->r.rechts, ru, function_g, 
                          syllable_table, menge_der_regeln) == 1)
               && (q != pos
               || memcmp(v.str, zeiger->r.links.str, sizeof(kurz_zkette)) != 0
               || smaller(ord_type, zeiger->r.rechts, rv, function_g, 
                     syllable_table, menge_der_regeln) == 1)
               && (q > u.length
               || q + zeiger->r.links.length < pos + v.length
               || q <= pos)
               && (q != 1 || zeiger->r.links.length <= pos
               || zeiger->r.links.length >= u.length));
            if (!redbar)
               q = index1_s(ov, zeiger->r.links, q + 1, ov.length);
         }
         if (!redbar)
            zeiger = zeiger->next_x;
      }
      if (redbar)
      {
         result = true;
         print_treffer(ov, compare1, compare2, zeiger);
      }
      else
         result = false;

      no_ip_handling = false;

      break;
      /*5*/

    case 6:  /*po*/
      if (compare1->pc_po_mark || compare2->pc_po_mark)
         result = false;
      else
      {
         while (zeiger != NULL && !redbar)
         {
            if (zeiger->pc_po_mark)
               redbar = (index1(ov, zeiger->r.links) != 0);
            if (!redbar)
               zeiger = zeiger->next_x;
         }
         if (redbar)
         {
            result = true;
            print_treffer(ov, compare1, compare2, zeiger);
         }
         else
            result = false;
      }
      break;
      /*6*/



   }/*case*/


   return (result);
}  /*CRITERIA_KB_OVERLAP*/




boolean criteria_kb_in(change, criteria, compare1, compare2,
                       menge_der_regeln, pos, len)
   boolean change;
   int criteria;
   regelmenge *compare1;
   regelmenge *compare2;
   regelmenge *menge_der_regeln;
   int pos;
   int len;
{

   /***********************************************************************/
   /**                                                                   **/
   /** level : 0                   called_by : check_only_in             **/
   /**                                                                   **/
   /** parameters :                                                      **/
   /** ----------                                                        **/
   /**      -ref. :                                                      **/
   /**                                                                   **/
   /**      -val. : change           | true: compare1 innere schleife    **/
   /**                               | false:compare1 aeussere schleife  **/
   /**              criteria         | 1:no 2:ka 3:wi 4:ku 5:op 6:po     **/
   /**              compare1         | Zeiger auf zu ueberl. Regel (TW)  **/
   /**              compare2         | Zeiger auf zu ueberl. Regel (W)   **/
   /**              menge_der_regeln | Zeiger auf set_of_rules           **/
   /**              pos              | Ueberlappung: w2'w1w2''           **/
   /**                               | dann gibt pos die Pos. von w1 an  **/
   /**              len              | len = |w1|                        **/
   /**                                                                   **/
   /**     -glob. :                                                      **/
   /**                                                                   **/
   /**                                                                   **/
   /** description :                                                     **/
   /** -----------                                                       **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /**                                                                   **/
   /***********************************************************************/
   boolean result;
   boolean redbar;
   boolean r_kleiner_ru;
   boolean r_kleiner_rv;
   wort u;
   wort v;
   wort ru;
   wort rv;
   wort ov;
   integer q;
   regelmenge *zeiger;


   ov = compare2->r.links;
   zeiger = menge_der_regeln;
   redbar = false;

   switch (criteria)
   {

    case 1:  /*no*/
      result = false;
      break;
      /*1*/

    case 2:  /*ka*/
      while (zeiger != NULL && !redbar)
      {
         redbar = (index1_s(ov, zeiger->r.links, pos + 1, ov.length)
                   != 0);
         if (!redbar)
            zeiger = zeiger->next_x;
      }
      if (redbar)
      {
         result = true;
         print_treffer(ov, compare2, compare1, zeiger);
      }
      else
         result = false;
      break;
      /*2*/

    case 3:  /*wi*/
      if (!change)
      {
         while (zeiger != compare2 && !redbar)
         {
            redbar = (index1_s(ov, zeiger->r.links,
                               pos - zeiger->r.links.length + 1,
                               pos) != 0);
            if (!redbar)
               zeiger = zeiger->next_x;
         }
      }
      else
      {
         while (zeiger != compare1 && !redbar)
         {
            redbar = (index1_s(ov, zeiger->r.links,
                               pos - zeiger->r.links.length + 1,
                               pos) != 0);
            if (!redbar)
               zeiger = zeiger->next_x;
         }
      }
      if (redbar)
      {
         result = true;
         print_treffer(ov, compare2, compare1, zeiger);
      }
      else
         result = false;
      break;
      /*3*/

    case 4:  /*ku*/
      if (!change)
      {
         while (zeiger != compare2 && !redbar)
         {
            redbar = (index1(ov, zeiger->r.links) != 0);
            if (!redbar)
               zeiger = zeiger->next_x;
         }
         if (redbar)
         {
            result = true;
            print_treffer(ov, compare2, compare1, zeiger);
         }
         else
         {
            zeiger = zeiger->next_x;
            while (zeiger != compare1 && !redbar)
            {
               redbar = (index1_s(ov, zeiger->r.links, 1,
                                  pos - zeiger->r.links.length) != 0
                         || index1_s(ov, zeiger->r.links,
                                     pos + compare1->r.links.length,
                                     ov.length) != 0);
               if (!redbar)
                  zeiger = zeiger->next_x;
            }
            if (redbar)
            {
               result = true;
               print_treffer(ov, compare2, compare1, zeiger);
            }
            else if (index1_s(ov, compare1->r.links, 1,
                              pos - compare1->r.links.length) != 0)
            {
               result = true;
               print_treffer(ov, compare2, compare1, compare1);
            }
            else
               result = false;
         }
      }
      else
      {
         while (zeiger != compare1 && !redbar)
         {
            redbar = (index1(ov, zeiger->r.links) != 0);
            if (!redbar)
               zeiger = zeiger->next_x;
         }
         if (redbar)
         {
            result = true;
            print_treffer(ov, compare2, compare1, zeiger);
         }
         else if (index1_s(ov, compare1->r.links, 1, pos - 1) != 0)
         {
            result = true;
            print_treffer(ov, compare2, compare1, compare1);
         }
         else
            result = false;
      }
      break;
      /*4*/

    case 5:  /*op*/

      u = compare2->r.links;
      ru = compare2->r.rechts;
      v = compare1->r.links;
      rv = compare1->r.rechts;

      no_ip_handling = true;

      while (zeiger != NULL && !redbar)
      {
         r_kleiner_ru = (smaller(ord_type, zeiger->r.rechts, ru,
                                 function_g, syllable_table,
                                 menge_der_regeln) == 1);
         r_kleiner_rv = (smaller(ord_type, zeiger->r.rechts, rv,
                                 function_g, syllable_table,
                                 menge_der_regeln) == 1);
         q = index1_s(ov, zeiger->r.links, 1, pos);
         while (q != 0 && !redbar)
         {
            redbar =
              ((memcmp(u.str, zeiger->r.links.str, sizeof(kurz_zkette)) != 0
                || r_kleiner_ru)
               && (memcmp(u.str, v.str, sizeof(kurz_zkette)) != 0
                || (memcmp(u.str, zeiger->r.links.str, sizeof(kurz_zkette)) == 0
                       && r_kleiner_ru && r_kleiner_rv))
               && (pos != q || memcmp(u.str, v.str, sizeof(kurz_zkette)) == 0
                   || v.length < zeiger->r.links.length
                   || (v.length == zeiger->r.links.length
                       && r_kleiner_rv))
               && (q >= pos
                 || memcmp(u.str, zeiger->r.links.str, sizeof(kurz_zkette)) == 0
                 || q + zeiger->r.links.length < pos
                 || v.length + pos - q < u.length));
            if (!redbar)
               q = index1_s(ov, zeiger->r.links, q + 1, pos);
         }
         if (!redbar)
            zeiger = zeiger->next_x;
      }
      if (redbar)
      {
         result = true;
         print_treffer(ov, compare2, compare1, zeiger);
      }
      else
         result = false;

      no_ip_handling = false;

      break;
      /*5*/


    case 6:  /*po*/
      if (compare1->pc_po_mark || compare2->pc_po_mark)
         result = false;
      else
      {
         while (zeiger != NULL && !redbar)
         {
            if (zeiger->pc_po_mark)
               redbar = (index1(ov, zeiger->r.links) != 0);
            if (!redbar)
               zeiger = zeiger->next_x;
         }
         if (redbar)
         {
            result = true;
            print_treffer(ov, compare2, compare1, zeiger);
         }
         else
            result = false;
      }
      break;
      /*6*/




   }/*case*/


   return (result);
}  /*CRITERIA_KB_IN*/







/* End. */
