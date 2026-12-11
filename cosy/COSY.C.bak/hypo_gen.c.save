/* Output from p2c, the Pascal-to-C translator */
/* From input file "hypo_gen.pas" */


#include "p2c.h"
#include "p2clib.inc"
#include "prakt.inc"
#include "dekl.inc"
#include "inout.inc"
#include "speicher.inc"
#include "faktor.inc"



t_exp_struktur exp_struktur;
    /*hier werden die Faktorisierungs-Sequenzen*/
/*von compare-factors global gepeichert*/
t_reg *hypo_passt = NULL;
t_reg *mischf_passt = NULL;
number_list *nix_passt = NULL;
integer act_anz_exp;
integer act_trenner;

t_hypothesis act_hypothesis = { NULL, false, 0, NULL, NULL, 0, 0, NULL };
/*hier werden die aktuellen Hypothesen*/
/*gespeichert*/

t_hypothesis *hypo_list = NULL;


scan_number_hypo(ini_, pos, length, number, ok)
   field ini_;
   range *pos;
   range length;
   int *number;
   boolean *ok;
{  /**SCAN_NUMBER**/
   /***********************************************************************/
   /**                                                                   **/
   /** description : SCAN_NUMBER liest in ini ab pos eine positive ganze **/
   /** -----------   Zahl. Das Ende der Zahl muss durch ',' oder ')'     **/
   /**               oder EOL gekennzeichnet sein.                       **/
   /**                                                                   **/
   /***********************************************************************/
   field ini;
   range i;

   memcpy(ini, ini_, sizeof(field));
   *ok = true;
   (*pos)++;
   i = *pos;
   while (i <= length && ini[i - 1] != ',' && ini[i - 1] != ')' && *ok)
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





standardize_input_hypo(ini, length)
   field ini;
   range *length;
{  /**STANDARDIZE_INPUT**/
   /***********************************************************************/
   /**                                                                   **/
   /** description : STANDARDIZE_INPUT entfernt blanks aus ini und       **/
   /** -----------   wandelt Gross- in Kleinbuchstaben um.               **/
   /**                                                                   **/
   /***********************************************************************/
   range n;
   range i;


   n = MAXLENG + 1;
   while (n > 1 && ini[n - 1] == ' ')
      n--;
   *length = 1;
   i = 1;
   while (i <= n)
   {
      if (ini[i - 1] != ' ')
      {
         if (isupper(ini[i - 1]))
            ini[*length - 1] = _tolower(ini[i - 1]);
         else
            ini[*length - 1] = ini[i - 1];
         i++;
         (*length)++;
      }
      else
         i++;
   }

}  /**STANDARDIZE_INPUT**/



search_block(nr, bl)
   int nr;
   t_mf_block **bl;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : search_block sucht in der Blockliste bl nach einem  **/
   /** -----------   Block mit Nummer nr. Wird ein solcher gefunden,     **/
   /**               zeigt bl am Ende darauf, sonst ist bl nil.          **/
   /**                                                                   **/
   /***********************************************************************/
   boolean weiter;

   *bl = exp_struktur.first_block;
   weiter = true;
   while (*bl != NULL && weiter)
   {
      if ((*bl)->block_nr == nr)
         weiter = false;
      else
         *bl = (*bl)->next_x;
   }

}  /*search_block*/


mark_rules(numbers, bl, ok)
   number_list *numbers;
   t_mf_block *bl;
   boolean *ok;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : mark_rules markiert 'Regeln' in dem Block auf den   **/
   /** -----------   bl zeigt. Ist numbers nil, so werden alle Regeln    **/
   /**               markiert, ansonsten nur diejenigen, deren Nummern   **/
   /**               in numbers angegeben sind.                          **/
   /**               ok wird true gesetzt, falls mindestens eine Regel   **/
   /**               markiert wird, sonst false.                         **/
   /**                                                                   **/
   /***********************************************************************/
   boolean weiter;
   t_reg *rg;

   *ok = false;
   if (numbers == NULL)
   {
      rg = bl->first_reg;
      while (rg != NULL)
      {
         *ok = true;
         rg->marke = true;
         rg = rg->next_x;
      }
   }
   else
   {
      rg = bl->first_reg;
      while (rg != NULL)
      {
         rg->marke = false;
         rg = rg->next_x;
      }
      while (numbers != NULL)
      {
         rg = bl->first_reg;
         weiter = true;
         while (rg != NULL && weiter)
         {
            if (rg->lfd_nr == numbers->number)
               weiter = false;
            else
               rg = rg->next_x;
         }
         if (rg == NULL)
            printf("\n\n--->> There is no Line with Number: %12d\n\n\n",
                   numbers->number);
         else
         {
            *ok = true;
            rg->marke = true;
         }
         numbers = numbers->next_x;
      }
   }

}  /*mark_rules*/



delete_all_other_blocks(bl)
   t_mf_block *bl;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : In exp_struktur werden alle Bloecke ausser dem-     **/
   /** -----------   jenigen, auf den bl zeit, geloescht.                **/
   /**               first_block, act_block und act_reg werden angepasst.**/
   /**               Ausserdem werden alle Regeln in bl, die nicht       **/
   /**               markiert sind, geloescht.                           *]
{*                                                                   **/
   /***********************************************************************/
   t_mf_block *bl1;
   t_mf_block *bl2;
   t_reg *h_rg;
   t_reg *rg;

   bl->block_nr = 1;
   bl1 = exp_struktur.first_block;
   while (bl1 != NULL)
   {
      if (bl != bl1)
      {
         bl2 = bl1;
         bl1 = bl1->next_x;
         frei_t_reg_liste(&(bl2->first_reg));
         frei_t_mf_block(bl2);
      }
      else
         bl1 = bl1->next_x;
   }
   bl->next_x = NULL;

   neu_t_reg(&rg);
   rg->next_x = bl->first_reg;
   bl->first_reg = rg;
   while (rg->next_x != NULL)
   {
      if (rg->next_x->marke)
         rg = rg->next_x;
      else
      {
         h_rg = rg->next_x;
         rg->next_x = h_rg->next_x;
         frei_t_reg(h_rg);
      }
   }
   rg = bl->first_reg;
   bl->first_reg = bl->first_reg->next_x;
   frei_t_reg(rg);

   exp_struktur.first_block = bl;
   exp_struktur.act_block = bl;
   rg = bl->first_reg;
   if (rg != NULL)
   {
      while (rg->next_x != NULL)
         rg = rg->next_x;
   }
   exp_struktur.act_reg = rg;

}  /*delete_all_other_blocks*/







expect_ei(ini_, length, pos, ok)
   field ini_;
   range length;
   range *pos;
   boolean *ok;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : In ini wird ab pos ein Ausdruck der Form            **/
   /** -----------   'e<zahl>,' oder 'e<zahl>)' erwartet. Kommt er vor,  **/
   /**               ist ok=true , sonst ok=false.                       **/
   /**                                                                   **/
   /***********************************************************************/
   field ini;

   memcpy(ini, ini_, sizeof(field));
   while (*pos <= length && ini[*pos - 1] != ')' && *ok)
   {
      if (ini[*pos - 1] == 'e')
      {
         (*pos)++;
         while (*pos <= length && isdigit(ini[*pos - 1]))
            (*pos)++;
         if (*pos <= length && ini[*pos - 1] == ',')
            (*pos)++;
         else if (ini[*pos - 1] != ')')
            *ok = false;
      }
      else
         *ok = false;
   }
   if (*pos <= length && ini[*pos - 1] == ')')
      *ok = true;
   else
      *ok = false;
}



boolean check_syntax(ini_, length)
   field ini_;
   range length;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : In ini wird die Spezifikation eines Funktionstyps   **/
   /** -----------   auf syntaktische Korrektheit gecheckt. Korrekt ist  **/
   /**               ein Ausdruck der Form:                              **/
   /**                 f(ei,ej,..,en)->(eo,ep,..,eq)                     **/
   /**               wobei 'i,j,n,o,e,q' fuer beliebige positive Zahlen  **/
   /**               stehen, 'f' weggelassen werden kann und '->' durch  **/
   /**               beliebige Zeichen (oder garkeins) ersetzt werden    **/
   /**               kann.                                               **/
   /**                                                                   **/
   /***********************************************************************/
   field ini;
   range pos;
   boolean ok;

   memcpy(ini, ini_, sizeof(field));
   ok = true;
   if (*ini == 'f')
      pos = 2;
   else
      pos = 1;
   if (ini[pos - 1] == '(')
   {
      pos++;
      expect_ei(ini, length, &pos, &ok);
      if (ok)
      {
         if (ini[pos - 1] == ')')
         {
            while (pos <= length && ini[pos - 1] != '(')
               pos++;
            if (ini[pos - 1] == '(')
            {
               pos++;
               expect_ei(ini, length, &pos, &ok);
               if (ok)
               {
                  if (ini[pos - 1] != ')')
                     ok = false;
               }
            }
         }
         else
            ok = false;
      }
   }
   else
      ok = false;

   return (ok);
}



