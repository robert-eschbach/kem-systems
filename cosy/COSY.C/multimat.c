/* Output from p2c, the Pascal-to-C translator */
/* From input file "multimat.pas" */


/*
[ INHERIT('DEKL.PEN'),ENVIRONMENT('MULTIMAT.PEN') ]
*/


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"
#include "zkette.inc"


g_feld g;   /* Darstellung des Automaten              */
f_feld f;   /* Darstellung der Failurefunktion        */
out_feld out_put;   /* Realisierung der Outputfunktion        */
out_feld rette;   /* Hilfsvariable zum Updaten              */
matched_at *m;   /* Liste zur Ausgabe der Matches          */
range1 newstate;   /* Variable zum erzeugen neuer Zustaende  */
regelmenge *wortmenge;   /* Regelmenge                             */
regelmenge *new_regel;   /* Neuhinzugekommene Regeln               */
regelmenge *hilf;   /* Hilfsvariable                          */
integer anfang;   /* Hilfsvariable zur Zeitmessung          */
integer ende;   /* Hilfsvariable zur Zeitmessung          */
wort muster;   /* Hilfsvariable zum Einlesen             */
boolean stop;   /* Hilsvariable                           */





init()
{  /*OF INIT*/

   /***************************************************************************/
   /*                                                                         */
   /*                                                            Level 1      */
   /*  Name:       INIT                                                       */
   /*  Global:     G         goto-Funktion                                    */
   /*              OUT_PUT   output-Funktion                                  */
   /*  Wirkung:    Initialisiert G mit fail fuer alle Buchstaben und Zu-      */
   /*              staende und OUT_PUT mit nil fuer alle Zustaende.           */
   /*                                                                         */
   /***************************************************************************/
   integer i;
   integer j;   /* Laufvariable             */


   for (i = 0; i <= MAXIMUM1; i++)
      out_put[i] = NULL;

   for (i = 0; i <= LASTCH - 32; i++)
   {
      for (j = 0; j <= MAXIMUM1; j++)
         g[i][j] = -1;
   }

}  /*OF INIT*/






enter_mul(hilf)
   regelmenge *hilf;
{  /*OF ENTER*/

   /***************************************************************************/
   /*                                                                         */
   /*                                                            Level 2      */
   /*  Name:      ENTER                                                       */
   /*  Dekl. in:  MAKE_G                                                      */
   /*  Parameter: HILF        Zeiger auf eine Regel                           */
   /*  Global:    G           goto-Funktion                                   */
   /*             OUT_PUT     output-Funktion                                 */
   /*             NEWSTATE    Erzeugen der Zustaende                          */
   /*  Wirkung:   Fuegt ein Wort in die goto-Funktion ein und aktualisiert    */
   /*             die output-Funktion                                         */
   /*  Aufruf in: MAKE_G                                                      */
   /*                                                                         */
   /***************************************************************************/
   integer j;
   integer p;
   integer m;   /* Laufvariablen                     */
   wort inwort;   /* Einzufuegendes Wort               */
   boolean stop;   /* Konditionales AND realisieren     */
   integer inlength;   /* Laenge des Eingabewortes          */
   range1 state;   /* Hilfsvarable fuer Zustaende       */
   int forlim;

   /*OF ENTER*/
   inwort = hilf->r.links;
   inlength = inwort.length;
   state = 0;
   j = 1;

   /* Eventuell vorhandenes Praefix vom Eingabewort in G ueberpruefen         */

   stop = false;
   while (!stop)
   {
      if (j <= inlength)
      {
         if (g[inwort.str[j - 1] - 32][state] != -1)
         {
            state = g[inwort.str[j - 1] - 32][state];
            j++;
         }
         else
            stop = true;
      }
      else
         stop = true;
   }
   forlim = inwort.length;

   /* Eventuell Rest vom Eingabewort in g einfuegen                           */

   for (p = j - 1; p < forlim; p++)
   {
      newstate++;
      g[inwort.str[p] - 32][state] = newstate;
      state = newstate;
   }

   /* OUT_PUT aktualisieren                                                   */

   if (out_put[state] == NULL)
   {
      out_put[state] = hilf;
      out_put[state]->nach = NULL;
   }
}




