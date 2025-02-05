/* Output from p2c, the Pascal-to-C translator */
/* From input file "prakt.pas" */


#include "p2c.h"
#include "p2clib.inc"


/*********************************************************
  *  const -  und  typ - deklarationen fuer alle module  *
  *********************************************************/

#define MAX_WORT_LAENGE  200
#define MAX_FELD_LAENGE  10500
#define MAX_REPS        5000
#define WORTMAX         100

#define T1              "** fehler !! **"
#define T2              "* eingabe ignoriert *"
#define T3              "* unbekanntes kommando *"


typedef struct class_element {
   int wert;
   struct class_element *vor;
   struct class_element *nach;
} class_element;

typedef struct int_element {
   int wert;
   struct int_element *next_x;
} int_element;

typedef struct queue_element {
   int j;
   int s;
   struct queue_element *next_x;
} queue_element;

typedef struct faktor {
   int l;
   int p;
   int cut;
   struct faktor *next_x;
   boolean trivial;
   union {
      char letter;
      struct faktor *faktorwort;
   } UU;
} faktor;


typedef struct maxform {
   faktor *w;
   struct maxform *n;
} maxform;

typedef struct p_elem {
   int zahl;
   struct p_elem *nextpos;
   struct p_elem *nextletter;
   char letter;
} p_elem;

typedef struct t_elem {
   int anzahl;
   p_elem *zeiger;
} t_elem;

typedef struct tw_liste_elem {
   int p_x;
   struct tw_liste_elem *n;
} tw_liste_elem;

typedef struct rep_element {
   int i;
   int p_x;
   int ex;
   struct rep_element *next_x;
} rep_element;

typedef struct feldtyp {
   int i;
   int p_x;
   int ex;
   boolean b;
} feldtyp;

typedef feldtyp liste[MAX_FELD_LAENGE];

typedef char namentyp[8];

typedef struct gesp_wort {
   int len;
   faktor *orig;
   faktor *lnf;
   faktor *rnf;
   maxform *maxlist;
   namentyp name;
} gesp_wort;

typedef gesp_wort wortspeicher[WORTMAX];



/*****************************************************************************/
/* quicksort-prozedur zum sortieren des feldes, das die repetitions enthaelt.*/
/*****************************************************************************/



/* Local variables for quicksort: */
struct LOC_quicksort {
   feldtyp *a;
} ;

sort_prakt(l, r, LINK)
   int l;
   int r;
   struct LOC_quicksort *LINK;
{
   int i;
   int j;
   feldtyp x;
   feldtyp y;

   i = l;
   j = r;
   x = LINK->a[(l + r) / 2 - 1];
   do
   {
      while (LINK->a[i - 1].i < x.i
             || (LINK->a[i - 1].i == x.i
                 && LINK->a[i - 1].p_x * LINK->a[i - 1].ex > x.p_x * x.ex))
         i++;
      while (x.i < LINK->a[j - 1].i
             || (x.i == LINK->a[j - 1].i
                 && x.p_x * x.ex > LINK->a[j - 1].p_x * LINK->a[j - 1].ex))
         j--;
      if (i <= j)
      {
         y = LINK->a[i - 1];
         LINK->a[i - 1] = LINK->a[j - 1];
         LINK->a[j - 1] = y;
         i++;
         j--;
      }
   } while (i <= j);
   if (l < j)
      sort_prakt(l, j, LINK);
   if (i < r)
      sort_prakt(i, r, LINK);
}


quicksort_prakt(a_, lo, hi)
   liste a_;
   int lo;
   int hi;
{   /*quicksort*/
   struct LOC_quicksort V;

   V.a = a_;
   sort_prakt(lo, hi, &V);
}




/****************************************************************
  * dieses modul enthaelt die prozeduren und variablen, die zur *
  * verwaltung der pointerstrukturen (generieren & freigeben)   *
  * vom programm benoetigt werden.                              *
  ****************************************************************/


faktor *freiliste1 = NULL;
maxform *freimaxliste = NULL;
p_elem *p_freiliste = NULL;
tw_liste_elem *t_freiliste = NULL;
int_element *i_freiliste = NULL;
queue_element *qp_freiliste = NULL;
rep_element *rp_freiliste = NULL;
class_element *cp_freiliste = NULL;


frei1(r_ptr)
   faktor *r_ptr;
{
   r_ptr->next_x = freiliste1;
   freiliste1 = r_ptr;
}


neu1(r_ptr)
   faktor **r_ptr;
{
   if (freiliste1 == NULL)
      *r_ptr = (faktor *)malloc(sizeof(faktor));
   else
   {
      *r_ptr = freiliste1;
      freiliste1 = freiliste1->next_x;
   }
}


wortfrei(w)
   faktor *w;
{
   if (w != NULL)
   {
      wortfrei(w->next_x);
      if (!w->trivial)
         wortfrei(w->UU.faktorwort);
      frei1(w);
   }
}


lneu(l)
   maxform **l;
{
   if (freimaxliste == NULL)
      *l = (maxform *)malloc(sizeof(maxform));
   else
   {
      *l = freimaxliste;
      freimaxliste = freimaxliste->n;
   }
}


lfrei(l)
   maxform **l;
{
   (*l)->n = freimaxliste;
   freimaxliste = *l;
   *l = NULL;
}


maxlistfrei(l)
   maxform *l;
{
   maxform *hl;

   while (l != NULL)
   {
      wortfrei(l->w);
      hl = l;
      l = l->n;
      lfrei(&hl);
   }
}


pneu(z)
   p_elem **z;
{
   if (p_freiliste == NULL)
      *z = (p_elem *)malloc(sizeof(p_elem));
   else
   {
      *z = p_freiliste;
      p_freiliste = p_freiliste->nextpos;
   }
}


pfrei(z)
   p_elem *z;
{
   z->nextpos = p_freiliste;
   p_freiliste = z;
}


p_listfrei(z)
   p_elem *z;
{
   p_elem *hz;

   while (z != NULL)
   {
      hz = z;
      z = z->nextletter;
      pfrei(hz);
   }
}


tneu(t)
   tw_liste_elem **t;
{
   if (t_freiliste == NULL)
      *t = (tw_liste_elem *)malloc(sizeof(tw_liste_elem));
   else
   {
      *t = t_freiliste;
      t_freiliste = t_freiliste->n;
   }
}


tfrei(t)
   tw_liste_elem *t;
{
   t->n = t_freiliste;
   t_freiliste = t;
}


ifrei(ip)
   int_element **ip;
{
   (*ip)->next_x = i_freiliste;
   i_freiliste = *ip;
   *ip = NULL;
}


ineu(ip)
   int_element **ip;
{
   if (i_freiliste == NULL)
      *ip = (int_element *)malloc(sizeof(int_element));
   else
   {
      *ip = i_freiliste;
      i_freiliste = i_freiliste->next_x;
   }
}


cpneu(cp)
   class_element **cp;
{
   if (cp_freiliste == NULL)
      *cp = (class_element *)malloc(sizeof(class_element));
   else
   {
      *cp = cp_freiliste;
      cp_freiliste = cp_freiliste->nach;
   }
}


cpfrei(cp)
   class_element **cp;
{
   (*cp)->nach = cp_freiliste;
   cp_freiliste = *cp;
   *cp = NULL;
}


rpneu(rp)
   rep_element **rp;
{
   if (rp_freiliste == NULL)
      *rp = (rep_element *)malloc(sizeof(rep_element));
   else
   {
      *rp = rp_freiliste;
      rp_freiliste = rp_freiliste->next_x;
   }
}


rpfrei(rp)
   rep_element **rp;
{
   (*rp)->next_x = rp_freiliste;
   rp_freiliste = *rp;
   *rp = NULL;
}


qpneu(qp)
   queue_element **qp;
{
   if (qp_freiliste == NULL)
      *qp = (queue_element *)malloc(sizeof(queue_element));
   else
   {
      *qp = qp_freiliste;
      qp_freiliste = qp_freiliste->next_x;
   }
}


qpfrei(qp)
   queue_element **qp;
{
   (*qp)->next_x = qp_freiliste;
   qp_freiliste = *qp;
   *qp = NULL;
}


/* Local variables for parse: */
struct LOC_parse {
   int *fehlerzahl;
   char source[257];
   int laenge;
   int i;
   long zahlen[9];
   long buchstaben[9];
} ;

/* Local variables for lieswort: */
struct LOC_lieswort {
   struct LOC_parse *LINK;
} ;

char peak(i, LINK)
   int i;
   struct LOC_lieswort *LINK;
{
   boolean sourceend;

