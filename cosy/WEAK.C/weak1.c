#include<malloc.h>
#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<ctype.h>

#define   PRE             1
#define   ALF             2
#define   SUB             4
#define   MAXLEN        512
#define   LEERWORT      '*'
#define   FEHLER        '?'
#define   NONPRINT   '\007'
#define   SLASH      '\134'
#define   SEMIKOLON  '\073'
#define   MAXTIME    4294.9673

typedef struct alphabet 
{
   char              buchstabe, invers[MAXLEN];
   struct alphabet   *naechster;
   struct alphabet   *next;
};
typedef struct automat 
{
   struct knoten        *wurzel;
   struct knotenliste   *alleknoten;
   struct automat       *next;
};
typedef struct kante 
{
   char            buchstabe;
   struct knoten   *knoten;
   struct kante    *naechster;
};
typedef struct knoten 
{
   short           akzept, index;
   struct kante    *kante;
   struct knoten   *next;
};
typedef struct knotenebene 
{
   struct knoten        *keyknoten;
   struct knotenliste   *knotenliste;
   struct knotenebene   *naechster;
};
typedef struct knotenkubus 
{
   struct knoten        *keyknoten;
   struct knotenebene   *knotenebene;
   struct knotenkubus   *naechster;
};
typedef struct knotenliste 
{
   struct knoten        *keyknoten, *knoten;
   struct knotenliste   *naechster;
};
typedef struct stack
{
   struct knoten   *knoten;
   struct kante    *kante;
   struct stack    *naechster;
};
typedef struct wortpaar 
{
   char              links[MAXLEN], rechts[MAXLEN];
   struct knoten     *akzept;
   struct wortpaar   *naechster;
};

struct alphabet      *freie_alphabet = NULL; 
struct automat       *freie_automat = NULL;
struct kante         *freie_kante = NULL;
struct knoten        *freie_knoten = NULL;
struct knotenebene   *freie_knotenebene = NULL;
struct knotenkubus   *freie_knotenkubus = NULL;
struct knotenliste   *freie_knotenliste = NULL;
struct stack         *freie_stack = NULL;
struct wortpaar      *freie_wortpaar = NULL;

FILE   *infile, *ergfile, *outfile;
char   indatei[MAXLEN], ergdatei[MAXLEN], protodatei[MAXLEN];
int    speicherplatz = 0;
int    daten[10] = {0,0,0,0,0,0,0,0,0,0};
int    turn = 0;

#include "weak2.c"
#include "weak3.c"
#include "weak4.c"
#include "weak5.c"
#include "weak6.c"


int main()
{
   double            cpu_alt, cpu_neu;
   int               get_name(), ausgabe_regelsystem(), erg;
   struct alphabet   *bestimme_alphabet(), *loesche_alphabet(), *sigma;
   struct wortpaar   *eingabe_regelsystem(), *loesche_regelsystem(),
                     *vertraeglichkeit(), *schwache_vervollstaendigung(),
                     *wp_bubbel(), *R0, *grenze;

   printf( "\n\nDieses Programm stellt folgenden Tool zur Verfuegung :" ); 
   printf( "\nEin endliches monadisches WES, das mit " ); 
   printf( "der durch ASCII induzierten laengenlexikographischen " ); 
   printf( "Ordnung vertraeglich ist, und dessen Monoid eine Gruppe " ); 
   printf( "ist, wird zu einem schwach konfluenten WES aequivalent " ); 
   printf( "erweitert. \n" ); 
   printf( "Wenn das zu konstruierende System nicht endlich ist, so " ); 
   printf( "wird der zur Verfuegung stehende Speicherplatz nicht " ); 
   printf( "ausreichen. \n" ); 
   printf( "\n %c bezeichnet das leere Wort \n", LEERWORT );

   cpu_alt = clock_x();

   R0     = eingabe_regelsystem();
   sigma  = bestimme_alphabet( R0 );
   R0     = vertraeglichkeit( R0 );

   get_name( protodatei, "weak_proto" );
   outfile = fopen( protodatei, "w" );

   if ( R0 != NULL ) 
      R0 = schwache_vervollstaendigung( sigma, R0 );

   cpu_neu = clock_x()-cpu_alt;
   cpu_neu += turn * MAXTIME;

   fprintf( outfile, "\n" );
   fprintf( outfile, "verbrauchte CPU-Zeit total    : %f \n", cpu_neu );
   fprintf( outfile, "verbrauchter Speicherplatz    : %d \n", speicherplatz );

   fprintf( stdout, "Endergebnis : \n" ); 
   erg = ausgabe_regelsystem( stdout, R0, grenze );

   printf( "\nSoll das Endergebnis in ein File geschrieben werden ?\n " );
   printf( "Wenn ja, dann gebe bitte den Dateinamen an ( %c sonst ) \n ",
            LEERWORT ); 
   printf( "\n   Datei : " ); 

   scanf( "%s", ergdatei );
   if ( ergdatei[0] != LEERWORT )
   {
      ergfile = fopen( ergdatei, "w" );
      fprintf(ergfile, "nr:%10d%ccr\n", erg, SLASH );
      for ( grenze = R0; grenze != NULL; grenze = grenze->naechster )
         fprintf(ergfile, "%s%c\n%s%c\n", grenze->links, SLASH, 
                                          grenze->rechts, SEMIKOLON );
      close( ergfile );
   }

   grenze = NULL;
   fprintf( outfile, "Endergebnis : \n" ); 
   R0 = wp_bubbel( R0 );
   erg = ausgabe_regelsystem( outfile, R0, grenze );
   close( outfile );

   printf( "\nEs wurde ein Protokoll erstellt. Es findet sich in : " );
   printf( "\n\n   %s\n\n", protodatei ); 

   R0     = loesche_regelsystem( R0 );
   sigma  = loesche_alphabet( sigma );

   return( erg );

} /*** main ***/


