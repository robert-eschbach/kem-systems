/* Output from p2c, the Pascal-to-C translator */
/* From input file "ableitung.pas" */


/*
[INHERIT('DEKL.PEN','MULTIMAT.PEN'),ENVIRONMENT('ABLEITUNG.PEN')]
*/


#include "p2c.h"
#include "p2clib.inc"
#include "dekl.inc"
#include "multimat.inc"
#include "zkette.inc"






/**********************************************************/
einfuege(l, r, regeln)
   wort l;
   wort r;
   regelmenge **regeln;
{
   regelmenge *h;

   h = (regelmenge *)malloc(sizeof(regelmenge));
   h->r.links = l;
   h->r.rechts = r;
   h->r.l_maxf = NULL;
   h->r.r_maxf = NULL;
   h->next_x = *regeln;
   *regeln = h;
}


/***********************************************************/



/***********************************************************/
wort links(r)
   regel r;
{
   /* LIEFERT LINKE SEITE DER REGEL R */
   return (r.links);
}


/***********************************************************/

/***********************************************************/
wort rechts(r)
   regel r;
{
   /* LIEFERT RECHTE SEITE DER REGEL R */
   return (r.rechts);
}


/***********************************************************/

/********************************************************/
int len(w)
   wort w;
{
   /* -> LAENGE VON W */
   return (w.length);
}


/*-------------------- distanz einer regel --------------*/
int distanz(r)
   regel r;
{
   return (len(r.links) - len(r.rechts));
}

/*------------- vergleich zweier regeln -----------------*/
boolean groesser(r1, r2)
   regel r1;
   regel r2;
{
   return (distanz(r1) > distanz(r2)
           || (distanz(r1) == distanz(r2)
               && len(r1.links) <= len(r2.links)));
}

/*-------------------------------------------------------*/
/*------------- vergleich zweier regeln -----------------*/
boolean kleiner_4(r1, r2)
   regel r1;
   regel r2;
{
   return (len(r1.links) < len(r2.links)
           || (len(r1.links) == len(r2.links)
               && distanz(r1) >= distanz(r2)));

}


/*******************************************************/



/**** einfuegen einer Regel in eine sortierte Liste ****/
einfuegen_sortiert(rule, liste, meth)
   regel rule;
   regelmenge **liste;
   int meth;
{
   regelmenge *zeiger1;
   regelmenge *zeiger2;
   regelmenge *h;
   boolean stop;

   /*-------------------------------------------------------*/
   zeiger1 = *liste;
   zeiger2 = *liste;
   stop = false;
   while (!stop)
   {
      if (zeiger2 != NULL)
      {
         switch (meth)
         {

          case 2:
            if (groesser(rule, zeiger2->r))
               stop = true;
            break;

          case 3:
            if (kleiner_4(rule, zeiger2->r))
               stop = true;
            break;
         }
         if (!stop)
         {
            if (zeiger1 != zeiger2)
               zeiger1 = zeiger2;
            zeiger2 = zeiger2->next_x;
         }
      }
      else
         stop = true;
   }
   /* rule hinter zeiger1 und vor zeiger2 einfuegen */
   h = (regelmenge *)malloc(sizeof(regelmenge));
   h->r = rule;
   h->r.l_maxf = NULL;
   h->r.r_maxf = NULL;
   h->next_x = zeiger2;
   if (zeiger2 != *liste)
      zeiger1->next_x = h;
   else
      *liste = h;
}


typedef struct element {
   integer d;
   integer ll;
   regelmenge *z;
} element;


/* Local variables for quicksort: */
struct LOC_quicksort {
   element *feld[1000];
   integer m;
} ;

sort(l, r, LINK)
   int l;
   int r;
   struct LOC_quicksort *LINK;
{
   integer i;
   integer j;
   element *x;
   element *w;

   i = l;
   j = r;
   LINK->m = l + r / 2;
   x = LINK->feld[LINK->m - 1];
   do
   {
      while (LINK->feld[i - 1]->d > x->d
             || (LINK->feld[i - 1]->d == x->d
                 && LINK->feld[i - 1]->ll < x->ll))
         i++;
      while (x->d > LINK->feld[j - 1]->d
             || (x->d == LINK->feld[j - 1]->d
                 && x->ll < LINK->feld[j - 1]->ll))
         j--;
      if (i <= j)
      {
         w = LINK->feld[i - 1];
         LINK->feld[i - 1] = LINK->feld[j - 1];
         LINK->feld[j - 1] = w;
         i++;
         j--;
      }
   } while (i <= j);
   if (l < j)
      sort(l, j, LINK);
   if (i < r)
      sort(i, r, LINK);
}

/*----------------------------  quicksort ---------------*/
quicksort(alte_liste, liste)
   regelmenge *alte_liste;
   regelmenge **liste;
{
   struct LOC_quicksort V;
   integer l;
   integer l1;
   int forlim;

   /* quicksort */
   /* feld aufbauen */
   l = 0;
   do
   {
      l++;
      V.feld[l - 1] = (element *)malloc(sizeof(element));
      V.feld[l - 1]->d = len(alte_liste->r.links)
                         - len(alte_liste->r.rechts);
      V.feld[l - 1]->ll = len(alte_liste->r.links);
      V.feld[l - 1]->z = alte_liste;
      alte_liste = alte_liste->next_x;
   } while (alte_liste != NULL);
   /* Sortieren des Feldes mit Quicksort;
      Primaerschluessel: D (absteigend)
      Sekundaerschluessel: ll (aufsteigend) */
   sort(1, l, &V);
   forlim = l;
   /* Aufbauen der Ergebnisliste */
   for (l1 = 1; l1 < forlim; l1++)
      V.feld[l1 - 1]->z->next_x = V.feld[l1]->z;
   V.feld[l - 1]->z->next_x = NULL;
   *liste = (*V.feld)->z;
}

/*-----------------------------------------------------------------*/
sort_durch_einf(alt, neu, meth)
   regelmenge *alt;
   regelmenge **neu;
   int meth;
{
   /* sort_durch_einf */
   *neu = (regelmenge *)malloc(sizeof(regelmenge));
   (*neu)->r = alt->r;
   (*neu)->next_x = NULL;
   alt = alt->next_x;
   while (alt != NULL)
   {   /* Platz in der Liste suchen und einfuegen */
      einfuegen_sortiert(alt->r, neu, meth);
      alt = alt->next_x;
   }
}


/***************************************************************/

/*******************************************************/
sortieren(regeln, neue_regeln, meth)
   regelmenge *regeln;
   regelmenge **neue_regeln;
   int meth;
{
   /* Die Regelmenge wird zunaechst nach der Distanz zwischen linker und
      rechter Seite einer Regel und dann nach der Laenge der linken Seite
      sortiert. Bis zu 10 Regeln erfolgt das Sortieren durch direktes
      Einfuegen, bei mehr Regeln durch Quicksort.*/
   /********** Korrektur ********
      Das Sortieren erfolgt in jedem Fall durch direktes Einfuegen, da
      irgendwo in Quicksort ein Fehler steckt !!  *********/
   char zaehler;
   regelmenge *h;

   /*-----------------------------------------------------------------*/
   /* initialisierung; Pruefen, ob mehr als 10 regeln */
   *neue_regeln = NULL;
   h = regeln;
   zaehler = 0;
   while (h != NULL && zaehler < 10)
   {
      h = h->next_x;
      zaehler++;
   }
   if (zaehler == 10)
      sort_durch_einf(regeln, neue_regeln, meth);
   else if (zaehler > 0)
      sort_durch_einf(regeln, neue_regeln, meth);
}


schrift_1()
{
   printf(
     "\n###############################################################################\n");
   printf(
     "# vorhandene Ableitungsmethoden:                                              #\n");
   printf(
     "#                                                                             #\n");
   printf(
     "# 1: Brutale Methode:                                                         #\n");
   printf(
     "#    Die Regelliste wird ohne Preprocessing jeweils sequentiell nach einer    #\n");
   printf(
     "#    anwendbaren Regel durchsucht. Dabei wird ein einfacher Patternmatcher    #\n");
   printf(
     "#    benutzt, der dann das erste Vorkommen eines Patterns im String sucht.    #\n");
   printf(
     "# 2: Sequentielle Suche auf sortierter Liste:                                 #\n");
   printf(
     "#    Wie 1., doch nun wird die Regelliste vorher sortiert nach                #\n");
   printf(
     "#      primaer: Grad der Verkuerzung eines Wortes durch Anwendung einer Regel,#\n");
   printf(
     "#      sekundaer: Laenge der linken Seite einer Regel                         #\n");
   printf(
     "# 3: Suchen mit Multimatcher:                                                 #\n");
   printf(
     "#    Fuer die Suche nach einer anwendbaren Regel wird ein Multimatcher be=    #\n");
   printf(
     "#    nutzt, der jedes Vorkommen jeder Regel in einem String liefert. Die Ab+  #\n");
   printf(
     "#    leitung beginnt links im String und sucht sich dann die Regeln aus, die  #\n");
   printf(
     "#    sich nicht ueberlappen.                                                  #\n");
   printf(
     "# 4: Wie 2., wobei Primaer- und Sekundaerschluessel vertauscht werden         #\n");
   printf(
     "#                                                                             #\n");
   printf(
     "###############################################################################\n");
}

/*---------------------------------------------------------------*/
schrift_2()
{
   printf("####################################################\n");
   printf("# Geben Sie die gewuenschte Ableitungsmethode ein: #\n");
   printf("# (0 fuer Help)                                    #\n");
   printf("####################################################\n");
   printf(">");
}


/*************************************************************/



/**********  Einlesen der Ableitungsmethode  ***********************/
int input_ableitungsmethode()
{
   integer m;
   boolean stop;

   /*---------------------------------------------------------------*/
   stop = false;
   printf("\n\n\n\n");
   do
   {
      schrift_2();
      scanf("%d%*[^\n]", &m);
      getchar();
      if (m == 0)
         schrift_1();
      else if (m > 0 && m < 5)
         stop = true;
      else
      {
         printf("keine gueltige eingabe !!\n");
         printf("Eingabe wiederholen !\n");
      }
   } while (!stop);
   return (m);
}


/************************************************************************/

/*************  Preprocessing fuer die Ableitung      *******************/
preproc_fuer_ableiten(methode, regeln)
   int methode;
   regelmenge **regeln;
{
   switch (methode)
   {

    case 1:   /*brutal ableiten, kein preprocessing */
      break;

    case 2:
    case 3:   /*ableitung ueber sortierter Regelmenge */
      sortieren(*regeln, regeln, methode);
      break;

    case 4:
    case 5:
    case 6:   /*Benutzung des Multipatternmatchers */
      break;
   }
}