make_g(hilf)
   regelmenge *hilf;
{  /*OF MAKE_G*/

   /***************************************************************************/
   /*                                                                         */
   /*                                                              Level 1    */
   /*    Name:      MAKE_G                                                    */
   /*    Parameter: HILF      Zeiger auf die Regelmenge                       */
   /*    Global:    G         goto-Funktion                                   */
   /*               OUT_PUT   output-Funktion                                 */
   /*               RETTE     Retten der output-Funktion                      */
   /*               NEWSTATE  Erzeugen der Zustaende                          */
   /*    Wirkung:   Berechnet die goto-Funktion und teilweise die output-Funk-*/
   /*               tion                                                      */
   /*    Benutzt:   ENTER                                                     */
   /*                                                                         */
   /***************************************************************************/
   integer i;   /* Laufvariable                       */
   int alpha, omega;

   /*OF MAKE_G*/
   newstate = 0;

   /* Alle Patterns in G einfuegen           */

   while (hilf != NULL)
   {
      enter_mul(hilf);
      hilf = hilf->next_x;
   }

   /* G[I,0] auf 0 setzen fuer alle I, bei denen G[I,0] = FAIL      */

   for (i = 0; i <= LASTCH - 32; i++)
   {
      if (*g[i] == -1)
         *g[i] = 0;
   }

   /* OUT_PUT fuer Updaten retten                  */

   omega = sizeof( out_feld ) / sizeof( regelmenge* );
   for ( alpha = 0; alpha < omega; alpha++ )
      rette[alpha] = out_put[alpha];
}


typedef struct element {
   integer inhalt;
   struct element *vorgaenger;
   struct element *nachfolger;
} element;

typedef struct schlange {
   element *anfang;
   element *ende;
} schlange;



make_f()
{  /*OF MAKE_F*/

   /***************************************************************************/
   /*                                                                         */
   /*                                                            Level 1      */
   /*    Name:      MAKE_F                                                    */
   /*    Global:    G           goto-Funktion                                 */
   /*               OUT_PUT     output-Funktion                               */
   /*               F           failure-Funktion                              */
   /*    Wirkung:   Berechnet die failure-Funktion und die output-Funktion    */
   /*               wird vervollstaendigt                                     */
   /*                                                                         */
   /***************************************************************************/
   schlange s;   /* Schlange fuer BFS                     */
   element *inelement;   /* Hilfsvariable zum Einfuegen           */
   element *killelement;   /* Hilfsvariable zum Ausfuegen           */
   range1 state;   /* Hilfsvariable fuer Zustaende          */
   integer i;   /* Laufvariable fuer Alphabet            */
   range1 t;   /* Hilfsvariable fuer Zustaende          */
   range1 r;   /* Hilfsvariable fuer Zustaende          */

   /*OF MAKE_F*/

   /* Schlange loeschen                                                       */

   s.anfang = NULL;
   s.ende = NULL;

   /* Einfuegen der Knoten der Tiefe 1 in die Schlange                        */
   /* F[T] =0 fuer alle diese Knoten                                          */

   for (i = 0; i <= LASTCH - 32; i++)
   {
      t = *g[i];
      if (t > 0)
      {
         inelement = (element *)malloc(sizeof(element));
         inelement->inhalt = t;
         inelement->vorgaenger = NULL;
         inelement->nachfolger = NULL;
         f[t - 1] = 0;
         if (s.anfang == NULL)
         {
            s.anfang = inelement;
            s.ende = inelement;
         }
         else
         {
            inelement->vorgaenger = s.ende;
            s.ende->nachfolger = inelement;
            s.ende = inelement;
         }
         f[t - 1] = 0;
      }
   }

   /* BFS fuer alle Knoten in der Schlange S, um F fuer alle Zustaende zu be- */
   /* rechnen                                                                 */

   while (s.anfang != NULL)
   {

      /* Erstes Element aus der Schlange holen                              */

      r = s.anfang->inhalt;
      killelement = s.anfang;
      s.anfang = s.anfang->nachfolger;
      if (s.anfang != NULL)
         s.anfang->vorgaenger = NULL;
      killelement->nachfolger = NULL;
      free((char*)killelement);

      /* Alle Nachfolger von R in die Schlange einfuegen und F fuer sie
         berechnen  und  OUT_PUT[T] mit OUT_PUT[F[T]] verbinden          */

      for (i = 0; i <= LASTCH - 32; i++)
      {
         t = g[i][r];
         if (t != -1)
         {
            inelement = (element *)malloc(sizeof(element));
            inelement->inhalt = t;
            inelement->vorgaenger = NULL;
            inelement->nachfolger = NULL;
            if (s.anfang == NULL)
            {
               s.anfang = inelement;
               s.ende = inelement;
            }
            else
            {
               inelement->vorgaenger = s.ende;
               s.ende->nachfolger = inelement;
               s.ende = inelement;
            }
            state = f[r - 1];
            while (g[i][state] == -1)
               state = f[state - 1];
            f[t - 1] = g[i][state];
            if (t != f[t - 1])
            {
               if (out_put[t] == NULL)
                  out_put[t] = out_put[f[t - 1]];
               else
                  out_put[t]->nach = out_put[f[t - 1]];
            }
         }
      }
   }
}