struct wortpaar *schwache_vervollstaendigung( sigma, R0 )
   struct alphabet   *sigma;
   struct wortpaar   *R0;
{
   char                 ch, str[MAXLEN], wort[MAXLEN];
   int                  normalform(), ausgabe_regelsystem(), i, anz, loop;
   struct alphabet      *sig;
   struct automat       *automat_automat(), *automat_wort(), *wort_automat(),
                        *irreduzible(), *loesche_automat(), *mache_automat(),
                        *nachfolger_automat(), *reversdomain(), *ri_automat(),
                        *dom, *irr, *nea1, *nea2, *pas, *revdom;
   struct kante         *kandum;
   struct knoten        *mache_knoten(), *knodum;
   struct knotenliste   *mache_knotenliste();
   struct wortpaar      *bestimme_iducp(), *minimiere_wortpaar(), 
                        *normalisation(), *inverse_buchstaben(),
                        *loesche_pas_sub(), *loesche_pas_pre(),
                        *loesche_regelsystem(), *pas_alf(), *pas_sub(),
                        *pas_pre(), *path_loop(), *wp_bubbel(),
                        *alfwp, *idu, *iducp, *prewp, *R1, *subwp, *grenze;

   double   alt_zeit, neu_zeit, zeit_diff;

   R1     = R0;
   R0     = NULL;
   loop   = 0;
   str[0] = LEERWORT;
   str[1] = '\0';
   kandum = NULL; 
   knodum = NULL;

   pas             = mache_automat();
   alfwp           = pas_alf( pas, sigma );
   dom             = mache_automat();
   dom->wurzel     = mache_knoten( 0, 0, kandum );
   dom->alleknoten = mache_knotenliste( dom->wurzel, knodum, dom->alleknoten );