#define FIRSTCH         32
#define LASTCH_x        126
#define MAXSTATE        100


typedef char malphabet;

typedef int posint;


/* Datenstruktur zur Darstellung der failure-Funktion                        */

typedef char failrange;

typedef struct failure {
   posint wert[MAXSTATE];
   struct failure *next_x;
} failure;

/* Datenstruktur zur Darstellung der output-Funktion                         */

typedef char outrange1;

typedef char outrange2;

typedef struct outputf1 {
   regelmenge *wert[MAXSTATE + 1];
   struct outputf2 *next_x;
} outputf1;

typedef struct outputf2 {
   regelmenge *wert[MAXSTATE];
   struct outputf2 *next_x;
} outputf2;

/* Datenstruktur zur Darstellung der goto-Funktion                           */

typedef char balancerange;

typedef struct goto_avl_tree {
   posint first;
   posint second;
   balancerange balance;
   struct goto_avl_tree *left;
   struct goto_avl_tree *right;
} goto_avl_tree;

typedef goto_avl_tree *goto_feld[LASTCH_x - FIRSTCH + 1];
typedef integer goto_von_null_feld[LASTCH_x - FIRSTCH + 1];



/* Datenstruktur zur Darstellung einer Schlange                              */

typedef struct element_x {
   integer inhalt;
   struct element_x *vorgaenger;
   struct element_x *nachfolger;
} element_x;

typedef struct schlange {
   element_x *anfang;
   element_x *ende;
} schlange;


#define MAXSTATE_x      100
#define FIRSTCH_x       32
#define LASTCH_x_x      126


typedef int posint_x;


/* Datenstruktur zur Darstellung aller Funktionen durch einen Graphen        */

typedef char balance_range;

typedef char alphabet;

typedef struct avl_tree {
   alphabet buchstabe;
   struct element_x_x *nachfolger;
   balance_range balance;
   struct avl_tree *links;
   struct avl_tree *rechts;
} avl_tree;

typedef struct element_x_x {
   posint_x zustand;
   avl_tree *bmenge;
   regelmenge *output;
   struct element_x_x *failure_x;
   struct element_x_x *fail2;
   long chset[LASTCH_x_x / 32 + 2];
} element_x_x;

/* Hilfsstruktur fuer den Aufbau des Graphen                                 */

typedef element_x_x *aufbauhilfsfeld[MAXSTATE_x];

typedef struct aufbauhilfe {
   aufbauhilfsfeld elementp;
   struct aufbauhilfe *next_x;
} aufbauhilfe;


/* Datenstruktur zur Darstellung einer Schlange                              */

typedef struct element_x_x_x {
   integer inhalt;
   struct element_x_x_x *vorgaenger;
   struct element_x_x_x *nachfolger;
} element_x_x_x;

typedef struct schlange_x {
   element_x_x_x *anfang;
   element_x_x_x *ende;
} schlange_x;


/* Local variables for ableiten: */
struct LOC_ableiten {
   regelmenge *regeln;
   int methode;
} ;

int match_1(muster, quelle, LINK)
   wort muster;
   wort quelle;
   struct LOC_ableiten *LINK;
{
   /* -> POSITION VON MUSTER IN QUELLE, BEI NICHT GEFUNDEN 0 */
   return (index1(quelle, muster));
}

wort teilwort(quelle, ps, ln)
   wort quelle;
   int ps;
   int ln;
{
   return (substr1(quelle, ps, ln));
}

/*------------------------------------------------------*/
wort ersetze(quelle, ersatz, pos, laenge, LINK)
   wort quelle;
   wort ersatz;
   int pos;
   int laenge;
   struct LOC_ableiten *LINK;
{
   /* -> NEUES WORT,BESTEHEND AUS QUELLE, AB DER POSITION POS
         WERDEN "LAENGE" BUCHSTABEN DURCH ERSATZ ERSETZT */
   return (conc1(conc1(teilwort(quelle, 1, pos - 1), ersatz),
                 teilwort(quelle, pos + laenge,
                          len(quelle) - laenge - pos + 1)));
}

/* Local variables for ableiten_1: */
struct LOC_ableiten_1 {
   struct LOC_ableiten *LINK;
   wort eingabe;
} ;

/*-------------------------------------------------------*/
zuruecksetzen(regelliste, LINK)
   rliste *regelliste;
   struct LOC_ableiten_1 *LINK;
{
   /* AB JETZT WIEDER MIT 1. REGEL WEiTER */
   regelliste->naechste_regel = regelliste->anfang;
}

/*-------------------------------------------------------*/
boolean regelda(regelliste, LINK)
   rliste regelliste;
   struct LOC_ableiten_1 *LINK;
{
   /* TRUE <==> ES GIBT REGEL, DIE SEIT LETZTEM RESET NICHT GEHOLT WURDE */
   boolean r;

   r = (regelliste.naechste_regel != NULL);
   if (LINK->LINK->methode == 3 && r)
      r = (len(LINK->eingabe) >= len(regelliste.naechste_regel->r.links));
   return (r);
}

/*-------------------------------------------------------*/
getregel(rule, regelliste, LINK)
   regel *rule;
   rliste *regelliste;
   struct LOC_ableiten_1 *LINK;
{
   /* LIEFERT NAECHSTE REGEL, ALLE REGELN DURCH -> FEHLER */
   rliste *with;

   if (regelda(*regelliste, LINK))
   {
      with = regelliste;
      *rule = with->naechste_regel->r;
      with->naechste_regel = with->naechste_regel->next_x;
   }
   else
      printf("fehler in getregel: keine regel mehr da!\n");
}

/*-----------  ableitungsprozedur fuer einfachen Matcher ----------------*/
ableiten_1(regeln, eingabe_, normalform, aenderung, LINK)
   regelmenge *regeln;
   wort eingabe_;
   wort *normalform;
   boolean *aenderung;
   struct LOC_ableiten *LINK;
{
   struct LOC_ableiten_1 V;
   integer stelle;
   regel rule;
   rliste regelliste;

   /*-------------------------------------------------------*/

   V.LINK = LINK;
   V.eingabe = eingabe_;
   *aenderung = false;
   regelliste.anfang = regeln;
   regelliste.naechste_regel = regeln;
   while (regelda(regelliste, &V))
   {
      getregel(&rule, &regelliste, &V);
      stelle = match_1(links(rule), V.eingabe, LINK);
      if (stelle > 0)
      {
         V.eingabe = ersetze(V.eingabe, rechts(rule), stelle,
                             len(links(rule)), LINK);
         zuruecksetzen(&regelliste, &V);
         *aenderung = true;
      }  /*if*/
   }  /*while*/
   *normalform = V.eingabe;
}




ableiten_1mb(regeln, eingabe, normalform, aenderung, LINK)
   regelmenge *regeln;
   wort eingabe;
   wort *normalform;
   boolean *aenderung;
   struct LOC_ableiten *LINK;
{
   integer stelle;
   regelmenge *hilf_rm;

   integer i;
   integer d;
   integer j;
   integer wo;
   boolean gefunden;

   wort w;
   int forlim;


   *aenderung = false;
   hilf_rm = regeln;

   while (hilf_rm != NULL)
   {
      if (eingabe.length >= hilf_rm->r.links.length)
      {

         gefunden = false;
         forlim = eingabe.length - hilf_rm->r.links.length;
         for (i = 0; i <= forlim; i++)
         {
            j = 1;
            while (hilf_rm->r.links.str[j - 1] == eingabe.str[i + j - 1]
                   && j <= hilf_rm->r.links.length)
               j++;
            if (j > hilf_rm->r.links.length)
            {
               gefunden = true;
               d = i + 1;
               break;
            }
         }
         if (gefunden)
            stelle = d;
         else
            stelle = 0;

         if (stelle > 0)
         {

            w.length = eingabe.length - hilf_rm->r.links.length
                       + hilf_rm->r.rechts.length;
            if (w.length > MAXLENG)
            {
               printf("\n  ---> ERROR: Wordlength > %5d\n\n", MAXLENG);
               return;
            }
            memcpy(w.str,
              "                                                                                                                                                                                                                                                               ",
              sizeof(zkette));
            wo = stelle - 1;
            forlim = wo;
            for (j = 0; j < forlim; j++)
               w.str[j] = eingabe.str[j];
            forlim = hilf_rm->r.rechts.length;
            for (j = 0; j < forlim; j++)
               w.str[wo + j] = hilf_rm->r.rechts.str[j];
            wo = hilf_rm->r.rechts.length - hilf_rm->r.links.length;
            forlim = eingabe.length;
            for (j = stelle + hilf_rm->r.links.length - 1; j < forlim; j++)
               w.str[wo + j] = eingabe.str[j];
            eingabe = w;
            /*writeln('red eing: ',eingabe.str:eingabe.length);*/

            *aenderung = true;
            hilf_rm = regeln;
         }
         else
            hilf_rm = hilf_rm->next_x;
         /*writeln('stelle: ',stelle,' eing: ',eingabe.str:eingabe.length,' ls: ',
           hilf_rm^.r.links.str:hilf_rm^.r.links.length,' rs: ', hilf_rm^.r.rechts.str:hilf_rm^.r.rechts.length);

           eingabe := conc1(conc1(substr1(eingabe,1,stelle-1),hilf_rm^.r.rechts),
                           substr1(eingabe,stelle+hilf_rm^.r.links.length,
                                   eingabe.length-hilf_rm^.r.links.length-stelle+1));
           Diese Funktionsaufrufe werden gespart durch folgende Zeilen*/
      }
      else
         hilf_rm = hilf_rm->next_x;
      /*stelle := index1(eingabe,hilf_rm^.r.links);*/
   }  /*while*/

   *normalform = eingabe;

}  /*ableiten_1mb*/

/* Local variables for auswahl: */
struct LOC_auswahl {
   struct LOC_ableiten *LINK;
} ;

parallel(matchliste, eingabe, LINK)
   matched_at *matchliste;
   wort *eingabe;
   struct LOC_auswahl *LINK;
{
   integer stelle;
   integer ende;
   integer k;
   regel rule;
   regelmenge *h1;

