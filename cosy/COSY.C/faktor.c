/* Output from p2c, the Pascal-to-C translator */
/* From input file "faktor.pas" */


#include "p2c.h"
#include "p2clib.inc"
#include "prakt.inc"
#include "dekl.inc"
#include "speicher.inc"
#include "zeigen.inc"




#define A_KL            'a'
#define B_KL            'b'

#define INIT_MAX_SPALTE  20


char stack[101];
integer top;

integer max_spalte;   /*fuer ausgabe von faktorisierungen*/

t_exp_struktur exp_struktur = { NULL, NULL, NULL, 0 };

integer fct_nummer = 0;



print_max_fakt_liste(ml)
   maxform *ml;
{

   /***********************************************************************/
   /** print_max_fakt_liste dient der Ausgabe einer maxform-Liste auf    **/
   /** dem Bildschirm.                                                   **/
   /***********************************************************************/
   if (ml == NULL)
      printf("liste leer: siehe faktor.pas/print_max_fakt_listen\n");
   else
   {
      printf("%2c", ' ');
      do
      {
         ausgabe(ml->w);
         printf("\n");
         ml = ml->n;
         if (ml != NULL)
            printf("%38c", ' ');
      } while (ml != NULL);
      /*writeln;*/
   }
}






maxform *faktorisiere_wort(w1)
   wort w1;
{

   /***********************************************************************/
   /** faktorisiere_wort berechnet zu dem Wort w1 die Liste der Maxi-    **/
   /** malformen. Diese Funktion ist die Schnittstelle zu dem Praktikum  **/
   /** Effiziente Alg. WS 89/90.                                         **/
   /***********************************************************************/
   faktor *w2;
   char w3[256];
   integer fe;
   integer le;

   if (w1.length == 0)
   {
      w2 = NULL;
      le = 0;
      fe = 0;
      /*weil parse mit einem leeren wort nicht funktioniert*/
   }
   else
   {
      sprintf(w3, "%.*s", MAXLENG, w1.str);
      w3[w1.length] = '\0';
      w2 = parse(&fe, &le, w3);
   }
   if (fe == 0)
      return (maxim(w2, le));
   else
   {
      printf(
        "fehler beim worteinlesen: siehe faktor.pas/faktorisiere_wort\n");
      return (NULL);
   }

}





print_str_max_fakt_listen(ml1, ml2)
   str_maxf *ml1;
   str_maxf *ml2;
{

   /***********************************************************************/
   /** print_str_max_fakt_listen dient der Ausgabe zweier maxform-Listen **/
   /** (normalerweise Maximalf. der linken und rechten Seite einer       **/
   /** Regel) auf dem Bildschirm. ml1 wird als linke Spalte ausgegeben,  **/
   /** ml2 als rechte. Dabei wird zuerst die max. Laenge der linken      **/
   /** Seiten berechnet. Dieser Wert wird global ueber Proz.-aufrufe ge- **/
   /** merkt, so dass die Spalte fuer den Beginn der rechten Seiten      **/
   /** monoton waechst. Initialisiert wird er mit 20.                    **/
   /***********************************************************************/
   str_maxf *hilf;



   if (ml1 == NULL && ml2 == NULL)
      printf("listen leer: siehe faktor.pas/print_str_max_fakt_listen\n");
   else
   {
      /*max_spalte:=0;  wird global gemacht*/
      hilf = ml1;
      while (hilf != NULL)
      {
         if (strlen(hilf->w) > max_spalte)
            max_spalte = strlen(hilf->w);
         hilf = hilf->next_x;
      }
      do
      {
         if (ml1 != NULL)
         {
            printf("%s%*c",
                   ml1->w, max_spalte - strlen(ml1->w) + 5, ' ');
            ml1 = ml1->next_x;
         }
         else
            printf("%*c", max_spalte + 5, ' ');
         if (ml2 != NULL)
         {
            if (*ml2->w != '\0')
               printf("%s", ml2->w);
            else
               printf("<eps>");
            ml2 = ml2->next_x;
         }
         printf("\n");
         if (ml1 != NULL || ml2 != NULL)
            printf("%17c", ' ');
      } while (ml1 != NULL || ml2 != NULL);
   }
}


/* Local variables for mische: */
struct LOC_mische {
   char a[MAXLENG + 1];
   char b[MAXLENG + 1];
   integer i;
   integer j;
} ;

int korr_klammer(art, LINK)
   int art;
   struct LOC_mische *LINK;
{

   /***********************************************************************/
   /** korr_klammer sucht in den als globale Variable zugreifbaren       **/
   /** Woertern a bzw. b die zu der Klammer an Stelle i bzw. j (auch     **/
   /** global) korrespondierende Klammer.                                **/
   /** Der Parameter art gibt an, ob in a oder b eine schliessende       **/
   /** oder eine oeffnende Klammer gesucht wird.                         **/
   /** Rueckgabewert ist die Anzahl der Buchstaben zwischen den korresp. **/
   /** Klammern.                                                         **/
   /***********************************************************************/
   integer wo;
   integer st;
   integer bst;   /* st zaehl klammerniveau, bst die buchstaben */

   st = 1;
   bst = 1;
   switch (art)
   {

    case -2:  /*korrespondierende oeffnende klammer in b*/
      wo = LINK->j;   /*wo auf aktuelle stelle*/
      while (st != 0)
      {
         wo--;
         if (LINK->b[wo - 1] == '(')
            st--;
         else if (LINK->b[wo - 1] == ')')
         {
            do
            {
               wo--;
            } while (LINK->b[wo - 1] != ')');
            st++;
         }
         else
            bst++;
      }
      break;

    case -1:  /*korrespondierende oeffnende klammer in a*/
      wo = LINK->i;   /*wo auf aktuelle stelle*/
      while (st != 0)
      {
         wo--;
         if (LINK->a[wo - 1] == '(')
            st--;
         else if (LINK->a[wo - 1] == ')')
         {
            do
            {
               wo--;
            } while (LINK->a[wo - 1] != ')');
            st++;
         }
         else
            bst++;
      }
      break;

    case 2:  /*korrespondierende schliessende klammer in b*/
      wo = LINK->j;   /*wo auf aktuelle stelle*/
      while (st != 0)
      {
         wo++;
         if (LINK->b[wo - 1] == ')')
         {
            st--;
            do
            {
               wo++;
            } while (LINK->b[wo - 1] != ')');
         }
         else if (LINK->b[wo - 1] == '(')
            st++;
         else
            bst++;
      }
      break;

    case 1:  /*korrespondierende schliessende klammer in a*/
      wo = LINK->i;   /*wo auf aktuelle stelle*/
      while (st != 0)
      {
         wo++;
         if (LINK->a[wo - 1] == ')')
         {
            st--;
            do
            {
               wo++;
            } while (LINK->a[wo - 1] != ')');
         }
         else if (LINK->a[wo - 1] == '(')
            st++;
         else
            bst++;
      }
      break;
   }
   return (bst);
}





