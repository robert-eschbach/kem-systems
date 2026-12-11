/* Output from p2c, the Pascal-to-C translator */
/* From input file "overlap.pas" */


/*
[environment('OVERLAP.PEN'),inherit('Dekl.pen')]
*/


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"
#include "zkette.inc"
#include "criteria.inc"
#include "speicher.inc"




#define MAXLENGTH       MAXLENG   /* maximale wortlaenge */


wort word1;
wort word2;
regelmenge *r1;
regelmenge *r2;
regelmenge *paarliste;
integer anz;
integer elim_time;

char pair_criteria;   /* von inout.pas */
integer number_elim_pairs;   /* von inout.pas */
boolean minimize_rules;   /* von inout.pas */
integer all_elim_time;   /* von inout.pas */


extern int clock_x();


/* von inout.pas */




/* Die Funktion eq testet zwei Woerter vom
   Typ Varying auf Gleichheit                 */


boolean eq(w1, w2)
   wort w1;
   wort w2;
{
   /* of eq */
   if (w1.length != w2.length)
      return (false);
   else
      return (memcmp(w1.str, w2.str, sizeof(kurz_zkette)) == 0);
}






/* ds_n_rest liefert den tail eines wortes ab dem n-ten buchstaben */


wort ds_n_rest(word1, n)
   wort word1;
   int n;
{
   wort result;
   integer laenge;
   integer lw1;

   lw1 = word1.length;
   laenge = lw1 - n + 1;

   if (n <= lw1)
      return (substr1(word1, n, laenge));
   memcpy(result.str,
     "                                                                                                                                                                                                                                                               ",
     sizeof(zkette));
   result.length = 0;
   return (result);
}




/* die funktion most_left_position bestimmt die stelle im wort1, ab der
   fruehestens eine ueberlappung mit wort2 moeglich ist                */


int most_left_position(w1, w2)
   wort w1;
   wort w2;
{
   if (w1.length <= w2.length)
      return (2);
   else
      return (w1.length - w2.length + 2);
}



/* MATCH_CH LIEFERT DAS SUFFIX VON WORD1 AB
   DEM ERSTEN AUFTRETEN DES BUCHSTABEN CH.
   TRITT CH NICHT IN WORD1 AUF SO WIRD DAS
   LEERE WORT GELIEFERT                    */


wort match_ch(word1, ch)
   wort word1;
   char ch;
{
   wort result;
   integer i;
   integer laenge;
   boolean found;

   /* OF MATCH_CH */
   i = 1;
   found = false;
   laenge = word1.length;
   while (!(i > laenge || found))
   {
      if (word1.str[i - 1] == ch)
         found = true;
      else
         i++;
   }
   if (found)
      return (substr1(word1, i, laenge - i + 1));
   memcpy(result.str,
     "                                                                                                                                                                                                                                                               ",
     sizeof(zkette));
   result.length = 0;
   return (result);


}





/* generate_critical_pair erzeugt mit w1=uv w2=vw und
   length = |v|  das paar (u_dollar_v_dollar_w,v)                      */


regelmenge *generate_critical_pair_overlap(r1, r2, pos, length)
   regelmenge *r1;
   regelmenge *r2;
   int pos;
   int length;
{
   regelmenge *result;
   regelmenge *r3;
   wort w1;
   wort w2;


   /* of generate_critical_pair_overlap */
   w1 = r1->r.links;
   w2 = r2->r.links;
   neu(&r3);
   r3->r.links = conc1(r1->r.rechts, ds_n_rest(w2, length + 1));
   r3->r.rechts = conc1(substr1(w1, 1, pos - 1), r2->r.rechts);
   r3->nr = r1->nr * 10000 + r2->nr;
   r3->next_x = NULL;
   if (!eq(r3->r.links, r3->r.rechts))
      return (r3);
   number_elim_pairs++;
   result = NULL;
   frei(r3);
   return (result);
}



regelmenge *generate_critical_pair_in(r1, r2, pos, length)
   regelmenge *r1;
   regelmenge *r2;
   int pos;
   int length;
{
   regelmenge *result;
   regelmenge *r3;
   wort w2;

   w2 = r2->r.links;
   neu(&r3);
   r3->r.links = conc1(conc1(substr1(w2, 1, pos - 1), r1->r.rechts),
                       ds_n_rest(w2, pos + length));
   r3->r.rechts = r2->r.rechts;
   r3->nr = r1->nr * 10000 + r2->nr;
   r3->next_x = NULL;
   if (!eq(r3->r.links, r3->r.rechts))
      return (r3);
   number_elim_pairs++;
   result = NULL;
   frei(r3);
   return (result);
}  /* of generate_critical_pair_in */