   ende = 0;
   k = 0;
   do
   {   /* nicht ueberlappende Regeln suchen */
      h1 = matchliste->outpat;
      do
      {
         rule = h1->r;
         stelle = matchliste->endpos - len(links(rule)) - k + 1;
         h1 = h1->nach;
      } while (stelle <= ende && h1 != NULL);
      if (stelle > ende)
      {
         *eingabe = ersetze(*eingabe, rechts(rule), stelle,
                            len(links(rule)), LINK->LINK);
         k += len(links(rule)) - len(rechts(rule));
         ende = matchliste->endpos - k;
      }
      matchliste = matchliste->next_x;
   } while (matchliste != NULL);
}

left_most(matchliste, eingabe, LINK)
   matched_at *matchliste;
   wort *eingabe;
   struct LOC_auswahl *LINK;
{
   integer stelle;

   stelle = matchliste->endpos - len(links(matchliste->outpat->r)) + 1;
   *eingabe = ersetze(*eingabe, rechts(matchliste->outpat->r), stelle,
                      len(links(matchliste->outpat->r)), LINK->LINK);
}







/*--------------------------------------------------------------*/
auswahl(matchliste, eingabe, auswahlmethode, LINK)
   matched_at *matchliste;
   wort *eingabe;
   int auswahlmethode;
   struct LOC_ableiten *LINK;
{
   struct LOC_auswahl V;


   V.LINK = LINK;
   switch (auswahlmethode)
   {

    case 1:
      parallel(matchliste, eingabe, &V);
      break;

    case 2:
      left_most(matchliste, eingabe, &V);
      break;
   }
}





/*---------  ableitungsprozedur mit Multimatcher ---------------*/
ableiten_4(eingabe, normalform, aenderung, LINK)
   wort eingabe;
   wort *normalform;
   boolean *aenderung;
   struct LOC_ableiten *LINK;
{
   boolean stop;
   matched_at *matchliste;

   init();
   make_g(LINK->regeln);
   make_f();
   stop = false;
   *aenderung = false;
   do
   {
      match(eingabe, &matchliste);
      if (matchliste == NULL)
         stop = true;
      else
         auswahl(matchliste, &eingabe, 2, LINK);
   } while (!stop);
   *normalform = eingabe;
}  /********** proc. ableiten_4 **********/

/* Local variables for ableiten_7: */
struct LOC_ableiten_7 {
   struct LOC_ableiten *LINK;
   failure *failure_funktion;   /* failure-Funktion               */
   outputf1 *output_funktion;   /* output-Funktion                */
   goto_von_null_feld goto_von_null;
       /* goto-                      */
   goto_feld goto_funktion;   /* Funktion                   */
} ;

init_treematcher(LINK)
   struct LOC_ableiten_7 *LINK;
{  /* OF INIT_TREEMATCHER */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                              Level 1      */
   /*    Name:       INIT_TREEMATCHER                                           */
   /*    Global:     GOTO_FUNKTION                                              */
   /*                GOTO_VON_NULL                                              */
   /*                OUTPUT_FUNKTION   output-Funktion                          */
   /*                FAILURE_FUNKTION  failure-Funktion                         */
   /*    Wirkung:    Initialisiert die globalen Variablen                       */
   /*                                                                           */
   /*****************************************************************************/
   malphabet i;   /* Hilfsvariablen zur                            */
   posint j;   /* Initialisierung                               */
   outputf1 *with;

   /* OF INIT_TREEMATCHER */
   for (i = FIRSTCH; i <= LASTCH_x; i++)
   {
      LINK->goto_von_null[i - FIRSTCH] = -1;
      LINK->goto_funktion[i - FIRSTCH] = NULL;
   }
   LINK->failure_funktion = (failure *)malloc(sizeof(failure));
   LINK->failure_funktion->next_x = NULL;
   LINK->output_funktion = (outputf1 *)malloc(sizeof(outputf1));
   with = LINK->output_funktion;
   with->next_x = NULL;
   for (j = 0; j <= MAXSTATE; j++)
      with->wert[j] = NULL;
}

int g_fkt(k, zustand, LINK)
   malphabet k;
   posint zustand;
   struct LOC_ableiten_7 *LINK;
{  /* OF G */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                              Level 1      */
   /*    Name:       G                                                          */
   /*    Parameter:  K                 Buchstabenwert                           */
   /*                ZUSTAND           Zustand                                  */
   /*    Global:     GOTO_FUNKTION     goto-                                    */
   /*                GOTO_VON_NULL     Funktion                                 */
   /*    Wirkung:    Berechnet G(K,ZUSTAND)                                     */
   /*    Aufruf in:  ENTER_GOTOTREEMATCHER                                      */
   /*                MAKE_FTREEMATCHER                                          */
   /*                TMATCH                                                     */
   /*                                                                           */
   /*****************************************************************************/
   goto_avl_tree *hilf;
       /* Hilfsvariablen zur                      */
   boolean stop;   /* Berechnung von G                        */

   /* OF G */
   if (zustand == 0)
      return (LINK->goto_von_null[k - FIRSTCH]);
   else
   {
      hilf = LINK->goto_funktion[k - FIRSTCH];
      stop = false;
      while (!stop)
      {
         if (hilf != NULL)
         {
            if (hilf->first == zustand)
               stop = true;
            else if (hilf->first < zustand)
               hilf = hilf->right;
            else
               hilf = hilf->left;
         }
         else
            stop = true;
      }
      if (hilf != NULL)
         return (hilf->second);
      else
         return (-1);
   }
}

posint f_fkt(k, LINK)
   posint k;
   struct LOC_ableiten_7 *LINK;
{  /* OF F */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                              Level 1      */
   /*    Name:       F                                                          */
   /*    Parameter:  K                 Zustand                                  */
   /*    Global:     FAILURE_FUNKTION  failure-Funktion                         */
   /*    Wirkung:    Berechnet F(K)                                             */
   /*    Aufruf in:  MAKE_FTREEMATCHER                                          */
   /*                TMATCH                                                     */
   /*                                                                           */
   /*****************************************************************************/
   failure *hilf;   /* Hilfsvariablen zur                   */
   posint divwert;   /* Berechnung von                       */
   posint modwert;   /* F                                    */

   /* OF F */
   if (k <= MAXSTATE)
      return (LINK->failure_funktion->wert[k - 1]);
   else
   {
      divwert = k / MAXSTATE;
      modwert = k % MAXSTATE;
      if (modwert == 0)
      {
         divwert--;
         modwert = MAXSTATE;
      }
      hilf = LINK->failure_funktion->next_x;
      while (divwert > 1)
      {
         hilf = hilf->next_x;
         divwert--;
      }
      return (hilf->wert[modwert - 1]);
   }
}

regelmenge *out_put_fkt(k, LINK)
   posint k;
   struct LOC_ableiten_7 *LINK;
{  /* OF OUT_PUT */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                              Level 1      */
   /*    Name:       OUT_PUT                                                    */
   /*    Parameter:  K                 Zustand                                  */
   /*    Global:     OUTPUT_FUNKTION   output-Funktion                          */
   /*    Wirkung:    Berechnet OUTPUT(K)                                        */
   /*    Aufruf in:  MAKE_FTREEMATCHER                                          */
   /*                TMATCH                                                     */
   /*                                                                           */
   /*****************************************************************************/
   outputf2 *hilf;   /* Hilfsvariablen zur                      */
   posint divwert;   /* Berechnung der                          */
   posint modwert;   /* output-Funktion                         */

   /* OF OUT_PUT */
   if (k <= MAXSTATE)
      return (LINK->output_funktion->wert[k]);
   else
   {
      divwert = k / MAXSTATE;
      modwert = k % MAXSTATE;
      if (modwert == 0)
      {
         divwert--;
         modwert = MAXSTATE;
      }
      hilf = LINK->output_funktion->next_x;
      while (divwert > 1)
      {
         hilf = hilf->next_x;
         divwert--;
      }
      return (hilf->wert[modwert - 1]);
   }
}

/* Local variables for make_gototreematcher: */
struct LOC_make_gototreematcher {
   struct LOC_ableiten_7 *LINK;
   posint newstate;   /* Variable zur Erzeugung neuer Zustaende  */
} ;

/* Local variables for enter_gototreematcher: */
struct LOC_enter_gototreematcher {
   struct LOC_make_gototreematcher *LINK;
} ;

insert_in_avl(zustand, neuzustand, help, ja)
   posint zustand;
   posint neuzustand;
   goto_avl_tree **help;
   boolean *ja;
{  /* OF INSERT_IN_AVL */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                              Level 4      */
   /*    Name:      INSERT_IN_AVL                                               */
   /*    Dekl. in:  INSERT_GOTOTREEMATCHER                                      */
   /*    Parameter: ZUSTAND            Zustand                                  */
   /*               NEUZUSTAND         Zustand                                  */
   /*               HELP               Zeiger auf GOTO_FUNKTION[K]              */
   /*               JA                 Hilfsvariable zum Rebalanzieren          */
   /*    Wirkung:   Fuegt einen Knoten in goto-Funktion ein                     */
   /*    Aufruf in: INSERT_GOTOTREEMATCHER                                      */
   /*                                                                           */
   /*****************************************************************************/
   goto_avl_tree *help1;   /* Hilfsvariablen zum Rebalanzieren      */
   goto_avl_tree *help2;   /* des AVL-Baumes                        */
   goto_avl_tree *with;

   /* OF INSERT_IN_AVL */
   if (*help == NULL)
   {
      *ja = true;
      *help = (goto_avl_tree *)malloc(sizeof(goto_avl_tree));
      with = *help;
      with->first = zustand;
      with->second = neuzustand;
      with->balance = 0;
      with->left = NULL;
      with->right = NULL;
   }
   else if (zustand < (*help)->first)
   {
      insert_in_avl(zustand, neuzustand, &(*help)->left, ja);
      if (*ja)
      {
         switch ((*help)->balance)
         {

          case 1:
            (*help)->balance = 0;
            *ja = false;
            break;

          case 0:
            (*help)->balance = -1;
            break;

          case -1:
            help1 = (*help)->left;
            if (help1->balance == -1)
            {

               /* Einfache LL Rotation                                                      */

               (*help)->left = help1->right;
               help1->right = *help;
               (*help)->balance = 0;
               *help = help1;
            }
            else
            {

               /* Doppelte LR Rotation                                                      */

               help2 = help1->right;
               help1->right = help2->left;
               help2->left = help1;
               (*help)->left = help2->right;
               help2->right = *help;
               if (help2->balance == -1)
                  (*help)->balance = 1;
               else
                  (*help)->balance = 0;
               if (help2->balance == 1)
                  help1->balance = -1;
               else
                  help1->balance = 0;
               *help = help2;
            }
            (*help)->balance = 0;
            *ja = false;
            break;
         }
      }
   }
   else if (zustand > (*help)->first)
   {
      insert_in_avl(zustand, neuzustand, &(*help)->right, ja);
      if (*ja)
      {
         switch ((*help)->balance)
         {

          case -1:
            (*help)->balance = 0;
            *ja = false;
            break;

          case 0:
            (*help)->balance = 1;
            break;

          case 1:
            help1 = (*help)->right;
            if (help1->balance == 1)
            {

               /* Einfache RR Rotation                                                      */

               (*help)->right = help1->left;
               help1->left = *help;
               (*help)->balance = 0;
               *help = help1;
            }
            else
            {

               /* Doppelte RL Rotation                                                      */

               help2 = help1->left;
               help1->left = help2->right;
               help2->right = help1;
               (*help)->right = help2->left;
               help2->left = *help;
               if (help2->balance == 1)
                  (*help)->balance = -1;
               else
                  (*help)->balance = 0;
               if (help2->balance == -1)
                  help1->balance = 1;
               else
                  help1->balance = 0;
               *help = help2;
            }
            (*help)->balance = 0;
            *ja = false;
            break;
         }
      }
   }
   else
      *ja = false;
}