mische(a_, b_, c, ok)
   char a_[MAXLENG + 1];
   char b_[MAXLENG + 1];
   char c[MAXLENG + 1];
   boolean *ok;
{

   /***********************************************************************/
   /** Die Prozedur Mische hat als Eingabe zwei faktorisierte Woerter    **/
   /** a,b in String-Form und als Ausgabe ein faktorisiertes Wort c      **/
   /** in String-Form und eine Status-Variable ok.                       **/
   /** Sie dient dazu, wenn moeglich die Faktor-Struktur von a und b     **/
   /** zu 'mischen', d.h. ein Wort c zu berechnen, das sowohl die        **/
   /** Faktor-Struktur von a als auch von b besitzt. Die Potenzen werden **/
   /** von a uebernommen. Beispiele:                                     **/
   /**    a = (ab)*2cde  b = abc(de)*2 --> c  = (ab)*2c(de)*1            **/
   /**    a = (ab)*2c    b = a(bc)*2   --> ok = false                    **/
   /** Die Prozedur arbeitet derart, dass zwei Zeiger i und j uber a     **/
   /** und b geschoben werden und nach den moeglichen Zeichengruppen     **/
   /** (oeffnende-, schliessende Klammer, Buchstabe) Fallunterscheidung  **/
   /** gemacht wird.                                                     **/
   /***********************************************************************/
   struct LOC_mische V;
   integer k;   /* positionen in a,b,c */
   integer t1;
   integer t2;

   strcpy(V.a, a_);
   strcpy(V.b, b_);

   top = 0;
   stack[top] = 'x';
   V.i = 1;
   V.j = 1;
   k = 1;
   *c = '\0';
   *ok = true;

   while (V.i <= strlen(V.a) && V.j <= strlen(V.b) && *ok)
   {

      if (V.a[V.i - 1] == '(')
      {
         if (V.b[V.j - 1] == '(')
         {
            t1 = korr_klammer(1, &V);
                /*korresp. schliessende klammer in a*/
            t2 = korr_klammer(2, &V);
                /*korresp. schliessende klammer in b*/
            if (t1 == t2)
            {
               c[k - 1] = '(';
               k++;
               V.i++;
               V.j++;
            }
            else if (t1 > t2)
            {
               c[k - 1] = '(';
               k++;
               top++;
               stack[top] = A_KL;
               V.i++;
            }
            else
            {
               c[k - 1] = '(';
               k++;
               top++;
               stack[top] = B_KL;
               V.j++;
            }
         }  /* ( - ( */
         else if (V.b[V.j - 1] == ')')
         {
            if (stack[top] == B_KL)
            {
               top--;
               c[k - 1] = ')';
               k++;

               c[k - 1] = '(';
               k++;
               c[k - 1] = '1';
               k++;
               c[k - 1] = ')';
               k++;

               do
               {
                  V.j++;
               } while (V.b[V.j - 1] != ')');
               V.j++;
            }
            else
               *ok = false;   /*writeln('() stackfehler');*/
         }
         else
         {
            c[k - 1] = '(';
            k++;
            top++;
            stack[top] = A_KL;
            V.i++;
         }

      }
      else if (V.a[V.i - 1] == ')')
      {
         if (V.b[V.j - 1] == '(')
         {
            if (stack[top] == A_KL)
            {
               top--;
               c[k - 1] = ')';
               k++;
               do
               {
                  V.i++;
                  c[k - 1] = V.a[V.i - 1];
                  k++;
               } while (V.a[V.i - 1] != ')');
               V.i++;
            }
            else
               *ok = false;   /*writeln(')( stackfehler');*/
         }  /* ) - ( */
         else if (V.b[V.j - 1] == ')')
         {
            t1 = korr_klammer(-1, &V);
                /*korresp. oeffnende klammer in a*/
            t2 = korr_klammer(-2, &V);
                /*korresp. oeffnende klammer in b*/
            if (t1 == t2)
            {
               c[k - 1] = ')';
               k++;
               do
               {
                  V.i++;
                  c[k - 1] = V.a[V.i - 1];
                  k++;
               } while (V.a[V.i - 1] != ')');
               V.i++;
               do
               {
                  V.j++;
               } while (V.b[V.j - 1] != ')');
               V.j++;
            }
            else if (t1 > t2)
            {
               if (stack[top] == B_KL)
                  top--;
               else
                  *ok = false;
               c[k - 1] = ')';
               k++;

               c[k - 1] = '(';
               k++;
               c[k - 1] = '1';
               k++;
               c[k - 1] = ')';
               k++;

               do
               {
                  V.j++;
               } while (V.b[V.j - 1] != ')');
               V.j++;
            }
            else
            {
               if (stack[top] == A_KL)
                  top--;
               else
                  *ok = false;
               c[k - 1] = ')';
               k++;
               do
               {
                  V.i++;
                  c[k - 1] = V.a[V.i - 1];
                  k++;
               } while (V.a[V.i - 1] != ')');
               V.i++;
            }
         }
         else if (stack[top] == A_KL)
         {
            top--;
            c[k - 1] = ')';
            k++;
            do
            {
               V.i++;
               c[k - 1] = V.a[V.i - 1];
               k++;
            } while (V.a[V.i - 1] != ')');
            V.i++;
         }
         else
            *ok = false;   /*writeln(')b stackfehler');*/

      }
      else if (V.b[V.j - 1] == '(')
      {
         c[k - 1] = '(';
         k++;
         top++;
         stack[top] = B_KL;
         V.j++;
      }
      else if (V.b[V.j - 1] == ')')
      {
         if (stack[top] == B_KL)
         {
            top--;
            c[k - 1] = ')';
            k++;

            c[k - 1] = '(';
            k++;
            c[k - 1] = '1';
            k++;
            c[k - 1] = ')';
            k++;

            do
            {
               V.j++;
            } while (V.b[V.j - 1] != ')');
            V.j++;
         }
         else
            *ok = false;   /*writeln('b) stackfehler');*/
      }
      else if (V.a[V.i - 1] == V.b[V.j - 1])
      {
         c[k - 1] = V.a[V.i - 1];
         k++;
         V.i++;
         V.j++;
      }
      else
         *ok = false;   /*writeln('b<>b');*/

   }  /*while*/

   if (*ok)
   {
      if (V.i <= strlen(V.a))
      {
         while (V.i <= strlen(V.a) && V.a[V.i - 1] == ')'
                && stack[top] == A_KL)
         {
            c[k - 1] = ')';
            k++;
            do
            {
               V.i++;
               c[k - 1] = V.a[V.i - 1];
               k++;
            } while (V.a[V.i - 1] != ')');
            V.i++;
            top--;
         }
         *ok = (top == 0 && V.i == strlen(V.a) + 1);
      }
      else if (V.j <= strlen(V.b))
      {
         while (V.j <= strlen(V.b) && V.b[V.j - 1] == ')'
                && stack[top] == B_KL)
         {
            c[k - 1] = ')';
            k++;

            c[k - 1] = '(';
            k++;
            c[k - 1] = '1';
            k++;
            c[k - 1] = ')';
            k++;

            do
            {
               V.j++;
            } while (V.b[V.j - 1] != ')');
            V.j++;
            top--;
         }
         *ok = (top == 0 && V.j == strlen(V.b) + 1);
      }
   }

   c[k - 1] = '\0';

   /*     writeln('Mische mit :',a,'  ',b,' Ergeb.: ',c);  */


   /* ( - ) */

   /*b.body[j]=buchst*/
   /* ( - buchst */
   /* ) - ) */

   /*b.body[j]=buchst*/
   /* ) - buchst */

   /*a.body[i]=buchst*/
   /* buchst - ( */

   /* buchst - ) */

   /*b.body[j]=buchst*/
   /* buchst - buchst */
   /*writeln('nicht ok aus while')*/
}  /*mische*/


/* Local variables for passend: */
struct LOC_passend {
   char a[MAXLENG + 1];
   char b[MAXLENG + 1];
   integer i;
   integer j;   /* positionen in a,b */
} ;

int korr_klammer_x(art, LINK)
   int art;
   struct LOC_passend *LINK;
{

   /***********************************************************************/
   /** korr_klammer sucht in den als globale Variable zugreifbaren       **/
   /** Woertern a bzw. b die zu der Klammer an Stelle i bzw. j (auch     **/
   /** global) korrespondierende Klammer.                                **/
   /** Der Parameter art gibt an, ob in a oder b eine schliessende       **/
   /** oder eine oeffnende Klammer gesucht wird.                         **/
   /** Rueckgabewert ist die Anzahl der Buchstaben zwischen den korresp. **/
   /** Klammern.                                                         **/
   /***********************************************************************/
   integer wo;
   integer st;
   integer bst;   /* st zaehl klammerniveau, bst die buchstaben */

   st = 1;
   bst = 1;
   switch (art)
   {

    case -2:  /*korrespondierende oeffnende klammer in b*/
      wo = LINK->j;   /*wo auf aktuelle stelle*/
      while (st != 0)
      {
         wo--;
         if (LINK->b[wo - 1] == '(')
            st--;
         else if (LINK->b[wo - 1] == ')')
         {
            do
            {
               wo--;
            } while (LINK->b[wo - 1] != ')');
            st++;
         }
         else
            bst++;
      }
      break;

    case -1:  /*korrespondierende oeffnende klammer in a*/
      wo = LINK->i;   /*wo auf aktuelle stelle*/
      while (st != 0)
      {
         wo--;
         if (LINK->a[wo - 1] == '(')
            st--;
         else if (LINK->a[wo - 1] == ')')
         {
            do
            {
               wo--;
            } while (LINK->a[wo - 1] != ')');
            st++;
         }
         else
            bst++;
      }
      break;

    case 2:  /*korrespondierende schliessende klammer in b*/
      wo = LINK->j;   /*wo auf aktuelle stelle*/
      while (st != 0)
      {
         wo++;
         if (LINK->b[wo - 1] == ')')
         {
            st--;
            do
            {
               wo++;
            } while (LINK->b[wo - 1] != ')');
         }
         else if (LINK->b[wo - 1] == '(')
            st++;
         else
            bst++;
      }
      break;

    case 1:  /*korrespondierende schliessende klammer in a*/
      wo = LINK->i;   /*wo auf aktuelle stelle*/
      while (st != 0)
      {
         wo++;
         if (LINK->a[wo - 1] == ')')
         {
            st--;
            do
            {
               wo++;
            } while (LINK->a[wo - 1] != ')');
         }
         else if (LINK->a[wo - 1] == '(')
            st++;
         else
            bst++;
      }
      break;
   }
   return (bst);
}