   sourceend = false;
   do
   {
      if (i == LINK->LINK->laenge)
         sourceend = true;
      else
         i++;
   } while (!(sourceend || LINK->LINK->source[i - 1] != ' '));
   if (sourceend)
      return ('#');
   else
      return (LINK->LINK->source[i - 1]);
}

char get(LINK)
   struct LOC_lieswort *LINK;
{
   boolean sourceend;

   sourceend = false;
   do
   {
      if (LINK->LINK->i == LINK->LINK->laenge)
         sourceend = true;
      else
         LINK->LINK->i++;
   } while (!(sourceend
              || LINK->LINK->source[LINK->LINK->i - 1] != ' '));
   if (sourceend)
      return ('#');
   else
      return (LINK->LINK->source[LINK->LINK->i - 1]);
}

int lieszahl(LINK)
   struct LOC_lieswort *LINK;
{
   int zahl;

   zahl = get(LINK) - 48;
   while (P_inset(peak(LINK->LINK->i, LINK), LINK->LINK->zahlen))
      zahl = zahl * 10 + get(LINK) - 48;
   return (zahl);
}

error(nr, index, LINK)
   int nr;
   int index;
   struct LOC_lieswort *LINK;
{
   int j;
   int forlim;

   forlim = index;
   for (j = 0; j < forlim; j++)
      printf("%c", LINK->LINK->source[j]);
   printf("<-- fehler\n");
   (*LINK->LINK->fehlerzahl)++;
   switch (nr)
   {

    case 1:
      printf("nach \")\" wird \"*\" erwartet\n");
      break;

    case 2:
      printf("nach \"*\" wird eine zahl erwartet\n");
      break;

    case 3:
      printf("buchstabe erwartet\n");
      break;

    case 4:
      printf("\")\" fehlt\n");
      break;
   }
}

faktor *lieswort(t, len, LINK)
   int t;
   int *len;
   struct LOC_parse *LINK;
{
   struct LOC_lieswort V;
   faktor *result;
   faktor *w1;
   faktor *w2;
   char z;
   boolean stop;

   V.LINK = LINK;
   neu1(&w1);
   w2 = w1;
   w1->trivial = true;
   *len = 0;
   stop = false;
   do
   {
      z = get(&V);
      if (z == '(')
      {
         w2->trivial = false;
         w2->UU.faktorwort = lieswort(t + 1, &w2->l, LINK);
         z = get(&V);
         if (z == '*')
         {
            z = peak(LINK->i, &V);
            if (P_inset(z, LINK->zahlen))
            {
               w2->p = lieszahl(&V);
               *len += w2->p * w2->l;
               w2->cut = *len;
            }
            else
               error(2, LINK->i, &V);
         }
         else
            error(1, LINK->i, &V);
      }
      else if (P_inset(z, LINK->buchstaben)
               || P_inset(z, LINK->zahlen))
      {
         w2->trivial = true;
         w2->UU.letter = z;
         w2->l = 1;
         z = peak(LINK->i, &V);
         if (z == '*')
         {
            z = get(&V);
            if (P_inset(peak(LINK->i, &V), LINK->zahlen))
            {
               w2->p = lieszahl(&V);
               *len += w2->p;
               w2->cut = *len;
            }
            else
               error(2, LINK->i, &V);
         }
         else
         {
            w2->p = 1;
            (*len)++;
            w2->cut = *len;
         }
      }
      else if (z != ')' || t == 0)
         error(3, LINK->i, &V);
      else
      {
         stop = true;
         if (*len == 0)
            error(3, LINK->i, &V);
      }
      z = peak(LINK->i, &V);
      stop = (stop || z == '#');
      if (!stop && (z == '(' || P_inset(z, LINK->buchstaben)
                    || P_inset(z, LINK->zahlen)))
      {   /*mb*/
         neu1(&w2->next_x);
         w2 = w2->next_x;
      }
      /*mb*/
   } while (!stop);
   w2->next_x = NULL;
   result = w1;
   if (z == '#' && t > 0)
      error(4, *len, &V);
   return (result);

   /*mb*/
   /*mb*/
}




faktor *parse(fehlerzahl_, len, source_)
   int *fehlerzahl_;
   int *len;
   char source_[257];
{
   /************************************************************************************/
   /** die funktion parse liefert fuer eine eingabe (=argument "source") einen zeiger **/
   /** auf die entsprechende interne darstellung, sofern die eingabe syntaktisch      **/
   /** korrekt war.                                                                   **/
   /** desweiteren werden in den call-by-reference - parametern "fehlerzahl" & "len"  **/
   /** die anzahl der syntaktischen fehler sowie die laenge des wortes uebergeben.    **/
   /************************************************************************************/
   struct LOC_parse V;
   faktor *ergw;
   long longdummy=0;

   V.fehlerzahl = fehlerzahl_;
   strcpy(V.source, source_);
   P_addsetr(P_expset(V.zahlen, longdummy), '0', '9');
   P_addsetr(P_expset(V.buchstaben, longdummy), 'a', 'z');
   P_addsetr(V.buchstaben, 'a', 'z');
   *V.fehlerzahl = 0;
   V.i = 0;
   V.laenge = strlen(V.source);
   if (V.laenge > 0)
   {
      ergw = lieswort(0, len, &V);
      if (*V.fehlerzahl > 0)
      {
         printf("fehlerhaftes wort wurde nicht uebergeben\n");
         wortfrei(ergw);
         return (NULL);
      }
      else
         return (ergw);
   }
   else
      return (NULL);
}



/************************************************************************
  * dieses modul enthaelt verschiedene kuerzere prozeduren & funktionen *
  * fuer kleinere und einfache dienstleistungen.                        *
  * was die einzelnen prozeduren & funktionen leisten, ist unten bei    *
  * den jeweiligen prozedur-/funktionskoepfen erlaeutert.               *
  ************************************************************************/

/** ausgabe **/
ausgabe(w)
   faktor *w;
{  /** diese prozedur erwartet als einziges  **/
   /*******************************************/
   while (w != NULL)   /** argument einen zeiger vom typ "wort"  **/
   {  /** und gibt das durch diesen zeiger be-  **/
      if (w->trivial)   /** stimmte wort auf den bildschirm in der**/
      {  /** ueblichen schreibweise aus.           **/
         printf("%c", w->UU.letter);
             /*******************************************/
         if (w->p > 1)
            printf("*%d", w->p);
      }
      else
      {
         printf("(");
         ausgabe(w->UU.faktorwort);
         printf(")*%d", w->p);
      }
      w = w->next_x;
   }
}


/** datei_ausgabe **/
datei_ausgabe(f, w)
   FILE *f;
   faktor *w;
{  /** diese prozedur erwartet als argumente **/
   /*******************************************/
   while (w != NULL)   /** eine textvariable, die die datei an-  **/
   {  /** gibt, in die die ausgabe (wie oben)   **/
      if (w->trivial)   /** geschrieben werden soll.              **/
      {  /*******************************************/
         fprintf(f, "%c", w->UU.letter);
         if (w->p > 1)
            fprintf(f, "*%d", w->p);
      }
      else
      {
         fprintf(f, "(");
         datei_ausgabe(f, w->UU.faktorwort);
         fprintf(f, ")*%d", w->p);
      }
      w = w->next_x;
   }
}


/** calc_cuts **/
calc_cuts(w)
   faktor *w;
{  /** den zeiger w vom typ "wort" bestimmte   **/
   /*********************************************/
   int aktcut;   /** diese prozedur berechnet fuer das durch **/

   aktcut = 0;   /** wort die schnitte.                      **/
   while (w != NULL)
   {   /*********************************************/
      aktcut += w->l * w->p;
      w->cut = aktcut;
      if (!w->trivial)
         calc_cuts(w->UU.faktorwort);
      w = w->next_x;
   }
}


/** simplify **/
simplify(w)
   faktor **w;
{  /** ueberfluessige klammerungen der sorte  **/
   /********************************************/
   faktor *hw1;
   faktor *hw2;
   faktor *hhw;   /** diese prozeduren entfernt aus worten   **/

   hw1 = *w;
   hw2 = NULL;   /** (...)*1, z.b. wird ein wort w der form **/
   while (hw1 != NULL)
       /** w = a (abda)*1 bc durch den aufruf von **/
       {  /** simplify(w) zu w=aabdabc               **/
      if (!hw1->trivial)
      {   /********************************************/
         simplify(&hw1->UU.faktorwort);
         if (hw1->p == 1)
         {
            hw1 = hw1->UU.faktorwort;
            while (hw1->next_x != NULL)
               hw1 = hw1->next_x;
            if (hw2 == NULL)
            {
               hw2 = *w;
               *w = (*w)->UU.faktorwort;
               hw1->next_x = hw2->next_x;
               frei1(hw2);
            }
            else
            {
               hw1->next_x = hw2->next_x->next_x;
               hhw = hw2->next_x;
               hw2->next_x = hw2->next_x->UU.faktorwort;
               frei1(hhw);
            }
         }
      }
      hw2 = hw1;
      hw1 = hw1->next_x;
   }
   calc_cuts(*w);
}


