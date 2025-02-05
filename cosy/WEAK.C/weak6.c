#include <time.h>
#include <sys/time.h>
#include <sys/timeb.h>
#include <sys/types.h>

int get_name( datei, mask )
   char datei[MAXLEN];
   char mask[MAXLEN];
{

   /***********************************************************************/
   /**                                                                   **/
   /** description : new_prot_name liefert einen neuen protokolldatei-   **/
   /** -----------   namen. aufbau : mask_dd.mm.yy_hh.mm.rul      .      **/
   /**                                                                   **/
   /***********************************************************************/

   char        name[MAXLEN];
   int         len;
   time_t      *ptloc, tloc;
   struct tm   *ptm;

   ptloc  = ( time_t* )malloc( sizeof( time_t ) );
   tloc   = time( ptloc );
   ptm    = localtime( ptloc );
   len    = sizeof( "_dd.mm.yy_hh.mm.rul" );
   strftime( name, len, "_%d.%m.%y_%H.%M.rul", ptm );
   name[len] = '\0';
   sprintf( datei, "%s%s", mask, name );

   return( len );

}  /*get_name*/

struct wortpaar *eingabe_regelsystem()
{
   char              links[MAXLEN], rechts[MAXLEN];
   int               get_name(), i, anz;
   struct knoten     *knodum;
   struct wortpaar   *mache_wortpaar(), *R0;

   printf( "\nSoll das zu bearbeitende Regelsystem aus einem File gelesen " ); 
   printf( "werden ?\n" ); 
   printf( "Wenn ja, dann gebe bitte den Dateinamen an ( %c sonst ) \n ",
            LEERWORT ); 
   printf( "\n   Datei : " ); 
   scanf( "%s", indatei );

   R0     = NULL;
   knodum = NULL;

   if ( indatei[0] == LEERWORT )
   {
      get_name( indatei, "weak_in" );
      infile = fopen( indatei, "w" );

      printf( "\nWieviele Regeln willst Du eingeben : " );
      scanf( "%d", &anz );

      fprintf( infile, "nr:%10d%ccr\n", anz, SEMIKOLON );

      for ( i = 1; i <= anz; i++ )
      {
         printf( "\n %3d. Regel linke Seite  : ", i );
         scanf( "%s", links );
         printf( " %3d. Regel rechte Seite : ", i );
         scanf( "%s", rechts );
         R0 = mache_wortpaar( links, rechts, knodum, R0 );
         if ( rechts[0] == LEERWORT )
            rechts[0] = '\0';
         fprintf( infile, "%s%c\n%s%c\n", links, SLASH, rechts, SEMIKOLON );
      }
      printf( "\nEingabe abgespeichert unter : %s\n", indatei );
      fclose( infile );
   }
   else
   {
      infile = fopen( indatei, "r" );
      fscanf( infile, "%s %d %s", links, &anz, rechts );
      for ( i = 0; i < anz; i++ )
      {
         fscanf( infile, "%s", links );
         fscanf( infile, "%s", rechts );
         if ( rechts[0] == SEMIKOLON )
         {
            rechts[0] = LEERWORT;
            rechts[1] = '\0';
         }
         else if ( rechts[1] == SEMIKOLON )
            rechts[1] = '\0';
         else
         {
            printf( "\n\n\007Regel %d ist nicht monadisch !\n\n", i );
            exit(0);
         }
         links[ strlen(links) - 1 ] = '\0';
         R0 = mache_wortpaar( links, rechts, knodum, R0 );
      }
      fclose( infile );
   }

   return( R0 );

} /*** eingabe_regelsystem ***/

int ausgabe_regelsystem( file, R0, grenze )
   FILE              *file;
   struct wortpaar   *R0, *grenze;

   /* ausgabewert ist die anzahl der regeln unter R0 bis grenze */
{
   int              erg;
   struct wortpaar  *reg;

   erg = 0;
   reg = R0;

   while ( ( reg != grenze ) && ( reg != NULL ) )
   {
      erg = erg + 1;
      if ( erg & 1 )
         fprintf( file, "\n" );
      fprintf( file, "%4d:%10s --> %-10s", erg, reg->links, reg->rechts );
      reg = reg->naechster;
   }
   if ( erg > 0 )
      fprintf( file, "\n\n" );

   return( erg );

} /*** ausgabe_regelsystem ***/