boolean passend(a_, b_, exp)
   char a_[MAXLENG + 1];
   char b_[MAXLENG + 1];
   char exp[MAXLENG + 1];
{

   /***********************************************************************/
   /** Die Funktion passend entscheidet, ob die Struktur von b auf die   **/
   /** Struktur von a 'passt', d.h. ob die Struktur von b durch          **/
   /** korrektes Einfuegen von Klammern in die Struktur von a ueber-     **/
   /** fuehrt werden kann. In exp werden die Potenzen von b vermerkt.    **/
   /** Dies ist noetig, weil die '1-er-Potenzen' aus b alleine nicht     **/
   /** ableitbar sind.                                                   **/
   /** Beispiele:                                                        **/
   /**   a = (a(bc)*2)*3        b = abc           passt   exp: 1 1       **/
   /**   a = a(bc)*2            b = (ab)*2c       passt nicht            **/
   /**   a = (a(b)*2(c)*2d)*2   b = (a(bc)*2d)*2  passt nicht            **/
   /***********************************************************************/
   struct LOC_passend V;
   integer stack;
   boolean ok;
   integer t1;
   integer t2;


   strcpy(V.a, a_);
   strcpy(V.b, b_);

   *exp = '\0';
   V.i = 1;
   V.j = 1;
   ok = true;
   stack = 0;

   while (V.i <= strlen(V.a) && V.j <= strlen(V.b) && ok)
   {

      if (V.a[V.i - 1] == '(')
      {
         if (V.b[V.j - 1] == '(')
         {
            t1 = korr_klammer_x(1, &V);
                /*korresp. schliessende klammer in a*/
            t2 = korr_klammer_x(2, &V);
                /*korresp. schliessende klammer in b*/
            if (t1 == t2)
            {
               V.i++;
               V.j++;
            }
            else if (t1 > t2)
            {
               V.i++;
               stack++;
            }
            else
               ok = false;
         }  /* ( - ( */
         else if (V.b[V.j - 1] == ')')
            ok = false;
         else
         {
            V.i++;
            stack++;
         }

      }
      else if (V.a[V.i - 1] == ')')
      {
         if (V.b[V.j - 1] == '(')
         {
            if (stack > 0)
            {
               do
               {
                  V.i++;
               } while (V.a[V.i - 1] != ')');
               V.i++;
               stack--;
               strcat(exp, " ");
               exp[strlen(exp) - 1] = '1';
               strcat(exp, " ");
               exp[strlen(exp) - 1] = ' ';
            }
            else
               ok = false;
         }  /* ) - ( */
         else if (V.b[V.j - 1] == ')')
         {
            t1 = korr_klammer_x(-1, &V);
                /*korresp. oeffnende klammer in a*/
            t2 = korr_klammer_x(-2, &V);
                /*korresp. oeffnende klammer in b*/
            if (t1 == t2)
            {
               do
               {
                  V.i++;
               } while (V.a[V.i - 1] != ')');
               V.i++;
               V.j++;   /*auf '('*/
               do
               {
                  V.j++;
                  strcat(exp, " ");
                  exp[strlen(exp) - 1] = V.b[V.j - 1];
               } while (V.b[V.j - 1] != ')');
               V.j++;
               exp[strlen(exp) - 1] = ' ';
            }
            else if (t1 < t2)
            {
               do
               {
                  V.i++;
               } while (V.a[V.i - 1] != ')');
               V.i++;
               stack--;
               strcat(exp, " ");
               exp[strlen(exp) - 1] = '1';
               strcat(exp, " ");
               exp[strlen(exp) - 1] = ' ';
            }
            else
               ok = false;
         }
         else if (stack > 0)
         {
            do
            {
               V.i++;
            } while (V.a[V.i - 1] != ')');
            V.i++;
            stack--;
            strcat(exp, " ");
            exp[strlen(exp) - 1] = '1';
            strcat(exp, " ");
            exp[strlen(exp) - 1] = ' ';
         }
         else
            ok = false;

      }
      else if (V.b[V.j - 1] == '(')
         ok = false;
      else if (V.b[V.j - 1] == ')')
         ok = false;
      else if (V.a[V.i - 1] == V.b[V.j - 1])
      {
         V.i++;
         V.j++;
      }
      else
         ok = false;   /*writeln('b<>b');*/

   }  /*while*/

   if (ok)
   {
      if (V.i <= strlen(V.a))
      {
         while (V.i <= strlen(V.a) && V.a[V.i - 1] == ')' && stack > 0)
         {
            do
            {
               V.i++;
            } while (V.a[V.i - 1] != ')');
            V.i++;
            stack--;
            strcat(exp, " ");
            exp[strlen(exp) - 1] = '1';
            strcat(exp, " ");
            exp[strlen(exp) - 1] = ' ';
         }
         ok = (V.i == strlen(V.a) + 1 && stack == 0);
      }
      else if (V.j <= strlen(V.b))
         ok = false;
   }

   return (ok);

   /*t1<t2*/
   /* ( - ) */

   /*b.body[j]=buchst*/
   /* ( - buchst */
   /*t1>t2*/
   /* ) - ) */

   /*b.body[j]=buchst*/
   /* ) - buchst */

   /*a.body[i]=buchst*/
   /* buchst - ( */

   /* buchst - ) */

   /*b.body[j]=buchst*/
   /* buchst - buchst */
   /*writeln('nicht ok aus while')*/
}  /*passend*/







print_rule_not_exists2(number)
   int number;
{
   printf("\007--->>  There is no rule with number   %7d   !!!\n",
          number);
   printf("--->>  Please look for the rules by :   SH:RU   !!!\n\n");
}




print_not_existing_rules(numbers)
   number_list *numbers;
{
   while (numbers != NULL)
   {
      print_rule_not_exists2(numbers->number);
      numbers = numbers->next_x;
   }
}




add_number(numbers, number)
   number_list **numbers;
   int number;
{
   number_list *h_num1;
   number_list *h_num2;
   boolean weiter;

   weiter = true;
   h_num1 = *numbers;
   h_num2 = *numbers;
   while (h_num1 != NULL && weiter)
   {
      if (h_num1->number < number)
      {
         h_num2 = h_num1;
         h_num1 = h_num1->next_x;
      }
      else
         weiter = false;
   }
   if (h_num1 == h_num2)
   {
      h_num1 = (number_list *)malloc(sizeof(number_list));
      h_num1->number = number;
      h_num1->next_x = *numbers;
      *numbers = h_num1;
   }
   else
   {
      h_num2->next_x = (number_list *)malloc(sizeof(number_list));
      h_num2 = h_num2->next_x;
      h_num2->number = number;
      h_num2->next_x = h_num1;
   }
}



char *inttostring_s(result, i)
   char result[MAXLENG + 1];
   int i;
{

   /***********************************************************************/
   /** IntToString_S wandelt eine positive Integer-Zahl in einen         **/
   /** entsprechenden String vom Typ str_wort um.                        **/
   /** Das Ergebnis ist linksbuendig.                                    **/
   /**                                                                   **/
   /***********************************************************************/
   integer j;
   integer d;
   char h[MAXLENG + 1];

   *h = '\0';
   d = 1;
   while (i / d > 0)
      d *= 10;
   d /= 10;
   j = 1;
   while (d > 0)
   {
      h[j - 1] = i / d + '0';
      i %= d;
      d /= 10;
      j++;
   }
   h[j - 1] = '\0';
   return (strcpy(result, h));
}  /*IntToString_S*/





p_wort_nach_str_wort(pw, wf)
   faktor *pw;
   str_maxf *wf;
{

   /***********************************************************************/
   /** p_wort_nach_wort wandelt ein Wort in der Datenstruktur des        **/
   /** Praktikums p_wort in die Datenstruktur str_maxf (String) um.      **/
   /***********************************************************************/
   integer i;
   char a[MAXLENG + 1];
   int forlim;

   while (pw != NULL)
   {
      if (pw->trivial)
      {
         wf->anz_bst++;
         if (pw->p > 1)
         {
            strcat(wf->w, " ");
            wf->w[strlen(wf->w) - 1] = '(';
         }
         strcat(wf->w, " ");
         wf->w[strlen(wf->w) - 1] = pw->UU.letter;
         if (pw->p > 1)
         {
            strcat(wf->w, " ");
            wf->w[strlen(wf->w) - 1] = ')';
            strcat(wf->w, " ");
            wf->w[strlen(wf->w) - 1] = '(';
            inttostring_s(a, pw->p);
            forlim = strlen(a);
            for (i = 0; i < forlim; i++)
            {
               strcat(wf->w, " ");
               wf->w[strlen(wf->w) - 1] = a[i];
            }
            strcat(wf->w, " ");
            wf->w[strlen(wf->w) - 1] = ')';
         }
      }
      else
      {
         strcat(wf->w, " ");
         wf->w[strlen(wf->w) - 1] = '(';
         p_wort_nach_str_wort(pw->UU.faktorwort, wf);
         strcat(wf->w, " ");
         wf->w[strlen(wf->w) - 1] = ')';

         strcat(wf->w, " ");
         wf->w[strlen(wf->w) - 1] = '(';
         inttostring_s(a, pw->p);
         forlim = strlen(a);
         for (i = 0; i < forlim; i++)
         {
            strcat(wf->w, " ");
            wf->w[strlen(wf->w) - 1] = a[i];
         }
         strcat(wf->w, " ");
         wf->w[strlen(wf->w) - 1] = ')';

      }
      pw = pw->next_x;
   }
}  /*p_wort_nach_str_wort*/







maxl_nach_maxfl(ml, wl)
   maxform *ml;
   str_maxf **wl;
{

   /***********************************************************************/
   /** maxl_nach_maxfl wandelt eine maxform-Liste der (Praktikums-       **/
   /** struktur) list_of_max in eine maxform-Liste der Struktur          **/
   /** list_of_str_maxf, bei der die Maxformen als Strings               **/
   /** repaesentiert sind, um.                                           **/
   /***********************************************************************/
   str_maxf *hilf;

   *wl = NULL;
   while (ml != NULL)
   {
      if (*wl == NULL)
      {
         neu_str_maxf(wl);
         hilf = *wl;
      }
      else
      {
         neu_str_maxf(&hilf->next_x);
         hilf = hilf->next_x;
      }
      *hilf->w = '\0';
      hilf->anz_bst = 0;
      p_wort_nach_str_wort(ml->w, hilf);
      ml = ml->n;
   }
   if (*wl != NULL)
      hilf->next_x = NULL;
}  /*maxl_nach_maxfl*/


int minimum_fak(rule_numbers)
   number_list **rule_numbers;
{
   int result;
   number_list *min_number;
   number_list *numbers;
   boolean first;



   if ((*rule_numbers)->next_x == NULL)
   {
      result = (*rule_numbers)->number;
      *rule_numbers = NULL;
   }
   else
   {
      min_number = *rule_numbers;
      numbers = *rule_numbers;
      first = true;
      while (first && numbers->next_x != NULL)
      {
         if (numbers->next_x->number < min_number->number)
         {
            min_number = numbers;
            first = false;
         }
         numbers = numbers->next_x;
      }
      while (numbers->next_x != NULL)
      {
         if (numbers->next_x->number < min_number->next_x->number)
            min_number = numbers;
         numbers = numbers->next_x;
      }
      if (min_number == *rule_numbers)
      {
         if (first)
         {
            result = min_number->number;
            *rule_numbers = (*rule_numbers)->next_x;
         }
         else
         {
            result = min_number->next_x->number;
            min_number->next_x = min_number->next_x->next_x;
         }
      }
      else
      {
         result = min_number->next_x->number;
         min_number->next_x = min_number->next_x->next_x;
      }
   }
   return (result);
}