/** clear **/
clear(w)
   faktor **w;
{  /** potenz 0 verschwinden.                   **/
   /**********************************************/
   faktor *hw;
   faktor *hhw;   /** diese prozedur laesst faktoren mit der   **/

   hw = *w;
   hhw = NULL;   /** z.b.: w = ab*0c(de)*0ba wird nach aufruf **/
   while (hw != NULL)
       /**       von clear(w) zu w=acba             **/
       {  /**********************************************/
      if (hw->p == 0)
      {
         if (!hw->trivial)
            wortfrei(hw->UU.faktorwort);
         if (hhw == NULL)
         {
            *w = (*w)->next_x;
            frei1(hw);
            hw = *w;
         }
         else
         {
            hhw->next_x = hw->next_x;
            frei1(hw);
            hw = hhw->next_x;
         }
      }
      else
      {
         if (!hw->trivial)
            clear(&hw->UU.faktorwort);
         hhw = hw;
         hw = hw->next_x;
      }
   }
}


/** spiegel **/
faktor *spiegel(w)
   faktor *w;
{  /** den zeiger w vom typ "wort" bestimmtes **/
   /********************************************/
   faktor *w1;
   faktor *w2;   /** diese funktion liefert fuer ein durch  **/

   w2 = NULL;   /** wort dessen spiegelung als funktions-  **/
   while (w != NULL)   /** wert (ebenfalls zeiger vom typ "wort").**/
   {  /** das urspruenglich als argument benutzte**/
      neu1(&w1);   /** wort wird dadurch nicht veraendert !   **/
      *w1 = *w;   /********************************************/
      w1->next_x = w2;
      if (!w1->trivial)
         w1->UU.faktorwort = spiegel(w->UU.faktorwort);
      w2 = w1;
      w = w->next_x;
   }
   calc_cuts(w2);
   return (w2);
}


/** getletter **/
char getletter(i, w)
   int i;
   faktor *w;
{  /** vom typ "wort" bestimmten wortes. **/
   /***************************************/
   /** diese funktion liefert den i-ten  **/
   int mark;   /** buchstaben des durch den zeiger w **/

   mark = 0;   /** das als argument beim aufruf be-  **/
_L11:
   if (w == NULL)
      return ('#');   /** nutzte wort wird dadurch nicht    **/
   else if (w->cut < i)
   {
      mark = w->cut;
      w = w->next_x;
      goto _L11;
   }
   else if (w->trivial)
      return (w->UU.letter);
   else
      return (getletter((i - mark - 1) % w->l + 1, w->UU.faktorwort));

   /** veraendert !                      **/
   /***************************************/
}


/** first1 **/
char first1(w)
   faktor *w;
{  /** diese funktion liefert den ersten **/
   /***************************************/
   if (w->trivial)
      return (w->UU.letter);
          /** buchstaben des durch den zeiger w **/
   else
      return (first1(w->UU.faktorwort));
          /** vom typ "wort" bestimmten wortes. **/
}  /** das als argument beim aufruf be-  **/


char get_help(i, w)
   int i;
   faktor *w;
{  /** ment w i.a. veraendert !            **/
   /** wie getletter, jedoch wird das argu-**/
   while (w->cut < i)   /*****************************************/
      w = w->next_x;
   if (w->trivial)
      return (w->UU.letter);
   else
      return (get_help((i - w->cut + w->l * w->p - 1) % w->l + 1,
                       w->UU.faktorwort));
}


/** nutzte wort wird dadurch nicht    **/
/** veraendert !                      **/
/***************************************/

/** get_quick **/
char get_quick(i, w)
   int i;
   faktor **w;
{
   /*****************************************/
   if (*w == NULL)
      return ('#');
   else if ((*w)->cut < i)
   {
      *w = (*w)->next_x;
      return (get_help(i, *w));
   }
   else
      return (get_help(i, *w));
}


/** copy **/
faktor *copy_x_x(w)
   faktor *w;
{  /** des argumentes w.                   **/
   /*****************************************/
   faktor *hc;
   faktor *merkc;   /** diese funktion liefert eine kopie   **/

   if (w == NULL)
      return (NULL);   /** dieses wird dabei nicht veraendert. **/
   else
   {  /*****************************************/
      neu1(&merkc);
      hc = merkc;
      do
      {
         *hc = *w;
         if (!w->trivial)
            hc->UU.faktorwort = copy_x_x(w->UU.faktorwort);
         w = w->next_x;
         if (w != NULL)
         {
            neu1(&hc->next_x);
            hc = hc->next_x;
         }
         else
            hc->next_x = NULL;
      } while (w != NULL);
      return (merkc);
   }
}


/** conc **/
faktor *conc(w1, w2)
   faktor *w1;
   faktor *w2;
{  /** tenation zweier worte w1,w2      **/
   /**************************************/
   faktor *hw;   /** diese funktion bildet die konka- **/

   w1 = copy_x_x(w1);   /** (argumente vom typ "wort").      **/
   w2 = copy_x_x(w2);   /** beide werden dadurch nicht ver-  **/
   if (w1 == NULL)
      return (w2);   /** aendert.                         **/
   else
   {  /**************************************/
      hw = w1;
      while (hw->next_x != NULL)
         hw = hw->next_x;
      hw->next_x = w2;
      calc_cuts(w1);
      return (w1);
   }
}


/** ab **/
faktor *ab(w)
   faktor *w;
{  /** als argument vom typ "wort"      **/
   /**************************************/
   faktor *hw;
   faktor *mw;   /** diese funktion liefert fuer ein  **/

   if (w == NULL)
      return (NULL);   /** uebergebenes wort w das wort u,  **/
   else
   {  /** wobei u dem wort w ohne den      **/
      if (w->trivial)   /** ersten buchstaben entspricht.    **/
      {  /** w wird dadurch nicht veraendert. **/
         if (w->p > 1)
            w->p--;   /**************************************/
         else
         {
            hw = w;
            w = w->next_x;
            frei1(hw);
         }
         hw = w;
      }
      else
      {
         mw = w;
         if (w->p == 1)
            w = w->next_x;
         else
            w->p--;
         hw = conc(ab(copy_x_x(mw->UU.faktorwort)), w);
         if (mw->p == 1)
         {
            wortfrei(mw->UU.faktorwort);
            frei1(mw);
         }
      }
      calc_cuts(hw);
      return (hw);
   }
}


/** gen_wort **/
faktor *gen_wort(w, a, b, l)
   faktor *w;
   int a;
   int b;
   int l;
{  /** wort w dessen teilwort von der posi- **/
   /******************************************/
   int mc;
   int k;   /** diese funktion liefert fuer ein als  **/
   faktor *hw1;
   faktor *hw2;
   faktor *hw3;   /** argument vom typ "wort" uebergebenes **/

   if (a == 1)
      hw3 = copy_x_x(w);
          /** tion a bis b.                        **/
   else
   {  /** ferner muss die laenge von w mit dem **/
      mc = 0;   /** parameter l uebergeben werden und    **/
      while (w->cut < a)
          /** folgende bedingung gelten: a<=b<=l.  **/
          {  /** w wird dabei nicht veraendert.       **/
         mc = w->cut;   /******************************************/
         w = w->next_x;
      }
      if (!w->trivial)
      {
         k = (w->p * w->l - a + mc + 1) / w->l;
         if (k == 0)
            hw1 = copy_x_x(w->next_x);
         else
         {
            hw1 = copy_x_x(w);
            hw1->p = k;
         }
         if ((a - mc - 1) % w->l > 0)
            hw2 = gen_wort(w->UU.faktorwort, (a - mc - 1) % w->l + 1,
                           w->l, w->l);
         else
            hw2 = NULL;
         hw3 = conc(hw2, hw1);
         wortfrei(hw1);
         wortfrei(hw2);
      }
      else
      {
         hw3 = copy_x_x(w);
         hw3->p += mc - a + 1;
      }
   }
   if (b < l)
   {
      hw1 = spiegel(hw3);
      wortfrei(hw3);
      hw2 = gen_wort(hw1, l - b + 1, l - a + 1, l - a + 1);
      wortfrei(hw1);
      hw3 = spiegel(hw2);
      wortfrei(hw2);
   }
   simplify(&hw3);
   return (hw3);
}