   while ( R1 != NULL )
   {
      while ( R1 != NULL )
      {
         grenze = NULL;
         R0     = normalisation( sigma, dom, R0, R1 );
         revdom = reversdomain( R0 );
         irr    = irreduzible( sigma, dom );
         subwp  = pas_sub( pas, R0 );
         fprintf( outfile, "\nR%d : ", loop );
         anz = ausgabe_regelsystem( outfile, R0, grenze );

         fprintf( stdout, "\nR%d : ", loop );
         anz = ausgabe_regelsystem( stdout, R0, grenze );
      
         if ( loop == 0 )
         {
            R0 = inverse_buchstaben( sigma, R0 );
            if ( R0 == NULL ) return( R0 );
         }
   
         for ( sig = sigma; sig != NULL; sig = sig->naechster )
            normalform( sig->invers, dom, R0 );
   
         R1 = NULL;

         neu_zeit  = clock_x();
         zeit_diff = neu_zeit - alt_zeit;
         alt_zeit  = neu_zeit;
         if ( zeit_diff < 0 )
         {
            turn++;
            zeit_diff += MAXTIME;
         }
         fprintf( outfile, "%10.3f :: CPU-Zeit fuer Vorlauf\n", zeit_diff );

         /* vgl. theorem 6.4 (1) */
         for ( sig = sigma; sig != NULL; sig = sig->naechster )
         {
            grenze  = R1;
            wort[0] = sig->buchstabe;
            wort[1] = '\0';
            ch      = wort[0];
            prewp   = pas_pre( pas, wort );
            nea1    = ri_automat( ch, sigma, revdom, pas, alfwp, subwp, prewp );
            nea1    = automat_wort( wort, nea1 );
            nea1    = nachfolger_automat( nea1, dom, R0 );
            nea2    = automat_automat( nea1, irr );
            nea1    = loesche_automat( nea1 );
            R1      = path_loop( LEERWORT, nea2, R1 );
            nea2    = loesche_automat( nea2 );
            prewp   = loesche_pas_pre( pas, prewp );
            R1      = minimiere_wortpaar( R1 );

            neu_zeit  = clock_x();
            zeit_diff = neu_zeit - alt_zeit;
            alt_zeit  = neu_zeit;
            if ( zeit_diff < 0 )
            {
               turn++;
               zeit_diff += MAXTIME;
            }
            fprintf( outfile, "%10.3f :: Test 2.4.8.1 mit Buchstabe %c\n",
                              zeit_diff, wort[0] );
            ausgabe_regelsystem( outfile, R1, grenze );
         }
         zeit_diff = turn * MAXTIME;
         zeit_diff += clock_x();
         fprintf( outfile, "\n\nverbrauchte CPU-Zeit : %10.3f\n", zeit_diff );
         fprintf( outfile,     "Anzahl der Daten     : " );
         for ( i = 1; i < 10; i++ )
            fprintf( outfile, "%d  ", daten[i] );
         fprintf( outfile, "\n\n" );
      
         /* vgl. theorem 6.6 */
         for ( sig = sigma; sig != NULL; sig = sig->naechster )
         if ( sig->invers[0] != LEERWORT )
         {
            grenze  = R1;
            prewp = pas_pre( pas, sig->invers );
            for ( i = 0; sig->invers[i+1] != '\0'; i++ );
            ch    = sig->invers[i];
            nea1  = ri_automat( ch, sigma, revdom, pas, alfwp, subwp, prewp );
            nea2  = automat_automat( nea1, irr );
            nea1  = loesche_automat( nea1 );
            R1    = path_loop( sig->buchstabe, nea2, R1 );
            nea2  = loesche_automat( nea2 );
            prewp = loesche_pas_pre( pas, prewp );
            R1    = minimiere_wortpaar( R1 );

            neu_zeit  = clock_x();
            zeit_diff = neu_zeit - alt_zeit;
            alt_zeit  = neu_zeit;
            if ( zeit_diff < 0 )
            {
               turn++;
               zeit_diff += MAXTIME;
            }
            fprintf( outfile, "%10.3f :: Test 2.4.9 mit %c-Invers=%s\n",
                           zeit_diff, sig->buchstabe, sig->invers );
            ausgabe_regelsystem( outfile, R1, grenze );
         }
         zeit_diff = turn * MAXTIME;
         zeit_diff += clock_x();
         fprintf( outfile, "\n\nverbrauchte CPU-Zeit : %10.3f\n", zeit_diff );
         fprintf( outfile,     "Anzahl der Daten     : " );
         for ( i = 1; i < 10; i++ )
            fprintf( outfile, "%d  ", daten[i] );
         fprintf( outfile, "\n\n" );
   
         if ( R1 != NULL )
         {
            revdom = loesche_automat( revdom );
            irr    = loesche_automat( irr );
            subwp  = loesche_pas_sub( pas, subwp );
            loop   = loop + 1;
         }

      } /* while R1 */

      grenze = NULL;
      iducp  = bestimme_iducp( dom, R0 );
      iducp  = minimiere_wortpaar( iducp );
      iducp  = wp_bubbel( iducp );

      fprintf( outfile, "\nIDUCP(R%d) : \n", loop  );
      anz = ausgabe_regelsystem( outfile, iducp, grenze );

      /* vgl. theorem 6.4(2) */
      for ( idu = iducp, anz = 1; idu != NULL; idu = idu->naechster, anz++ )
      {
         grenze  = R1;
         prewp = pas_pre( pas, idu->links );
         for ( i = 0; idu->links[i+1] != '\0'; i++ );
         ch    = idu->links[i];
         nea1  = ri_automat( ch, sigma, revdom, pas, alfwp, subwp, prewp );
         nea1  = wort_automat( idu->rechts, nea1 );
         nea1  = nachfolger_automat( nea1, dom, R0 );
         nea2  = automat_automat( nea1, irr );
         nea1  = loesche_automat( nea1 );
         R1    = path_loop( LEERWORT, nea2, R1 );
         nea2  = loesche_automat( nea2 );
         prewp = loesche_pas_pre( pas, prewp );

         prewp = pas_pre( pas, idu->rechts );
         for ( i = 0; idu->rechts[i+1] != '\0'; i++ );
         ch    = idu->rechts[i];
         nea1  = ri_automat( ch, sigma, revdom, pas, alfwp, subwp, prewp );
         nea1  = wort_automat( idu->links, nea1 );
         nea1  = nachfolger_automat( nea1, dom, R0 );
         nea2  = automat_automat( nea1, irr );
         nea1  = loesche_automat( nea1 );
         R1    = path_loop( LEERWORT, nea2, R1 );
         nea2  = loesche_automat( nea2 );
         prewp = loesche_pas_pre( pas, prewp );
         R1    = minimiere_wortpaar( R1 );

         neu_zeit  = clock_x();
         zeit_diff = neu_zeit - alt_zeit;
         alt_zeit  = neu_zeit;
         if ( zeit_diff < 0 )
         {
            turn++;
            zeit_diff += MAXTIME;
         }

         fprintf( outfile, "%10.3f :: iducp-Test %4d mit ( %10s , %10s )\n",
                            zeit_diff, anz, idu->links, idu->rechts );
         ausgabe_regelsystem( outfile, R1, grenze );
      }
      zeit_diff = turn * MAXTIME;
      zeit_diff += clock_x();
      fprintf( outfile, "\n\nverbrauchte CPU-Zeit : %10.3f\n", zeit_diff );
      fprintf( outfile,     "Anzahl der Daten     : " );
      for ( i = 1; i < 10; i++ )
         fprintf( outfile, "%d  ", daten[i] );
      fprintf( outfile, "\n\n" );

      revdom = loesche_automat( revdom );
      irr    = loesche_automat( irr );
      subwp  = loesche_pas_sub( pas, subwp );
      iducp  = loesche_regelsystem( iducp );
      loop   = loop + 1;

   } /* while R1 */ 