fakt_rules(set_of_rules, rule_numbers)
   regelmenge **set_of_rules;
   number_list *rule_numbers;
{  /**FAKT_RULES**/

   /***********************************************************************/
   /** FAKT_RULES berechnet zu den Regeln, deren Nummern in rule_numbers **/
   /** uebergeben werden, die Maximalformen und speichert sie bei den    **/
   /** entsprechenden Regeln in set_of_rules ab, allerdings nur, falls   **/
   /** dies noch nicht getan wurde.                                      **/
   /** Auf jeden Fall werden die Maximalformen auf dem Bildschirm ange-  **/
   /** zeigt.                                                            **/
   /***********************************************************************/
   regelmenge *ptr;
   number_list *wrong_numbers;
   integer min;
   integer i;
   boolean found;
   maxform *ml1;
   maxform *ml2;



   max_spalte = INIT_MAX_SPALTE;
   i = 1;
   found = true;
   ptr = *set_of_rules;
   wrong_numbers = NULL;

   printf("\n       **********************************************\n");
   printf("       Factorized rules :\n");
   printf("       **********************************************\n");

   while (rule_numbers != NULL && found)
   {
      if (ptr == NULL)
      {
         found = false;
         while (rule_numbers != NULL)
         {
            /*              PRINT_RULE_NOT_EXISTS2(rule_numbers^.number);*/
            add_number(&wrong_numbers, rule_numbers->number);
            rule_numbers = rule_numbers->next_x;
         }
      }
      else
      {
         min = minimum_fak(&rule_numbers);
         while (min != i && ptr != NULL)
         {
            i++;
            ptr = ptr->next_x;
         }

         if (min == i && ptr != NULL)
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

            printf("          %4d:  ", i);
            print_str_max_fakt_listen(ptr->r.l_maxf, ptr->r.r_maxf);
            printf("\n");

            if (ptr != NULL)
            {
               ptr = ptr->next_x;
               i++;
            }
         }
         else
         {
            found = false;
            /*              PRINT_RULE_NOT_EXISTS2(min);*/
            add_number(&wrong_numbers, min);
            while (rule_numbers != NULL)
            {
               /*                  PRINT_RULE_NOT_EXISTS2(rule_numbers^.number);*/
               add_number(&wrong_numbers, rule_numbers->number);
               rule_numbers = rule_numbers->next_x;
            }
         }
      }
   }  /*while*/

   printf("       **********************************************\n\n");

   if (wrong_numbers != NULL)
      print_not_existing_rules(wrong_numbers);

}  /**FAKT_RULES**/





versch_potenzen(muster, text)
   faktor *muster;
   faktor *text;
{

   /***********************************************************************/
   /** versch_potenzen gibt bei zwei strukturgleichen Woertern die-      **/
   /** jenigen Potenzen, die sich unterscheiden, aus.                    **/
   /***********************************************************************/
   while (muster != NULL && text != NULL)
   {
      if (muster->trivial && text->trivial)
      {
         if (muster->p != text->p)
            printf("%d  ", text->p);
      }
      else if (!(muster->trivial || text->trivial))
      {
         versch_potenzen(muster->UU.faktorwort, text->UU.faktorwort);
         if (muster->p != text->p)
            printf("%d  ", text->p);
      }
      else
         printf("fehler bei faktor.pas/versch_potenzen\n");
      muster = muster->next_x;
      text = text->next_x;
   }
}




boolean gleiche_faktoren_struktur(muster, text)
   faktor *muster;
   faktor *text;
{

   /***********************************************************************/
   /** gleiche_faktoren_struktur untersucht, ob sich zwei faktorisierte  **/
   /** Woerter nur in den Potenzen, nicht aber in der Struktur unter-    **/
   /** scheiden.                                                         **/
   /***********************************************************************/
   boolean gleich;

   gleich = true;
   while (muster != NULL && text != NULL && gleich)
   {
      if (muster->trivial && text->trivial)
      {
         if (muster->UU.letter != text->UU.letter)
            gleich = false;
      }
      else if (!(muster->trivial || text->trivial))
         gleich = gleiche_faktoren_struktur(muster->UU.faktorwort,
                                            text->UU.faktorwort);
      else
         gleich = false;
      if (gleich)
      {
         muster = muster->next_x;
         text = text->next_x;
      }
   }
   return (gleich && muster == NULL && text == NULL);
}



vergl_faktoren(muster, text, treffer, wo)
   maxform *muster;
   maxform *text;
   boolean *treffer;
   maxform **wo;
{

   /***********************************************************************/
   /** vergl_faktoren untersucht, ob es ein Paar von faktorisierten      **/
   /** Woertern aus Muster und Text gibt, die die gleiche Faktoren-      **/
   /** Struktur besitzen. Wenn ja, zeigt wo auf das entsprechende Wort   **/
   /** in text.                                                          **/
   /***********************************************************************/
   maxform *hilf;
   boolean gefunden;

   gefunden = false;
   while (muster != NULL && !gefunden)
   {
      hilf = text;
      while (hilf != NULL && !gefunden)
      {
         if (gleiche_faktoren_struktur(muster->w, hilf->w))
            gefunden = true;
         else
            hilf = hilf->n;
      }
      if (!gefunden)
         muster = muster->n;
   }

   if (gefunden)
   {
      *treffer = true;
      *wo = hilf;
   }
   else
   {
      *treffer = false;
      *wo = NULL;
   }
}


int minimum_x(rule_numbers)
   number_list **rule_numbers;
{
   int result;
   number_list *min_number;
   number_list *numbers;
   boolean first;



   if ((*rule_numbers)->next_x == NULL)
   {
      result = (*rule_numbers)->number;
      *rule_numbers = NULL;
   }
   else
   {
      min_number = *rule_numbers;
      numbers = *rule_numbers;
      first = true;
      while (first && numbers->next_x != NULL)
      {
         if (numbers->next_x->number < min_number->number)
         {
            min_number = numbers;
            first = false;
         }
         numbers = numbers->next_x;
      }
      while (numbers->next_x != NULL)
      {
         if (numbers->next_x->number < min_number->next_x->number)
            min_number = numbers;
         numbers = numbers->next_x;
      }
      if (min_number == *rule_numbers)
      {
         if (first)
         {
            result = min_number->number;
            *rule_numbers = (*rule_numbers)->next_x;
         }
         else
         {
            result = min_number->next_x->number;
            min_number->next_x = min_number->next_x->next_x;
         }
      }
      else
      {
         result = min_number->next_x->number;
         min_number->next_x = min_number->next_x->next_x;
      }
   }
   return (result);
}



comp_fakt_strukt(set_of_rules, rule_numbers, erste_zahl)
   regelmenge *set_of_rules;
   number_list *rule_numbers;
   int erste_zahl;
{  /**COMP_FAKT_STRUKT**/

   /***********************************************************************/
   /** Diese Prozedur vergleicht die Maximalformen der in erste_zahl an- **/
   /** gegebenen Regel mit denjenigen von rule_numbers bzgl. ihrer Struk-**/
   /** tur. Dazu werden die Maximalformen der linken und rechten Seiten  **/
   /** der 'ersten_zahl'-Regel jeweils mit den entsprechenden Maximalfor-**/
   /** men der 'rule_numbers'-Regeln durch vergl_faktoren verglichen.    **/
   /** Gibt es sowohl bei linker als auch bei rechter Seite Ueberein-    **/
   /** stimmungen, wird die Regel auf dem Bildschirm angezeigt.          **/
   /** Sind die genannten Maximalformen noch nicht abgespeichert,so wird **/
   /** dies hier getan.                                                  **/
   /***********************************************************************/
   regelmenge *ptr;
   number_list *wrong_numbers;
   integer min;
   integer i;
   boolean found;
   maxform *ml1;
   maxform *ml2;
   maxform *ml3;
   maxform *ml4;
   maxform *wo1;
   maxform *wo2;
   boolean treffer1;
   boolean treffer2;



   max_spalte = INIT_MAX_SPALTE;
   i = 1;
   ptr = set_of_rules;
   wrong_numbers = NULL;

   while (i != erste_zahl && ptr != NULL)
   {
      i++;
      ptr = ptr->next_x;
   }  /*while*/

   if (i == erste_zahl && ptr != NULL)
   {
      ml1 = faktorisiere_wort(ptr->r.links);
      ml2 = faktorisiere_wort(ptr->r.rechts);
      if (ptr->r.l_maxf == NULL)
      {
         maxl_nach_maxfl(ml1, &ptr->r.l_maxf);
         maxl_nach_maxfl(ml2, &ptr->r.r_maxf);
      }

      printf("       **********************************************\n");
      printf("       Structural similarities :\n");
      printf("       ----------------------------------------------\n");
      printf("          %4d:  %.*s --> ",
             i, ptr->r.links.length, ptr->r.links.str);
      if (ptr->r.rechts.length != 0)
         printf("%.*s\n", ptr->r.rechts.length, ptr->r.rechts.str);
      else
         printf("<eps>\n");
      printf("       **********************************************\n");

      i = 1;
      found = true;
      ptr = set_of_rules;
      while (rule_numbers != NULL && found)
      {
         if (ptr == NULL)
         {
            found = false;
            while (rule_numbers != NULL)
            {
               /*PRINT_RULE_NOT_EXISTS2(rule_numbers^.number);*/
               add_number(&wrong_numbers, rule_numbers->number);
               rule_numbers = rule_numbers->next_x;
            }
         }
         else
         {
            min = minimum_x(&rule_numbers);
            if (min != erste_zahl)
            {
               while (min != i && ptr != NULL)
               {
                  i++;
                  ptr = ptr->next_x;
               }

               if (min == i && ptr != NULL)
               {
                  ml3 = faktorisiere_wort(ptr->r.links);
                  ml4 = faktorisiere_wort(ptr->r.rechts);
                  if (ptr->r.l_maxf == NULL)
                  {
                     maxl_nach_maxfl(ml3, &ptr->r.l_maxf);
                     maxl_nach_maxfl(ml4, &ptr->r.r_maxf);
                  }


                  treffer1 = false;
                  treffer2 = false;
                  vergl_faktoren(ml1, ml3, &treffer1, &wo1);
                  if (treffer1)
                     vergl_faktoren(ml2, ml4, &treffer2, &wo2);
                  if (treffer1 && treffer2)
                  {
                     printf("          %4d:  ", i);
                     ausgabe(wo1->w);
                     printf(" --> ");
                     if (wo2->w != NULL)
                        ausgabe(wo2->w);
                     else
                        printf("<eps>");
                     printf("\n");
                  }

                  maxlistfrei(ml3);
                  maxlistfrei(ml4);

                  if (ptr != NULL)
                  {
                     ptr = ptr->next_x;
                     i++;
                  }
               }
               else
               {
                  found = false;
                  /*PRINT_RULE_NOT_EXISTS2(min);*/
                  add_number(&wrong_numbers, min);
                  while (rule_numbers != NULL)
                  {
                     /*PRINT_RULE_NOT_EXISTS2(rule_numbers^.number);*/
                     add_number(&wrong_numbers, rule_numbers->number);
                     rule_numbers = rule_numbers->next_x;
                  }
               }
            }
         }
      }  /*while*/
      maxlistfrei(ml1);
      maxlistfrei(ml2);
      printf("       **********************************************\n\n");
      if (wrong_numbers != NULL)
         print_not_existing_rules(wrong_numbers);
   }
   else
      print_rule_not_exists2(erste_zahl);
}  /**COMP_FAKT_STRUKT**/