update_enter(hilf)
   regelmenge *hilf;
{  /*OF UPDATE_ENTER*/

   /***************************************************************************/
   /*                                                                         */
   /*                                                            Level 2      */
   /*    Name:      UPDATE_ENTER                                              */
   /*    Dekl. in:  UPDATE_G                                                  */
   /*    Parameter: HILF        Zeiger auf eine Regel                         */
   /*    Global:    G           goto-Funktion                                 */
   /*               OUT_PUT     output-Funktion                               */
   /*               NEWSTATE    Erzeugen der Zustaende                        */
   /*    Wirkung:   Fuegt ein Wort in die goto-Funktion ein und aktualisiert  */
   /*               die output-Funktion                                       */
   /*    Aufruf in: UPDATE_G                                                  */
   /*                                                                         */
   /***************************************************************************/
   integer j;
   integer p;
   integer m;   /* Laufvariablen                     */
   wort inwort;   /* Einzufuegendes Wort               */
   boolean stop;   /* Konditionales AND realisieren     */
   integer inlength;   /* Laenge des Eingabewortes          */
   range1 state;   /* Hilfsvarable fuer Zustaende       */
   int forlim;

   /*OF UPDATE_ENTER*/
   inwort = hilf->r.links;
   inlength = inwort.length;
   state = 0;
   j = 1;

   /* Eingabewort auf Praefix in G testen                                     */

   if (g[inwort.str[j - 1] - 32][state] > 0)
   {
      stop = false;
      while (!stop)
      {
         if (j <= inlength)
         {
            if (g[inwort.str[j - 1] - 32][state] != -1)
            {
               state = g[inwort.str[j - 1] - 32][state];
               j++;
            }
            else
               stop = true;
         }
         else
            stop = true;
      }
   }
   forlim = inwort.length;

   /* Eventuell Rest des Eingabewortes in G einfuegen                         */

   for (p = j - 1; p < forlim; p++)
   {
      newstate++;
      g[inwort.str[p] - 32][state] = newstate;
      state = newstate;
   }

   /* OUT_PUT aktualisieren                                                   */

   if (out_put[state] == NULL)
   {
      out_put[state] = hilf;
      out_put[state]->nach = NULL;
   }
}