   alfwp = loesche_regelsystem( alfwp );
   pas   = loesche_automat( pas );
   dom   = loesche_automat( dom );

   return( R0 );

} /*** schwache_vervollstaendigung ***/

struct wortpaar *inverse_buchstaben( sigma, R0 )
   struct alphabet   *sigma;
   struct wortpaar   *R0;

   /* berechnung von invers-kandidaten irreduzibler buchstaben ( modulo eines
      reduzierten monad. systems R0 ) aus sigma, vgl. #8 p.108 
      - da sich die reiehenfolge der wortpaare aendern kann, muss neue liste
      retour gehen */
{
   int              groesse_regelsystem(), groesse_alphabet(), anzsigma,
                    anzinv, anzregel, anzloop, maxloop, i, j, k;
   struct alphabet  *finde_alphabet(), *sig1, *sig2;
   struct wortpaar  *loesche_regelsystem(), *queue, *queueende, *altqueue, *R1;

   /* in jedem durchlauf von R muss mind. ein kandidat gefunden werden, daher
      ist maxloop eine obere grenze fuer die anzahl betrachteter regeln,
      momentan unbrauchbare regeln kommen zunaechst ans ende */

   anzinv   = 0;
   anzloop  = 0;
   anzregel = groesse_regelsystem( R0 );
   anzsigma = groesse_alphabet( sigma );
   maxloop  = ( ( anzregel + 1 ) * anzregel ) / 2;

   /* queue zeigt auf die naechst zu betrachtende regel, altqueue zeigt auf
      die regel vor queue, regelende zeigt auf die letzte regel in der liste */

   altqueue = NULL;
   queue    = R0;
   R1       = R0;
   for ( queueende = R0;
         queueende->naechster != NULL;
         queueende = queueende->naechster ) /* nix */;

   /* wiederhole ... bis zu jedem buchstaben ein kandidat
      gefunden wurde, bzw. bis fehler auftritt */
   while (( anzinv < anzsigma )&&( queue != NULL )&&( anzloop < maxloop ))
   {
      /* 1.fall |l|=1: reduzibler buchstabe, bei reduziertem system einziges
         auftreten dieses buchstabens, man muss keinen kandidaten bestimmen */
      if ( queue->links[1] == '\0' )
      {
         anzinv   = anzinv + 1;
         altqueue = queue;
         queue    = queue->naechster;
      }
      /* 2.fall spezielle regel: l=xay --> a.invers=yx */
      else if ( queue->rechts[0] == LEERWORT )
      {
         for ( i = 0; queue->links[i] != '\0'; i++ )
         {
            /* existiert schon ein kandidat zu l[i] ? */
            sig1 = finde_alphabet( sigma, queue->links[i] );
            if ( sig1->invers[0] == LEERWORT )
            {
               for ( j = 0, k = i + 1; queue->links[k] != '\0'; j++, k++ )
                  sig1->invers[j] = queue->links[k];
               for ( k = 0; k < i; j++, k++ )
                  sig1->invers[j] = queue->links[k];
               sig1->invers[j] = '\0';

               anzinv = anzinv + 1;
            }

         } /* for */

         altqueue = queue;
         queue    = queue->naechster;
      } /* else if */
      else
      {
         sig2 = finde_alphabet( sigma, queue->rechts[0] );
         /* 3.fall (l,r)=(xay,b), b.invers bestimmt --> a.invers=yb.inversx */
         if ( sig2->invers[0] != LEERWORT )
         {
            for ( i = 0; queue->links[i] != '\0'; i++ )
            {
               /* existiert schon ein kandidat zu l[i] ? */
               sig1 = finde_alphabet( sigma, queue->links[i] );
               if ( sig1->invers[0] == LEERWORT )
               {
                  for ( j = 0, k = i + 1; queue->links[k] != '\0'; j++, k++ )
                     sig1->invers[j] = queue->links[k];
                  for ( k = 0; (sig2->invers[k]!='\0')&&(j<MAXLEN); j++, k++ )
                     sig1->invers[j] = sig2->invers[k];
                  for ( k = 0; ( k < i )&&( j<MAXLEN ); j++, k++ )
                     sig1->invers[j] = queue->links[k];

                  if ( j == MAXLEN )
                  {
                     printf( "maximale Wortlaenge ueberschritten -" );
                     printf( "P R O G R A M M A B B R U C H ! ! !\n" );
                     exit( 0 );
                  }
                  sig1->invers[j] = '\0';
                  anzinv   = anzinv + 1;
               } /* if */
            } /* for */

            altqueue = queue;
            queue    = queue->naechster;
         } /* if */
         else 
         {
            for ( i = 0, k = 0; queue->links[i] != '\0'; i++ )
            {
               sig2 = finde_alphabet( sigma, queue->links[i] );
               if ( sig2->invers[0] != LEERWORT )
                  k = k + 1;
            }
            if ( i == k )
            {
               /* 4.fall (l,r)=(l[1]...l[k],a), l[i].invers bestimmt */ 
               /* --> a.invers=l[k].invers ... l[1].invers */
               sig1 = finde_alphabet( sigma, queue->rechts[0] );
               for ( i = k-1, j = 0; i >= 0; i-- )
               {
                  sig2 = finde_alphabet( sigma, queue->links[i] );
                  for ( k = 0; sig2->invers[k] != '\0'; k++, j++ )
                     sig1->invers[j] = sig2->invers[k];
               }
               sig1->invers[j] = '\0';
               anzinv          = anzinv + 1;
               altqueue        = queue;
               queue           = queue->naechster;
            }
            /* 5.fall l.invers und r.invers nicht bestimmt --> regel ans ende */
            else if ( altqueue != NULL )
            {
               altqueue->naechster  = queue->naechster;
               queue->naechster     = NULL;
               queueende->naechster = queue;
               queueende            = queueende->naechster;
               queue                = altqueue->naechster;
            }
            else
            {
               queueende->naechster = queue;
               queue                = queue->naechster;
               queueende            = queueende->naechster;
               queueende->naechster = NULL;
               R1                   = queue;
            }

         } /* else */

      } /* else */

      anzloop = anzloop + 1;

   } /* while */

   if ( anzinv < anzsigma )
   {
      printf( "Wortersetzungssystem ist keine Gruppe !!!\n ");
      printf( "P R O G R A M M A B B R U C H ! ! !\n" );
      exit( 0 );
   }
  
   return( R1 );

} /*** inverse_buchstaben ***/