insert_gototreematcher(k, zustand, neuzustand, LINK)
   malphabet k;
   posint zustand;
   posint neuzustand;
   struct LOC_enter_gototreematcher *LINK;
{  /* OF INSERT_GOTOTREEMATCHER */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                              Level 3      */
   /*    Name:      INSERT_GOTOTREEMATCHER                                      */
   /*    Dekl. in:  ENTER_GOTOTREEMATCHER                                       */
   /*    Parameter: K                  Buchstabenwert                           */
   /*               ZUSTAND            Zustand                                  */
   /*               NEUZUSTAND         Zustand                                  */
   /*    Global:    GOTO_FUNKTION      goto-                                    */
   /*               GOTO_VON_NULL      Funktion                                 */
   /*    Wirkung:   Fuegt G(K,ZUSTAND) = NEUZUSTAND in goto-Funktion ein        */
   /*    Benutzt:   INSERT_IN_AVL                                               */
   /*    Aufruf in: ENTER_GOTOTREEMATCHER                                       */
   /*                                                                           */
   /*****************************************************************************/
   boolean ok;   /* Hilfsvariable zum Einfuegen          */

   /* OF INSERT_GOTOTREEMATCHER */

   /* Einfuegen eines neuen Zustandes in die goto-Funktion                      */

   if (zustand == 0)
      LINK->LINK->LINK->goto_von_null[k - FIRSTCH] = neuzustand;
   else
   {
      ok = false;
      insert_in_avl(zustand, neuzustand,
                    &LINK->LINK->LINK->goto_funktion[k - FIRSTCH],
                    &ok);
   }
}

enter_gototreematcher(hilf, LINK)
   regelmenge *hilf;
   struct LOC_make_gototreematcher *LINK;
{  /* OF ENTER_GOTOTREEMATCHER */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                              Level 2      */
   /*    Name:      ENTER_GOTOTREEMATCHER                                       */
   /*    Dekl. in:  MAKE_GOTOTREEMATCHER                                        */
   /*    Parameter: HILF        Zeiger auf eine Regel                           */
   /*    Global:    GOTO_FUNKTION      goto-                                    */
   /*               GOTO_VON_NULL      Funktion                                 */
   /*               OUTPUT_FUNKTION    output-Funktion                          */
   /*               NEWSTATE    Erzeugen der Zustaende                          */
   /*    Wirkung:   Fuegt ein Wort in die goto-Funktion ein und aktualisiert    */
   /*               die output-Funktion                                         */
   /*    Aufruf in: MAKE_GOTOTREEMATCHER                                        */
   /*    Benutzt:   G, INSERT_GOTOTREEMATCHER                                   */
   /*                                                                           */
   /*****************************************************************************/
   struct LOC_enter_gototreematcher V;
   posint j;
   posint p;
   posint m;   /* Laufvariablen                     */
   wort inwort;   /* Einzufuegendes Wort               */
   boolean stop;   /* Konditionales AND realisieren     */
   integer inlength;   /* Laenge des Eingabewortes          */
   posint state;   /* Hilfsvarable fuer Zustaende       */
   integer k;   /* Hilfsvariable                     */
   outputf2 *help;   /* Hilfsvariable                     */
   posint divwert;   /* Hilfsvariable                     */
   posint modwert;   /* Hilfsvariable                     */
   posint forlim;

   V.LINK = LINK;
   /* OF ENTER_GOTOTREEMATCHER */
   inwort = hilf->r.links;
   inlength = inwort.length;
   state = 0;
   j = 1;

   /* Eventuell vorhandenes Praefix des Eingabewortes abarbeiten                */

   stop = false;
   while (!stop)
   {
      if (j <= inlength)
      {
         k = g_fkt(inwort.str[j - 1], state, LINK->LINK);
         if (k != -1)
         {
            state = k;
            j++;
         }
         else
            stop = true;
      }
      else
         stop = true;
   }
   forlim = inlength;

   /* Eventuell Rest vom Eingabewort in goto-Funktion eintragen                 */

   for (p = j - 1; p < forlim; p++)
   {
      LINK->newstate++;
      insert_gototreematcher(inwort.str[p], state, LINK->newstate, &V);
      state = LINK->newstate;
   }

   /* OUTPUT_FUNKTION aktualisieren                                             */

   if (state <= MAXSTATE)
      LINK->LINK->output_funktion->wert[state] = hilf;
   else
   {
      divwert = state / MAXSTATE;
      modwert = state % MAXSTATE;
      if (modwert == 0)
      {
         divwert--;
         modwert = MAXSTATE;
      }
      help = LINK->LINK->output_funktion->next_x;
      if (help == NULL)
      {
         LINK->LINK->output_funktion->next_x =
           (outputf2 *)malloc(sizeof(outputf2));
         help = LINK->LINK->output_funktion->next_x;
         help->next_x = NULL;
         for (m = 0; m < MAXSTATE; m++)
            help->wert[m] = NULL;
      }
      while (divwert > 1)
      {
         if (help->next_x == NULL)
         {
            help->next_x = (outputf2 *)malloc(sizeof(outputf2));
            for (m = 0; m < MAXSTATE; m++)
               help->next_x->wert[m] = NULL;
            help->next_x->next_x = NULL;
         }
         divwert--;
         help = help->next_x;
      }
      help->wert[modwert - 1] = hilf;
   }
   hilf->nach = NULL;
}

make_gototreematcher(hilf, LINK)
   regelmenge *hilf;
   struct LOC_ableiten_7 *LINK;
{  /* OF MAKE_GOTOTREEMATCHER*/

   /*****************************************************************************/
   /*                                                                           */
   /*                                                              Level 1      */
   /*    Name:      MAKE_GOTOTREEMATCHER                                        */
   /*    Parameter: HILF      Zeiger auf die Regelmenge                         */
   /*    Global:    GOTO_FUNKTION         goto-                                 */
   /*               GOTO_VON_NULL         Funktion                              */
   /*               OUTPUT_FUNKTION       output-Funktion                       */
   /*    Wirkung:   Berechnet die goto-Funktion und teilweise die output-Funk-  */
   /*               tion                                                        */
   /*    Benutzt:   ENTER_GOTOTREEMATCHER                                       */
   /*                                                                           */
   /*****************************************************************************/
   struct LOC_make_gototreematcher V;
   malphabet i;   /* Laufvariable                            */

   V.LINK = LINK;
   /* OF MAKE_GOTOTREEMATCHER */
   V.newstate = 0;

   /* Alle Pattern in goto-Funktion eintragen                                   */

   while (hilf != NULL)
   {
      enter_gototreematcher(hilf, &V);
      hilf = hilf->next_x;
   }

   /* G(I,0) = 0 fuer alle I aus Alphabet mit G(I,0) = fail setzen              */

   for (i = FIRSTCH; i <= LASTCH_x; i++)
   {
      if (LINK->goto_von_null[i - FIRSTCH] == -1)
         LINK->goto_von_null[i - FIRSTCH] = 0;
   }
}

/* Local variables for make_ftreematcher: */
struct LOC_make_ftreematcher {
   struct LOC_ableiten_7 *LINK;
} ;

einfuege_in_s(s, zustand, LINK)
   schlange *s;
   posint zustand;
   struct LOC_make_ftreematcher *LINK;
{  /* OF EINFUEGE_IN_S */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                              Level 2      */
   /*    Name:      EINFUEGE_IN_S                                               */
   /*    Dekl. in:  MAKE_FTREEMATCHER                                           */
   /*    Parameter: S                  Schlange                                 */
   /*               ZUSTAND            Zustand                                  */
   /*    Wirkung:   Fuegt ZUSTAND in die Schlange S ein                         */
   /*    Aufruf in: MAKE_FTREEMATCHER                                           */
   /*                                                                           */
   /*****************************************************************************/
   element_x *inelement;   /* Hilfsvariable zum Einfuegen           */
   element_x *with;

   /* OF EINFUEGE_IN_S */
   inelement = (element_x *)malloc(sizeof(element_x));
   with = inelement;
   with->inhalt = zustand;
   with->vorgaenger = NULL;
   with->nachfolger = NULL;
   if (s->anfang == NULL)
   {
      s->anfang = inelement;
      s->ende = inelement;
   }
   else
   {
      inelement->vorgaenger = s->ende;
      s->ende->nachfolger = inelement;
      s->ende = inelement;
   }
}

insert_ftreematcher(zustand, wert, LINK)
   posint zustand;
   posint wert;
   struct LOC_make_ftreematcher *LINK;
{  /* OF INSERT_FTREEMATCHER */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                              Level 2      */
   /*    Name:      INSERT_FTREEMATCHER                                         */
   /*    Dekl. in:  MAKE_FTREEMATCHER                                           */
   /*    Parameter: ZUSTAND            Zustand                                  */
   /*               WERT               Zustand                                  */
   /*    Global:    FAILURE_FUNKTION   failure-Funktion                         */
   /*    Wirkung:   Fuegt WERT in die failure-Funktion an Stelle ZUSTAND ein    */
   /*    Aufruf in: MAKE_FTREEMATCHER                                           */
   /*                                                                           */
   /*****************************************************************************/
   integer divwert;   /* Hilfsvariablen zum                 */
   posint modwert;   /* Einfuegen von WERT                 */
   failure *help;   /* in die failure-Funktion            */