/** length **/
int length_x_x(x)
   faktor *x;
{  /** diese funktion ermittelt die laenge **/
   /*****************************************/
   if (x != NULL)   /** des wortes x (argument vom zeiger-  **/
   {  /** typ "wort").                        **/
      while (x->next_x != NULL)
             /*****************************************/
                x = x->next_x;
      return (x->cut);
   }
   else
      return (0);
}


einfuegen_prakt(pos, c, r1, r2)
   int pos;
   char c;
   t_elem *r1;
   t_elem r2;
{
   p_elem *hz;
   t_elem *with;

   with = r1;
   hz = with->zeiger;
   pneu(&with->zeiger);
   with->zeiger->zahl = pos;
   with->zeiger->letter = c;
   with->zeiger->nextletter = hz;
   with->zeiger->nextpos = NULL;
   if (hz == NULL)
      with->anzahl = 1;
   else
      with->anzahl++;
   if (pos > 1)
      r2.zeiger->nextpos = r1->zeiger;
}


int q(w, l)
   faktor *w;
   int l;
{
   /************************************
    * diese funktion liefert die erste *
    * quadratstelle von w, falls sie   *
    * existiert, 0 sonst.              *
    ************************************/
   /*  var t:array['a'..'z'] of t_elem;*/
   t_elem t['z' + 1 - '0'];
   char pc;
   char ch;
   int zaehler;
   int i;
   int max_i;
   int abstand;
   int min_q;
   p_elem *mz1;
   p_elem *mz2;
   p_elem *z1;
   p_elem *z2;

   for (ch = '0'; ch <= 'z'; ch++)
      t[ch - '0'].zeiger = NULL;
   i = 1;
   max_i = 0;
   min_q = l;
   ch = '0';
   while (i <= l && min_q > 1)
   {
      if (i > max_i)
      {
         pc = ch;
         ch = get_quick(i, &w);
         einfuegen_prakt(i, ch, &t[ch - '0'], t[pc - '0']);
         z1 = t[ch - '0'].zeiger;
         max_i = i;
      }
      else
         ch = z1->letter;
      if (t[ch - '0'].anzahl == 1)
         z2 = NULL;
      else if (z2 == NULL)
      {
         zaehler = 1;
         mz1 = z1;
         mz2 = z1->nextletter;
         z2 = mz2;
         abstand = z1->zahl - z2->zahl;
      }
      else if (z1->letter == z2->letter)
         zaehler++;
      else
      {
         mz2 = mz2->nextletter;
         z1 = mz1;
         z2 = mz2;
         i = z1->zahl;
         if (z2 != NULL)
         {
            abstand = z1->zahl - z2->zahl;
            zaehler = 1;
         }
      }
      if (z2 != NULL)
      {
         if (abstand == zaehler)
         {
            if (mz2->zahl < min_q)
               min_q = mz2->zahl;
            mz2 = mz2->nextletter;
            z1 = mz1;
            z2 = mz2;
            i = z1->zahl;
            if (z2 != NULL)
            {
               abstand = z1->zahl - z2->zahl;
               z2 = z2->nextpos;
               zaehler = 1;
            }
         }
         else
            z2 = z2->nextpos;
      }
      i++;
      z1 = z1->nextpos;
   }
   for (ch = '0'; ch <= 'z'; ch++)
      p_listfrei(t[ch - '0'].zeiger);
   return (min_q % l);
}


#define MAX_LAENGE      (MAX_WORT_LAENGE * 2 + 1)


/* Local variables for rep: */
struct LOC_rep {

   class_element *leel[MAX_LAENGE];
   class_element *eclass[MAX_LAENGE];
   int eclass_anz[MAX_LAENGE];

   class_element *ldel[MAX_LAENGE + 1];
   class_element *dclass[MAX_LAENGE + 1];
       /* dclass(oo) = dclass(0) */

   class_element *cp;

   int_element *subclass[MAX_LAENGE];   /* subklassen */
   int_element *lscp[MAX_LAENGE];
       /* pointer auf das letzte element einer subklasse */
} ;

/********************************************/
/* einfuegen eines indices in eine e-klasse */
/********************************************/

add_to_eclass(wert, klasse, LINK)
   int wert;
   int klasse;
   struct LOC_rep *LINK;
{
   cpneu(&LINK->cp);
   LINK->cp->wert = wert;
   LINK->cp->nach = NULL;
   if (LINK->eclass[klasse - 1] == NULL)
   {
      LINK->eclass[klasse - 1] = LINK->cp;
      LINK->cp->vor = NULL;
      LINK->leel[klasse - 1] = LINK->cp;
   }
   else
   {
      LINK->cp->vor = LINK->leel[klasse - 1];
      LINK->leel[klasse - 1]->nach = LINK->cp;
      LINK->leel[klasse - 1] = LINK->cp;
   }
   LINK->eclass_anz[klasse - 1]++;
}



/*********************************************/
/* loeschen eines indices aus einer e-klasse */
/*********************************************/

delete_in_eclass(wert, klasse, LINK)
   int wert;
   int klasse;
   struct LOC_rep *LINK;
{
   class_element *hilf1;
   class_element *hilf2;
   boolean weiter;

   hilf1 = LINK->eclass[klasse - 1];
   if (hilf1 != NULL)
      weiter = true;
   else
      weiter = false;
   while (weiter)
   {
      if (hilf1->wert != wert)
         hilf1 = hilf1->nach;
      weiter = (hilf1 != NULL);
      if (weiter)
         weiter = (hilf1->wert != wert);
   }
   if (hilf1 != NULL)
   {

      if (hilf1->nach != NULL && hilf1->vor != NULL)
      {
         hilf2 = hilf1->vor;
         hilf2->nach = hilf1->nach;
         hilf1->nach->vor = hilf2;
         cpfrei(&hilf1);
      }
      else if (hilf1->nach == NULL && hilf1->vor != NULL)
      {
         hilf2 = hilf1->vor;
         LINK->leel[klasse - 1] = hilf2;
         hilf2->nach = NULL;
         cpfrei(&hilf1);
      }
      else if (hilf1->nach != NULL && hilf1->vor == NULL)
      {
         LINK->eclass[klasse - 1] = hilf1->nach;
         LINK->eclass[klasse - 1]->vor = NULL;
         cpfrei(&hilf1);
      }
      else if (hilf1->nach == NULL && hilf1->vor == NULL)
      {
         LINK->eclass[klasse - 1] = NULL;
         LINK->leel[klasse - 1] = NULL;
         cpfrei(&hilf1);
      }
      if (LINK->eclass[klasse - 1] != NULL)
         LINK->eclass_anz[klasse - 1]--;
      else
         LINK->eclass_anz[klasse - 1] = 0;

   }
}



/********************************************/
/* einfuegen eines indices in eine d-klasse */
/********************************************/

add_to_dclass(wert, klasse, LINK)
   int wert;
   int klasse;
   struct LOC_rep *LINK;
{
   cpneu(&LINK->cp);
   LINK->cp->wert = wert;
   LINK->cp->nach = NULL;
   if (LINK->dclass[klasse] == NULL)
   {
      LINK->dclass[klasse] = LINK->cp;
      LINK->cp->vor = NULL;
      LINK->ldel[klasse] = LINK->cp;
   }
   else
   {
      LINK->cp->vor = LINK->ldel[klasse];
      LINK->ldel[klasse]->nach = LINK->cp;
      LINK->ldel[klasse] = LINK->cp;
   }
}

/*********************************************/
/* loeschen eines indices aus einer d-klasse */
/*********************************************/

delete_in_dclass(wert, klasse, LINK)
   int wert;
   int klasse;
   struct LOC_rep *LINK;
{
   class_element *hilf1;
   class_element *hilf2;
   boolean weiter;