scan_function_type(args, ergs, anz_args, anz_ergs, max_exp, ok)
   number_list **args;
   number_list **ergs;
   int *anz_args;
   int *anz_ergs;
   int max_exp;
   boolean *ok;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Ueber Tastatur wird die Spezifikation eines         **/
   /** -----------   Funktionstyps erwartet.                             **/
   /**               Eingabe: max_exp: Nummer des groessten zulaessigen  **/
   /**                                 Exponenten                        **/
   /**               Ausgabe: ergs: Liste der Nummern der Eingabe-Exp.   **/
   /**                        args: Liste der Nummern der Ausgabe-Exp.   **/
   /**                        anz_ergs: Anzahl der Eingabe-Exp.          **/
   /**                        anz_args: Anzahl der Ausgabe-Exp.          **/
   /**                                                                   **/
   /***********************************************************************/
   field ini;
   range length;
   range pos;
   integer nr;
   number_list *h_nr;
   boolean ok1;
   boolean ok2;


   *args = NULL;
   *anz_args = 0;
   *ergs = NULL;
   *anz_ergs = 0;
   *ok = true;

   do
   {
      memcpy(ini,
        "                                                                                                                                                                                                                                                                ",
        sizeof(field));
      printf("Funktions-Typ: (f(e1,e2,...,en)-->(e1,e2,...,em)) ");
      P_readlnpaoc(stdin, ini, sizeof(field));
      standardize_input_hypo(ini, &length);
      ok1 = check_syntax(ini, length);
      if (ok1)
      {
         /*args*/
         pos = 1;
         do
         {
            while (ini[pos - 1] != 'e' && ini[pos - 1] != ')')
               pos++;
            if (ini[pos - 1] == 'e')
            {
               scan_number_hypo(ini, &pos, length, &nr, &ok2);
               if (ok2)
               {
                  if (nr <= max_exp)
                  {   /*und nicht drin*/
                     if (*args == NULL)
                     {
                        *args = (number_list *)malloc(sizeof(number_list));
                        h_nr = *args;
                     }
                     else
                     {
                        h_nr->next_x = (number_list *)
                                       malloc(sizeof(number_list));
                        h_nr = h_nr->next_x;
                     }
                     h_nr->number = nr;
                     h_nr->next_x = NULL;
                     (*anz_args)++;
                  }
                  else
                     printf(
                       "\n--->>  e%d   No such exponent available\n\n",
                       nr);
               }
            }
         } while (ini[pos - 1] != ')');

         /*ergs*/
         pos++;
         do
         {
            while (ini[pos - 1] != 'e' && ini[pos - 1] != ')')
               pos++;
            if (ini[pos - 1] == 'e')
            {
               scan_number_hypo(ini, &pos, length, &nr, &ok2);
               if (ok2)
               {
                  if (nr <= max_exp)
                  {   /*und nicht drin*/
                     if (*ergs == NULL)
                     {
                        *ergs = (number_list *)malloc(sizeof(number_list));
                        h_nr = *ergs;
                     }
                     else
                     {
                        h_nr->next_x = (number_list *)
                                       malloc(sizeof(number_list));
                        h_nr = h_nr->next_x;
                     }
                     h_nr->number = nr;
                     h_nr->next_x = NULL;
                     (*anz_ergs)++;
                  }
                  else
                     printf("\nNo such exponent available\n\n");
               }
            }
         } while (ini[pos - 1] != ')');
      }
      else
         printf("Syntax-Fehler\n");

   } while (!ok1);
}  /*scan_function_type*/


int ggt(p_x, q)
   int p_x;
   int q;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Zu p und q wird der groesste gemeinsame Teiler      **/
   /** -----------   berechnet.                                          **/
   /**                                                                   **/
   /***********************************************************************/
   p_x = abs(p_x);
   q = abs(q);
   while (p_x != 0 && q != 0)
   {
      if (p_x > q)
         p_x %= q;
      else
         q %= p_x;
   }
   if (p_x == 0)
      return (q);
   else
      return (p_x);
}


kuerze(p_x, q)
   int *p_x;
   int *q;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Der Bruch p/q wird gekuerzt, so dass ggT(p,q)=1     **/
   /** -----------   bzw. p=q=0 und q>=0 ist.                            **/
   /**                                                                   **/
   /***********************************************************************/
   integer g;

   if (*p_x == 0)
      *q = 0;
   else
   {
      g = ggt(*p_x, *q);
      *p_x /= g;
      *q /= g;
      if (*q < 0)
      {
         *p_x = -*p_x;
         *q = -*q;
      }
   }
}



zwei_punkte_gleichung(bl, x, y, d_x, d_y, p_x, q, ok)
   t_mf_block *bl;
   int x;
   int y;
   int *d_x;
   int *d_y;
   int *p_x;
   int *q;
   boolean *ok;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Die Prozedur sucht sich nach Moeglichkeit 2         **/
   /** -----------   markierte Regeln (r1,r2) in bl und legt dann durch  **/
   /**               Punkte (r1.exp[x],r1.exp[y]) und                    **/
   /**               (r2.exp[x],r2.exp[y]) eine Gerade:                  **/
   /**               ey = d_x/d_y*ex + p/q                               **/
   /**               Findet sie nur einen x-Wert, liefert sie eine       **/
   /**               Konstante ey = p/q.                                 **/
   /**                                                                   **/
   /***********************************************************************/
   integer x1;
   integer x2;
   integer y1;
   integer y2;
   integer h1;
   integer h2;
   t_reg *rg;
   boolean stop;

   *ok = true;
   if (bl != NULL)
   {
      rg = bl->first_reg;
      while (rg != NULL && rg->marke == false)
         rg = rg->next_x;
      if (rg != NULL)
      {
         x1 = rg->exp[x - 1];
         y1 = rg->exp[y - 1];
         rg = rg->next_x;
         stop = false;
         do
         {
            while (rg != NULL && rg->marke == false)
               rg = rg->next_x;
            if (rg != NULL)
            {
               if (rg->exp[x - 1] != x1)
               {
                  x2 = rg->exp[x - 1];
                  y2 = rg->exp[y - 1];
                  stop = true;
               }
               else
                  rg = rg->next_x;
            }
         } while (!(rg == NULL || stop));
         if (stop)
         {
            *d_x = x2 - x1;
            *d_y = y2 - y1;
            if (*d_y != 0)
            {
               h1 = y1 * *d_x;
               h2 = *d_y * x1;
               *p_x = h1 - h2;
               *q = *d_x;
               kuerze(d_y, d_x);
               kuerze(p_x, q);
            }
            else
            {  /*beide y-Werte gleich*/
               *d_x = 0;
               *p_x = y1;
               if (*p_x == 0)
                  *q = 0;
               else
                  *q = 1;
            }
         }
         else
         {  /*nur ein x-Wert*/
            *d_x = 0;
            *d_y = 0;
            *p_x = y1;
            if (*p_x == 0)
               *q = 0;
            else
               *q = 1;
         }
      }
      else
         *ok = false;
   }
   else
      *ok = false;
}  /*zwei_punkte_gleichung*/





test_zwei_punkte_gleichung(bl, x, y, d_x, d_y, p_x, q, ok)
   t_mf_block *bl;
   int x;
   int y;
   int d_x;
   int d_y;
   int p_x;
   int q;
   boolean *ok;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Zu einer gegebenen Geradengleichung                 **/
   /** -----------   ey=d_x/d_y*ey + p/q wird getestet, ob die Punkte    **/
   /**               (rg.exp[x],rg.exp[y]) der markierten regeln rg von  **/
   /**               Block bl auf der Geraden liegen. Ist dies der Fall, **/
   /**               wird ok=true, sonst false.                          **/
   /**                                                                   **/
   /***********************************************************************/
   integer h1;
   integer h2;
   t_reg *rg;

   *ok = true;
   if (bl != NULL)
   {
      rg = bl->first_reg;
      do
      {
         while (rg != NULL && rg->marke == false)
            rg = rg->next_x;
         if (rg != NULL)
         {
            if (d_x != 0)
            {
               if (p_x != 0)
               {
                  h1 = d_y * rg->exp[x - 1] * q + p_x * d_x;
                  h2 = d_x * q;
                  kuerze(&h1, &h2);
                  if (h2 != 1 || h1 != rg->exp[y - 1])
                     *ok = false;
               }
               else
               {
                  h1 = d_y * rg->exp[x - 1];
                  h2 = d_x;
                  kuerze(&h1, &h2);
                  if (h2 != 1 || h1 != rg->exp[y - 1])
                     *ok = false;
               }
            }
            else if (p_x != rg->exp[y - 1])
               *ok = false;
            rg = rg->next_x;
         }
      } while (rg != NULL && *ok);
   }
}  /*test_zwei_punkte_gleichung*/


schreibe_bruch(p_x, q)
   int p_x;
   int q;
{
   if (q == 0 || q == 1)
      printf("%d", p_x);
   else
      printf("%d/%d", p_x, q);
}