   /* OF INSERT_FTREEMATCHER */
   if (zustand <= MAXSTATE && zustand != 0)
      LINK->LINK->failure_funktion->wert[zustand - 1] = wert;
   else
   {
      divwert = zustand / MAXSTATE;
      modwert = zustand % MAXSTATE;
      if (modwert == 0)
      {
         divwert--;
         modwert = MAXSTATE;
      }
      help = LINK->LINK->failure_funktion->next_x;
      if (help == NULL)
      {
         LINK->LINK->failure_funktion->next_x =
           (failure *)malloc(sizeof(failure));
         help = LINK->LINK->failure_funktion->next_x;
         help->next_x = NULL;
      }
      while (divwert > 1)
      {
         if (help->next_x == NULL)
         {
            help->next_x = (failure *)malloc(sizeof(failure));
            help->next_x->next_x = NULL;
         }
         help = help->next_x;
         divwert--;
      }
      help->wert[modwert - 1] = wert;
   }
}


make_ftreematcher(LINK)
   struct LOC_ableiten_7 *LINK;
{  /* OF MAKE_FTREEMATCHER */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                              Level 1      */
   /*    Name:      MAKE_FTREEMATCHER                                           */
   /*    Global:    GOTO_FUNKTION           goto-                               */
   /*               GOTO_VON_NULL           Funktion                            */
   /*               OUTPUT_FUNKTION         output-Funktion                     */
   /*               FAILURE_FUNKTION        failure-Funktion                    */
   /*    Wirkung:   Berechnet die failure-Funktion und die output-Funktion      */
   /*               wird vervollstaendigt                                       */
   /*    Benutzt:   G, F, OUT_PUT                                               */
   /*               EINFUEGE_IN_S                                               */
   /*               INSERT_FTREEMATCHER                                         */
   /*                                                                           */
   /*****************************************************************************/
   struct LOC_make_ftreematcher V;
   schlange s;   /* Schlange fuer BFS                     */
   element_x *killelement;
       /* Hilfsvariable zum Ausfuegen           */
   posint state;   /* Hilfsvariable fuer Zustaende          */
   posint i;   /* Laufvariable fuer Alphabet            */
   integer t;   /* Hilfsvariable fuer Zustaende          */
   posint r;   /* Hilfsvariable fuer Zustaende          */
   posint divwert;   /* Hilfsvariable                         */
   posint modwert;   /* Hilfsvariable                         */
   failure *help;   /* Hilfsvariable                         */
   outputf2 *hilf;   /* Hilfsvariable                         */

   V.LINK = LINK;
   /* OF MAKE_FTREEMATCHER */

   /* Schlange loeschen                                                         */

   s.anfang = NULL;
   s.ende = NULL;

   /* Einfuegen der Knoten der Tiefe 1 in die Schlange und F(T) = 0 fuer        */
   /* alle diese Knoten setzen                                                  */

   for (i = FIRSTCH; i <= LASTCH_x; i++)
   {
      t = g_fkt(i, 0, LINK);
      if (t > 0)
         einfuege_in_s(&s, t, &V);
      insert_ftreematcher(t, 0, &V);
   }

   /* BFS fuer alle Knoten in S durchfuehren zur Berechnung der failure-        */
   /* Funktion der restlichen Zustaende                                         */

   while (s.anfang != NULL)
   {

      /* Erstes Element aus der Schlange entfernen                              */

      r = s.anfang->inhalt;
      killelement = s.anfang;
      s.anfang = s.anfang->nachfolger;
      if (s.anfang != NULL)
         s.anfang->vorgaenger = NULL;
      killelement->nachfolger = NULL;
      free((char*)killelement);
      /* Alle Nachfolger von R in die Schlange S einfuegen und F fuer sie */
      /* berechnen, output(T) mit output(f(T)) verbinden                  */

      for (i = FIRSTCH; i <= LASTCH_x; i++)
      {
         t = g_fkt(i, r, LINK);
         if (t != -1)
         {
            einfuege_in_s(&s, t, &V);
            state = f_fkt(r, LINK);
            while (g_fkt(i, state, LINK) == -1)
               state = f_fkt(state, LINK);
            insert_ftreematcher(t, g_fkt(i, state, LINK), &V);

            /* output-Funktion aktualisieren                              */

            if (t != f_fkt(t, LINK))
            {
               if (out_put_fkt(t, LINK) == NULL)
               {
                  if (t <= MAXSTATE)
                     LINK->output_funktion->wert[t] 
                               = out_put_fkt(f_fkt(t, LINK), LINK);
                  else
                  {
                     divwert = t / MAXSTATE;
                     modwert = t % MAXSTATE;
                     if (modwert == 0)
                     {
                        divwert--;
                        modwert = MAXSTATE;
                     }
                     hilf = LINK->output_funktion->next_x;
                     while (divwert > 1)
                     {
                        divwert--;
                        hilf = hilf->next_x;
                     }
                     hilf->wert[modwert - 1] = out_put_fkt(f_fkt(t, LINK),LINK);
                  }
               }
               else if (t <= MAXSTATE)
                  LINK->output_funktion->wert[t]->nach = out_put_fkt(
                      f_fkt(t, LINK), LINK);
               else
               {
                  divwert = t / MAXSTATE;
                  modwert = t % MAXSTATE;
                  if (modwert == 0)
                  {
                     divwert--;
                     modwert = MAXSTATE;
                  }
                  hilf = LINK->output_funktion->next_x;
                  while (divwert > 1)
                  {
                     divwert--;
                     hilf = hilf->next_x;
                  }
                  hilf->wert[modwert - 1]->nach = out_put_fkt(f_fkt(t, LINK),
                                                          LINK);
               }
            }
         }
      }
   }
}

tmatch(inwort, m, LINK)
   wort inwort;
   matched_at **m;
   struct LOC_ableiten_7 *LINK;
{  /* OF MATCH */

   /***************************************************************************/
   /*                                                                         */
   /*                                                            Level 1      */
   /*    Name:      TMATCH                                                    */
   /*    Parameter: INWORT      Zu untersuchendes Wort                        */
   /*               M           Ausgabeliste fuer die Matches                 */
   /*    Global:    GOTO_FUNKTION    goto-                                    */
   /*               GOTO_VON_NULL    Funktion                                 */
   /*               OUTPUT_FUNKTION  output-Funktion                          */
   /*               FAILURE_FUNKTION failure-Funktion                         */
   /*    Wirkung:   Sucht alle Vorkommen der Pattern in Inwort und gibt sie   */
   /*               in M aus. M enthaelt in jedem Record einen Verweis auf    */
   /*               die output-Funktion und die momentane Position im Inwort  */
   /*    Benutzt:   G, F, OUT_PUT                                             */
   /*                                                                         */
   /***************************************************************************/
   posint i;   /* Laufvariable fuer Eingabewort            */
   posint state;   /* Hilfsvariable fuer Zustaende             */
   matched_at *hilfm1;
       /* Hilfsvariablen fuer Einfuegen            */
   matched_at *hilfm2;
       /* in MatchedLISTE                          */
   posint forlim;
   matched_at *with;

   /*OF MATCH*/

   /* STATE und M initialisieren                                                */

   state = 0;
   *m = NULL;
   forlim = inwort.length;

   /* Matchzyklus, der Laenge vom Eingabewort mal durchlaufen wird              */

   for (i = 1; i <= forlim; i++)
   {
      while (g_fkt(inwort.str[i - 1], state, LINK) == -1)
         state = f_fkt(state, LINK);
      state = g_fkt(inwort.str[i - 1], state, LINK);

      /* Einfuegen von Matches in M, falls OUT_PUT[STATE] nicht leer ist           */
      /* Eingefuegt wird die momentane Position im String und der Zustand, indem   */
      /* sich die Patternmatchingmaschine befindet(Patterns stehen in OUT_PUT an   */
      /* dieser Stelle                                                             */

      if (out_put_fkt(state, LINK) != NULL)
      {
         hilfm1 = (matched_at *)malloc(sizeof(matched_at));
         with = hilfm1;
         with->endpos = i;
         with->outpat = out_put_fkt(state, LINK);
         with->next_x = NULL;
         if (*m == NULL)
         {
            *m = hilfm1;
            hilfm2 = hilfm1;
         }
         else
         {
            hilfm2->next_x = hilfm1;
            hilfm2 = hilfm2->next_x;
         }
      }
   }
}

/*----------------------------------------------------------------*/

/*---------  ableitungsprozedur mit Treematcher ------------------*/
ableiten_7(regeln, eingabe, normalform, aenderung, LINK)
   regelmenge *regeln;
   wort eingabe;
   wort *normalform;
   boolean *aenderung;
   struct LOC_ableiten *LINK;
{











   /*****************************************************************************/
   /*                                                                           */
   /*                                                              Level 0      */
   /*    Benutzt:   INIT_TREEMATCHER                                            */
   /*               MAKE_GOTOTREEMATCHER                                        */
   /*               MAKE_FTREEMATCHER                                           */
   /*               MATCH                                                       */
   /*                                                                           */
   /*****************************************************************************/
   struct LOC_ableiten_7 V;
   matched_at *matchliste;
   boolean stop;

   V.LINK = LINK;
   /* ableiten_7 */

   init_treematcher(&V);
   make_gototreematcher(regeln, &V);
   make_ftreematcher(&V);

   stop = false;
   *aenderung = false;
   do
   {
      tmatch(eingabe, &matchliste, &V);
      if (matchliste == NULL)
         stop = true;
      else
      {
         *aenderung = true;
         auswahl(matchliste, &eingabe, 1, LINK);
      }
   } while (!stop);
   *normalform = eingabe;
}

#undef FIRSTCH
#undef LASTCH_x
#undef MAXSTATE

/* Local variables for ableiten_6: */
struct LOC_ableiten_6 {
   struct LOC_ableiten *LINK;
   element_x_x *graph;
       /* Darstellung der Patternmatchmaschine      */
   element_x_x *knotenfeld[250];
} ;

init_x(graph, hilf, LINK)
   element_x_x **graph;
   aufbauhilfe **hilf;
   struct LOC_ableiten_6 *LINK;
{  /* OF INIT */

   /***************************************************************************/
   /*                                                                         */
   /*                                                          Level 1        */
   /*        Name:        INIT                                                */
   /*        Wirkung:     Initialisiert GRAPH und HILF                        */
   /*        Parameter:   GRAPH        Zeiger auf den Graphen                 */
   /*                     HILF         Zeiger auf die Hilfsstruktur           */
   /*                                                                         */
   /***************************************************************************/
   char i;   /* Hilfsvariable zur Initialisierung        */
   element_x_x *with;
   aufbauhilfe *with1;
   long dummy=0;