   hilf1 = LINK->dclass[klasse];
   if (hilf1 != NULL)
      weiter = true;
   else
      weiter = false;
   while (weiter)
   {
      if (hilf1->wert != wert)
         hilf1 = hilf1->nach;
      weiter = (hilf1 != NULL);
      if (weiter)
         weiter = (hilf1->wert != wert);
   }
   if (hilf1 != NULL)
   {
      if (hilf1->nach != NULL && hilf1->vor != NULL)
      {
         hilf2 = hilf1->vor;
         hilf2->nach = hilf1->nach;
         hilf1->nach->vor = hilf2;
         cpfrei(&hilf1);
      }
      else if (hilf1->nach == NULL && hilf1->vor != NULL)
      {
         hilf2 = hilf1->vor;
         LINK->ldel[klasse] = hilf2;
         hilf2->nach = NULL;
         cpfrei(&hilf1);
      }
      else if (hilf1->nach != NULL && hilf1->vor == NULL)
      {
         LINK->dclass[klasse] = hilf1->nach;
         LINK->dclass[klasse]->vor = NULL;
         cpfrei(&hilf1);
      }
      else if (hilf1->nach == NULL && hilf1->vor == NULL)
      {
         LINK->dclass[klasse] = NULL;
         LINK->ldel[klasse] = NULL;
         cpfrei(&hilf1);
      }
   }
}


/**********************************************/
/* einfuegen eines indices in eine sub-klasse */
/**********************************************/

add_to_subclass(wert, klasse, LINK)
   int wert;
   int klasse;
   struct LOC_rep *LINK;
{
   int_element *ip;

   ineu(&ip);
   ip->wert = wert;
   ip->next_x = NULL;
   if (LINK->subclass[klasse - 1] == NULL)
   {
      LINK->subclass[klasse - 1] = ip;
      LINK->lscp[klasse - 1] = ip;
   }
   else
   {
      LINK->lscp[klasse - 1]->next_x = ip;
      LINK->lscp[klasse - 1] = ip;
   }
}



/*************************************************************************************************/
/* berechnung der repetitions nach max crochemore "an optimal algorithm for computing the re -   */
/* petitions in a word".                                                                         */
/* uebergeben wird ein zeiger auf das wort und dessen laenge.                                    */
/* zurueckgeliefert wird ein zeiger auf eine liste der repetitions, wobei i den index angibt, an */
/* dem die repetition beginnt, p die anzahl der buchstaben, die wiederholt vorkommen und ex gibt */
/* an, wie oft die buchstaben wiederholt werden.                                                 */
/*************************************************************************************************/

rep_element *rep(x, n)
   faktor *x;
   int n;
{
   struct LOC_rep V;
   rep_element *result;

   int newindex[MAX_LAENGE];   /* indices der klassen */
   int sp;   /* stackpointer */

   int d[MAX_LAENGE / 2];
   int e[MAX_LAENGE / 2];
       /* felder die angeben in welcher e/d-klasse sich die einzelnen */
   /* buchstaben(-stuecke) befinden.                              */

   int_element *small;
   int_element *split;
   int_element *lsp;

   int k;
   int k1;
   int p_x;
   int i;
   int i1;
   int ex;
   int j;
   int s;
   int ni;
   char ch;

   queue_element *queue;
   queue_element *qp;
   queue_element *lqp;

   int lastsmall[MAX_LAENGE];

   int_element *ip;
   int_element *ip1;
   int_element *ip2;
   int_element *lip;
   int test['z' + 1 - 'a'];

   rep_element *rp;
   rep_element *r;
   rep_element *lrp;
   int forlim;

   /* ------------------------------------  beginn von rep -------------------------- */

   /* initialisierung */
   sp = 0;
   r = NULL;
   for (k = n * 2; k >= 1; k--)
   {
      sp++;
      newindex[sp - 1] = k;
      V.eclass[k - 1] = NULL;
      V.eclass_anz[k - 1] = 0;
      V.dclass[k] = NULL;
   }
   *V.dclass = NULL;

   /* 1 */
   /* berechne fuer alle buchstaben e und d, speichere in small alle indices der e-klassen */
   small = NULL;
   for (ch = 'a'; ch <= 'z'; ch++)
      test[ch - 'a'] = 0;
   forlim = n;
   for (i = 1; i <= forlim; i++)
   {
      ch = getletter(i, x);
      if (test[ch - 'a'] != 0)
         k = e[test[ch - 'a'] - 1];
      else
      {
         test[ch - 'a'] = i;
         k = newindex[sp - 1];
         ineu(&ip);
         ip->wert = k;
         ip->next_x = NULL;
         if (small == NULL)
         {
            small = ip;
            lip = ip;
         }
         else
         {
            lip->next_x = ip;
            lip = ip;
         }
         sp--;
      }
      e[i - 1] = k;
      add_to_eclass(i, k, &V);
   }
   forlim = n;
   for (i = 1; i <= forlim; i++)
   {
      k = e[i - 1];
      V.cp = V.eclass[k - 1];
      while (V.cp != NULL && V.cp->wert != i)
         V.cp = V.cp->nach;
      if (V.cp != NULL && V.cp->nach != NULL)
         d[i - 1] = V.cp->nach->wert - i;
      else
         d[i - 1] = 0;
      /* anhaengen an dclass */
      add_to_dclass(i, d[i - 1], &V);
   }
   p_x = 1;
   rp = NULL;
   queue = NULL;
   split = NULL;

   /* 2 */
   /* existieren noch small-klassen ? */
   while (small != NULL)
   {

      /* 3 */
      /* haenge an liste der repetitions alle repetitions der laenge p an */
      while (V.dclass[p_x] != NULL)
      {
         i = V.dclass[p_x]->wert;
         do
         {
            i += p_x;
         } while (d[i - 1] == p_x);
         ex = 1;
         do
         {
            i -= p_x;
            ex++;

            /* 3.1 */
            rpneu(&rp);
            rp->next_x = NULL;
            rp->p_x = p_x;
            rp->ex = ex;
            rp->i = i;
            if (r == NULL)
            {
               r = rp;
               lrp = rp;
            }
            else
            {
               lrp->next_x = rp;
               lrp = rp;
            }
            delete_in_dclass(i, p_x, &V);
            /* 3.2 */
         } while (i - p_x > 0 && d[i - p_x - 1] == p_x);
      }

      /* 4 */
      /* erhoehe die lange p um 1, wenn die laenge p > wortlaenge/2, dann fertig */
      p_x++;
      if (p_x > n / 2.0)
         goto _L1;

      /* 5.1 */
      /* kopiere die small-klassen nach queue (nicht alle) */
      while (small != NULL)
      {
         s = small->wert;
         ip = small;
         small = small->next_x;
         ifrei(&ip);
         V.cp = V.eclass[s - 1];
         while (V.cp != NULL)
         {
            j = V.cp->wert;
            if (j != 1)
            {
               qpneu(&qp);
               qp->j = j;
               qp->s = s;
               qp->next_x = NULL;
               if (queue == NULL)
               {
                  queue = qp;
                  lqp = qp;
               }
               else
               {
                  lqp->next_x = qp;
                  lqp = qp;
               }
               k = e[j - 2];
               ip = split;
               while (ip != NULL && ip->wert != k)
                  ip = ip->next_x;
               if (ip == NULL)
               {
                  ineu(&ip);
                  ip->wert = k;
                  ip->next_x = NULL;
                  if (split == NULL)
                  {
                     split = ip;
                     lsp = ip;
                  }
                  else
                  {
                     lsp->next_x = ip;
                     lsp = ip;
                  }
                  ineu(&ip);
                  ip->next_x = NULL;
                  ip->wert = k;
                  V.subclass[k - 1] = ip;
                  lastsmall[k - 1] = 0;
                  V.lscp[k - 1] = ip;
               }
            }  /* of j<>1 */
            V.cp = V.cp->nach;
         }
      }

      /* 5.2 */
      /* berechnung der neuen e-klassen und der neuen d-klassen aufgrund der snmall-klassen */
      while (queue != NULL)
      {
         j = queue->j;
         s = queue->s;
         i = j - 1;
         k = e[i - 1];
         qp = queue;
         queue = queue->next_x;
         qpfrei(&qp);
         if (lastsmall[k - 1] != s)
         {
            lastsmall[k - 1] = s;
            ni = newindex[sp - 1];
            sp--;
            add_to_subclass(ni, k, &V);
         }
         k1 = V.lscp[k - 1]->wert;
         V.cp = V.eclass[k - 1];
         while (V.cp->wert != i)
            V.cp = V.cp->nach;
         if (V.cp->vor != NULL)
         {
            i1 = V.cp->vor->wert;
            delete_in_dclass(i1, d[i1 - 1], &V);
            d[i1 - 1] += d[i - 1];
            if (V.cp->nach == NULL)
               d[i1 - 1] = 0;
            add_to_dclass(i1, d[i1 - 1], &V);
         }
         add_to_eclass(i, k1, &V);
         delete_in_eclass(i, k, &V);
         e[i - 1] = k1;
         delete_in_dclass(i, d[i - 1], &V);
         d[i - 1] = 0;
         add_to_dclass(i, d[i - 1], &V);
         V.cp = V.eclass[k1 - 1];
         while (V.cp->wert != i)
            V.cp = V.cp->nach;
         if (V.cp->vor != NULL)
         {
            i1 = V.cp->vor->wert;
            delete_in_dclass(i1, d[i1 - 1], &V);
            d[i1 - 1] = i - i1;
            add_to_dclass(i1, d[i1 - 1], &V);
         }
      }

      /* 6 */
      /* bestimmung der neuen small-klassen */
      while (split != NULL)
      {
         ip = split;
         k = split->wert;
         split = split->next_x;
         ifrei(&ip);
         if (V.eclass_anz[k - 1] == 0)
         {
            sp++;
            newindex[sp - 1] = k;
            ip = V.subclass[k - 1];
            if (ip->wert != k)
            {
               while (ip->next_x->wert != k)
                  ip = ip->next_x;
               ip1 = ip->next_x;
               ip->next_x = ip->next_x->next_x;
               ifrei(&ip1);
            }
            else
            {
               /* k ist erstes element in subclass[k] */
               V.subclass[k - 1] = V.subclass[k - 1]->next_x;
               ifrei(&ip);
            }
         }
         /* add to small ... */
         do
         {
            ip = V.subclass[k - 1];
            if (ip != NULL && ip->next_x != NULL)
            {
               ip1 = ip->next_x;
               if (V.eclass_anz[ip->wert - 1]
                   <= V.eclass_anz[ip1->wert - 1])
               {
                  ineu(&ip2);
                  ip2->wert = ip->wert;
                  ip2->next_x = NULL;
                  if (small == NULL)
                  {
                     small = ip2;
                     lip = ip2;
                  }
                  else
                  {
                     lip->next_x = ip2;
                     lip = ip2;
                  }
                  V.subclass[k - 1] = V.subclass[k - 1]->next_x;
                  ifrei(&ip);
               }
               else
               {
                  ineu(&ip2);
                  ip2->wert = ip->next_x->wert;
                  ip2->next_x = NULL;
                  if (small == NULL)
                  {
                     small = ip2;
                     lip = ip2;
                  }
                  else
                  {
                     lip->next_x = ip2;
                     lip = ip2;
                  }
                  ip = ip->next_x;
                  V.subclass[k - 1]->next_x = ip->next_x;
                  ifrei(&ip);
               }
            }
            else if (ip != NULL)
            {
               V.subclass[k - 1] = V.subclass[k - 1]->next_x;
               ifrei(&ip);
            }
         } while (V.subclass[k - 1] != NULL);
      }
   }
_L1:
   result = r;
   forlim = n;
   /* freigeben der dclas u. eclass-pointer */
   for (i = 1; i <= forlim; i++)
   {
      delete_in_eclass(i, *e, &V);
      delete_in_dclass(i, d[i - 1], &V);
   }
   return (result);
}