char *nur_faktoren(result, w_)
   char result[MAXLENG + 1];
   char w_[MAXLENG + 1];
{

   /***********************************************************************/
   /** nur_faktoren liefert ein Wort, das aus dem faktorisierten Eingabe-**/
   /** Wort w entsteht, indem man die Potenzen der Faktoren entfernt.    **/
   /** Beispiel: (ab)(2)c(3)  -->  (ab)c                                 **/
   /***********************************************************************/
   char w[MAXLENG + 1];
   integer i;
   integer j;
   char hw[MAXLENG + 1];

   strcpy(w, w_);
   i = 1;
   j = 1;
   *hw = '\0';
   while (i <= strlen(w))
   {
      if (w[i - 1] == ')')
      {
         hw[j - 1] = ')';
         j++;
         do
         {
            i++;
         } while (w[i - 1] != ')');
         i++;
      }
      else
      {
         hw[j - 1] = w[i - 1];
         j++;
         i++;
      }
   }  /*while*/
   hw[j - 1] = '\0';
   return (strcpy(result, hw));
}  /*nur_faktoren*/




boolean nicht_bearbeitet(l_fakt_, r_fakt_, bearb_fakt)
   char l_fakt_[MAXLENG + 1];
   char r_fakt_[MAXLENG + 1];
   str_maxf *bearb_fakt;
{

   /***********************************************************************/
   /** nicht_bearbeitet untersucht, ob die beiden Faktor-Strukturen      **/
   /** l_fakt und r_fakt in bearb_fakt aufeinanderfolgend enthalten,     **/
   /** d.h. bereits bearbeitet sind.                                     **/
   /***********************************************************************/
   char l_fakt[MAXLENG + 1];
   char r_fakt[MAXLENG + 1];
   boolean nicht_bearb;

   strcpy(l_fakt, l_fakt_);
   strcpy(r_fakt, r_fakt_);
   nicht_bearb = true;
   while (bearb_fakt != NULL && nicht_bearb)
   {
      if (strcmp(bearb_fakt->w, l_fakt) == 0
          && strcmp(bearb_fakt->next_x->w, r_fakt) == 0)
         nicht_bearb = false;
      bearb_fakt = bearb_fakt->next_x->next_x;
   }
   return (nicht_bearb);
}  /*nicht_bearbeitet*/





hinzufuegen(l_fakt_, r_fakt_, bearb_fakt)
   char l_fakt_[MAXLENG + 1];
   char r_fakt_[MAXLENG + 1];
   str_maxf **bearb_fakt;
{

   /***********************************************************************/
   /** hinzufuegen fuegt die beiden Faktor-Strukturen l_fakt und r_fakt  **/
   /** zu den bereits bearbeiteten Faktorstrukturen bearb_fakt hinzu.    **/
   /***********************************************************************/
   char l_fakt[MAXLENG + 1];
   char r_fakt[MAXLENG + 1];
   str_maxf *h;

   strcpy(l_fakt, l_fakt_);
   strcpy(r_fakt, r_fakt_);
   neu_str_maxf(&h);
   strcpy(h->w, r_fakt);
   h->anz_bst = -1;
   h->next_x = *bearb_fakt;
   *bearb_fakt = h;
   neu_str_maxf(&h);
   strcpy(h->w, l_fakt);
   h->anz_bst = -1;
   h->next_x = *bearb_fakt;
   *bearb_fakt = h;
}  /*hinzufuegen*/




zeige_mischform(l_mischform_, r_mischform_, mit_nr)
   char l_mischform_[MAXLENG + 1];
   char r_mischform_[MAXLENG + 1];
   boolean mit_nr;
{

   /***********************************************************************/
   /** zeige_mischform gibt zwei mischformen nebeneinander auf dem Bild- **/
   /** schirm aus. Die konkreten Exponenten werden dabei durch Variablen **/
   /** der Form expi ersetzt. Beispiel (ab)*exp1c(d)*exp2    (cd)*exp3   **/
   /** Danach werden die Exp-Var nochmals als Kopfzeile einer Tabelle    **/
   /** auf den Bilschirm geschrieben. siehe auch zeige_exponenten        **/
   /***********************************************************************/
   char l_mischform[MAXLENG + 1];
   char r_mischform[MAXLENG + 1];
   integer i;
   integer j;
   integer k;
   int forlim;

   strcpy(l_mischform, l_mischform_);
   strcpy(r_mischform, r_mischform_);
   if (mit_nr)
      fct_nummer++;

   printf("       **********************************************\n");
   if (mit_nr)
      printf("       Factorization%2d: ", fct_nummer);
   else
      printf("                      ");
   j = 1;
   i = 1;
   while (i <= strlen(l_mischform))
   {
      printf("%c", l_mischform[i - 1]);
      if (l_mischform[i - 1] == ')')
      {
         printf("*exp%d ", j);
         j++;
         i++;
         while (l_mischform[i - 1] != ')')
            i++;
         i++;
      }
      else
         i++;
   }
   printf(" --> ");
   i = 1;
   k = j - 1;
   if (*r_mischform == '\0')
      printf("<eps>");
   else
   {
      while (i <= strlen(r_mischform))
      {
         printf("%c", r_mischform[i - 1]);
         if (r_mischform[i - 1] == ')')
         {
            printf("*exp%d ", j);
            j++;
            i++;
            while (r_mischform[i - 1] != ')')
               i++;
            i++;
         }
         else
            i++;
      }
   }

   printf("\n       ----------------------------------------------\n");
   printf("                rule%5c", ' ');
   forlim = j;
   for (i = 1; i < forlim; i++)
   {
      printf("exp%d%3c", i, ' ');
      if (i == k)
         printf("%5c", ' ');
   }
   printf("\n       **********************************************\n");
}  /*zeige_mischform*/





zeige_exponenten(regel_nr, ex1_, ex2_)
   int regel_nr;
   char ex1_[MAXLENG + 1];
   char ex2_[MAXLENG + 1];
{

   /***********************************************************************/
   /** zeige_exponenten gibt Folgen von Exp. derart auf dem Bildschirm   **/
   /** aus, dass sie zu der Kopfzeile von zeige_mischform passen.        **/
   /***********************************************************************/
   char ex1[MAXLENG + 1];
   char ex2[MAXLENG + 1];
   integer i;
   integer j;
   integer l;
   integer exp;
   int forlim;

   strcpy(ex1, ex1_);
   strcpy(ex2, ex2_);
   printf("%11c", ' ');
   printf("%3d ", exp_struktur.act_block->act_reg_nr + 1);
   printf("%4d:  ", regel_nr);
   i = 1;
   exp = 0;
   while (i <= strlen(ex1))
   {
      if (ex1[i - 1] != ' ')
      {
         j = 0;
         exp++;
         while (ex1[i - 1] != ' ')
         {
            j++;
            i++;
         }
         if (exp < 10)
            printf("%*c", 7 - j, ' ');
         else
            printf("%*c", 8 - j, ' ');
         forlim = i - 2;
         for (l = i - j - 1; l <= forlim; l++)
            printf("%c", ex1[l]);
      }
      else
         i++;
   }

   printf("%5c", ' ');

   i = 1;
   while (i <= strlen(ex2))
   {
      if (ex2[i - 1] != ' ')
      {
         j = 0;
         exp++;
         while (ex2[i - 1] != ' ')
         {
            j++;
            i++;
         }
         if (exp < 10)
            printf("%*c", 7 - j, ' ');
         else
            printf("%*c", 8 - j, ' ');
         forlim = i - 2;
         for (l = i - j - 1; l <= forlim; l++)
            printf("%c", ex2[l]);
      }
      else
         i++;
   }
   printf("\n");
}  /*zeige_exponenten*/




zeige_array_exp(rg, anz_exp, trenner)
   t_reg *rg;
   int anz_exp;
   int trenner;
{

   /***********************************************************************/
   /** zeige_exponenten gibt Folgen von Exp. derart auf dem Bildschirm   **/
   /** aus, dass sie zu der Kopfzeile von zeige_mischform passen.        **/
   /***********************************************************************/
   integer i;
   int forlim;

   printf("%11c", ' ');
   printf("%3d ", rg->lfd_nr);
   printf("%4d:  ", rg->reg_nr);
   forlim = anz_exp;

   for (i = 1; i <= forlim; i++)
   {
      if (i < 10)
         printf("%7d", rg->exp[i - 1]);
      else
         printf("%8d", rg->exp[i - 1]);
      if (i == trenner)
         printf("%5c", ' ');
   }

   printf("\n");
}  /*zeige_array_exp*/