int groesse_alphabet( sigma )
   struct alphabet   *sigma;
{
   int               erg;
   struct alphabet   *sig;

   for ( sig = sigma, erg = 0; sig != NULL; sig = sig->naechster, erg++ )
      /* nix */;
   return( erg );
} /*** groesse_alphabet ***/

int groesse_regelsystem( R0 )
   struct wortpaar   *R0;
{
   int               erg;
   struct wortpaar   *reg;

   for ( reg = R0, erg = 0; reg != NULL; reg = reg->naechster, erg++ )
      /* nix */;
   return( erg );
} /*** groesse_regelsystem ***/


struct alphabet *bestimme_alphabet( R0 )
   struct wortpaar   *R0;
{
   char              ch, str[MAXLEN];
   int               i;
   struct alphabet   *finde_alphabet(), *mache_alphabet(), *sigma, *sig;
   struct wortpaar   *reg;

   reg    = R0;
   sigma  = NULL;
   str[0] = LEERWORT;
   str[1] = '\0';

   while ( reg != NULL )
   {
      for ( i = 0; reg->links[i] != '\0'; i++ )
      {
         ch  = reg->links[i];
         sig = finde_alphabet( sigma, ch );

         if (( sig == NULL )&&( ch != LEERWORT ))
            sigma = mache_alphabet( ch, str, sigma );
      } /* for */

      ch  = reg->rechts[0];
      sig = finde_alphabet( sigma, ch );

      if (( sig == NULL )&&( ch != LEERWORT ))
         sigma = mache_alphabet( ch, str, sigma );

      reg = reg->naechster;
   }