#undef MAX_LAENGE




extern int clock_x();


/* in inout.pas */

int c1;
int c2;


/* Local variables for maxim: */
struct LOC_maxim {
   liste feld;
   int hilfsfeld[MAX_REPS];
   int anz;
} ;

/* Local variables for max_liste: */
struct LOC_max_liste {
   struct LOC_maxim *LINK;
   int ende;
   maxform *lp;
   maxform *lp1;
   maxform *lp2;
   maxform *lp3;
} ;

loesche_wort(w)
   faktor *w;
{
   faktor *hw;

   while (w != NULL)
   {
      if (!w->trivial)
         loesche_wort(w->UU.faktorwort);
      hw = w;
      hw->next_x = NULL;
      w = w->next_x;
      frei1(hw);
      hw = NULL;
   }
}

/* prozedur zum loeschen einer (potentiellen) maximalform */

loesche(lp, LINK)
   maxform *lp;
   struct LOC_max_liste *LINK;
{  /* of loesche */
   maxform *hlp;

   while (lp != NULL)
   {
      loesche_wort(lp->w);
      hlp = lp;
      hlp->n = NULL;
      lp = lp->n;
      lfrei(&hlp);
   }
}


/* berechnet fuer eine (potentielle) maximalform die schnitte (cuts) zum nachfolgenden test, */
/* ob wirklich eine maximalform vorliegt.                                                    */

schnitte(lp, LINK)
   maxform *lp;
   struct LOC_max_liste *LINK;
{
   while (lp != NULL)
   {
      calc_cuts(lp->w);
      lp = lp->n;
   }
}

/* testet aufgrund der cuts, ob die momentane "maximalform" auch wirklich maximal ist. */
/* uebergeben wird ein zeiger auf das wort der momentanen maximalform und ein zeiger   */
/* auf die liste der schon gefundenen maximalformen (d. h. der maximalformen fuer das  */
/* momentan zu untersuchende teilstueck ).                                             */

boolean max_test(w, lp, LINK)
   faktor *w;
   maxform *lp;
   struct LOC_max_liste *LINK;
{
   int z;
   boolean ok;
   faktor *hw;
   faktor *tw;

   ok = true;
   if (lp != NULL)
   {
      /* test mit allen momentan ex. maximalformen (des aktuellen teilstuecks).  */
      while (lp != NULL && ok)
      {
         z = 1;
         tw = lp->w;
         hw = w;
         do
         {
            if (hw->cut < tw->cut)
            {
               if (z > 0)
                  z++;
               hw = hw->next_x;
            }
            else if (hw->cut == tw->cut)
            {
               if (z > 1)
                  ok = false;
               else
               {
                  z = 1;
                  hw = hw->next_x;
                  tw = tw->next_x;
               }
            }
            else
            {
               z = 0;
               tw = tw->next_x;
               ok = (tw != NULL);
            }
         } while (hw != NULL && ok);
         lp = lp->n;
      }
   }
   return (ok);
}


/***************************************************************************************/
/* prozedur zum test, ob eine repetition fuer das zu untersuchende teilstueck vorliegt.*/
/* ragt die repetition ueber das teilstueck hinaus, so wird eine anpassung vorgenommen */
/* zuruckgeliefert wird true, wenn die repetition ganz in dem teilstueck liegt.        */
/***************************************************************************************/

boolean ganz_enthalten(i, p_x, ex, anfang, ende, LINK)
   int i;
   int p_x;
   int *ex;
   int anfang;
   int ende;
   struct LOC_max_liste *LINK;
{
   boolean ok;

   if (anfang <= i && i < ende)
   {
      do
      {
         ok = (i + p_x * *ex - 1 <= ende);
         if (!ok)
            (*ex)--;
      } while (!(ok || *ex <= 1));
      if (*ex <= 1)
         return (false);
      else
         return (true);
   }
   else
      return (false);
}

/***************************************************************************************/
/* prozedur zum pruefen, ob diese repetition zur bildung einer maximalform genommen    */
/* werden darf.                                                                        */
/***************************************************************************************/

boolean pruefe(i, p_x, ex, k, anf, LINK)
   int i;
   int p_x;
   int ex;
   int k;
   int anf;
   struct LOC_max_liste *LINK;
{
   boolean fertig;
   boolean test;
   boolean ok;
   boolean ok1;
   int hilf_ex;
   int hilf_ex2;
   int k1;
   int k2;