str_exp_nach_array_exp(ex1_, ex2_, exp, anz_exp, trenner)
   char ex1_[MAXLENG + 1];
   char ex2_[MAXLENG + 1];
   t_exp_arr exp;
   int *anz_exp;
   int *trenner;
{
   char ex1[MAXLENG + 1];
   char ex2[MAXLENG + 1];
   integer i;
   integer j;
   integer l;
   integer a2i;
   int forlim;

   strcpy(ex1, ex1_);
   strcpy(ex2, ex2_);

   i = 1;
   *anz_exp = 0;
   while (i <= strlen(ex1))
   {
      if (ex1[i - 1] != ' ')
      {
         j = 0;
         (*anz_exp)++;
         while (ex1[i - 1] != ' ')
         {
            j++;
            i++;
         }
         a2i = 0;
         forlim = i - 2;
         for (l = i - j - 1; l <= forlim; l++)
            a2i = a2i * 10 + ex1[l] - '0';
         if (*anz_exp <= MAXEXP)
            exp[*anz_exp - 1] = a2i;
         else
            printf(
              "--->>  Fehler in str_exp_nach_array_exp in faktor.pas\n");

      }
      else
         i++;
   }

   *trenner = *anz_exp;

   i = 1;
   while (i <= strlen(ex2))
   {
      if (ex2[i - 1] != ' ')
      {
         j = 0;
         (*anz_exp)++;
         while (ex2[i - 1] != ' ')
         {
            j++;
            i++;
         }
         a2i = 0;
         forlim = i - 2;
         for (l = i - j - 1; l <= forlim; l++)
            a2i = a2i * 10 + ex2[l] - '0';
         if (*anz_exp <= MAXEXP)
            exp[*anz_exp - 1] = a2i;
         else
            printf(
              "--->>  Fehler in str_exp_nach_array_exp in faktor.pas\n");
      }
      else
         i++;
   }

}


speichere_exponenten(exp_struktur, regel_nr, ex1_, ex2_)
   t_exp_struktur *exp_struktur;
   int regel_nr;
   char ex1_[MAXLENG + 1];
   char ex2_[MAXLENG + 1];
{

   /***********************************************************************/
   /** speichere_exponenten gibt Folgen von Exp. derart auf dem Bildschirm**/
   /** aus, dass sie zu der Kopfzeile von zeige_mischform passen.        **/
   /***********************************************************************/
   char ex1[MAXLENG + 1];
   char ex2[MAXLENG + 1];
   integer exp;
   integer tr;

   strcpy(ex1, ex1_);
   strcpy(ex2, ex2_);

   /*if heuristic_generation then*/
   if (exp_struktur->act_reg == NULL)
   {
      neu_t_reg(&exp_struktur->act_reg);
      exp_struktur->act_block->first_reg = exp_struktur->act_reg;
   }
   else
   {
      neu_t_reg(&exp_struktur->act_reg->next_x);
      exp_struktur->act_reg = exp_struktur->act_reg->next_x;
   }
   exp_struktur->act_reg->reg_nr = regel_nr;
   exp_struktur->act_block->act_reg_nr++;
   exp_struktur->act_reg->lfd_nr = exp_struktur->act_block->act_reg_nr;

   str_exp_nach_array_exp(ex1, ex2, exp_struktur->act_reg->exp, &exp,
                          &tr);

   exp_struktur->act_block->anz_exp = exp;
   exp_struktur->act_block->trenner = tr;
}  /*speichere_exponenten*/





zeige_exponenten1(regel_nr, mf1_, mf2_)
   int regel_nr;
   char mf1_[MAXLENG + 1];
   char mf2_[MAXLENG + 1];
{

   /***********************************************************************/
   /** arbeitet im Prinzip wie zeige_exponenten, allerdings mit zwei     **/
   /** kompletten Maximalformen anstelle von Exp-Folgen. Dies gibt       **/
   /** Probleme, wenn auch 'einige' 1-er Exp. ausgegeben werden sollen.  **/
   /***********************************************************************/
   char mf1[MAXLENG + 1];
   char mf2[MAXLENG + 1];
   integer i;
   integer j;
   integer l;
   integer exp;
   int forlim;

   strcpy(mf1, mf1_);
   strcpy(mf2, mf2_);
   printf("%10c", ' ');
   printf("%4d:  ", regel_nr);
   i = 1;
   exp = 0;
   while (i <= strlen(mf1))
   {
      if (mf1[i - 1] == ')')
      {
         j = 0;
         i += 2;
         exp++;
         while (mf1[i - 1] != ')')
         {
            j++;
            i++;
         }
         i++;
         if (exp < 10)
            printf("%*c", 7 - j, ' ');
         else
            printf("%*c", 8 - j, ' ');
         forlim = i - 3;
         for (l = i - j - 2; l <= forlim; l++)
            printf("%c", mf1[l]);
      }
      else
         i++;
   }

   printf("%5c", ' ');

   i = 1;
   while (i <= strlen(mf2))
   {
      if (mf2[i - 1] == ')')
      {
         j = 0;
         i += 2;
         exp++;
         while (mf2[i - 1] != ')')
         {
            j++;
            i++;
         }
         i++;
         if (exp < 10)
            printf("%*c", 7 - j, ' ');
         else
            printf("%*c", 8 - j, ' ');
         forlim = i - 3;
         for (l = i - j - 2; l <= forlim; l++)
            printf("%c", mf2[l]);
      }
      else
         i++;
   }
   printf("\n");
}  /*zeige_exponenten1*/








bearbeite_a_regel(a_ptr, a_nr, l_mischf_, r_mischf_)
   regelmenge *a_ptr;
   int a_nr;
   char l_mischf_[MAXLENG + 1];
   char r_mischf_[MAXLENG + 1];
{

   /***********************************************************************/
   /** bearbeite_a_regel untersucht die Maximalformen der 'a_ptr'-Regel  **/
   /** nach zu l_mischf/r_mischf 'passenden'. vgl. 'vgl_faktoren'        **/
   /***********************************************************************/
   char l_mischf[MAXLENG + 1];
   char r_mischf[MAXLENG + 1];
   str_maxf *l_passend;
   str_maxf *r_passend;
   str_maxf *hilf;
   str_maxf *hilf1;
   str_maxf *ende1;
   str_maxf *ende2;
   char exponenten[MAXLENG + 1];

   /*writeln('bearbeite a_regel nr: ',a_nr);*/
   strcpy(l_mischf, l_mischf_);
   strcpy(r_mischf, r_mischf_);

   l_passend = NULL;
   r_passend = NULL;

   hilf = a_ptr->r.l_maxf;
   while (hilf != NULL)
   {
      if (passend(l_mischf, hilf->w, exponenten))
      {
         if (l_passend == NULL)
         {
            neu_str_maxf(&l_passend);
            strcpy(l_passend->w, exponenten);
            ende1 = l_passend;
         }
         else
         {
            neu_str_maxf(&ende1->next_x);
            ende1 = ende1->next_x;
            strcpy(ende1->w, exponenten);
         }
      }
      hilf = hilf->next_x;
   }  /*while*/
   if (l_passend != NULL)
      ende1->next_x = NULL;

   hilf = a_ptr->r.r_maxf;
   while (hilf != NULL)
   {
      if (passend(r_mischf, hilf->w, exponenten))
      {
         if (r_passend == NULL)
         {
            neu_str_maxf(&r_passend);
            strcpy(r_passend->w, exponenten);
            ende2 = r_passend;
         }
         else
         {
            neu_str_maxf(&ende2->next_x);
            ende2 = ende2->next_x;
            strcpy(ende2->w, exponenten);
         }
      }
      hilf = hilf->next_x;
   }  /*while*/
   if (r_passend != NULL)
      ende2->next_x = NULL;

   if (l_passend != NULL && r_passend != NULL)
   {
      hilf = l_passend;
      while (hilf != NULL)
      {
         hilf1 = r_passend;
         while (hilf1 != NULL)
         {
            zeige_exponenten(a_nr, hilf->w, hilf1->w);
            speichere_exponenten(&exp_struktur, a_nr, hilf->w,
                                 hilf1->w);
            hilf1 = hilf1->next_x;
         }
         hilf = hilf->next_x;
      }
   }
   else
      printf("-->>  Fehler bei cf: \"erste Regel passt nicht\"\n");
   if (l_passend != NULL)
      frei_list_of_str_maxf(l_passend, ende1);
   if (r_passend != NULL)
      frei_list_of_str_maxf(r_passend, ende2);
}  /*bearbeite_a_regel*/




untersuche_regel(r_ptr, l_mischf_, r_mischf_, l_passend, r_passend)
   regelmenge *r_ptr;
   char l_mischf_[MAXLENG + 1];
   char r_mischf_[MAXLENG + 1];
   str_maxf **l_passend;
   str_maxf **r_passend;
{

   /***********************************************************************/
   /** untersuche_regel untersucht die Maximalformen der 'r_ptr'-Regel   **/
   /** nach zu l_mischf/r_mischf 'passenden'. vgl. 'vgl_faktoren'        **/
   /***********************************************************************/
   char l_mischf[MAXLENG + 1];
   char r_mischf[MAXLENG + 1];
   str_maxf *hilf;
   str_maxf *ende1;
   str_maxf *ende2;
   char exponenten[MAXLENG + 1];

   strcpy(l_mischf, l_mischf_);
   strcpy(r_mischf, r_mischf_);

   *l_passend = NULL;
   *r_passend = NULL;

   hilf = r_ptr->r.l_maxf;
   while (hilf != NULL)
   {
      if (passend(l_mischf, hilf->w, exponenten))
      {
         if (*l_passend == NULL)
         {
            neu_str_maxf(l_passend);
            strcpy((*l_passend)->w, exponenten);
            ende1 = *l_passend;
         }
         else
         {
            neu_str_maxf(&ende1->next_x);
            ende1 = ende1->next_x;
            strcpy(ende1->w, exponenten);
         }
      }
      hilf = hilf->next_x;
   }  /*while*/
   if (*l_passend != NULL)
      ende1->next_x = NULL;

   hilf = r_ptr->r.r_maxf;
   while (hilf != NULL)
   {
      if (passend(r_mischf, hilf->w, exponenten))
      {
         if (*r_passend == NULL)
         {
            neu_str_maxf(r_passend);
            strcpy((*r_passend)->w, exponenten);
            ende2 = *r_passend;
         }
         else
         {
            neu_str_maxf(&ende2->next_x);
            ende2 = ende2->next_x;
            strcpy(ende2->w, exponenten);
         }
      }
      hilf = hilf->next_x;
   }  /*while*/
   if (*r_passend != NULL)
      ende2->next_x = NULL;

}  /*untersuche_regel*/






