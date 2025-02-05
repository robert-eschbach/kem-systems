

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


extern ausgabe();

extern faktor *spiegel();

extern calc_cuts();

extern char getletter();

extern faktor *copy_x_x();

extern int length_x_x();

extern clear();

extern faktor *conc();

extern char get_quick();

extern simplify();

extern faktor *gen_wort();

extern char first1();

extern faktor *ab();

extern datei_ausgabe();

extern int q();

extern maxform *maxim();

/*********************************************************/
/**                                                     **/
/**         INC-DATEI fuer das Modul PARSE              **/
/**                                                     **/
/*********************************************************/


extern faktor *parse();

extern quicksort();

extern rep_element *rep();

/*********************************************************/
/**                                                     **/
/**        INC-DATEI fuer das Modul SPEICHER            **/
/**                                                     **/
/*********************************************************/


extern frei1();

extern neu1();

extern wortfrei();

extern lneu();

extern lfrei();

extern maxlistfrei();

extern pneu();

extern p_listfrei();

extern tneu();

extern tfrei();

extern ifrei();

extern ineu();

extern cpneu();

extern cpfrei();

extern rpneu();

extern rpfrei();

extern qpneu();

extern qpfrei();


/* End. */