struct wortpaar *wp_bubbel( R )
   struct wortpaar   *R;
{
   struct wortpaar   *X, *Y, *Z, *S;
   int               groesser(), gr;

   if ( R == NULL ) return( R );

   S            = R;
   R            = R->naechster;
   S->naechster = NULL;

   while ( R != NULL )
   {
      X  = R;
      R  = R->naechster;
      Y  = S;
      Z  = S;
      gr = groesser( X->links, Y->links );
      while ( gr > 0 )
      {
         Z = Y;
         Y = Y->naechster;
         if ( Y != NULL )
            gr = groesser( X->links, Y->links );
         else
            gr = 0;
      }
      if ( Y != Z )
      {
         Z->naechster = X;
         X->naechster = Y;
      }
      else
      {
         X->naechster = S;
         S            = X;
      }
   }
   return( S );

} /*** wp_bubbel ***/

struct wortpaar *minimiere_wortpaar( iducp )
   struct wortpaar   *iducp;

{
   struct wortpaar   *idu, *paar, *loesche_wortpaar();
   char              dummy[MAXLEN];
   int               groesser();

   idu = iducp;
   while ( idu != NULL )
   {
      if ( groesser( idu->rechts, idu->links ) > 0 )
      {
         (void)strcpy( dummy, idu->links );
         (void)strcpy( idu->links, idu->rechts );
         (void)strcpy( idu->rechts, dummy );
      }
      paar = iducp;
      while ( paar != idu )
      {
         if ( ( groesser( idu->links, paar->links ) == 0 ) &&
              ( groesser( idu->rechts, paar->rechts ) == 0 ) )
         {
            iducp = loesche_wortpaar( iducp, paar );
            paar  = idu;
         }
         else paar = paar->naechster;
      }
      idu = idu->naechster;
   }
   return( iducp );

}  /*** minimiere_wortpaar ***/


double clock_x()
{
   /***********************************************************************/
   /**                                                                   **/
   /** description : clock liefert die verbrauchte cpu-zeit              **/
   /** -----------   in sekunden.                                        **/
   /**                                                                   **/
   /***********************************************************************/

   double   tcpu;

   tcpu = (double)clock() / 1000000.0;
   return( tcpu );
}

int ausgabe_automat( nea )
   struct automat   *nea;
{
   char                 mit;
   int                  diff, erg, von, nach, ind1, ind2, akz1, akz2;
   struct kante         *kan;
   struct knotenliste   *kl;

   if ( nea == NULL ) return( 0 );

   erg = 0;

   (void)printf( "ind akz von  mit nach ind akz     " );
   (void)printf( "ind akz von  mit nach ind akz\n" );
   diff = (int)nea->wurzel;

   for ( kl = nea->alleknoten; kl != NULL; kl = kl->naechster )
   {
      ind1 = kl->keyknoten->index;
      akz1 = kl->keyknoten->akzept;
      von  = (int)kl->keyknoten - diff;
      von  = von/24;
      for ( kan = kl->keyknoten->kante; kan != NULL; kan = kan->naechster )
      {
         if ( kan->knoten != NULL )
         {
            ind2 = kan->knoten->index;
            akz2 = kan->knoten->akzept;
            mit  = kan->buchstabe;
            nach = (int)kan->knoten - diff;
            nach = nach/24;
            (void)printf( "%-3d %-3d %-5d %c %5d %3d %3d     ",
                         ind1, akz1, von, mit, nach, ind2, akz2 );
         }
         else
         {
            mit  = kan->buchstabe;
            (void)printf( "%-3d %-3d %-5d %c       ", ind1, akz1, von, mit );
         }
         if ( erg & 1 )
            (void)printf( "\n" );
         erg++;

      } /* for kan */

   } /* for kl */

   if ( erg > 10 )
      printf( "\nDas waren %d Uebergaenge !!!\n" , erg );                  
   return( diff );

} /*** ausgabe_automat ***/