zeige_gerade(d_x, d_y, p_x, q, x, y)
   int d_x;
   int d_y;
   int p_x;
   int q;
   int x;
   int y;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Die Proz. gibt die Geraden-Gleichung der durch die  **/
   /** -----------   Parameter gegebenen Gerade auf den Bildschirm aus.  **/
   /**                                                                   **/
   /***********************************************************************/
   /*
     writeln;
     writeln('Loesung:');
     writeln;
   */
   printf("   e%d = ", y);
   schreibe_bruch(d_y, d_x);
   printf("e%d + ", x);
   schreibe_bruch(p_x, q);
   printf("\n");
}


boolean ist_null(x)
   float x;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Die Funktion liefert treu, falls x 'nahe genug'     **/
   /** -----------   bei Null liegt, d.h. |x-0| < EPS, sonst false.      **/
   /**                                                                   **/
   /***********************************************************************/
   if (fabs(x) < EPS)
      return (true);
   else
      return (false);
}  /*Ist_Null*/


suche_max(mat, n1, z, sp, anz_z, anz_sp, r, c, stop)
   matrix mat;
   int n1;
   zv_vektor z;
   spv_vektor sp;
   int anz_z;
   int anz_sp;
   int *r;
   int *c;
   boolean *stop;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Suche_Max sucht in der durch mat,z,sp,anz_z,anz_sp  **/
   /** -----------   gegebenen Matrix in den Zeilen n1 bis anz_z und     **/
   /**               den Spalten n1 bis anz_sp nach dem betragsmaessigen **/
   /**               Maximum. r und c werden auf den Zeilen- bzw.        **/
   /**               Spaltenwert des Maximums gesetzt.                   **/
   /**                                                                   **/
   /***********************************************************************/
   float max;
   integer r1;
   integer c1;
   int forlim;
   int forlim1;

   max = 0.0;
   forlim = anz_z;
   for (r1 = n1; r1 <= forlim; r1++)
   {
      forlim1 = anz_sp;
      for (c1 = n1; c1 <= forlim1; c1++)
      {
         if (fabs(mat[z[r1 - 1] - 1][sp[c1 - 1] - 1]) > max)
         {
            max = fabs(mat[z[r1 - 1] - 1][sp[c1 - 1] - 1]);
            *r = r1;
            *c = c1;
         }
      }
   }
   *stop = ist_null(max);
}  /*Suche_Max*/


loese_lgs(mat, b, x, anz_z, anz_sp, ret)
   matrix mat;
   svektor b;
   zvektor x;
   int anz_z;
   int anz_sp;
   int *ret;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Loese_LGS sucht nach einer Loesung fuer das LGS     **/
   /** -----------   mat*x=b (wobei in mat anz_z Zeilen und anz_sp       **/
   /**               Spalten relevant sind). Wird eine Loesung gefunden, **/
   /**               wird sie in x abgelegt.                             **/
   /**               ret: 0 genau eine Loesung                           **/
   /**                    1 mehrere Loesungen                            **/
   /**                    2 keine Loesung                                **/
   /**                                                                   **/
   /***********************************************************************/
   zv_vektor z;   /*ZeilenVertauschungsVektor*/
   spv_vektor sp;   /*SpaltenVertauschungsVektor*/
   integer i;
   integer n;
   integer n1;
   integer r;
   integer c;
   integer h;
   float pivot;
   float m;
   boolean stop;
   boolean alle_null;
   int forlim;
   int forlim1;

   forlim = anz_z;
   for (i = 1; i <= forlim; i++)
      z[i - 1] = i;
   forlim = anz_sp;
   for (i = 1; i <= forlim; i++)
      sp[i - 1] = i;
   if (anz_z < anz_sp)
      n = anz_z;
   else
      n = anz_sp;

   n1 = 1;
   stop = false;

   while (n1 <= n && !stop)
   {
      suche_max(mat, n1, z, sp, anz_z, anz_sp, &r, &c, &stop);
      if (!stop)
      {
         if (r != n1)
         {   /*Vertausche Zeile*/
            h = z[r - 1];
            z[r - 1] = z[n1 - 1];
            z[n1 - 1] = h;
         }
         if (c != n1)
         {   /*Vertausche Spalte*/
            h = sp[c - 1];
            sp[c - 1] = sp[n1 - 1];
            sp[n1 - 1] = h;
         }
         pivot = mat[z[n1 - 1] - 1][sp[n1 - 1] - 1];
         forlim = anz_z;
         for (r = n1; r < forlim; r++)
         {   /*Reduziere Spalte n1*/
            if (mat[z[r] - 1][sp[n1 - 1] - 1] != 0)
            {
               m = mat[z[r] - 1][sp[n1 - 1] - 1] / pivot;
               mat[z[r] - 1][sp[n1 - 1] - 1] = 0.0;
               b[z[r] - 1] -= m * b[z[n1 - 1] - 1];
               forlim1 = anz_sp;
               for (c = n1; c < forlim1; c++)
               {
                  mat[z[r] - 1]
                    [sp[c] - 1] -= m * mat[z[n1 - 1] - 1][sp[c] - 1];
                  if (ist_null(mat[z[r] - 1][sp[c] - 1]))
                     mat[z[r] - 1][sp[c] - 1] = 0.0;
               }  /*for*/
            }
         }  /*for*/
         n1++;
      }  /*if*/
   }  /*while*/

   n1--;

   *ret = 0;
   if (n1 < anz_z)
   {
      alle_null = true;
      forlim = anz_z;
      for (i = n1; i < forlim; i++)
         alle_null = (alle_null && ist_null(b[z[i] - 1]));
      if (!alle_null)
      {
         /*        writeln('keine Loesung'); */
         *ret = 2;
         return;
      }
   }  /*if*/
   forlim = anz_sp;

   for (i = n1; i < forlim; i++)
   {
      /*     writeln('x',sp[i]:1,' beliebig, hier null');*/
      x[sp[i] - 1] = 0.0;
      *ret = 1;
   }
   for (r = n1 - 1; r >= 0; r--)
   {
      forlim1 = anz_sp;
      for (c = r + 1; c < forlim1; c++)
         b[z[r] - 1] -= mat[z[r] - 1][sp[c] - 1] * x[sp[c] - 1];
      x[sp[r] - 1] = b[z[r] - 1] / mat[z[r] - 1][sp[r] - 1];
      if (ist_null(x[sp[r] - 1]))
         x[sp[r] - 1] = 0.0;
   }

}  /*Loese_LSG*/



mache_lgs(bl, args, erg, mat, b, anz_z, ok)
   t_mf_block *bl;
   number_list *args;
   int erg;
   matrix mat;
   svektor b;
   int *anz_z;
   boolean *ok;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Mache_LGS traegt die 'Daten' fuer das durch bl,args **/
   /** -----------   und erg gegebene LGS in mat und b ein und setzt     **/
   /**               anz_z.                                              **/
   /**               Bsp.: Ist args=(1,3,5) erg=4 und zeigt rg auf eine  **/
   /**                     markierte Regel, so ergibt sich eine Zeile    **/
   /**                     in mat mit                                    **/
   /**                        [rg.exp[1],rg.exp[3],rg.exp[5],1]          **/
   /**                     und ein Eintrag in b zu rg.exp[4]             **/
   /**                                                                   **/
   /***********************************************************************/
   number_list *n_ptr;
   t_reg *rg;
   integer i;

   *anz_z = 0;
   *ok = true;
   if (bl != NULL)
   {
      rg = bl->first_reg;
      while (rg != NULL)
      {
         if (rg->marke)
         {
            (*anz_z)++;
            if (*anz_z > ZMAX)
            {
               *ok = false;
               printf(
                 "\n\n--->>  ZMAX zu klein. Siehe Modul hypo_gen.pas.\n\n\n");
               return;
            }
            b[*anz_z - 1] = rg->exp[erg - 1];
            n_ptr = args;
            i = 1;
            while (n_ptr != NULL)
            {
               mat[*anz_z - 1][i - 1] = rg->exp[n_ptr->number - 1];
               i++;
               n_ptr = n_ptr->next_x;
            }
            mat[*anz_z - 1][i - 1] = 1.0;
         }
         rg = rg->next_x;
      }
   }
   else
      *ok = false;
}  /*Mache_LGS*/



zeige_lsg_lgs(x_, ret, args, erg)
   zvektor x_;
   int ret;
   number_list *args;
   int erg;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Zeige_Lsg gibt die Loesung eines LGS auf dem        **/
   /** -----------   Bildschirm aus.                                     **/
   /**                                                                   **/
   /***********************************************************************/
   zvektor x;
   integer i;
   int alpha, omega;

   omega = sizeof( zvektor ) / sizeof( float );
   for ( alpha = 0; alpha < omega; alpha++ )
      x[alpha] = x_[alpha];

   printf("  e%d = ", erg);
   i = 1;
   while (args != NULL)
   {
      printf("%6.4fe%d + ", x[i - 1], args->number);
      args = args->next_x;
      i++;
   }
   printf("%6.4f", x[i - 1]);

   if (ret == 1)
      printf("     (mehrere Loesungen moeglich)\n");
   else
      printf("\n");

}  /*Zeige_Lsg_LGS*/