/* DIESE FUNKTION ERSTELLT EINE LISTE ALLER
   KRITISCHEN PAARE , IN WELCHEN W1 EIN
   ECHTES TEILWORT VON W2 IST - EBENFALLS
   UNTER DER VORAUSSETZUNG |W1|<=|W2|     */


regelmenge *check_only_in(change, r1, r2, menge_der_regeln)
   boolean change;
   regelmenge *r1;
   regelmenge *r2;
   regelmenge *menge_der_regeln;
{
   integer i;
   wort w1;
   wort w2;
   regelmenge *liste;
   regelmenge *help;
   integer length_of_w1;
   int forlim;
   wort subwort;

   /* OF CHECK_ONLY_IN */
   w1 = r1->r.links;
   w2 = r2->r.links;
   liste = NULL;
   length_of_w1 = w1.length;
   forlim = w2.length - length_of_w1 + 1;
   for (i = 1; i <= forlim; i++)
   {
      subwort = substr1( w2, i, length_of_w1 );
      if ( memcmp(w1.str, subwort.str, sizeof(kurz_zkette) ) == 0)
      {
         if (pair_criteria != 1)
         {
            elim_time = clock_x();
            if (criteria_kb_in(change, pair_criteria, r1, r2,
                               menge_der_regeln, i, length_of_w1))
            {
               elim_time = clock_x() - elim_time;
               all_elim_time += elim_time;
               help = NULL;
               number_elim_pairs++;
            }
            else
            {
               elim_time = clock_x() - elim_time;
               all_elim_time += elim_time;
               help = generate_critical_pair_in(r1, r2, i,
                                                length_of_w1);
            }
         }
         else
            help = generate_critical_pair_in(r1, r2, i, length_of_w1);

         if (help != NULL)
         {
            help->next_x = liste;
            liste = help;
         }
      }
   }
   return (liste);
}






/* die funktion check_only_overlap prueft, ob sich w1 und w2 ueberlappen,
   d. h. ob es ein suffix von w1 gibt, welches zugleich praefix von w2
   ist und liefert eine liste aller moeglichen ueberlappungen           */


regelmenge *check_only_overlap(change, r1, r2, menge_der_regeln)
   boolean change;
   regelmenge *r1;
   regelmenge *r2;
   regelmenge *menge_der_regeln;
{
   regelmenge *liste;
   regelmenge *help;
   wort w1;
   wort w2;
   wort w3;
   integer lw1;
   integer lw3;
   boolean hilf;
   wort subwort;

   liste = NULL;
   w1 = r1->r.links;
   w2 = r2->r.links;
   lw1 = w1.length;
   w3 = ds_n_rest(w1, most_left_position(w1, w2));

   while (w3.length != 0)
   {
      w3 = match_ch(w3, *w2.str);
      lw3 = w3.length;
      if (lw3 != 0)
      {
         subwort = substr1( w2, 1, lw3 );
         if ( memcmp( w3.str, subwort.str, sizeof( kurz_zkette ) ) == 0)
         {
            if (pair_criteria != 1)
            {
               elim_time = clock_x();
               if (minimize_rules)
               {
                  if (change)
                     hilf = criteria_mod(true, pair_criteria, r2, r1,
                                         menge_der_regeln,
                                         lw1 - lw3 + 1, lw3);
                  else
                     hilf = criteria_mod(false, pair_criteria, r1, r2,
                                         menge_der_regeln,
                                         lw1 - lw3 + 1, lw3);
               }
               else
                  hilf = criteria_kb_overlap(change, pair_criteria,
                                             r1, r2, menge_der_regeln,
                                             lw1 - lw3 + 1, lw3);
               elim_time = clock_x() - elim_time;
               all_elim_time += elim_time;
               if (hilf)
               {
                  help = NULL;
                  number_elim_pairs++;
               }
               else
                  help = generate_critical_pair_overlap(r1, r2,
                      lw1 - lw3 + 1, lw3);
            }
            else
               help = generate_critical_pair_overlap(r1, r2,
                   lw1 - lw3 + 1, lw3);

            if (help != NULL)
            {
               help->next_x = liste;
               liste = help;
            }
         }
         if (lw3 > 1)
            w3 = substr1(w3, 2, lw3 - 1);
         else
         {
            memcpy(w3.str,
              "                                                                                                                                                                                                                                                               ",
              sizeof(zkette));
            w3.length = 0;
         }
      }
   }

   return (liste);
}