   k1 = k;
   ok = true;
   while (k > anf && ok)
   {
      k--;
      hilf_ex = LINK->LINK->feld[k - 1].ex;
      do
      {
         ok1 = (LINK->LINK->feld[k - 1].i
                + LINK->LINK->feld[k - 1].p_x * hilf_ex - 1
                <= LINK->ende);
         if (!ok1)
            hilf_ex--;
      } while (!(ok1 || hilf_ex <= 1));
      if (hilf_ex > 1)
         ok = (LINK->LINK->feld[k - 1].i > i
               || LINK->LINK->feld[k - 1].i
                  + hilf_ex * LINK->LINK->feld[k - 1].p_x < i + p_x * ex);
   }
   /* ok = teststueck der repetition ganz in oberer repetition enthalten    */
   /* jetzt test, ob andere maximale faktorisierung mit dieser repetitions- */
   /* teilstueck moeglich ist.                                              */
   if (!ok)
   {
      fertig = false;
      test = true;
      k2 = k1;
      while (!fertig
             && LINK->LINK->feld[k1 - 1].i
                < LINK->LINK->feld[k - 1].i
                  + LINK->LINK->feld[k - 1].p_x * hilf_ex && test)
      {
         if (LINK->LINK->feld[k1 - 1].i < LINK->LINK->feld[k - 1].i
               + LINK->LINK->feld[k - 1].p_x * hilf_ex
             && LINK->LINK->feld[k1 - 1].i
                >= LINK->LINK->feld[k2 - 1].i
                   + LINK->LINK->feld[k2 - 1].p_x
                     * LINK->LINK->feld[k2 - 1].ex)
         {
            hilf_ex2 = LINK->LINK->feld[k1 - 1].ex;
            while (hilf_ex2 > 1
                   && LINK->LINK->feld[k1 - 1].i
                      + LINK->LINK->feld[k1 - 1].p_x * hilf_ex2
                      < LINK->LINK->feld[k - 1].i
                        + LINK->LINK->feld[k - 1].p_x * hilf_ex
                   && LINK->LINK->feld[k1 - 1].i
                      + LINK->LINK->feld[k1 - 1].p_x * hilf_ex2 - 1
                      > LINK->ende)
               hilf_ex2--;
            if (hilf_ex2 >= 2)
               fertig = true;
         }
         if (!fertig)
         {
            if (k1 <= LINK->LINK->anz)
               k1++;
            else
            {
               fertig = true;
               test = false;
            }
         }
      }
      ok = test;
   }
   /* test ob stueck schon vorher verwendet wurde */
   if (ok)
   {
      k = k1;
      while (k > anf && ok)
      {
         k--;
         hilf_ex = LINK->LINK->feld[k - 1].ex;
         do
         {
            ok1 = (LINK->LINK->feld[k - 1].i
                   + LINK->LINK->feld[k - 1].p_x * hilf_ex - 1 < i);
            if (!ok1)
               hilf_ex--;
         } while (!(ok1 || hilf_ex <= 1));
         if (hilf_ex > 1)
            ok = false;
      }
   }
   return (ok);
}

/***************************************************************************************/
/* prozedur zum zusammenhaengen der jeweiligen teilstuecke zu einer (potentiell) maxi- */
/* malen faktorisierung.                                                               */
/* 1: einfuegen der maximalen unterfaktorisierungen.                                   */
/* 2: einfuegen der maximalen "rechten" faktorisierungen.                              */
/* 3: einfuegen der maximalen "linken" faktoriesierungen.                              */
/* wenn eine repetition gewaehlt wird, so wird lp1,lp2,lp3 gebildet und hier verknuepft*/
/***************************************************************************************/

mischen(i, LINK)
   int i;
   struct LOC_max_liste *LINK;
{
   maxform *hilf_lp;
   maxform *hilf_lp1;
   maxform *hilf_lp2;
   maxform *p1;
   maxform *p2;
   faktor *wp1;
   faktor *wp2;
   faktor *wp;

   hilf_lp = NULL;
   switch (i)
   {

    case 1:
      hilf_lp1 = NULL;
      p1 = LINK->lp;
      while (p1 != NULL)
      {
         p2 = LINK->lp1;
         while (p2 != NULL)
         {
            wp1 = copy_x_x(p1->w);
            wp2 = copy_x_x(p2->w);
            wp1->UU.faktorwort = wp2;
            lneu(&hilf_lp2);
            hilf_lp2->w = wp1;
            hilf_lp2->n = NULL;
            if (hilf_lp == NULL)
            {
               hilf_lp = hilf_lp2;
               hilf_lp1 = hilf_lp2;
            }
            if (hilf_lp1 != hilf_lp2)
            {
               hilf_lp1->n = hilf_lp2;
               hilf_lp1 = hilf_lp2;
            }
            p2 = p2->n;
         }
         p1 = p1->n;
      }
      loesche(LINK->lp1, LINK);
      break;

    case 2:
      hilf_lp1 = NULL;
      p1 = LINK->lp;
      while (p1 != NULL)
      {
         p2 = LINK->lp2;
         while (p2 != NULL)
         {
            wp1 = copy_x_x(p1->w);
            wp = wp1;
            while (wp1->next_x != NULL)
               wp1 = wp1->next_x;
            wp2 = copy_x_x(p2->w);
            wp1->next_x = wp2;
            lneu(&hilf_lp2);
            hilf_lp2->w = wp;
            hilf_lp2->n = NULL;
            if (hilf_lp == NULL)
            {
               hilf_lp = hilf_lp2;
               hilf_lp1 = hilf_lp2;
            }
            if (hilf_lp1 != hilf_lp2)
            {
               hilf_lp1->n = hilf_lp2;
               hilf_lp1 = hilf_lp2;
            }
            p2 = p2->n;
         }
         p1 = p1->n;
      }
      loesche(LINK->lp2, LINK);
      break;

    case 3:
      hilf_lp1 = NULL;
      p1 = LINK->lp;
      while (p1 != NULL)
      {
         p2 = LINK->lp3;
         while (p2 != NULL)
         {
            wp1 = copy_x_x(p1->w);
            wp2 = copy_x_x(p2->w);
            wp = wp2;
            while (wp2->next_x != NULL)
               wp2 = wp2->next_x;
            wp2->next_x = wp1;
            lneu(&hilf_lp2);
            hilf_lp2->w = wp;
            hilf_lp2->n = NULL;
            if (hilf_lp == NULL)
            {
               hilf_lp = hilf_lp2;
               hilf_lp1 = hilf_lp2;
            }
            if (hilf_lp1 != hilf_lp2)
            {
               hilf_lp1->n = hilf_lp2;
               hilf_lp1 = hilf_lp2;
            }
            p2 = p2->n;
         }
         p1 = p1->n;
      }
      loesche(LINK->lp3, LINK);
      break;
   }
   /* frei lp */
   loesche(LINK->lp, LINK);
   LINK->lp = hilf_lp;
}

/***************************************************************************************/
/* wenn keine faktorisierung in dem aktuellen teilstueck moeglich ist, so wird eine    */
/* buchstaben-kette zurueckgeliefert.                                                  */
/***************************************************************************************/

faktor *kette(anfang, ende, w, LINK)
   int anfang;
   int ende;
   faktor *w;
   struct LOC_max_liste *LINK;
{
   faktor *wp;
   faktor *wp1;
   faktor *wa;
   int i;
   int forlim;

   wp = NULL;
   wa = NULL;
   forlim = ende;
   for (i = anfang; i <= forlim; i++)
   {
      neu1(&wp1);
      if (wp == NULL && wa == NULL)
      {
         wp = wp1;
         wa = wp1;
      }
      wp1->p = 1;
      wp1->l = 1;
      wp1->trivial = true;
      wp1->UU.letter = getletter(i, w);
      wp1->next_x = NULL;
      if (wp1 != wp)
         wp->next_x = wp1;
      wp = wp1;
   }
   return (wa);
}


/***************************************************************************************/
/* prozedur zur bildung der maximalformen aufgrund der repetitions.                    */
/* uebergeben wird ein zeiger auf das wort und der anfang u. das ende des zu maximi -  */
/* mierenden stueckes.                                                                 */
/* zurueckgeliefert wird ein zeiger auf die liste der maximalformen.                   */
/***************************************************************************************/

maxform *max_liste(anfang, ende_, w, LINK)
   int anfang;
   int ende_;
   faktor *w;
   struct LOC_maxim *LINK;
{  /* of max_liste */
   struct LOC_max_liste V;
   maxform *lpanf;
   maxform *llp;
   maxform *hlp;
   int anf;
   int i;
   int k;
   int p_x;
   int ex;
   boolean weiter;
   boolean ok;
   boolean schluss;
   faktor *wp1;
   faktor *wp;