interpoliere(bl, ex, ey, n, a, b, f, ok)
   t_mf_block *bl;
   int ex;
   int ey;
   int *n;
   vektor a;
   vektor b;
   vektor f;
   boolean *ok;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Interpoliere loest die durch bl,ex,ey gegebene      **/
   /** -----------   Interpolationsaufgabe nach der Methode der          **/
   /**               dividierten Differenzen von Newton. Zuerst werden   **/
   /**               die (x[i],f[i]) aus den in Block bl markierten      **/
   /**               Regeln an den durch ex,ey gegebenen Stellen         **/
   /**               initialisiert. (x[i]=rg.exp[ex],f[i]=rg.exp[ey] fuer**/
   /**               die i-te markierte Regel). Sind fuer zwei gleiche   **/
   /**               x-Werte die f-Werte verschieden, wird ok=false.     **/
   /**               Danach werden in a die                              **/
   /**               Koeffizienten fuer das Interpolationspolynom        **/
   /**               (als Hornerschema) und in b die Koeffizienten fuer  **/
   /**               die normale Polynomdarstellung berechnet.           **/
   /**               In n wird die Anzahl der Stuetzstellen (0..n) ein-  **/
   /**               getragen, in ok der Erfolg vermerkt.                **/
   /**                                                                   **/
   /***********************************************************************/
   t_reg *rg;
   vektor x;
   vektor t;
   integer i;
   integer j;
   boolean schon_drin;
   int forlim;
   int forlim1;

   *n = 0;
   *ok = true;
   if (bl != NULL)
   {
      rg = bl->first_reg;
      while (rg != NULL && *ok)
      {
         if (rg->marke)
         {
            if (*n > ZMAX)
               *ok = false;
            else
            {
               x[*n] = rg->exp[ex - 1];
               f[*n] = rg->exp[ey - 1];
               schon_drin = false;
               forlim = *n;
               for (i = 0; i < forlim; i++)
               {
                  if (x[i] == x[*n])
                  {
                     if (f[i] == f[*n])
                        schon_drin = true;
                     else
                        *ok = false;
                  }
               }
               if (!schon_drin)
                  (*n)++;
            }
         }
         rg = rg->next_x;
      }
      (*n)--;
   }
   else
      *ok = false;

   if (*n > 0 && *ok)
   {
      forlim = *n;
      /*Berechne a[i] zu x[i] und f[i] (Hornerschema) */
      for (i = 0; i <= forlim; i++)
      {
         t[i] = f[i];
         for (j = i - 1; j >= 0; j--)
            t[j] = (t[j + 1] - t[j]) / (x[i] - x[j]);
         a[i] = *t;
      }
      forlim = *n;

      /*Berechne b[i] (Polynom-Koeffizienten) */
      for (i = 0; i <= forlim; i++)
         b[i] = a[i];
      for (i = *n - 1; i >= 0; i--)
      {
         forlim1 = *n;
         for (j = i; j < forlim1; j++)
            b[j] -= b[j + 1] * x[i];
      }

   }
}  /*Interpoliere*/


zeige_polynom(a_, b_, ex, ey, n)
   vektor a_;
   vektor b_;
   int ex;
   int ey;
   int n;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Zeige Polynom gibt ein Polynom auf dem Bildschirm   **/
   /** -----------   aus.                                                **/
   /**                                                                   **/
   /***********************************************************************/
   vektor a;
   vektor b;
   integer i;
   int alpha, omega;

   omega = sizeof( vektor ) / sizeof( float );
   for ( alpha = 0; alpha < omega; alpha++ )
      a[alpha] = a_[alpha];
   for ( alpha = 0; alpha < omega; alpha++ )
      b[alpha] = b_[alpha];

   printf("  e%d = ", ey);
   for (i = n; i >= 1; i--)
   {
      if (!ist_null(b[i]))
         printf("%6.4f*e%d^%d + ", b[i], ex, i);
   }
   printf("%6.4f\n", *b);
   /*
     writeln;writeln;
   */
}  /*Zeige_Polynom*/



hypo_test_li_1(rg, hypothesis, hypo, ok)
   t_reg *rg;
   t_hypothesis hypothesis;
   t_sub_hypo *hypo;
   boolean *ok;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Es wird getestet, ob die unter rg abgespeicherten   **/
   /** -----------   Exponenten einer Regel zu der der unter hypo abge-  **/
   /**               speicherten Hypothese passen.                       **/
   /**               Bei hypo handelt es sich um eine Hypothese der Art  **/
   /**               li_1, d.h. um eine lineare Funktion mit einem       **/
   /**               Eingabe-Parameter.                                  **/
   /**               Trifft die Hypothese zu wird ok=true, sonst false.  **/
   /**                                                                   **/
   /***********************************************************************/
   integer h1;
   integer h2;

   *ok = true;
   if (rg != NULL)
   {
      if (hypo->UU.U0.d_x != 0)
      {
         if (hypo->UU.U0.p != 0)
         {
            h1 = hypo->UU.U0.d_y * rg->exp[hypothesis.args->number - 1]
                 * hypo->UU.U0.q + hypo->UU.U0.p * hypo->UU.U0.d_x;
            h2 = hypo->UU.U0.d_x * hypo->UU.U0.q;
            kuerze(&h1, &h2);
            if (h2 != 1 || h1 != rg->exp[hypo->erg_nr - 1])
               *ok = false;
         }
         else
         {
            h1 = hypo->UU.U0.d_y * rg->exp[hypothesis.args->number - 1];
            h2 = hypo->UU.U0.d_x;
            kuerze(&h1, &h2);
            if (h2 != 1 || h1 != rg->exp[hypo->erg_nr - 1])
               *ok = false;
         }
      }
      else if (hypo->UU.U0.p != rg->exp[hypo->erg_nr - 1])
         *ok = false;
   }
}  /*hypo_test_li_1*/


hypo_test_li_n(rg, hypothesis, hypo, ok)
   t_reg *rg;
   t_hypothesis hypothesis;
   t_sub_hypo *hypo;
   boolean *ok;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Es wird getestet, ob die unter rg abgespeicherten   **/
   /** -----------   Exponenten einer Regel zu der der unter hypo abge-  **/
   /**               speicherten Hypothese passen.                       **/
   /**               Bei hypo handelt es sich um eine Hypothese der Art  **/
   /**               li_n, d.h. um eine lineare Funktion mit mehreren    **/
   /**               Eingabe-Parametern.                                 **/
   /**               Trifft die Hypothese zu wird ok=true, sonst false.  **/
   /**                                                                   **/
   /***********************************************************************/
   number_list *nr;
   integer i;
   float s;

   nr = hypothesis.args;
   i = 0;
   s = 0.0;
   while (nr != NULL)
   {
      s += rg->exp[nr->number - 1] * hypo->UU.U1.x[i - 1];
      nr = nr->next_x;
      i++;
   }
   s += hypo->UU.U1.x[i - 1];
   s -= rg->exp[hypo->erg_nr - 1];
   *ok = ist_null(s);
}  /*hypo_test_li_n*/


hypo_test_po_1(rg, hypothesis, hypo, ok)
   t_reg *rg;
   t_hypothesis hypothesis;
   t_sub_hypo *hypo;
   boolean *ok;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Es wird getestet, ob die unter rg abgespeicherten   **/
   /** -----------   Exponenten einer Regel zu der der unter hypo abge-  **/
   /**               speicherten Hypothese passen.                       **/
   /**               Bei hypo handelt es sich um eine Hypothese der Art  **/
   /**               po_1, d.h. um eine polynomiale Funktion mit einem   **/
   /**               Eingabe-Parameter.                                  **/
   /**               Es wird auf die globale Variable hypothesis zuge-   **/
   /**               griffen.                                            **/
   /**               Trifft die Hypothese zu wird ok=true, sonst false.  **/
   /**                                                                   **/
   /***********************************************************************/
   integer i;
   float z;
   float p_x;
   int forlim;

   z = rg->exp[hypothesis.args->number - 1];
   p_x = *hypo->UU.U2.ai;
   forlim = hypo->UU.U2.grad;
   for (i = 1; i <= forlim; i++)
   {
      p_x += hypo->UU.U2.ai[i] * z;
      z *= z;
   }
   p_x -= rg->exp[hypo->erg_nr - 1];
   *ok = ist_null(p_x);
}  /*hypo_test_po_1*/