update_g(hilf)
   regelmenge *hilf;
{  /*OF UPDATE_G*/

   /***************************************************************************/
   /*                                                                         */
   /*                                                            Level 1      */
   /*    Name:      UPDATE_G                                                  */
   /*    Parameter: HILF      Zeiger auf die Menge der neuen Regeln           */
   /*    Global:    G         goto-Funktion                                   */
   /*               OUT_PUT   output-Funktion                                 */
   /*               RETTE     Retten der output-Funktion                      */
   /*               NEWSTATE  Erzeugen der Zustaende                          */
   /*    Wirkung:   Berechnet die goto-Funktion und teilweise die output-Funk-*/
   /*               tion, indem sie in die schon vorhandenen Felder die neuen */
   /*               Regeln einfuegt                                           */
   /*    Benutzt:   UPDATE_ENTER                                              */
   /*                                                                         */
   /***************************************************************************/
   /*OF UPDATE_G*/

   /* Zustand von OUT_PUT aendern auf Stand vor F-Berechnung    */
   int alpha, omega;

   omega = sizeof( out_feld ) / sizeof( regelmenge* );
   for ( alpha = 0; alpha < omega; alpha++ )
      out_put[alpha] = rette[alpha];

   /* Alle neuen Patterns in G einfuegen   */

   while (hilf != NULL)
   {
      update_enter(hilf);
      hilf = hilf->next_x;
   }

   /* OUT_PUT retten fuer Updaten  */
   omega = sizeof( out_feld ) / sizeof( regelmenge* );
   for ( alpha = 0; alpha < omega; alpha++ )
      rette[alpha] = out_put[alpha];
}


match(inwort, m)
   wort inwort;
   matched_at **m;
{  /*OF MATCH*/

   /***************************************************************************/
   /*                                                                         */
   /*                                                            Level 1      */
   /*    Name:      MATCH                                                     */
   /*    Parameter: INWORT      Zu untersuchendes Wort                        */
   /*               M           Ausgabeliste fuer die Matches                 */
   /*    Global:    G           goto-Funktion                                 */
   /*               OUT_PUT     output-Funktion                               */
   /*               F           failure-Funktion                              */
   /*    Wirkung:   Sucht alle Vorkommen der Pattern in Inwort und gibt sie   */
   /*               in M aus. M enthaelt in jedem Record einen Verweis auf    */
   /*               die Regelmenge und die momentane Position im Inwort       */
   /*                                                                         */
   /***************************************************************************/
   integer i;   /* Laufvariable fuer Eingabewort            */
   range1 state;   /* Hilfsvariable fuer Zustaende             */
   matched_at *hilf3;   /* Hilfsvariablen fuer Einfuegen            */
   matched_at *hilf4;   /* in Matchedliste                          */
   int forlim;

   /*OF MATCH*/

   /* Zustand auf 0 setzen und M loeschen                                     */

   state = 0;
   *m = NULL;
   forlim = inwort.length;

   /* Operationszyklus, der Laenge vom Eingabewort mal durchlaufen wird       */

   for (i = 1; i <= forlim; i++)
   {
      while (g[inwort.str[i - 1] - 32][state] == -1)
         state = f[state - 1];
      state = g[inwort.str[i - 1] - 32][state];

   /* Einfuegen von Matches in M, falls OUT_PUT[STATE] nicht leer ist         */
   /* Eingefuegt wird die momentane Position im String und der Zustand, indem */
   /* sich die Patternmatchingmaschine befindet(Patterns stehen in OUT_PUT an */
   /* dieser Stelle                                                           */

      if (out_put[state] != NULL)
      {
         hilf3 = (matched_at *)malloc(sizeof(matched_at));
         hilf3->endpos = i;
         hilf3->outpat = out_put[state];
         hilf3->next_x = NULL;
         if (*m == NULL)
         {
            *m = hilf3;
            hilf4 = hilf3;
         }
         else
         {
            hilf4->next_x = hilf3;
            hilf4 = hilf4->next_x;
         }
      }
   }
}



/* End. */