   return( sigma );

} /*** bestimme_alphabet ***/

struct automat *nachfolger_automat( nea, dom, R0 )
   struct automat    *nea, *dom;
   struct wortpaar   *R0;
{
   char                 ch;
   int                  ergaenze_kanten(), erg;
   struct kante         *finde_kante_mb(), *wurkan, *kan1, *kan2;
   struct knoten        *knodum, *kno1, *kno2;
   struct knotenebene   *mache_knotenebene(), *loesche_knotenebene(), *ke;
   struct knotenliste   *mache_knotenliste(), *loesche_knotenliste(), 
                        *liste, *klzyk, *kl1, *kl2;
   struct stack         *mache_stack(), *loesche_stack(), *stack;
   struct wortpaar      *finde_wortpaar(), *wopa;

   if ( nea == NULL ) return( nea );

   /* lasse kurzfristig alle loops an der dom-wurzel im hintergrund
      verschwinden, diese loops stehen am anfang der dom-wurzel-kanten */
   wurkan = dom->wurzel->kante;
   while ( dom->wurzel->kante->knoten == dom->wurzel )
      dom->wurzel->kante = dom->wurzel->kante->naechster;

   /* falls es nur einen nea-knoten gibt, dupliziere nea-alleknoten */
   if ( nea->alleknoten->naechster == NULL )
      nea->alleknoten = mache_knotenliste( nea->alleknoten->keyknoten,
                                   nea->alleknoten->knoten, nea->alleknoten );

   /* schliesse nea-alleknoten zu einem zyklus */
   for ( liste = nea->alleknoten; liste != NULL; liste = liste->naechster )
      klzyk = liste;
   klzyk->naechster = nea->alleknoten;
   liste            = klzyk;
   ke               = NULL;
   kl1              = NULL;
   stack            = NULL;
   knodum           = NULL;