test_hypothesis(rg, hypothesis, ok)
   t_reg *rg;
   t_hypothesis hypothesis;
   boolean *ok;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Es wird getestet, ob die unter rg abgespeicherten   **/
   /** -----------   Exponenten einer Regel zu den unter hypothesis abge-**/
   /**               speicherten Hypothesen passen.                      **/
   /**               Treffen die Hypothesen zu wird ok=true, sonst false.**/
   /**                                                                   **/
   /***********************************************************************/
   t_sub_hypo *h_hypo;
   boolean ok1;


   if (hypothesis.anz_hypos > 0)
   {

      *ok = true;
      h_hypo = hypothesis.hypos;

      switch (hypothesis.hypos->hypo_art)
      {

       case LI_1:
         while (h_hypo != NULL)
         {
            hypo_test_li_1(rg, hypothesis, h_hypo, &ok1);
            *ok = (*ok && ok1);
            h_hypo = h_hypo->next_x;
         }
         break;

       case LI_N:
         while (h_hypo != NULL)
         {
            hypo_test_li_n(rg, hypothesis, h_hypo, &ok1);
            *ok = (*ok && ok1);
            h_hypo = h_hypo->next_x;
         }
         break;

       case PO_1:
         while (h_hypo != NULL)
         {
            hypo_test_po_1(rg, hypothesis, h_hypo, &ok1);
            *ok = (*ok && ok1);
            h_hypo = h_hypo->next_x;
         }
         break;
      }/*case*/
   }
   else
      printf("\n--->> Keine gueltigen Hypothesen vorhanden!!!\n\n");
   /* if (hypothesis.gueltig) then*/
}  /*test_hypothesis*/







next_hypo(hypothesis, hypo)
   t_hypothesis *hypothesis;
   t_sub_hypo **hypo;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : next_hypo liefert unter hypo Speicherplatz fuer     **/
   /** -----------   eine Hypothese. hypothesis wird angepasst.          **/
   /**                                                                   **/
   /***********************************************************************/
   if (hypothesis->hypos == NULL)
   {
      neu_t_sub_hypo(&hypothesis->hypos);
      *hypo = hypothesis->hypos;
   }
   else
   {
      neu_t_sub_hypo(&(*hypo)->next_x);
      *hypo = (*hypo)->next_x;
   }
   hypothesis->anz_hypos++;
}  /*next_hypo*/



delete_hypothesis(hypothesis)
   t_hypothesis *hypothesis;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Die Hypothesen werden geloescht, d.h. die           **/
   /** -----------   Variable hypothesis wird zurueckgesetzt.            **/
   /**                                                                   **/
   /***********************************************************************/
   hypothesis->args = NULL;
   hypothesis->ergs = NULL;
   hypothesis->anz_args = 0;
   hypothesis->anz_ergs = 0;
   hypothesis->gueltig = false;
   hypothesis->anz_hypos = 0;
   frei_alle_sub_hypos(hypothesis->hypos);
   hypothesis->hypos = NULL;

}



new_hypothesis(args, ergs, anz_args, anz_ergs, bl, hypothesis, ok)
   number_list *args;
   number_list *ergs;
   int anz_args;
   int anz_ergs;
   t_mf_block *bl;
   t_hypothesis *hypothesis;
   boolean *ok;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : new_hypothesis generiert zu den Eingabewerten args  **/
   /** -----------   und den Ergebniswerten ergs im Block bl Hypothesen. **/
   /**               Die Art der Hypothesen (linear, polyn.) wird aus der**/
   /**               globalen Variablen hypothesis_gen bestimmt.         **/
   /**               Die generierten Hypothesen werden unter             **/
   /**               hypothesis abgespeichert.                           **/
   /**                                                                   **/
   /***********************************************************************/
   t_sub_hypo *h_hypo;
   boolean ok1;
   integer d_x;
   integer d_y;
   integer p_x;
   integer q;

   matrix mat;
   svektor b;
   zvektor x;
   integer anz_z;
   integer anz_sp;
   integer ret;
   int alpha, omega;
   vektor a;
   vektor a1;
   vektor f;
   integer n;



   delete_hypothesis(hypothesis);

   hypothesis->args = args;
   hypothesis->ergs = ergs;
   hypothesis->anz_args = anz_args;
   hypothesis->anz_ergs = anz_ergs;

   switch (hypothesis_gen)
   {

    case 1:  /*li*/
      while (ergs != NULL)
      {
         if (anz_args <= 1)
         {
            zwei_punkte_gleichung(bl, args->number, ergs->number,
                                  &d_x, &d_y, &p_x, &q, &ok1);
            if (ok1)
            {
               test_zwei_punkte_gleichung(bl, args->number,
                                          ergs->number, d_x, d_y, p_x,
                                          q, &ok1);
               if (ok1)
               {
                  next_hypo(hypothesis, &h_hypo);
                  h_hypo->erg_nr = ergs->number;
                  h_hypo->UU.U0.d_x = d_x;
                  h_hypo->UU.U0.d_y = d_y;
                  h_hypo->UU.U0.p = p_x;
                  h_hypo->UU.U0.q = q;
                  h_hypo->hypo_art = LI_1;
                  h_hypo->next_x = NULL;
               }
               else
                  *ok = false;
            }
         }
         else
         {  /*anz_args>1*/
            anz_sp = anz_args + 1;
            if (anz_sp <= SMAX)
            {
               mache_lgs(bl, args, ergs->number, mat, b, &anz_z, &ok1);
               if (ok1 && anz_z > 0)
               {
                  loese_lgs(mat, b, x, anz_z, anz_sp, &ret);
                  if (ret == 0 || ret == 1)
                  {
                     next_hypo(hypothesis, &h_hypo);
                     h_hypo->erg_nr = ergs->number;
                     omega = sizeof( zvektor ) / sizeof( float );
                     for ( alpha = 0; alpha < omega; alpha++ )
                        h_hypo->UU.U1.x[alpha] = x[alpha];
                     h_hypo->UU.U1.ret = ret;
                     h_hypo->hypo_art = LI_N;
                     h_hypo->next_x = NULL;
                  }
                  else if (ret == 2)
                     *ok = false;
               }
            }
            else
               printf(
                 "\n\n--->>  SMAX zu klein. Siehe Modul hypo_gen.pas.\n\n\n");
         }

         ergs = ergs->next_x;
      }
      break;
      /*1*/

    case 2:  /*po*/
      while (ergs != NULL)
      {
         if (anz_args <= 1)
         {
            interpoliere(bl, args->number, ergs->number, &n, a, a1, f,
                         &ok1);
            if (ok1)
            {
               next_hypo(hypothesis, &h_hypo);
               h_hypo->erg_nr = ergs->number;
               omega = sizeof( vektor ) / sizeof( float );
               for ( alpha = 0; alpha < omega; alpha++ )
                  h_hypo->UU.U2.ai[alpha] = a1[alpha];
               for ( alpha = 0; alpha < omega; alpha++ )
                  h_hypo->UU.U2.ai_horner[alpha] = a[alpha];
               for ( alpha = 0; alpha < omega; alpha++ )
                  h_hypo->UU.U2.fi[alpha] = f[alpha];
               h_hypo->UU.U2.grad = n;
               h_hypo->hypo_art = PO_1;
               h_hypo->next_x = NULL;
            }
            else
               *ok = false;
         }

         ergs = ergs->next_x;
      }
      break;
      /*2*/
   }/*case*/
   if (*ok)
      hypothesis->gueltig = true;


   /*anz_args>1*/
   /*            writeln('Noch nicht implementiert3');*/
}  /*new_hypothesis*/



make_args(bitmap, anz_exp, args, ergs, anz_args, anz_ergs)
   int bitmap;
   int anz_exp;
   number_list **args;
   number_list **ergs;
   int *anz_args;
   int *anz_ergs;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : make_args erzeugt zwei Mengen von Zahlen. bitmap    **/
   /** -----------   wird dabei als Bit-Vektor der Laenge anz_exp ange-  **/
   /**               sehen. Die Stellen                                  **/
   /**               der gesetzten Bits, rechts bei Stelle 1 beginnend   **/
   /**               werden in args vermerkt, die anderen in ergs.       **/
   /**               anz_args und anz_ergs sind selbstredend.           **/
   /**               Bsp.: bitmap=00101 args=(1,3) ergs=(2,4,5)          **/
   /**                                                                   **/
   /***********************************************************************/
   integer i;
   integer stelle;
   number_list *h_nr1;
   number_list *h_nr2;
   int forlim;

   forlim = anz_exp;
   for (i = 0; i < forlim; i++)
   {
      stelle = 1;
      if (((stelle << i) & bitmap) != 0)
      {
         /*bei args hinzufuegen*/
         if (*args == NULL)
         {
            *args = (number_list *)malloc(sizeof(number_list));
            h_nr1 = *args;
         }
         else
         {
            h_nr1->next_x = (number_list *)malloc(sizeof(number_list));
            h_nr1 = h_nr1->next_x;
         }
         h_nr1->number = i + 1;
         h_nr1->next_x = NULL;
         (*anz_args)++;
      }
      else
      {
         /*bei ergs hinzufuegen*/
         if (*ergs == NULL)
         {
            *ergs = (number_list *)malloc(sizeof(number_list));
            h_nr2 = *ergs;
         }
         else
         {
            h_nr2->next_x = (number_list *)malloc(sizeof(number_list));
            h_nr2 = h_nr2->next_x;
         }
         h_nr2->number = i + 1;
         h_nr2->next_x = NULL;
         (*anz_ergs)++;
      }
   }
}  /*make_args*/