create_next_mf_block()
{
   if (exp_struktur.first_block == NULL)
   {
      neu_t_mf_block(&exp_struktur.first_block);
      exp_struktur.act_block = exp_struktur.first_block;
   }
   else
   {
      neu_t_mf_block(&exp_struktur.act_block->next_x);
      exp_struktur.act_block = exp_struktur.act_block->next_x;
   }
   exp_struktur.act_reg = NULL;
   exp_struktur.act_block_nr++;
   exp_struktur.act_block->block_nr = exp_struktur.act_block_nr;
}



show_exp_struktur(bl)
   t_mf_block *bl;
{
   t_reg *h_reg;
   integer i;

   while (bl != NULL)
   {
      printf("\nBlock Nummer: %12d\n", bl->block_nr);
      printf("Anzahl Expon: %12d\n\n", bl->anz_exp);
      h_reg = bl->first_reg;
      while (h_reg != NULL)
      {
         printf("Regel Nummer: %2d Laufende Nummer: %2d Exp: ",
                h_reg->reg_nr, h_reg->lfd_nr);
         for (i = 0; i < MAXEXP; i++)
            printf("%3d", h_reg->exp[i]);
         printf("\n");
         h_reg = h_reg->next_x;
      }
      bl = bl->next_x;
   }
}


vgl_faktoren(a_ptr, a_nr, b_c_liste)
   regelmenge *a_ptr;
   int a_nr;
   r_bereich_elem *b_c_liste;
{
   /*cf:a,b-c*/

   /***********************************************************************/
   /** In der Prozedur vgl_faktoren werden die Maximalformen der Regel,  **/
   /** auf die a_ptr zeigt, mit denjenigen, die durch b_c_liste reprae-  **/
   /** sentiert sind, verglichen.                                        **/
   /** Zuerst werden alle Kombinationen der Maximalformen der linken     **/
   /** und der rechten Seiten von a_ptr gebildet.                        **/
   /** Zu diesen Kombinationen werden jeweils alle moeglichen Misch-     **/
   /** formen mit Maximalformen von b_c-Regeln bestimmt und dann die     **/
   /** zur jeweiligen Mischformkombination 'passenden' Maximalform-      **/
   /** Kombinationen der b_c-Regeln bestimmt und angezeigt.              **/
   /***********************************************************************/
   r_bereich_elem *h_b_c_l1;
   r_bereich_elem *h_b_c_l2;
   str_maxf *a_l_akt;
   str_maxf *a_r_akt;
   mischf_elem *akt_l_mischf;
   mischf_elem *akt_r_mischf;
   mischf_elem *akt2_l_mischf;
   mischf_elem *akt2_r_mischf;
   char l_fakt[MAXLENG + 1];
   char r_fakt[MAXLENG + 1];
   boolean passt_l;
   boolean passt_r;
   boolean erstmals;
   boolean einmal;

   str_maxf *bearbeitete_faktoren;


   frei_alle_t_mf_block(exp_struktur.first_block);
   exp_struktur.first_block = NULL;
   exp_struktur.act_block = NULL;
   exp_struktur.act_reg = NULL;
   exp_struktur.act_block_nr = 0;
   /*kommt alles nach frei_all....*/

   fct_nummer = 0;

   if (b_c_liste != NULL)
   {
      bearbeitete_faktoren = NULL;
      a_l_akt = a_ptr->r.l_maxf;
      h_b_c_l1 = b_c_liste;
      while (a_l_akt != NULL)
      {
         a_r_akt = a_ptr->r.r_maxf;
         while (a_r_akt != NULL)
         {
            do
            {   /*until h_b_c_l1=b_c_liste*/
               /*Invariante: In der b_c_liste zeigen die l/r-akt-Zeiger auf die
                            zu a_l/r_akt gehoerenden Mischformlisten          */
               akt_l_mischf = h_b_c_l1->l_akt->passende;
               if (akt_l_mischf != NULL)
               {
                  do
                  {
                         /*until (akt_l_mischf=h_b_c_l1^.l_akt^.passende)*/
                            akt_r_mischf = h_b_c_l1->r_akt->passende;
                     if (akt_r_mischf != NULL)
                     {
                        do
                        {
                               /*until (akt_r_mischf=h_b_c_l1^.r_akt^.passende)*/
                                  /*Jetzt sind die akt. Mischformen links,rechts verfuegbar*/
                                  nur_faktoren(l_fakt,
                                    akt_l_mischf->mischform);
                           nur_faktoren(r_fakt,
                                        akt_r_mischf->mischform);
                           erstmals = true;
                               /*steuert, dass die kopfzeile nur einmal kommt*/
                           einmal = true;
                               /*steuert, dass die a_ptr-regel genau einmal betrachtet wird*/
                           if (nicht_bearbeitet(l_fakt, r_fakt,
                                                bearbeitete_faktoren))
                           {
                              hinzufuegen(l_fakt, r_fakt,
                                          &bearbeitete_faktoren);
                              h_b_c_l2 = b_c_liste;
                              do
                              {   /*until (h_b_c_l2=b_c_liste)*/
                                 passt_l = false;
                                 passt_r = false;
                                 akt2_l_mischf = h_b_c_l2->l_akt->
                                                 passende;
                                 if (akt2_l_mischf != NULL)
                                 {
                                    do
                                    {
                                       if (passend(
                                             akt_l_mischf->mischform,
                                             akt2_l_mischf->passende_mf->w,
                                             akt2_l_mischf->exp))
                                       {
                                          akt2_l_mischf->passt = true;
                                          passt_l = true;
                                       }
                                       else
                                          akt2_l_mischf->passt = false;
                                       akt2_l_mischf = akt2_l_mischf->
                                                       next_x;
                                    } while (akt2_l_mischf
                                             != h_b_c_l2->l_akt->passende);
                                 }

                                 akt2_r_mischf = h_b_c_l2->r_akt->
                                                 passende;
                                 if (akt2_r_mischf != NULL)
                                 {
                                    do
                                    {
                                       if (passend(
                                             akt_r_mischf->mischform,
                                             akt2_r_mischf->passende_mf->w,
                                             akt2_r_mischf->exp))
                                       {
                                          akt2_r_mischf->passt = true;
                                          passt_r = true;
                                       }
                                       else
                                          akt2_r_mischf->passt = false;
                                       akt2_r_mischf = akt2_r_mischf->
                                                       next_x;
                                    } while (akt2_r_mischf
                                             != h_b_c_l2->r_akt->passende);
                                 }

                                 if (passt_l && passt_r)
                                 {
                                    akt2_l_mischf = h_b_c_l2->l_akt->
                                                    passende;
                                    do
                                    {
                                       if (akt2_l_mischf->passt)
                                       {
                                          akt2_r_mischf =
                                            h_b_c_l2->r_akt->passende;
                                          do
                                          {
                                             if (akt2_r_mischf->passt)
                                             {
                                                /*ausgeben(akt2_l_mischf,akt2_r_mischf);*/
                                                if (erstmals)
                                                {
                                                   zeige_mischform(
                                                     akt_l_mischf->
                                                     mischform,
                                                     akt_r_mischf->
                                                     mischform, true);
                                                   erstmals = false;
                                                   create_next_mf_block();
                                                   strcpy(
                                                     exp_struktur.
                                                     act_block->l_mischf,
                                                     akt_l_mischf->
                                                     mischform);
                                                   strcpy(
                                                     exp_struktur.
                                                     act_block->r_mischf,
                                                     akt_r_mischf->
                                                     mischform);
                                                }

                                                if (h_b_c_l2->regel_nr
                                                    > a_nr && einmal)
                                                {
                                                   bearbeite_a_regel(
                                                     a_ptr, a_nr,
                                                     akt_l_mischf->
                                                     mischform,
                                                     akt_r_mischf->
                                                     mischform);
                                                   einmal = false;
                                                }
                                                zeige_exponenten(
                                                  h_b_c_l2->regel_nr,
                                                  akt2_l_mischf->exp,
                                                  akt2_r_mischf->exp);
                                                speichere_exponenten(
                                                  &exp_struktur,
                                                  h_b_c_l2->regel_nr,
                                                  akt2_l_mischf->exp,
                                                  akt2_r_mischf->exp);

                                             }
                                             akt2_r_mischf =
                                               akt2_r_mischf->next_x;
                                          } while (akt2_r_mischf
                                                   != h_b_c_l2->r_akt->
                                                      passende);
                                       }
                                       akt2_l_mischf = akt2_l_mischf->
                                                       next_x;
                                    } while (akt2_l_mischf
                                             != h_b_c_l2->l_akt->passende);
                                 }  /*if*/
                                 h_b_c_l2 = h_b_c_l2->next_x;
                              } while (h_b_c_l2 != b_c_liste);
                              if (einmal && !erstmals)
                              {
                                 bearbeite_a_regel(a_ptr, a_nr,
                                   akt_l_mischf->mischform,
                                   akt_r_mischf->mischform);
                                 einmal = false;
                              }
                              printf(
                                "       **********************************************\n\n\n");
                           }  /*if*/
                           akt_r_mischf = akt_r_mischf->next_x;
                        } while (akt_r_mischf
                                 != h_b_c_l1->r_akt->passende);
                     }
                     akt_l_mischf = akt_l_mischf->next_x;
                  } while (akt_l_mischf != h_b_c_l1->l_akt->passende);
               }
               h_b_c_l1 = h_b_c_l1->next_x;
            } while (h_b_c_l1 != b_c_liste);

            a_r_akt = a_r_akt->next_x;
            h_b_c_l2 = b_c_liste;
            if (a_r_akt == NULL)
            {
               if (a_l_akt->next_x != NULL)
               {
                  do
                  {
                     h_b_c_l2->l_akt = h_b_c_l2->l_akt->next_x;
                     h_b_c_l2->r_akt = h_b_c_l2->r_passende;
                     h_b_c_l2 = h_b_c_l2->next_x;
                  } while (h_b_c_l2 != b_c_liste);
               }
               else
               {
                  do
                  {
                     h_b_c_l2->l_akt = h_b_c_l2->l_passende;
                     h_b_c_l2->r_akt = h_b_c_l2->r_passende;
                     h_b_c_l2 = h_b_c_l2->next_x;
                  } while (h_b_c_l2 != b_c_liste);
               }
            }
            else
            {
               do
               {
                  h_b_c_l2->r_akt = h_b_c_l2->r_akt->next_x;
                  h_b_c_l2 = h_b_c_l2->next_x;
               } while (h_b_c_l2 != b_c_liste);
            }
         }  /*while*/
         a_l_akt = a_l_akt->next_x;
      }  /*while*/

   }  /*if*/
   else
      printf("--->>  There are no similarities !!!\n\n\n");

   /* writeln('schon bearbeitet')*/
}  /*vgl_faktoren*/