   /* OF INIT */
   *graph = NULL;
   *graph = (element_x_x *)malloc(sizeof(element_x_x));
   with = *graph;
   with->zustand = 0;
   with->bmenge = NULL;
   with->output = NULL;
   with->failure_x = NULL;
   with->fail2 = NULL;
   P_expset(with->chset, dummy);
   *hilf = NULL;
   *hilf = (aufbauhilfe *)malloc(sizeof(aufbauhilfe));
   with1 = *hilf;
   for (i = 0; i < MAXSTATE_x; i++)
      with1->elementp[i] = NULL;
   with1->next_x = NULL;
}

element_x_x *search_in_avl(hilf, buchstabe, LINK)
   avl_tree *hilf;
   alphabet buchstabe;
   struct LOC_ableiten_6 *LINK;
{  /* OF SEARCH_IN_AVL */

   /***************************************************************************/
   /*                                                                         */
   /*                                                          Level 1        */
   /*        Name:        SEARCH_IN_AVL                                       */
   /*        Wirkung:     Liefert Zeiger auf einen Knoten im Graphen zurueck, */
   /*                     falls der BUCHSTABE in HILF enthalten ist, NIL sonst*/
   /*        Parameter:   HILF         Zeiger auf einen AVL-Baum              */
   /*                     BUCHSTABE    Buchstabe aus dem Alphabet             */
   /*        Aufruf in:   G, FMATCH                                           */
   /*                                                                         */
   /***************************************************************************/
   boolean stop;   /* Hilfsvariable zum Abbrechen der Suche    */

   /* OF SEARCH_IN_AVL */
   stop = false;
   while (!stop)
   {
      if (hilf != NULL)
      {
         if (hilf->buchstabe == buchstabe)
            stop = true;
         else if (hilf->buchstabe < buchstabe)
            hilf = hilf->rechts;
         else
            hilf = hilf->links;
      }
      else
         stop = true;
   }
   if (hilf != NULL)
      return (hilf->nachfolger);
   else
      return (NULL);
}

/* Local variables for aufbau: */
struct LOC_aufbau {
   struct LOC_ableiten_6 *LINK;
   element_x_x *graph;
} ;

element_x_x *g_x(zustand, buchstabe, hilf, ja, LINK)
   posint_x zustand;
   alphabet buchstabe;
   aufbauhilfe *hilf;
   boolean ja;
   struct LOC_aufbau *LINK;
{  /* OF G */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                            Level 2        */
   /*        Name:        G                                                     */
   /*        Dekl. in:    AUFBAU                                                */
   /*        Global:      GRAPH                                                 */
   /*        Wirkung:     Bestimmt den Wert der goto-Funktion                   */
   /*        Parameter:   ZUSTAND      Nummer eines Zustandes im Graphen        */
   /*                     BUCHSTABE    Buchstabe aus dem Alphabet               */
   /*                     HILF         Zeiger auf Hilfsstruktur                 */
   /*                     JA           Bestimmt Ausgabe fuer Zustand 0          */
   /*        Aufruf in:   ENTER, MAKE_F                                         */
   /*        Benutzt:     SEARCH_IN_AVL                                         */
   /*                                                                           */
   /*****************************************************************************/
   aufbauhilfe *help;
       /* Hilfsvariable zum Suchen im Graph             */
   posint_x divwert;
       /* Hilfsvariablen zum                            */
   posint_x modwert;
       /* Suchen im Graph                               */
   element_x_x *ghilf;
       /* Hilfsvariable zur Wertbestimmung von G        */
   element_x_x *with;

   /* OF G */
   if (zustand == 0)
   {
      if (P_inset(buchstabe, LINK->graph->chset))
         ghilf = search_in_avl(LINK->graph->bmenge, buchstabe,
                               LINK->LINK);
      else
         ghilf = NULL;
      if (ja && ghilf == NULL)
         return (LINK->graph);
      else
         return (ghilf);
   }
   else
   {
      if (zustand <= MAXSTATE_x)
      {
         modwert = zustand;
         help = hilf;
      }
      else
      {
         help = hilf->next_x;
         divwert = zustand / MAXSTATE_x - 1;
         modwert = zustand % MAXSTATE_x;
         if (modwert == 0)
         {
            divwert--;
            modwert = MAXSTATE_x;
         }
         while (divwert > 0)
         {
            divwert--;
            help = help->next_x;
         }
      }
      with = help->elementp[modwert - 1];
      if (P_inset(buchstabe, with->chset))
         return (search_in_avl(with->bmenge, buchstabe, LINK->LINK));
      else
         return (NULL);
   }
}

element_x_x *f_x(zustand, hilf, LINK)
   posint_x zustand;
   aufbauhilfe *hilf;
   struct LOC_aufbau *LINK;
{  /* OF F */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                            Level 2        */
   /*        Name:        F                                                     */
   /*        Dekl. in:    AUFBAU                                                */
   /*        Wirkung:     Bestimmt den Wert der failure-Funktion                */
   /*        Parameter:   ZUSTAND      Nummer eines Zustandes im Graphen        */
   /*                     HILF         Zeiger auf Hilfsstruktur                 */
   /*        Aufruf in:   MAKE_F                                                */
   /*                                                                           */
   /*****************************************************************************/
   aufbauhilfe *help;   /* Hilfsvariablen zum                       */
   posint_x divwert;   /* Bestimmen der                            */
   posint_x modwert;   /* failure-Funktion                         */

   /* OF F */
   if (zustand == 0)
      return (NULL);
   else
   {
      if (zustand <= MAXSTATE_x)
      {
         modwert = zustand;
         help = hilf;
      }
      else
      {
         help = hilf->next_x;
         divwert = zustand / MAXSTATE_x - 1;
         modwert = zustand % MAXSTATE_x;
         if (modwert == 0)
         {
            divwert--;
            modwert = MAXSTATE_x;
         }
         while (divwert > 0)
         {
            divwert--;
            help = help->next_x;
         }
      }
      return (help->elementp[modwert - 1]->failure_x);
   }
}

regelmenge *out_put_x(zustand, hilf, LINK)
   posint_x zustand;
   aufbauhilfe *hilf;
   struct LOC_aufbau *LINK;
{  /* OF OUT_PUT */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                            Level 2        */
   /*        Name:        OUT_PUT                                               */
   /*        Dekl. in:    AUFBAU                                                */
   /*        Wirkung:     Bestimmt den Wert der output-Funktion                 */
   /*        Parameter:   ZUSTAND      Nummer eines Zustandes im Graphen        */
   /*                     HILF         Zeiger auf Hilfsstruktur                 */
   /*        Aufruf in:   MAKE_F                                                */
   /*                                                                           */
   /*****************************************************************************/
   aufbauhilfe *help;   /* Hilfsvariablen zur                     */
   posint_x divwert;   /* Bestimmung der                         */
   posint_x modwert;   /* output-Funktion                        */

   /* OF OUT_PUT */
   if (zustand == 0)
      return (NULL);
   else
   {
      if (zustand <= MAXSTATE_x)
      {
         modwert = zustand;
         help = hilf;
      }
      else
      {
         help = hilf->next_x;
         divwert = zustand / MAXSTATE_x - 1;
         modwert = zustand % MAXSTATE_x;
         if (modwert == 0)
         {
            divwert--;
            modwert = MAXSTATE_x;
         }
         while (divwert > 0)
         {
            divwert--;
            help = help->next_x;
         }
      }
      return (help->elementp[modwert - 1]->output);
   }
}

/* Local variables for make_g_x: */
struct LOC_make_g_x {
   struct LOC_aufbau *LINK;
} ;

insert_in_avl_x(help, b, hilf, ja)
   avl_tree **help;
   alphabet b;
   element_x_x *hilf;
   boolean *ja;
{  /* OF INSERT_IN_AVL */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                            Level 4        */
   /*        Name:        INSERT_IN_AVL                                         */
   /*        Dekl. in:    ENTER                                                 */
   /*        Wirkung:     Fuegt einen Zeiger auf HILF in HELP an Stelle B ein   */
   /*        Parameter:   HELP         Zeiger auf AVL-Baum                      */
   /*                     B            Buchstabe aus dem Alphabet               */
   /*                     HILF         Zeiger aufKnoten im Graph                */
   /*                     JA           Hilfsvariable zum Einfuegen und          */
   /*                                  Rebalancieren                            */
   /*        Aufruf in:   ENTER                                                 */
   /*                                                                           */
   /*****************************************************************************/
   avl_tree *help1;   /* Hilfsvariablen zum Rebalanzieren      */
   avl_tree *help2;   /* des AVL-Baumes                        */
   avl_tree *with;

   /* OF INSERT_IN_AVL */
   if (*help == NULL)
   {
      *ja = true;
      *help = (avl_tree *)malloc(sizeof(avl_tree));
      with = *help;
      with->buchstabe = b;
      with->nachfolger = hilf;
      with->balance = 0;
      with->links = NULL;
      with->rechts = NULL;
   }
   else if (b < (*help)->buchstabe)
   {
      insert_in_avl_x(&(*help)->links, b, hilf, ja);
      if (*ja)
      {
         switch ((*help)->balance)
         {

          case 1:
            (*help)->balance = 0;
            *ja = false;
            break;

          case 0:
            (*help)->balance = -1;
            break;

          case -1:
            help1 = (*help)->links;
            if (help1->balance == -1)
            {

               /* Einfache LL Rotation                                                      */

               (*help)->links = help1->rechts;
               help1->rechts = *help;
               (*help)->balance = 0;
               *help = help1;
            }
            else
            {

               /* Doppelte LR Rotation                                                      */

               help2 = help1->rechts;
               help1->rechts = help2->links;
               help2->links = help1;
               (*help)->links = help2->rechts;
               help2->rechts = *help;
               if (help2->balance == -1)
                  (*help)->balance = 1;
               else
                  (*help)->balance = 0;
               if (help2->balance == 1)
                  help1->balance = -1;
               else
                  help1->balance = 0;
               *help = help2;
            }
            (*help)->balance = 0;
            *ja = false;
            break;
         }
      }
   }
   else if (b > (*help)->buchstabe)
   {
      insert_in_avl_x(&(*help)->rechts, b, hilf, ja);
      if (*ja)
      {
         switch ((*help)->balance)
         {

          case -1:
            (*help)->balance = 0;
            *ja = false;
            break;

          case 0:
            (*help)->balance = 1;
            break;

          case 1:
            help1 = (*help)->rechts;
            if (help1->balance == 1)
            {

               /* Einfache RR Rotation                                                      */

               (*help)->rechts = help1->links;
               help1->links = *help;
               (*help)->balance = 0;
               *help = help1;
            }
            else
            {

               /* Doppelte RL Rotation                                                      */

               help2 = help1->links;
               help1->links = help2->rechts;
               help2->rechts = help1;
               (*help)->rechts = help2->links;
               help2->links = *help;
               if (help2->balance == 1)
                  (*help)->balance = -1;
               else
                  (*help)->balance = 0;
               if (help2->balance == -1)
                  help1->balance = 1;
               else
                  help1->balance = 0;
               *help = help2;
            }
            (*help)->balance = 0;
            *ja = false;
            break;
         }
      }
   }
   else
      *ja = false;
}

