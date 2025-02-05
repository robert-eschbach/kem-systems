

/* Include file prakt.c from faktor.c */




/*********************************************************
  *  CONST -  UND  TYP - DEKLARATIONEN FUER ALLE MODULE  *
  *********************************************************/

#define MAX_WORT_LAENGE  200
#define MAX_FELD_LAENGE  10500
#define MAX_REPS        5000
#define WORTMAX         100

#define T1              "** FEHLER !! **"
#define T2              "* Eingabe ignoriert *"
#define T3              "* unbekanntes Kommando *"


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


/*********************************************************/
/**                                                     **/
/**     INC-DATEI fuer das Modul KLEIN_PROC             **/
/**                                                     **/
/*********************************************************/


extern ausgabe(faktor *w);

extern faktor *spiegel(faktor *w);

extern calc_cuts(faktor *w);

extern char getletter(int i, faktor *w);

extern faktor *copy_x_x(faktor *w);

extern int length_x_x(faktor *x);

extern clear(faktor **w);

extern faktor *conc(faktor *w1, faktor *w2);

extern char get_quick(int i, faktor **w);

extern simplify(faktor **w);

extern faktor *gen_wort(faktor *w, int a, int b, int l);

extern char first1(faktor *w);

extern faktor *ab(faktor *w);

extern datei_ausgabe(FILE *f, faktor *w);

extern int q(faktor *w, int l);

extern maxform *maxim(faktor *w, int len);

/*********************************************************/
/**                                                     **/
/**         INC-DATEI fuer das Modul PARSE              **/
/**                                                     **/
/*********************************************************/


extern faktor *parse(int *fehlerzahl_, int *len, char *source_);

extern quicksort(regelmenge *alte_liste, regelmenge **liste);

extern rep_element *rep(faktor *x, int n);

/*********************************************************/
/**                                                     **/
/**        INC-DATEI fuer das Modul SPEICHER            **/
/**                                                     **/
/*********************************************************/


extern frei1(faktor *r_ptr);

extern neu1(faktor **r_ptr);

extern wortfrei(faktor *w);

extern lneu(maxform **l);

extern lfrei(maxform **l);

extern maxlistfrei(maxform *l);

extern pneu(p_elem **z);

extern p_listfrei(p_elem *z);

extern tneu(tw_liste_elem **t);

extern tfrei(tw_liste_elem *t);

extern ifrei(int_element **ip);

extern ineu(int_element **ip);

extern cpneu(class_element **cp);

extern cpfrei(class_element **cp);

extern rpneu(rep_element **rp);

extern rpfrei(rep_element **rp);

extern qpneu(queue_element **qp);

extern qpfrei(queue_element **qp);


/* End. */