int minimum_x_x(rule_numbers)
   number_list **rule_numbers;
{
   int result;
   number_list *min_number;
   number_list *numbers;
   boolean first;



   if ((*rule_numbers)->next_x == NULL)
   {
      result = (*rule_numbers)->number;
      *rule_numbers = NULL;
   }
   else
   {
      min_number = *rule_numbers;
      numbers = *rule_numbers;
      first = true;
      while (first && numbers->next_x != NULL)
      {
         if (numbers->next_x->number < min_number->number)
         {
            min_number = numbers;
            first = false;
         }
         numbers = numbers->next_x;
      }
      while (numbers->next_x != NULL)
      {
         if (numbers->next_x->number < min_number->next_x->number)
            min_number = numbers;
         numbers = numbers->next_x;
      }
      if (min_number == *rule_numbers)
      {
         if (first)
         {
            result = min_number->number;
            *rule_numbers = (*rule_numbers)->next_x;
         }
         else
         {
            result = min_number->next_x->number;
            min_number->next_x = min_number->next_x->next_x;
         }
      }
      else
      {
         result = min_number->next_x->number;
         min_number->next_x = min_number->next_x->next_x;
      }
   }
   return (result);
}




comp_fakt(set_of_rules, rule_numbers, erste_zahl)
   regelmenge *set_of_rules;
   number_list *rule_numbers;
   int erste_zahl;
{  /**COMP_FAKT**/

   /***********************************************************************/
   /** cf:a,b-c bestimmt die Namensgebung.                               **/
   /** Diese Prozedur vergleicht die Maximalformen der in erste_zahl     **/
   /** angegebenen Regel mit denjenigen von rule_numbers.                **/
   /** Dazu wird bei der Berechnung der Maximalformen eine Struktur      **/
   /** b_c_liste aufgebaut, in die die Information ueber die Beziehungen **/
   /** zwischen den Maximalformen der 'erste_zahl'-Regel und denjenigen  **/
   /** der 'rule_numbers'-Regeln eingetragen werden.                     **/
   /** Diese Struktur wird dann von vgl_faktoren verarbeitet.            **/
   /***********************************************************************/
   regelmenge *ptr;
   regelmenge *a_ptr;
   r_bereich_elem *b_c_liste;
   r_bereich_elem *h_b_c_liste;
   number_list *wrong_numbers;
   integer min;
   integer i;
   boolean found;
   maxform *ml1;
   maxform *ml2;
   boolean rechts_ok;
   boolean links_ok;
   boolean das_geht;
   str_maxf *h1_smfl;
   str_maxf *h2_smfl;
   mf_elem *h_mfl;
   mischf_elem *h_mifl;
   char h_sw[MAXLENG + 1];



   max_spalte = INIT_MAX_SPALTE;
   i = 1;
   ptr = set_of_rules;
   b_c_liste = NULL;
   wrong_numbers = NULL;

   while (i != erste_zahl && ptr != NULL)
   {
      i++;
      ptr = ptr->next_x;
   }  /*while*/

   if (i == erste_zahl && ptr != NULL)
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
      a_ptr = ptr;
      i = 1;
      found = true;
      ptr = set_of_rules;
      while (rule_numbers != NULL && found)
      {
         if (ptr == NULL)
         {
            found = false;
            while (rule_numbers != NULL)
            {
               /*PRINT_RULE_NOT_EXISTS2(rule_numbers^.number);*/
               add_number(&wrong_numbers, rule_numbers->number);
               rule_numbers = rule_numbers->next_x;
            }
         }
         else
         {
            min = minimum_x_x(&rule_numbers);
            if (min != erste_zahl)
            {
               while (min != i && ptr != NULL)
               {
                  i++;
                  ptr = ptr->next_x;
               }

               if (min == i && ptr != NULL)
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

                  /*          - Aufbau der b_c_liste -         */
                  links_ok = false;
                  rechts_ok = false;
                  neu_r_bereich(&h_b_c_liste);
                  h_b_c_liste->regel_x = ptr;

                  h1_smfl = a_ptr->r.l_maxf;
                  h_mfl = NULL;
                  while (h1_smfl != NULL)
                  {
                     if (h_mfl == NULL)
                     {
                        neu_mf(&h_mfl);
                        h_b_c_liste->l_passende = h_mfl;
                        h_b_c_liste->l_akt = h_mfl;
                     }
                     else
                     {
                        neu_mf(&h_mfl->next_x);
                        h_mfl = h_mfl->next_x;
                     }
                     h2_smfl = ptr->r.l_maxf;
                     h_mifl = NULL;
                     while (h2_smfl != NULL)
                     {
                        if (h1_smfl->anz_bst == h2_smfl->anz_bst)
                        {
                           mische(h1_smfl->w, h2_smfl->w, h_sw,
                                  &das_geht);
                           if (das_geht)
                           {
                              links_ok = true;
                              if (h_mifl == NULL)
                              {
                                 neu_mischf(&h_mifl);
                                 h_mfl->passende = h_mifl;
                              }
                              else
                              {
                                 neu_mischf(&h_mifl->next_x);
                                 h_mifl->next_x->prev = h_mifl;
                                 h_mifl = h_mifl->next_x;
                              }
                              strcpy(h_mifl->mischform, h_sw);
                              h_mifl->passende_mf = h2_smfl;
                           }
                        }

                        h2_smfl = h2_smfl->next_x;
                     }
                     if (h_mifl != NULL)
                     {
                        h_mifl->next_x = h_mfl->passende;
                        h_mfl->passende->prev = h_mifl;
                     }
                     else
                        h_mfl->passende = NULL;

                     h1_smfl = h1_smfl->next_x;
                  }  /*while*/
                  h_mfl->next_x = NULL;

                  h1_smfl = a_ptr->r.r_maxf;
                  h_mfl = NULL;
                  while (h1_smfl != NULL)
                  {
                     if (h_mfl == NULL)
                     {
                        neu_mf(&h_mfl);
                        h_b_c_liste->r_passende = h_mfl;
                        h_b_c_liste->r_akt = h_mfl;
                     }
                     else
                     {
                        neu_mf(&h_mfl->next_x);
                        h_mfl = h_mfl->next_x;
                     }
                     h2_smfl = ptr->r.r_maxf;
                     h_mifl = NULL;
                     while (h2_smfl != NULL)
                     {
                        if (h1_smfl->anz_bst == h2_smfl->anz_bst)
                        {
                           mische(h1_smfl->w, h2_smfl->w, h_sw,
                                  &das_geht);
                           if (das_geht)
                           {
                              rechts_ok = true;
                              if (h_mifl == NULL)
                              {
                                 neu_mischf(&h_mifl);
                                 h_mfl->passende = h_mifl;
                              }
                              else
                              {
                                 neu_mischf(&h_mifl->next_x);
                                 h_mifl->next_x->prev = h_mifl;
                                 h_mifl = h_mifl->next_x;
                              }
                              strcpy(h_mifl->mischform, h_sw);
                              h_mifl->passende_mf = h2_smfl;
                           }
                        }

                        h2_smfl = h2_smfl->next_x;
                     }
                     if (h_mifl != NULL)
                     {
                        h_mifl->next_x = h_mfl->passende;
                        h_mfl->passende->prev = h_mifl;
                     }
                     else
                        h_mfl->passende = NULL;

                     h1_smfl = h1_smfl->next_x;
                  }  /*while*/
                  h_mfl->next_x = NULL;

                  if (links_ok && rechts_ok)
                  {
                     /*writeln('aufgenommene Regel: ',min);*/
                     h_b_c_liste->regel_nr = min;
                     if (b_c_liste == NULL)
                     {
                        b_c_liste = h_b_c_liste;
                        b_c_liste->prev = b_c_liste;
                        b_c_liste->next_x = b_c_liste;
                     }
                     else
                     {
                        b_c_liste->prev->next_x = h_b_c_liste;
                        b_c_liste->prev = h_b_c_liste;
                        h_b_c_liste->next_x = b_c_liste;
                     }
                  }
                  else
                  {
                     h_b_c_liste->prev = h_b_c_liste;
                     h_b_c_liste->next_x = h_b_c_liste;
                     rek_frei_r_bereich_liste(h_b_c_liste,
                                              h_b_c_liste);
                  }

                  if (ptr != NULL)
                  {
                     ptr = ptr->next_x;
                     i++;
                  }
               }
               else
               {
                  found = false;
                  /*PRINT_RULE_NOT_EXISTS2(min);*/
                  add_number(&wrong_numbers, min);
                  while (rule_numbers != NULL)
                  {
                     /*PRINT_RULE_NOT_EXISTS2(rule_numbers^.number);*/
                     add_number(&wrong_numbers, rule_numbers->number);
                     rule_numbers = rule_numbers->next_x;
                  }
               }
            }
         }
      }  /*while*/
      /*zeige_r_bereich_liste(b_c_liste);*/
      vgl_faktoren(a_ptr, erste_zahl, b_c_liste);
      if (wrong_numbers != NULL)
         print_not_existing_rules(wrong_numbers);
      if (b_c_liste != NULL)
         rek_frei_r_bereich_liste(b_c_liste, b_c_liste->prev);

      /*show_exp_struktur(exp_struktur.first_block);*/

   }
   else
      print_rule_not_exists2(erste_zahl);
}  /**COMP_FAKT**/






/* End. */