   /* gehe zyklisch alle knoten des automaten durch, merke an welchem
      eine veraenderung geschah, einmal muss ein zyklus ohne auswirkungen
      abgearbeitet worden sein */
   do
   {
      stack = mache_stack( dom->wurzel, dom->wurzel->kante, stack );
      kl1   = mache_knotenliste( liste->keyknoten, knodum, kl1 );
      ke    = mache_knotenebene( stack->knoten, kl1, ke );
      erg   = 0;

      /* gehe alle pfade in dom ab dom-wurzel, finde alle entsprechenden pfade
         in nea ab liste-keyknoten, diese erreichten knoten werden in 
         ebenenweise abgespeichert, wird ein akzeptor in dom erreicht, so
         ergaenze anhand der aktuellen ebene die kanten an liste-keyknoten */

      while ( stack != NULL )
      {
         kno1 = stack->knoten;
         kan1 = stack->kante;

         if ( kan1 == NULL )
         {
            if ( kno1->akzept == 1 )
            {
               wopa = finde_wortpaar( R0, kno1 );
               for ( kl1 = ke->knotenliste; kl1 != NULL; kl1 = kl1->naechster )
               {
                  kno2 = kl1->keyknoten;
                  /* es gibt einen pfad von liste-keyknoten 
                     nach kno2 fuer wopa-links */
                  erg = erg + ergaenze_kanten( wopa->rechts[0], kno2, liste );
               }
            }
            /* entferne oberstes stackelement und oberste ebene */
            while ( ke->knotenliste != NULL )
               ke->knotenliste = loesche_knotenliste( ke->knotenliste, 
                                         ke->knotenliste->keyknoten );
            ke    = loesche_knotenebene( ke, ke->keyknoten );
            stack = loesche_stack( stack );
            if ( stack != NULL )
               stack->kante = stack->kante->naechster;

         } /* if kan1 */

         else
         {
            ch  = kan1->buchstabe;
            kl2 = NULL;
            /* finde alle nea-knoten, die von einem ke-keyknoten mit ch 
               erreichbar sind, lege sie in kl2 ab, kl2 wird die naechst
               hoehere ebene */
            for ( kl1 = ke->knotenliste; kl1 != NULL; kl1 = kl1->naechster )
            {
               kan2 = finde_kante_mb( kl1->keyknoten->kante, ch );
               while ( kan2 != NULL )
               {
                  kno2 = kan2->knoten;
                  if ( finde_knotenliste( kl2, kno2 ) == NULL )
                     kl2 = mache_knotenliste( kno2, knodum, kl2 );
                  kan2 = kan2->naechster;
                  kan2 = finde_kante_mb( kan2, ch );
               }
            }
            /* erste kante am dom-knoten kan1-knoten ist der fail-uebergang */
            stack = mache_stack( kan1->knoten,
                                 kan1->knoten->kante->naechster, stack );
            ke    = mache_knotenebene( stack->knoten, kl2, ke );

         } /* else */

      } /* while stack */

      /* gab es eine aenderung an liste-keyknoten, so beginne suche von vorn */
      if ( erg > 0 )
         klzyk = liste;

      liste = liste->naechster;

   } while ( liste != klzyk );

   /* trenne ring an klzyk auf */
   nea->alleknoten  = klzyk->naechster;
   klzyk->naechster = NULL;

   /* falls es nur einen nea-knoten gibt, restauriere nea-alleknoten */
   if ( nea->alleknoten->keyknoten == nea->alleknoten->naechster->keyknoten )
      nea->alleknoten = loesche_knotenliste( nea->alleknoten,
                                             nea->alleknoten->keyknoten );
   /* restauriere die dom-wurzel */
   dom->wurzel->kante = wurkan;

   return( nea );

} /*** nachfolger_automat ***/

struct automat *wort_automat( wort, nea )
   char             wort[MAXLEN];
   struct automat   *nea;
{
   int                  i;
   struct kante         *mache_kante(), *kante;
   struct knoten        *mache_knoten(), *altkn, *neukn, *wurzel;
   struct knotenliste   *mache_knotenliste();