show_args(args, ergs, anz_args, anz_ergs)
   number_list *args;
   number_list *ergs;
   int anz_args;
   int anz_ergs;
{

   /***********************************************************************/
   /**                                                                   **/
   /** description : show_args zeigt die Zahlenmengen args und ergs auf  **/
   /** -----------   dem Bildschirm an. Die Proz. dient zu Testzwecken.  **/
   /**                                                                   **/
   /***********************************************************************/
   printf("Anz. Args: %12d Anz. Ergs: %12d\n", anz_args, anz_ergs);
   if (args != NULL)
      printf("%5cargs\n", ' ');
   while (args != NULL)
   {
      printf("%12d\n", args->number);
      args = args->next_x;
   }
   if (ergs != NULL)
      printf("%5cergs\n", ' ');
   while (ergs != NULL)
   {
      printf("%12d\n", ergs->number);
      ergs = ergs->next_x;
   }

}


/* Local variables for all_hypothesis: */
struct LOC_all_hypothesis {
   t_hypothesis *hypothesis_ptr;
} ;

next_hypothesis(LINK)
   struct LOC_all_hypothesis *LINK;
{
   if (hypo_list == NULL)
   {
      neu_t_hypothesis(&hypo_list);
      LINK->hypothesis_ptr = hypo_list;
   }
   else
   {
      neu_t_hypothesis(&LINK->hypothesis_ptr->next_x);
      LINK->hypothesis_ptr = LINK->hypothesis_ptr->next_x;
   }
}  /*next_hypothesis*/


all_hypothesis(bl, ok)
   t_mf_block *bl;
   boolean *ok;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : all_hypothesis generiert zu der unter bl abge-      **/
   /** -----------   speicherten Faktorisierung Hypothesen. Dabei werden **/
   /**               alle Funktionalitaeten                              **/
   /**               f(ei,ej,...,en)-->(ek,el,...,em) durchgespielt.     **/
   /**                                                                   **/
   /***********************************************************************/
   struct LOC_all_hypothesis V;
   integer i;
   integer bis;
   number_list *args;
   number_list *ergs;
   integer anz_args;
   integer anz_ergs;
   int forlim;



   if (bl->anz_exp >= 32)
      printf("\n--->> probleme mit der anzahl der exponenten\n\n");
   else
   {
      frei_alle_hypothesis(hypo_list);
      hypo_list = NULL;
      bis = 1;
      bis = bis << bl->anz_exp;
      forlim = bis - 2;
      for (i = 1; i <= forlim; i++)
      {
         args = NULL;
         ergs = NULL;
         anz_args = 0;
         anz_ergs = 0;
         make_args(i, bl->anz_exp, &args, &ergs, &anz_args, &anz_ergs);
         /*       show_args(args,ergs,anz_args,anz_ergs);*/
         next_hypothesis(&V);
         new_hypothesis(args, ergs, anz_args, anz_ergs, bl,
                        V.hypothesis_ptr, ok);
      }
   }
}  /*all_hypothesis*/


show_function(hypothesis, nr)
   t_hypothesis hypothesis;
   int nr;
{

   /***********************************************************************/
   /**                                                                   **/
   /** description : show_function zeigt die Funktionalitaet der unter   **/
   /** -----------   hypothesis abgespeicherten Hypothese am Bildschirm  **/
   /**               an.                                                 **/
   /**                                                                   **/
   /***********************************************************************/
   number_list *h_nr;

   printf("\n");
   if (nr != 0)
      printf("%2d. ", nr);
   printf("f(");
   h_nr = hypothesis.args;
   while (h_nr != NULL)
   {
      printf("e%d", h_nr->number);
      if (h_nr->next_x != NULL)
         printf(",");
      h_nr = h_nr->next_x;
   }
   printf(") --> (");
   h_nr = hypothesis.ergs;
   while (h_nr != NULL)
   {
      printf("e%d", h_nr->number);
      if (h_nr->next_x != NULL)
         printf(",");
      h_nr = h_nr->next_x;
   }
   printf("):\n");
   printf("-------------------------\n");
}  /*show_funktion*/


show_hypothesis(hypothesis, nr)
   t_hypothesis hypothesis;
   int nr;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Die unter hypothesis abgespeicherten Hypothesen     **/
   /** -----------   werden am Bildschirm angezeigt.                     **/
   /**                                                                   **/
   /***********************************************************************/
   t_sub_hypo *h_hypo;
   integer z;


   show_function(hypothesis, nr);

   if (hypothesis.anz_hypos > 0)
   {
      /* if (hypothesis.gueltig) then*/
      /*
          if (hypothesis.anz_hypos<hypothesis.anz_ergs) then
            begin
             writeln;
             writeln('--->> Es wurden nur fuer ',hypothesis.anz_hypos,
                     ' Erg.-Exponenten Hypothesen generiert');
             writeln;
            end;
      */
      h_hypo = hypothesis.hypos;

      switch (hypothesis.hypos->hypo_art)
      {

       case LI_1:
         z = 1;
         while (h_hypo != NULL)
         {
            if (nr != 0)
               printf("%2d. ", z);
            zeige_gerade(h_hypo->UU.U0.d_x, h_hypo->UU.U0.d_y,
                         h_hypo->UU.U0.p, h_hypo->UU.U0.q,
                         hypothesis.args->number, h_hypo->erg_nr);
            h_hypo = h_hypo->next_x;
            z++;
         }
         break;

       case LI_N:
         z = 1;
         while (h_hypo != NULL)
         {
            if (nr != 0)
               printf("%2d. ", z);
            zeige_lsg_lgs(h_hypo->UU.U1.x, h_hypo->UU.U1.ret,
                          hypothesis.args, h_hypo->erg_nr);
            h_hypo = h_hypo->next_x;
            z++;
         }
         break;

       case PO_1:
         z = 1;
         while (h_hypo != NULL)
         {
            if (nr != 0)
               printf("%2d. ", z);
            zeige_polynom(h_hypo->UU.U2.ai_horner, h_hypo->UU.U2.ai,
                          hypothesis.args->number, h_hypo->erg_nr,
                          h_hypo->UU.U2.grad);
            h_hypo = h_hypo->next_x;
            z++;
         }
         break;
      }/*case*/
   }
   else
      printf("  Es konnten keine Hypothesen generiert werden!!!\n");
}  /*show_hypothesis*/


show_all_hypothesis(hypo_l)
   t_hypothesis *hypo_l;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Die unter hypo_l abgespeicherten Hypothesen         **/
   /** -----------   werden am Bildschirm angezeigt.                     **/
   /**                                                                   **/
   /***********************************************************************/
   integer z;

   z = 1;
   while (hypo_l != NULL)
   {
      show_hypothesis(*hypo_l, z);
      hypo_l = hypo_l->next_x;
      z++;
   }
   printf("\n");
}  /*show_all_hypothesis*/