/* die funktion check liefert eine liste aller
   kritischen paare mithilfe von check_only_in
   und check_only_overlap                      */


regelmenge *check(r1, r2, menge_der_regeln)
   regelmenge *r1;
   regelmenge *r2;
   regelmenge *menge_der_regeln;
{
   regelmenge *hpair1;
   regelmenge *hpair2;
   regelmenge *hpair3;

   /* of check */
   hpair1 = check_only_overlap(false, r1, r2, menge_der_regeln);
   if (r1->nr != r2->nr)
   {
      hpair2 = check_only_overlap(true, r2, r1, menge_der_regeln);

      hpair3 = hpair1;
      if (hpair3 == NULL)
         hpair1 = hpair2;
      else
      {
         while (hpair3->next_x != NULL)
            hpair3 = hpair3->next_x;
         hpair3->next_x = hpair2;
      }

      if (minimize_rules)
         hpair2 = NULL;
      else if (r1->r.links.length > r2->r.links.length)
         hpair2 = check_only_in(true, r2, r1, menge_der_regeln);
      else
         hpair2 = check_only_in(false, r1, r2, menge_der_regeln);

      hpair3 = hpair1;
      if (hpair3 == NULL)
         hpair1 = hpair2;
      else
      {
         while (hpair3->next_x != NULL)
            hpair3 = hpair3->next_x;
         hpair3->next_x = hpair2;
      }
   }

   return (hpair1);

}





/* die prozedur generate_all_critical_pairs erzeugt alle
   moeglichen kritischen paare der beiden regelmengen rm1
   und rm2 indem es fuer das vollstaendige kartesische
   produkt die funktion check aufruft.
   Der Algorithmus bricht vorzeitig ab,falls die Anzahl
   aller bisher gebildeten kritischen Paare eine gegebene
   Obergrenze ueberschreitet.
   menge_der_regeln ist ein Zeiger auf set_of_rules.
   Das Flag init gibt an,ob die Regelmengen rm1 und rm2
   gleich - bei der Initialisierung -  oder disjunkt
   - beim Hinzufuegen neuer Regeln -  sind                */



generate_all_critical_pairs(rm1, rm2, menge_der_regeln,
                            anzahl_der_kritischen_paare, obergrenze,
                            init, critical_pair_list, plus_overlap)
   regelmenge *rm1;
   regelmenge *rm2;
   regelmenge *menge_der_regeln;
   int *anzahl_der_kritischen_paare;
   int obergrenze;
   boolean init;
   regelmenge **critical_pair_list;
   int *plus_overlap;
{
   regelmenge *ende;
   regelmenge *help;

   /* of generate_all_critical_pairs */
   *anzahl_der_kritischen_paare = 0;
   *critical_pair_list = NULL;
   ende = NULL;



   while (rm1 != NULL && *anzahl_der_kritischen_paare < obergrenze)
   {
      if (!eq(rm1->r.links, rm1->r.rechts))
      {
         help = rm2;

         while (help != rm1->next_x
                && *anzahl_der_kritischen_paare < obergrenze)
         {
            if (!eq(help->r.links, help->r.rechts))
            {
               if (ende != NULL)
               {
                  ende->next_x = check(rm1, help, menge_der_regeln);

                  if (rm1->marked || help->marked)
                     (*plus_overlap)++;

                  while (ende->next_x != NULL)
                  {
                     (*anzahl_der_kritischen_paare)++;
                     ende = ende->next_x;
                  }
               }
               else
               {
                  *critical_pair_list = check(rm1, help,
                                              menge_der_regeln);
                  ende = *critical_pair_list;

                  if (rm1->marked || help->marked)
                     (*plus_overlap)++;

                  if (ende != NULL)
                  {
                     while (ende->next_x != NULL)
                     {
                        (*anzahl_der_kritischen_paare)++;
                        ende = ende->next_x;
                     }
                     (*anzahl_der_kritischen_paare)++;
                  }
               }

            }
            help = help->next_x;
         }

      }
      rm1 = rm1->next_x;
   }


}



/* End. */