   if ( nea == NULL ) return( nea );

   altkn  = NULL;
   kante  = NULL;
   neukn  = wurzel = mache_knoten( 0, 0, kante );
   nea->alleknoten = mache_knotenliste( wurzel, altkn, nea->alleknoten );

   for ( i = 0; wort[i+1] != '\0'; i++ )
   {
      altkn           = neukn;
      neukn           = mache_knoten( 0, 0, kante );
      altkn->kante    = mache_kante( wort[i], neukn, altkn->kante );
      altkn           = NULL;
      nea->alleknoten = mache_knotenliste( neukn, altkn, nea->alleknoten );

   } /* for */

   neukn->kante = mache_kante( wort[i], nea->wurzel, neukn->kante );
   nea->wurzel  = wurzel;

   return( nea );

} /*** wort_automat ***/

struct automat *automat_wort( wort, nea )
   char             wort[MAXLEN];
   struct automat   *nea;
{
   int                  i;
   struct kante         *mache_kante(), *kante;
   struct knoten        *mache_knoten(), *altkn, *neukn, *wurzel;
   struct knotenliste   *mache_knotenliste(), *kl;

   if ( nea == NULL ) return( nea );

   kante  = NULL;
   altkn  = NULL;
   neukn  = wurzel = mache_knoten( 0, 0, kante );
   nea->alleknoten = mache_knotenliste( wurzel, altkn, nea->alleknoten );

   for ( kl = nea->alleknoten; kl != NULL; kl = kl->naechster )
   {
      neukn = kl->keyknoten;
      if ( neukn->akzept == 1 )
      {
         neukn->kante  = mache_kante( wort[0], wurzel, neukn->kante );
         neukn->akzept = 0;
      }

   } /* for kl */

   neukn = wurzel;

   for ( i = 1; wort[i] != '\0'; i++ )
   {
      altkn           = neukn;
      neukn           = mache_knoten( 0, 0, kante );
      altkn->kante    = mache_kante( wort[i], neukn, altkn->kante );
      altkn           = NULL;
      nea->alleknoten = mache_knotenliste( neukn, altkn, nea->alleknoten );

   } /* for i */

   neukn->akzept = 1;

   return( nea );

} /*** automat_wort ***/

int ergaenze_kanten( buchstabe, kno, kl )
   char                 buchstabe;
   struct knoten        *kno;
   struct knotenliste   *kl;

   /* werden zusaetzliche kanten an kl->keyknoten angefuegt,
      so gebe 1 retour */
{
   char            ch;
   int             erg;
   struct kante    *finde_kante_mb(), *mache_kante(), *kante, *kan;
   struct knoten   *knoten;

   erg    = 0;
   knoten = kl->keyknoten;
   ch     = buchstabe;

   if ( ch != LEERWORT )
   {
      /* kommt man mit ch von knoten nach kno ? */
      kante = knoten->kante;
      if (( kante->knoten != kno )||( kante->buchstabe != ch ))
      do
      {
         kante = kante->naechster;
         kante = finde_kante_mb( kante, ch );
      }
      while (( kante != NULL )&&( kante->knoten != kno ));

      /* existiert die kante nicht, so mach sie */
      if ( kante == NULL )
      {
         knoten->kante = mache_kante( ch, kno, knoten->kante );
         erg           = 1;
      }
   } /* if ch */

   else if ( kno != knoten )
   {
      /* existiert der epsilonuebergang noch nicht, so vereinige die kanten
         der beiden knoten */

      kan = kno->kante;
      while ( kan != NULL )
      {
         kante = knoten->kante;
         ch    = kan->buchstabe;
         if (( kante->knoten != kan->knoten )||( kante->buchstabe != ch ))
         do
         {
            kante = kante->naechster;
            kante = finde_kante_mb( kante, ch );
         }
         while (( kante != NULL )&&( kante->knoten != kan->knoten ));

         if ( kante == NULL )
         {
            knoten->kante = mache_kante( ch, kan->knoten, knoten->kante );
            erg           = 1;
         }
         kan = kan->naechster; 
        
      } /* while kno->kante */

      if ( kno->akzept == 1 )
         knoten->akzept = 1;

   } /* else */

   return ( erg );

} /*** ergaenze_kanten ***/