bearbeite_regel(ptr, reg_nr, hypothesis)
   regelmenge *ptr;
   int reg_nr;
   t_hypothesis hypothesis;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : bearbeite_regel berechnet zu einer Regel die Faktor-**/
   /** -----------   risierungen, falls das nicht schon getan wurde.     **/
   /**               Danach wird untersucht, welche Faktorisierungen     **/
   /**               auf diejenige, zu der Hypothesen generiert wurden,  **/
   /**               passen. Fuer die passenden wird dann getestet, ob   **/
   /**               sie auch zu den Hypothesen passen.                  **/
   /**               Je nach Ausgang der Tests werden sie dann in den    **/
   /**               Mengen nix_passt, mischf_passt und hypo_passt       **/
   /**               abgelegt.                                           **/
   /**                                                                   **/
   /***********************************************************************/
   maxform *ml1;
   maxform *ml2;
   str_maxf *l_passend;
   str_maxf *r_passend;
   str_maxf *l_hilf;
   str_maxf *hilf;
   t_reg *ende;
   t_reg *h_rg;
   number_list *nr_ptr;
   boolean ok;

   if (ptr != NULL)
   {
      if (ptr->r.l_maxf == NULL)
      {
         ml1 = faktorisiere_wort(ptr->r.links);
         ml2 = faktorisiere_wort(ptr->r.rechts);
         maxl_nach_maxfl(ml1, &ptr->r.l_maxf);
         maxl_nach_maxfl(ml2, &ptr->r.r_maxf);
         maxlistfrei(ml1);
         maxlistfrei(ml2);
      }
      untersuche_regel(ptr, exp_struktur.first_block->l_mischf,
                       exp_struktur.first_block->r_mischf, &l_passend,
                       &r_passend);
      l_hilf = NULL;
      if (l_passend != NULL && r_passend != NULL)
      {
         l_hilf = l_passend;
         while (l_passend != NULL)
         {
            hilf = r_passend;
            while (hilf != NULL)
            {
               neu_t_reg(&h_rg);
               h_rg->reg_nr = reg_nr;   /*ptr^.nr*/
               h_rg->lfd_nr = 0;
               str_exp_nach_array_exp(l_passend->w, hilf->w,
                                      h_rg->exp, &act_anz_exp,
                                      &act_trenner);
               test_hypothesis(h_rg, hypothesis, &ok);
               if (ok)
               {   /*nach hypo_passt*/
                  if (hypo_passt == NULL)
                  {
                     h_rg->next_x = hypo_passt;
                     hypo_passt = h_rg;
                     hypo_passt->next_x = NULL;
                  }
                  else
                  {
                     ende = hypo_passt;
                     while (ende->next_x != NULL)
                        ende = ende->next_x;
                     ende->next_x = h_rg;
                     h_rg->next_x = NULL;
                  }
               }
               else if (mischf_passt == NULL)
               {
                  h_rg->next_x = mischf_passt;
                  mischf_passt = h_rg;
                  mischf_passt->next_x = NULL;
               }
               else
               {
                  ende = mischf_passt;
                  while (ende->next_x != NULL)
                     ende = ende->next_x;
                  ende->next_x = h_rg;
                  h_rg->next_x = NULL;
               }
               hilf = hilf->next_x;
            }
            l_passend = l_passend->next_x;
         }
      }
      else
      {
         nr_ptr = (number_list *)malloc(sizeof(number_list));
         nr_ptr->number = reg_nr;   /*ptr^.nr*/
         nr_ptr->next_x = nix_passt;
         nix_passt = nr_ptr;
      }

      /*r_passend,l_passend freigeben*/

      l_passend = l_hilf;

      if (l_passend != NULL)
      {
         hilf = l_passend;
         while (hilf->next_x != NULL)
            hilf = hilf->next_x;
         frei_list_of_str_maxf(l_passend, hilf);
      }

      if (r_passend != NULL)
      {
         hilf = r_passend;
         while (hilf->next_x != NULL)
            hilf = hilf->next_x;
         frei_list_of_str_maxf(r_passend, hilf);
      }

   }

   /*zu den nicht passenden*/
}  /*bearbeite_regel*/




check_hypothesis(rules_new, numbers)
   regelmenge *rules_new;
   number_list *numbers;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : check_hypothesis untersucht die 'neuen' Regeln      **/
   /** -----------   daraufhin, ob die unter act_hypothesis abgespeich.  **/
   /**               Hypothesen darauf passen. Ist numbers=nil,werden    **/
   /**               alle neuen Regeln untersucht, sonst nur die in      **/
   /**               numbers angegebenen.                                **/
   /**               Die Regeln werden aufgegliedert in solche, auf die  **/
   /**               die Hypothese(n) passt (passen), solche, auf die die**/
   /**               Faktor-Struktur passt und solche, auf die garnix    **/
   /**               passt. Diese Aufteilung wird am Bildschirm          **/
   /**               angezeigt.                                          **/
   /**                                                                   **/
   /***********************************************************************/
   regelmenge *ptr;
   integer lfd_nr;
   integer i;
   t_reg *h_rg;
   number_list *nr_ptr;



   frei_t_reg_liste(&hypo_passt);
   hypo_passt = NULL;

   frei_t_reg_liste(&mischf_passt);
   mischf_passt = NULL;

   nix_passt = NULL;

   if (act_hypothesis.anz_hypos > 0)
   {

      ptr = rules_new;
      if (numbers == NULL)
      {
         i = 1;
         while (ptr != NULL)
         {
            bearbeite_regel(ptr, i, act_hypothesis);
            ptr = ptr->next_x;
            i++;
         }
      }
      else
      {
         while (numbers != NULL)
         {
            i = numbers->number;
            ptr = rules_new;
            while (ptr != NULL && i > 1)
            {
               ptr = ptr->next_x;
               i--;
            }
            if (ptr != NULL)
               bearbeite_regel(ptr, numbers->number, act_hypothesis);
            else
               printf("\n--->>  There is no rule with number:%12d\n\n",
                      numbers->number);
            numbers = numbers->next_x;
         }
      }

      if (hypo_passt != NULL || mischf_passt != NULL)
         zeige_mischform(exp_struktur.first_block->l_mischf,
                         exp_struktur.first_block->r_mischf, false);
      if (hypo_passt != NULL)
         printf("%5chypo passt\n", ' ');
      lfd_nr = 1;
      h_rg = hypo_passt;
      while (h_rg != NULL)
      {
         h_rg->lfd_nr = lfd_nr;
         lfd_nr++;
         zeige_array_exp(h_rg, act_anz_exp, act_trenner);
         h_rg = h_rg->next_x;
      }
      if (mischf_passt != NULL)
         printf("%5cmischf passt\n", ' ');
      h_rg = mischf_passt;
      while (h_rg != NULL)
      {
         h_rg->lfd_nr = lfd_nr;
         lfd_nr++;
         zeige_array_exp(h_rg, act_anz_exp, act_trenner);
         h_rg = h_rg->next_x;
      }

      if (hypo_passt != NULL || mischf_passt != NULL)
         printf("       **********************************************\n");


      printf("\n\n");

      if (nix_passt != NULL)
         printf("%5cnix passt\n", ' ');
      nr_ptr = nix_passt;
      while (nr_ptr != NULL)
      {
         printf("%12d\n", nr_ptr->number);
         nr_ptr = nr_ptr->next_x;
      }
   }
   else
      printf("\n--->> Keine gueltigen Hypothesen vorhanden!!!\n\n");
   /* if (act_hypothesis.gueltig) then*/

}  /*CHECK_HYPOTHESIS*/



fuege_in_exp_str(rg)
   t_reg *rg;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : In die globale exp_struktur wird rg eingefuegt.     **/
   /** -----------   Wo, bestimmt act_reg.                               **/
   /**               act_reg, first_reg, act_reg_nr und lfd_nr werden    **/
   /**               angepasst.                                          **/
   /**                                                                   **/
   /***********************************************************************/
   rg->marke = true;

   if (exp_struktur.act_reg == NULL)
   {
      exp_struktur.act_reg = rg;
      exp_struktur.act_reg->next_x = NULL;
      exp_struktur.act_block->first_reg = rg;
   }
   else
   {
      exp_struktur.act_reg->next_x = rg;
      exp_struktur.act_reg = exp_struktur.act_reg->next_x;
      exp_struktur.act_reg->next_x = NULL;
   }
   exp_struktur.act_block->act_reg_nr++;
   exp_struktur.act_reg->lfd_nr = exp_struktur.act_block->act_reg_nr;

}


take_example(numbers)
   number_list *numbers;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Von den Faktorisierungen, die mit check_hypothesis  **/
   /** -----------   aufgegliedert wurden, werden welche in die Menge der**/
   /**               fuer die Hypothesen betrachteten aufgenommen.       **/
   /**               Ist numbers=nil, werden alle aus hypo_passt ueber-  **/
   /**               nommen. Ist numbers<>nil, werden nur die in numbers **/
   /**               angegebenen aus hypo_passt und mischf_passt ueber-  **/
   /**               nommen. Werden welche aus mischf_passt genommen, so **/
   /**               werden neue Hypothesen generiert.                   **/
   /**                                                                   **/
   /***********************************************************************/
   number_list *nr_ptr;
   t_reg *h_rg;
   t_reg *h_rg1;
   boolean aus_mischf_passt;
   boolean weiter;
   boolean ok;
   integer i;

   if (numbers == NULL)
   {
      h_rg = hypo_passt;
      i = 1;
      while (h_rg != NULL)
      {
         h_rg->reg_nr = i;
         i++;
         h_rg1 = h_rg;
         h_rg = h_rg->next_x;
         fuege_in_exp_str(h_rg1);
      }
      /*    show_exp_struktur(exp_struktur.first_block);*/
      hypo_passt = NULL;
      frei_t_reg_liste(&mischf_passt);
      nix_passt = NULL;
   }
   else
   {
      aus_mischf_passt = false;
      nr_ptr = numbers;
      while (nr_ptr != NULL)
      {
         h_rg = hypo_passt;
         weiter = true;
         while (weiter && h_rg != NULL)
         {   /*suche in hypo_passt*/
            weiter = (h_rg->lfd_nr != nr_ptr->number);
            if (weiter)
               h_rg = h_rg->next_x;
         }
         if (h_rg != NULL)
         {
            neu_t_reg(&h_rg1);
            *h_rg1 = *h_rg;
            h_rg1->reg_nr = nr_ptr->number;
            fuege_in_exp_str(h_rg1);
         }
         else
         {
            h_rg = mischf_passt;
            weiter = true;
            while (weiter && h_rg != NULL)
            {   /*suche in michf_passt*/
               weiter = (h_rg->lfd_nr != nr_ptr->number);
               if (weiter)
                  h_rg = h_rg->next_x;
            }
            if (h_rg != NULL)
            {
               neu_t_reg(&h_rg1);
               *h_rg1 = *h_rg;
               h_rg1->reg_nr = nr_ptr->number;
               fuege_in_exp_str(h_rg1);
               aus_mischf_passt = true;
            }
            else
               printf(
                 "\n--->>  Zeile mit der Nummer:%3d nicht vorhanden\n\n",
                 nr_ptr->number);
         }
         nr_ptr = nr_ptr->next_x;
      }

      if (aus_mischf_passt)
      {
         new_hypothesis(act_hypothesis.args, act_hypothesis.ergs,
           act_hypothesis.anz_args, act_hypothesis.anz_ergs,
           exp_struktur.first_block, &act_hypothesis, &ok);
         if (act_hypothesis.anz_hypos > 0)
         {
            show_hypothesis(act_hypothesis, 0);
            printf("\n");
         }
         else
            printf(
              "\n--->>  Es konnte keine Hypothese erzeugt werden\n\n");
      }

      /*    show_exp_struktur(exp_struktur.first_block);*/

      frei_t_reg_liste(&hypo_passt);
      frei_t_reg_liste(&mischf_passt);
      hypo_passt = NULL;
      mischf_passt = NULL;
      nix_passt = NULL;
   }

}  /*TAKE_EXAMPLE*/