enter_abl(graph, hilf, inregel, newstate, LINK)
   element_x_x *graph;
   aufbauhilfe *hilf;
   regelmenge *inregel;
   posint_x *newstate;
   struct LOC_make_g_x *LINK;
{  /* OF ENTER */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                            Level 3        */
   /*        Name:        ENTER                                                 */
   /*        Dekl. in:    MAKE_G                                                */
   /*        Wirkung:     Fuegt eine Regel in den Graphen ein                   */
   /*        Parameter:   GRAPH        Zeiger auf den Graphen                   */
   /*                     HILF         Zeiger auf Hilfsstruktur                 */
   /*                     INREGEL      Zeiger auf eine Regel                    */
   /*                     NEWSTATE     Zustand                                  */
   /*        Aufruf in:   MAKE_G                                                */
   /*        Benutzt:     INSERT_IN_AVL                                         */
   /*                                                                           */
   /*****************************************************************************/
   posint_x j;
   posint_x p;
   posint_x m;   /* Hilfsvariablen                        */
   element_x_x *state;   /*                                       */
   wort inwort;   /*                                       */
   posint_x inlength;   /* zum                                   */
   boolean stop;   /*                                       */
   posint_x divwert;   /*                                       */
   posint_x modwert;   /* Einfuegen                             */
   aufbauhilfe *hilfs;   /*                                       */
   element_x_x *help;   /*                                       */
   alphabet alphawt;   /*                                       */
   posint_x forlim;
   aufbauhilfe *with;
   element_x_x *with1;
   int set[LASTCH_x_x / 32 + 2];
   long dummy=0;

   /* OF ENTER */
   inwort = inregel->r.links;
   inlength = inwort.length;
   state = graph;
   j = 1;
   stop = false;

   /* Test auf ein schon eingefuegtes Praefix des einzufuegenden Wortes         */

   while (!stop)
   {
      if (j <= inlength)
      {
         help = g_x(state->zustand, inwort.str[j - 1], hilf, false,
                    LINK->LINK);
         if (help != NULL)
         {
            state = help;
            j++;
         }
         else
            stop = true;
      }
      else
         stop = true;
   }
   forlim = inlength;

   /* Eventuell Rest vom Eingabewort eintragen                                  */

   for (p = j - 1; p < forlim; p++)
   {
      (*newstate)++;
      hilfs = hilf;
      if (*newstate <= MAXSTATE_x)
         modwert = *newstate;
      else
      {
         divwert = *newstate / MAXSTATE_x - 1;
         modwert = *newstate % MAXSTATE_x;
         if (modwert == 0)
         {
            divwert--;
            modwert = MAXSTATE_x;
         }
         if (hilfs->next_x == NULL)
         {
            hilfs->next_x = (aufbauhilfe *)malloc(sizeof(aufbauhilfe));
            with = hilfs->next_x;
            for (m = 0; m < MAXSTATE_x; m++)
               with->elementp[m] = NULL;
            with->next_x = NULL;
         }
         hilfs = hilfs->next_x;
         while (divwert > 0)
         {
            divwert--;
            if (hilfs->next_x == NULL)
            {
               hilfs->next_x = (aufbauhilfe *)malloc(sizeof(aufbauhilfe));
               with = hilfs->next_x;
               for (m = 0; m < MAXSTATE_x; m++)
                  with->elementp[m] = NULL;
               with->next_x = NULL;
            }
            hilfs = hilfs->next_x;
         }
      }
      alphawt = inwort.str[p];
      hilfs->elementp[modwert - 1] = (element_x_x *)
                                     malloc(sizeof(element_x_x));
      with1 = hilfs->elementp[modwert - 1];
      with1->zustand = *newstate;
      with1->bmenge = NULL;
      with1->output = NULL;
      with1->failure_x = NULL;
      with1->fail2 = NULL;
      P_expset(with1->chset, dummy);
      stop = false;
      insert_in_avl_x(&state->bmenge, alphawt,
                      hilfs->elementp[modwert - 1], &stop);
      P_addset(state->chset, alphawt);
      state = hilfs->elementp[modwert - 1];
   }

   /* Output aktualisieren                                                      */

   state->output = inregel;
   state->output->nach = NULL;
}

make_g_x(graph, hilf, wmenge, neuzustand, LINK)
   element_x_x *graph;
   aufbauhilfe *hilf;
   regelmenge *wmenge;
   posint_x *neuzustand;
   struct LOC_aufbau *LINK;
{  /* OF MAKE_G */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                            Level 2        */
   /*        Name:        MAKE_G                                                */
   /*        Dekl. in:    AUFBAU                                                */
   /*        Wirkung:     Baut den Graphen auf ohne failure-Funktion            */
   /*        Parameter:   GRAPH        Zeiger auf den Graphen                   */
   /*                     HILF         Zeiger auf Hilfsstruktur                 */
   /*                     WMENGE       Zeiger auf die Regelmenge                */
   /*        Aufruf in:   AUFBAU                                                */
   /*        Benutzt:     ENTER                                                 */
   /*                                                                           */
   /*****************************************************************************/
   struct LOC_make_g_x V;

   V.LINK = LINK;
   /* OF MAKE_G */
   *neuzustand = 0;
   while (wmenge != NULL)
   {
      enter_abl(graph, hilf, wmenge, neuzustand, &V);
      wmenge = wmenge->next_x;
   }
}

einfuege_in_s_x(s, zustand)
   schlange_x *s;
   posint_x zustand;
{  /* OF EINFUEGE_IN_S */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                              Level 3      */
   /*    Name:      EINFUEGE_IN_S                                               */
   /*    Dekl. in:  MAKE_F                                                      */
   /*    Parameter: S                  Schlange                                 */
   /*               ZUSTAND            Zustand                                  */
   /*    Wirkung:   Fuegt ZUSTAND in die Schlange S ein                         */
   /*    Aufruf in: MAKE_F                                                      */
   /*                                                                           */
   /*****************************************************************************/
   element_x_x_x *inelement;
       /* Hilfsvariable zum Einfuegen           */
   element_x_x_x *with;

   /* OF EINFUEGE_IN_S */
   inelement = (element_x_x_x *)malloc(sizeof(element_x_x_x));
   with = inelement;
   with->inhalt = zustand;
   with->vorgaenger = NULL;
   with->nachfolger = NULL;
   if (s->anfang == NULL)
   {
      s->anfang = inelement;
      s->ende = inelement;
   }
   else
   {
      inelement->vorgaenger = s->ende;
      s->ende->nachfolger = inelement;
      s->ende = inelement;
   }
}


make_f_x(graph, hilf, LINK)
   element_x_x *graph;
   aufbauhilfe *hilf;
   struct LOC_aufbau *LINK;
{  /* OF MAKE_F */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                            Level 2        */
   /*        Name:        MAKE_F                                                */
   /*        Dekl. in:    AUFBAU                                                */
   /*        Wirkung:     Ergaenzt den Graphen um die failure-Funktion          */
   /*        Parameter:   GRAPH        Zeiger auf den Graphen                   */
   /*                     HILF         Zeiger auf Hilfsstruktur                 */
   /*        Aufruf in:   AUFBAU                                                */
   /*        Benutzt:     EINFUEGE_IN_S                                         */
   /*                                                                           */
   /*****************************************************************************/
   schlange_x s;   /* Schlange fuer BFS                     */
   element_x_x_x *killelement;
       /* Hilfsvariable zum Ausfuegen           */
   element_x_x *state;   /* Hilfsvariable fuer Zustaende          */
   posint_x i;   /* Laufvariable fuer Alphabet            */
   element_x_x *t;   /* Hilfsvariable fuer Zustaende          */
   posint_x r;   /* Hilfsvariable fuer Zustaende          */
   regelmenge *helpo;   /* Hilfsvariablen zur                    */
   element_x_x *helpf;   /* Aktualisierung                        */
   regelmenge *help;   /* der                                   */
   element_x_x *ghilf;   /* output-Funktion                       */

   /* OF MAKE_F */

   /* Schlange loeschen                                                         */

   s.anfang = NULL;
   s.ende = NULL;

   /* Einfuegen der Knoten der Tiefe 1 in die Schlange und F(T) = 0 fuer        */
   /* alle diese Knoten setzen                                                  */

   for (i = FIRSTCH_x; i <= LASTCH_x_x; i++)
   {
      t = g_x(0, i, hilf, false, LINK);
      if (t != NULL)
      {
         einfuege_in_s_x(&s, t->zustand);
         t->failure_x = graph;
         t->fail2 = graph;
      }
   }

   /* BFS fuer alle Knoten in S durchfuehren zur Berechnung der failure-        */
   /* Funktion der restlichen Zustaende                                         */

   while (s.anfang != NULL)
   {

      /* Erstes Element aus der Schlange entfernen                                 */

      r = s.anfang->inhalt;
      killelement = s.anfang;
      s.anfang = s.anfang->nachfolger;
      if (s.anfang != NULL)
         s.anfang->vorgaenger = NULL;
      killelement->nachfolger = NULL;
      free((char*)killelement);
      /* Alle Nachfolger von R in die Schlange S einfuegen und F fuer sie   */
      /* berechnen, output(T) mit output(f(T)) verbinden                    */

      for (i = FIRSTCH_x; i <= LASTCH_x_x; i++)
      {
         t = g_x(r, i, hilf, true, LINK);
         if (t != NULL)
         {
            einfuege_in_s_x(&s, t->zustand);
            state = f_x(r, hilf, LINK);
            while (g_x(state->zustand, i, hilf, true, LINK) == NULL)
               state = f_x(state->zustand, hilf, LINK);
            t->failure_x = g_x(state->zustand, i, hilf, true, LINK);
            if (t->failure_x->zustand != 0)
               t->fail2 = f_x(t->failure_x->zustand, hilf, LINK);
            else
               t->fail2 = t->failure_x;

            /* output-Funktion aktualisieren                                */

            if (t != f_x(t->zustand, hilf, LINK))
            {
               help = out_put_x(t->zustand, hilf, LINK);
               helpf = f_x(t->zustand, hilf, LINK);
               helpo = out_put_x(helpf->zustand, hilf, LINK);
               if (help == NULL)
                  t->output = helpo;
               else
                  t->output->nach = helpo;
            }
         }
      }
   }
}