   V.LINK = LINK;
   V.ende = ende_;
   llp = NULL;
   lpanf = NULL;
   V.lp = NULL;
   weiter = true;
   anf = LINK->hilfsfeld[anfang - 1];
   k = anf;
   /* liegt eine repetition fuer das aktuelle teilstueck vor ? */
   if (k != 0)
   {
      do
      {
         V.lp1 = NULL;
         V.lp2 = NULL;
         V.lp3 = NULL;
         schluss = false;
         if (weiter)
         {
            i = LINK->feld[k - 1].i;
            p_x = LINK->feld[k - 1].p_x;
            ex = LINK->feld[k - 1].ex;
         }
         /* darf (teil-)repetition genommen werden, d.h. ragt sie nicht ueber ende ? */
         ok = ganz_enthalten(i, p_x, &ex, anfang, V.ende, &V);
         if (ok)
         {
            /* (teil-)repetition schon in anderer repetition enthalten ? */
            ok = pruefe(i, p_x, ex, k, anf, &V);
            if (ok)
            {
               /* rumpf des wortes besteht aus der momentanen faktorisierung aufgrund der (teil-)repetition */
               neu1(&wp);
               wp->l = p_x;
               wp->p = ex;
               wp->next_x = NULL;
               lneu(&V.lp);
               V.lp->n = NULL;
               V.lp->w = wp;

               /* unterfaktoriserungen bilden (lp1 oder direkt, wenn nur 1 oder 2 lang) */
               if (p_x == 1)
               {
                  wp->trivial = true;
                  wp->UU.letter = getletter(i, w);
               }
               if (p_x == 2)
               {
                  wp->trivial = false;
                  neu1(&wp1);
                  wp1->l = 1;
                  wp1->p = 1;
                  wp1->trivial = true;
                  wp1->UU.letter = getletter(i, w);
                  wp->UU.faktorwort = wp1;
                  neu1(&wp1);
                  wp->UU.faktorwort->next_x = wp1;
                  wp1->l = 1;
                  wp1->p = 1;
                  wp1->trivial = true;
                  wp1->UU.letter = getletter(i + 1, w);
                  wp1->next_x = NULL;
               }

               /* faktorisierung > 2 --> unterfaktorisierungen bilden (lp1) */
               if (p_x > 2)
               {
                  wp->trivial = false;
                  wp->UU.faktorwort = NULL;
                  V.lp1 = max_liste(i, i + p_x - 1, w, LINK);
               }

               /* faktorisierung reicht bis zum ende */
               if (V.ende - i - p_x * ex == -1)
               {
                  schluss = true;
                  weiter = true;
               }
               else if (V.ende - i - p_x * ex == 0)
               {
                  /* "rechter rest" besteht aus einem buchstaben */
                  neu1(&wp);
                  wp->p = 1;
                  wp->l = 1;
                  wp->next_x = NULL;
                  lneu(&V.lp2);
                  wp->trivial = true;
                  wp->UU.letter = getletter(i + p_x * ex, w);
                  V.lp2->n = NULL;
                  V.lp2->w = wp;
               }
               else
                  V.lp2 = max_liste(i + p_x * ex, V.ende, w, LINK);

               /* faktorisierungen des "rechten rests" (lp2) bilden, wenn noetig */

               /* faktorisierungen des "linken rests" (lp3) bilden, wenn noetig */
               if (i - anfang == 1)
               {
                  /* "linker rest" aus einem buchstaben */
                  neu1(&wp);
                  wp->p = 1;
                  wp->l = 1;
                  wp->next_x = NULL;
                  lneu(&V.lp3);
                  wp->trivial = true;
                  wp->UU.letter = getletter(anfang, w);
                  V.lp3->n = NULL;
                  V.lp3->w = wp;
               }
               else if (i - anfang > 1)
               {
                  lneu(&V.lp3);
                  V.lp3->n = NULL;
                  V.lp3->w = kette(anfang, i - 1, w, &V);
               }

               /* "zusammenbauen der teilstuecke" */
               if (V.lp1 != NULL)
                  mischen(1, &V);
               if (V.lp2 != NULL)
                  mischen(2, &V);
               if (V.lp3 != NULL)
                  mischen(3, &V);

               /* berechnung der schnitte */
               schnitte(V.lp, &V);

               /* einhaengen der maximalen faktorisierungen */
               hlp = V.lp;
               while (V.lp != NULL)
               {
                  if (max_test(V.lp->w, lpanf, &V))
                  {
                     if (lpanf == NULL)
                     {
                        lpanf = V.lp;
                        llp = V.lp;
                        V.lp = V.lp->n;
                        llp->n = NULL;
                     }
                     else if (llp != V.lp)
                     {
                        llp->n = V.lp;
                        V.lp = V.lp->n;
                        llp = llp->n;
                        llp->n = NULL;
                     }
                  }
                  else
                  {
                     hlp = V.lp;
                     V.lp = V.lp->n;
                     hlp->n = NULL;
                     loesche(hlp, &V);
                  }
               }
               V.lp = hlp;
            }
         }

         /* wenn der exponent der faktorisierung > 2 ist, wird getestet, ob noch andere maximale */
         /* faktorisierungen mit vermindertem exponent moeglich sind, ansonsten wird getestet,   */
         /* ob noch andere repetitions in dem aktuellen teilstueck vorliegen.                    */
         if (ex > 2)
         {
            weiter = false;
            ex--;
         }
         else
         {
            weiter = true;
            k++;
         }
      } while (!(LINK->feld[k - 1].i >= V.ende || schluss
                 || k > LINK->anz));
   }
   /* keine wiederholung im teilstueck ? */
   if (V.lp == NULL)
   {
      lneu(&lpanf);
      lpanf->n = NULL;
      lpanf->w = kette(anfang, V.ende, w, &V);
   }
   return (lpanf);
}


/***************************************************************************************/
/* prozedur  zur berechnung der maximalformen ueber repetitions.                       */
/* uebergeben wird ein zeiger auf das wort und dessen laenge.                          */
/* zurueckgeliefert wird ein zeiger auf die liste der maximalformen.                   */
/***************************************************************************************/

maxform *maxim(w, len)
   faktor *w;
   int len;
{  /* of maxim */
   struct LOC_maxim V;
   rep_element *r;
   rep_element *hilf;
   int i;
   int k;
   int j;
   int m;
   maxform *lp;
   boolean weiter;

   faktor *w1;
   faktor *w2;
   faktor *w3;
   faktor *hw;
   int i1;
   int j1;
   int hl;
   maxform *lm;
   int forlim;


   /*  -------- beginn von maxim ----------------------- */

   c1 = clock_x();
   /* berechnung der repetitions nach einem algorithmus von max crochemore */

   if (len == 0)
   {   /*weil q und andere fktionen mit leeren woertern nicht laufen*/
      lneu(&lp);
      lp->n = NULL;
      lp->w = copy_x_x(w);
      return (lp);
   }
   else
   {

      j1 = q(w, len);
      if (j1 > 1)
         w1 = gen_wort(w, 1, j1 - 1, len);
      else
         w1 = NULL;
      w2 = spiegel(w);
      i1 = q(w2, len);
      if (i1 > 1)
      {
         w3 = gen_wort(w2, 1, i1 - 1, len);
         wortfrei(w2);
         w2 = spiegel(w3);
         wortfrei(w3);
      }
      else
      {
         wortfrei(w2);
         w2 = NULL;
      }
      if (j1 > 0)
      {
         hw = gen_wort(w, j1, len - i1 + 1, len);
         hl = len - i1 - j1 + 2;
      }
      else
      {
         hw = w;
         hl = len;
      }

      r = rep(hw, hl);
      c2 = clock_x();
      /*  writeln('berechnung der repetitions : ',c2-c1,' ms');*/
      V.anz = 0;
      /* ablegen der repetitions (i,p,ex) in einem array */
      while (r != NULL)
      {
         V.anz++;
         V.feld[V.anz - 1].i = r->i;
         V.feld[V.anz - 1].p_x = r->p_x;
         V.feld[V.anz - 1].ex = r->ex;
         V.feld[V.anz - 1].b = false;
         hilf = r;
         r = r->next_x;
         rpfrei(&hilf);
      }
      /* existieren repetitions ? */
      if (V.anz > 0)
      {
         /* sortieren des feldes nach steigendem index (i) und bei gleichem index nach der fallender laenge der wiederholung (p) */
         quicksort_prakt(V.feld, 1, V.anz);

         /* ann.: mindestens eine wiederholung existiert */
         /* anlegen eines hilfsfeldes zum schnelleren zugriff auf die zu einer position gehoerenden repetition */
         /* hilffeld initialisieren */
         k = 1;
         m = 1;
         weiter = true;
         while (k <= V.anz && weiter)
         {
            j = V.feld[k - 1].i;
            forlim = j;
            for (i = m - 1; i < forlim; i++)
               V.hilfsfeld[i] = k;
            m = j + 1;
            do
            {
               k++;
               if (k > V.anz)
                  weiter = false;
            } while (j >= V.feld[k - 1].i && weiter);
         }
         forlim = len;
         for (i = j; i < forlim; i++)
            V.hilfsfeld[i] = 0;

         /* bildung der maximalformen aufgrund der repetitions */
         lp = max_liste(1, hl, hw, &V);
      }
      else
      {
         /* keine maximalform vorhanden, d.h. maximalform entspricht dem ursprungswort */
         lneu(&lp);
         lp->n = NULL;
         lp->w = copy_x_x(hw);
      }

      lm = lp;
      while (lm != NULL)
      {
         w3 = conc(w1, lm->w);
         wortfrei(lm->w);
         lm->w = conc(w3, w2);
         wortfrei(w3);
         lm = lm->n;
      }
      wortfrei(w1);
      wortfrei(w2);
      wortfrei(hw);

      return (lp);
   }
}





/* End. */