choose_act_hypo(sub_hypos, hypo)
   number_list *sub_hypos;
   int hypo;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : CHOOSE_ACT_HYPO gestattet es, aus einer mittels     **/
   /** -----------   gh.../al erzeugten Liste von Hypothesen eine        **/
   /**               Hypothese auszusuchen.                              **/
   /**                 **/
   /**                                                                   **/
   /***********************************************************************/
   integer i;
   integer h_anz_ergs;
   boolean ok;
   number_list *h_ergs1;
   number_list *h_ergs2;
   t_hypothesis *h_hyp;
   t_hypothesis *h_act_hyp;
   t_sub_hypo *h_sub_hyp;
   t_sub_hypo *h_act_sub_hyp;
   int forlim;

   /*
     writeln('CHOOSE_ACT_HYPO');
     writeln('hypo: ',hypo);
     while (sub_hypos<>nil) do
       begin
        writeln(sub_hypos^.number);
        sub_hypos:=sub_hypos^.next
       end;
   */
   h_hyp = hypo_list;
   forlim = hypo;
   for (i = 1; i < forlim; i++)
   {
      if (h_hyp != NULL)
         h_hyp = h_hyp->next_x;
   }
   if (h_hyp != NULL)
   {
      neu_t_hypothesis(&h_act_hyp);
      *h_act_hyp = *h_hyp;
      h_act_hyp->hypos = NULL;
      h_act_hyp->next_x = NULL;
      ok = false;
      if (sub_hypos == NULL)
      {
         h_sub_hyp = h_hyp->hypos;
         h_act_hyp->hypos = NULL;
         while (h_sub_hyp != NULL)
         {
            if (h_act_hyp->hypos == NULL)
            {
               neu_t_sub_hypo(&h_act_hyp->hypos);
               h_act_sub_hyp = h_act_hyp->hypos;
            }
            else
            {
               neu_t_sub_hypo(&h_act_sub_hyp->next_x);
               h_act_sub_hyp = h_act_sub_hyp->next_x;
            }
            *h_act_sub_hyp = *h_sub_hyp;
            ok = true;
            h_sub_hyp = h_sub_hyp->next_x;
         }
      }
      else
      {
         h_ergs1 = NULL;
         h_anz_ergs = 0;
         while (sub_hypos != NULL)
         {
            h_sub_hyp = h_hyp->hypos;
            forlim = sub_hypos->number;
            for (i = 1; i < forlim; i++)
            {
               if (h_sub_hyp != NULL)
                  h_sub_hyp = h_sub_hyp->next_x;
            }
            if (h_sub_hyp != NULL)
            {
               neu_t_sub_hypo(&h_act_sub_hyp);
               *h_act_sub_hyp = *h_sub_hyp;
               h_act_sub_hyp->next_x = h_act_hyp->hypos;
               h_act_hyp->hypos = h_act_sub_hyp;
               h_ergs2 = (number_list *)malloc(sizeof(number_list));
               h_ergs2->number = h_sub_hyp->erg_nr;
               h_ergs2->next_x = h_ergs1;
               h_ergs1 = h_ergs2;
               h_anz_ergs++;
               ok = true;
            }
            else
               printf(
                 "\n--->> Keine Unter-Hypothese mit Nummer: %2d vorhanden\n\n",
                 sub_hypos->number);
            sub_hypos = sub_hypos->next_x;
         }
         h_act_hyp->ergs = h_ergs1;
         h_act_hyp->anz_ergs = h_anz_ergs;
      }
      if (ok)
      {
         delete_hypothesis(&act_hypothesis);
         act_hypothesis = *h_act_hyp;
      }
      else
         printf(
           "\n--->> Fuer Nummer: %2d konnte keine Hypothese ausgewaehlt werden\n\n",
           hypo);
   }
   else
      printf("\n--->> Keine Hypothese mit Nummer: %2d vorhanden\n\n",
             hypo);

}  /*CHOOSE_ACT_HYPO*/


show_act_hypo()
{
   if (act_hypothesis.args == NULL)
      printf("\n--->> Es ist keine aktuelle Hypothese vorhanden!!!\n\n");
   else
      show_hypothesis(act_hypothesis, 0);
   printf("\n");
}  /*SHOW_ACT_HYPO*/


show_act_examples()
{
   t_reg *h_rg;

   if (exp_struktur.first_block != NULL && act_hypothesis.args != NULL)
   {
      zeige_mischform(exp_struktur.first_block->l_mischf,
                      exp_struktur.first_block->r_mischf, false);
      h_rg = exp_struktur.first_block->first_reg;
      while (h_rg != NULL)
      {
         /*      h_rg^.lfd_nr:=lfd_nr;
               lfd_nr:=lfd_nr+1; */
         zeige_array_exp(h_rg, exp_struktur.first_block->anz_exp,
                         exp_struktur.first_block->trenner);
         h_rg = h_rg->next_x;
      }
      printf("       **********************************************\n\n");
   }
   else
      printf("\n--->> Es sind keine aktuellen Beispiele vorhanden!!!\n\n");
}  /*SHOW_ACT_EXAMPLES*/



generate_hypothesis(nr, numbers, all)
   int nr;
   number_list *numbers;
   boolean all;
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : Generate_Hypothesis generiert nach Moeglichkeit     **/
   /** -----------   zu der Faktorisierungs-Sequenz nr (dort zu den      **/
   /**               Regeln numbers, falls numbers<>nil, sonst zu allen) **/
   /**               Hypothesen fuer die Funktionalitaet der vermerkten  **/
   /**               Exponenten untereinander. Dabei werden die          **/
   /**               Funktionenklassen eingeschraenkt. Moeglich sind zur **/
   /**               Zeit lineare Funktionen und Polynome. (siehe Befehl **/
   /**               hs) Der Benutzer muss auch spezifizieren, welche    **/
   /**               Exponenten Argumente und welche Ergebniswerte sind. **/
   /**               (in der Form f(ei,...,ej)->(el,..,ek)               **/
   /**               Bei mehreren Ergebnisexp. werden parallel auszu-    **/
   /**               fuehrende Funktionen generiert. Mehrere Argumentexp.**/
   /**               sind nur bei linearen Funktionen zulaessig.         **/
   /**                                                                   **/
   /***********************************************************************/
   t_mf_block *bl;
   number_list *args;
   number_list *ergs;
   integer anz_args;
   integer anz_ergs;
   boolean ok;


   /*
writeln('nr:',nr);
if numbers<>nil then writeln('numbers<>nil')
                   else writeln('numbers=nil');
if all          then writeln('all')
                   else writeln('not all');
   */


   search_block(nr, &bl);

   if (bl == NULL)
      printf("--->> There is no Sequence with Number: %12d\n", nr);
   else
   {
      mark_rules(numbers, bl, &ok);
      if (ok)
      {
         delete_all_other_blocks(bl);
         /*       show_exp_struktur(bl);*/
         if (all)
         {
            all_hypothesis(bl, &ok);
            show_all_hypothesis(hypo_list);
         }
         else
         {
            scan_function_type(&args, &ergs, &anz_args, &anz_ergs,
                               bl->anz_exp, &ok);
            if (ok)
            {
               new_hypothesis(args, ergs, anz_args, anz_ergs, bl,
                              &act_hypothesis, &ok);
               if (act_hypothesis.anz_hypos > 0)
               {
                  show_hypothesis(act_hypothesis, 0);
                  printf("\n");
               }
               else
                  printf(
                    "\n--->>  Es konnte keine Hypothese erzeugt werden\n\n");
            }
         }
      }
      else
         printf("\n--->>  Keine der angegebenen Zeilen vorhanden\n\n");
   }
}  /*GENERATE_HYPOTHESIS*/




/* End. */