killhilf(help, maximum, LINK)
   aufbauhilfe **help;
   posint_x maximum;
   struct LOC_aufbau *LINK;
{  /* OF KILLHILF */

   /***************************************************************************/
   /*                                                                         */
   /*                                                          Level 2        */
   /*        Name:        KILLHILF                                            */
   /*        Dekl. in:    AUFBAU                                              */
   /*        Wirkung:     Loescht die Hilfsstruktur                           */
   /*        Parameter:   HELP         Zeiger auf die Hilfsstruktur           */
   /*                     MAXIMUM      Anzahl der Zustaende im Graph          */
   /*        Aufruf in:   AUFBAU                                              */
   /*                                                                         */
   /***************************************************************************/
   aufbauhilfe *hilf;   /* Variablen zum Loeschen der          */
   char i;              /* Hilfsstruktur                       */

   /* OF KILLHILF */
   while (*help != NULL)
   {
      for (i = 0; i < MAXSTATE_x; i++)
         (*help)->elementp[i] = NULL;
      hilf = *help;
      *help = (*help)->next_x;
      free((char*)hilf);
   }
}

aufbau(graph_, hilf, wortmenge, LINK)
   element_x_x *graph_;
   aufbauhilfe *hilf;
   regelmenge *wortmenge;
   struct LOC_ableiten_6 *LINK;
{  /* OF AUFBAU */

   /***************************************************************************/
   /*                                                                         */
   /*                                                          Level 1        */
   /*      Name:        AUFBAU                                                */
   /*      Wirkung:     Baut den Graphen auf, der fuer das Matchen benoetigt  */
   /*                   wird                                                  */
   /*      Parameter:   GRAPH        Zeiger auf den Graphen                   */
   /*                   HILF         Zeiger auf Hilfsstruktur                 */
   /*                   WORTMENGE    Zeiger auf die Regelmenge                */
   /*      Benutzt:     MAKE_G, MAKE_F, KILLHILF                              */
   /*                                                                         */
   /***************************************************************************/
   struct LOC_aufbau V;
   posint_x k;   /* Hilfsvariable zum Loeschen der Hilfsstruktur  */

   V.LINK = LINK;
   /* OF AUFBAU */
   V.graph = graph_;
   make_g_x(V.graph, hilf, wortmenge, &k, &V);
   make_f_x(V.graph, hilf, &V);
   /*  KILLHILF(HILF,K)*/
}

fmatch(graph, inwort, m, LINK)
   element_x_x *graph;
   wort inwort;
   matched_at **m;
   struct LOC_ableiten_6 *LINK;
{  /* OF MATCH */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                            Level 1        */
   /*        Name:        FMATCH                                                */
   /*        Wirkung:     Realisiert das Matchen                                */
   /*        Parameter:   GRAPH        Zeiger auf den Graphen                   */
   /*                     INWORT       Zu untersuchende Wort                    */
   /*                     M            Liste zur Ausgabe der Matches            */
   /*                                                                           */
   /*****************************************************************************/
   posint_x i;   /* Hilfsvariable fuer Matchzyklus        */
   element_x_x *state;   /* Momentaner Zustand der PMM            */
   matched_at *hilfm1;   /* Hilfsvariablen zum Aufbau der         */
   matched_at *hilfm2;   /* Matchedliste M                        */
   alphabet alphawt;   /* Hilfsvariable vom Typ Alphabet        */
   posint_x inleng;
   matched_at *with;

   /* OF FMATCH */

   /* Initialisierung                                                           */

   *m = NULL;
   state = graph;
   i = 1;
   inleng = inwort.length;

   /* Matchzyklus                                                               */

   while (i <= inleng && *m == NULL)
   {
      alphawt = inwort.str[i - 1];
      if (state->zustand == 0)
      {
         if (P_inset(alphawt, state->chset))
            state = search_in_avl(state->bmenge, alphawt, LINK);
      }
      else
      {
         while (state->zustand != 0 && !P_inset(alphawt, state->chset))
         {
            if (P_inset(alphawt, state->failure_x->chset))
               state = state->failure_x;
            else
               state = state->fail2;
         }
         if (P_inset(alphawt, state->chset))
            state = search_in_avl(state->bmenge, alphawt, LINK);
         else
            state = graph;
      }
      LINK->knotenfeld[i - 1] = state;
      if (state->output != NULL)
      {
         hilfm1 = NULL;
         hilfm1 = (matched_at *)malloc(sizeof(matched_at));
         with = hilfm1;
         with->endpos = i;
         with->outpat = state->output;
         with->next_x = NULL;
         *m = hilfm1;
      }
      i++;
   }
}

linksfmatch(stelle, inwort, m, LINK)
   int stelle;
   wort inwort;
   matched_at **m;
   struct LOC_ableiten_6 *LINK;
{  /* OF MATCH */

   /*****************************************************************************/
   /*                                                                           */
   /*                                                            Level 1        */
   /*        Name:        LINKSFMATCH                                           */
   /*        Wirkung:     Realisiert das Matchen mit Aufsetzen                  */
   /*        Parameter:   STELLE       Aufsetzpunkt                             */
   /*                     INWORT       Zu untersuchende Wort                    */
   /*                     M            Liste zur Ausgabe der Matches            */
   /*                                                                           */
   /*****************************************************************************/
   posint_x i;   /* Hilfsvariable fuer Matchzyklus        */
   element_x_x *state;   /* Momentaner Zustand der PMM            */
   matched_at *hilfm1;   /* Hilfsvariablen zum Aufbau der         */
   matched_at *hilfm2;   /* Matchedliste M                        */
   alphabet alphawt;   /* Hilfsvariable vom Typ Alphabet        */
   posint_x inleng;
   matched_at *with;

   /* OF LINKSFMATCH */

   /* Initialisierung                                                           */

   *m = NULL;
   state = LINK->knotenfeld[stelle - 1];
   i = stelle + 1;
   inleng = inwort.length;

   /* Matchzyklus, der nur das erste Match ausgibt.                             */

   while (i <= inleng && *m == NULL)
   {
      alphawt = inwort.str[i - 1];
      if (state->zustand == 0)
      {
         if (P_inset(alphawt, state->chset))
            state = search_in_avl(state->bmenge, alphawt, LINK);
      }
      else
      {
         while (state->zustand != 0 && !P_inset(alphawt, state->chset))
         {
            if (P_inset(alphawt, state->failure_x->chset))
               state = state->failure_x;
            else
               state = state->fail2;
         }
         if (P_inset(alphawt, state->chset))
            state = search_in_avl(state->bmenge, alphawt, LINK);
         else
            state = LINK->graph;
      }
      LINK->knotenfeld[i - 1] = state;
      if (state->output != NULL)
      {
         hilfm1 = NULL;
         hilfm1 = (matched_at *)malloc(sizeof(matched_at));
         with = hilfm1;
         with->endpos = i;
         with->outpat = state->output;
         with->next_x = NULL;
         *m = hilfm1;
      }
      i++;
   }
}




ableiten_6(regeln, eingabe, normalform, aenderung, LINK)
   regelmenge *regeln;
   wort eingabe;
   wort *normalform;
   boolean *aenderung;
   struct LOC_ableiten *LINK;
{
   struct LOC_ableiten_6 V;
   aufbauhilfe *hilf;
       /* Hilfsvariable zum Aufbau des Graphen      */
   matched_at *matchliste;
   integer stelle;
   boolean stop;


















   V.LINK = LINK;
   init_x(&V.graph, &hilf, &V);
   aufbau(V.graph, hilf, regeln, &V);
   fmatch(V.graph, eingabe, &matchliste, &V);
   stop = false;
   *aenderung = false;
   do
   {
      if (matchliste == NULL)
         stop = true;
      else
      {
         *aenderung = true;
         stelle = matchliste->endpos
                  - len(links(matchliste->outpat->r)) + 1;
         eingabe = ersetze(eingabe, rechts(matchliste->outpat->r),
                           stelle, len(links(matchliste->outpat->r)),
                           LINK);
         stelle--;
         if (stelle <= 1)
            fmatch(V.graph, eingabe, &matchliste, &V);
         else
            linksfmatch(stelle, eingabe, &matchliste, &V);
      }
   } while (!stop);
   *normalform = eingabe;
}

#undef MAXSTATE_x
#undef FIRSTCH_x
#undef LASTCH_x_x


/************************************************************************/

/*******************  Ableitungsprozedur  *******************************/
ableiten(regeln_, eingabe, normalform, methode_, aenderung)
   regelmenge *regeln_;
   wort eingabe;
   wort *normalform;
   int methode_;
   boolean *aenderung;
{

   /*------------------------------------------------------*/
   struct LOC_ableiten V;


   V.regeln = regeln_;
   V.methode = methode_;
   switch (V.methode)
   {

    /*    1,2,3: ableiten_1(regeln,eingabe,normalform,aenderung);*/
    case 1:
    case 2:
    case 3:   /*implementiert von M.Buchheit 23.6.89*/
      ableiten_1mb(V.regeln, eingabe, normalform, aenderung, &V);
      break;

    case 4:
      ableiten_4(eingabe, normalform, aenderung, &V);
      break;

    case 6:
      ableiten_6(V.regeln, eingabe, normalform, aenderung, &V);
      break;

    case 7:
      ableiten_7(V.regeln, eingabe, normalform, aenderung, &V);
      break;
   }
}


regelmenge *ap(x, y)
   regelmenge *x;
   regelmenge *y;
{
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


/************************************************************************/

/***********  Einfuegen von  Regeln in die Regelmenge  ******************/
einfuegen(regeln, menge, methode)
   regelmenge *regeln;
   regelmenge **menge;
   int methode;
{
   /*--------- Konkatenation zweier Regelmengen ----------*/
   /*-----------------------------------------------------*/

   switch (methode)
   {

    case 1:
      *menge = ap(regeln, *menge);
      break;

    case 2:
    case 3:
      while (regeln != NULL)
      {
         einfuegen_sortiert(regeln->r, menge, methode);
         regeln = regeln->next_x;
      }
      break;

    case 4:
      update_g(regeln);
      make_f();
      break;

    case 5:
    case 6:
    case 7:
      /* blank case */
      break;
   }
}


/***********************************************************************/








/* End. */
