struct alphabet *finde_alphabet( alphabet, buchstabe )
   struct alphabet   *alphabet;
   char              buchstabe;
{
   struct alphabet   *x_alphabet;

   x_alphabet = alphabet;
   while (( x_alphabet != NULL )&&( x_alphabet->buchstabe != buchstabe ))
      x_alphabet = x_alphabet->naechster;

   return( x_alphabet );

} /*** finde_alphabet ***/

struct kante *finde_kante_mb( kante, buchstabe )
   struct kante   *kante;
   char           buchstabe;
{
   struct kante   *x_kante;

   x_kante = kante;
   while (( x_kante != NULL )&&( x_kante->buchstabe != buchstabe ))
      x_kante = x_kante->naechster;
   return( x_kante );
} /*** finde_kante_mb ***/

struct kante *finde_kante_mk( kante, knoten )
   struct kante    *kante;
   struct knoten   *knoten;
{
   struct kante   *x_kante;

   x_kante = kante;
   while (( x_kante != NULL )&&( x_kante->knoten != knoten ))
      x_kante = x_kante->naechster;
   return( x_kante );
} /*** finde_kante_mk ***/

struct knotenebene *finde_knotenebene( knotenebene, keyknoten )
   struct knotenebene   *knotenebene;
   struct knoten        *keyknoten;
{
   struct knotenebene   *x_knotenebene;

   x_knotenebene = knotenebene;
   while (  ( x_knotenebene != NULL )
          &&( x_knotenebene->keyknoten != keyknoten ))
      x_knotenebene = x_knotenebene->naechster;
   return( x_knotenebene );
} /*** finde_knotenebene ***/

struct knotenkubus *finde_knotenkubus( knotenkubus, keyknoten )
   struct knotenkubus   *knotenkubus;
   struct knoten        *keyknoten;
{
   struct knotenkubus   *x_knotenkubus;

   x_knotenkubus = knotenkubus;
   while (  ( x_knotenkubus != NULL )
          &&( x_knotenkubus->keyknoten != keyknoten ))
      x_knotenkubus = x_knotenkubus->naechster;
   return( x_knotenkubus );
} /*** finde_knotenkubus ***/

struct knotenliste *finde_knotenliste( knotenliste, keyknoten )
   struct knotenliste   *knotenliste;
   struct knoten        *keyknoten;
{
   struct knotenliste   *x_knotenliste;

   x_knotenliste = knotenliste;
   while (  ( x_knotenliste != NULL )
          &&( x_knotenliste->keyknoten != keyknoten ))
      x_knotenliste = x_knotenliste->naechster;
   return( x_knotenliste );
} /*** finde_knotenliste ***/

struct wortpaar *finde_wortpaar( wortpaar, akzept )
   struct wortpaar   *wortpaar;
   struct knoten     *akzept; 
{
   struct wortpaar   *x_wortpaar;

   x_wortpaar = wortpaar;
   while (( x_wortpaar != NULL )&&( x_wortpaar->akzept != akzept ))
      x_wortpaar = x_wortpaar->naechster;
   return( x_wortpaar );
} /*** finde_wortpaar ***/

struct alphabet *mache_alphabet( buchstabe, invers, naechster )
   char              buchstabe, invers[MAXLEN];
   struct alphabet   *naechster;
{
   struct alphabet   *x_alphabet;

   if ( freie_alphabet == NULL )
   {
      x_alphabet = ( struct alphabet* )malloc( sizeof( struct alphabet ) );
      speicherplatz += sizeof( struct alphabet );
      daten[1]++;
   }
   else
   {
      x_alphabet     = freie_alphabet;
      freie_alphabet = x_alphabet->next;
   }

   if ( x_alphabet == NULL )
   {
      (void)printf( "Speicherplatz reicht nicht aus - " );
      (void)printf( "P R O G R A M M A B B R U C H ! ! ! \n" );
      exit(0);
   }
   (void)strcpy( x_alphabet->invers, invers );
   x_alphabet->buchstabe = buchstabe;
   x_alphabet->naechster = naechster;
   x_alphabet->next      = NULL;

   return( x_alphabet );
} /*** mache_alphabet ***/

struct automat *mache_automat()
{
   struct automat       *x_automat;

   if ( freie_automat == NULL )
   {
      x_automat = ( struct automat* )malloc( sizeof( struct automat ) );
      speicherplatz += sizeof( struct automat );
      daten[2]++;
   }
   else
   {
      x_automat = freie_automat;
      freie_automat = x_automat->next;
   }

   if ( x_automat == NULL )
   {
      (void)printf( "Speicherplatz reicht nicht aus - " );
      (void)printf( "P R O G R A M M A B B R U C H ! ! ! \n" );
      exit(0);
   }
   x_automat->wurzel     = NULL;
   x_automat->alleknoten = NULL;
   x_automat->next       = NULL;

   return( x_automat );
} /*** mache_automat ***/

struct kante *mache_kante( buchstabe, knoten, naechster )
   char            buchstabe;
   struct knoten   *knoten;
   struct kante    *naechster;
{
   struct kante   *x_kante;
   int            i;

   if ( freie_kante == NULL )
   {
      for ( i = 0; i < 20000; i++ )
      {
         x_kante = ( struct kante* )malloc( sizeof( struct kante ) );
         x_kante->naechster = freie_kante;
         freie_kante = x_kante;
         daten[3]++;
      }
      speicherplatz += sizeof( struct kante );
   }
   x_kante     = freie_kante;
   freie_kante = x_kante->naechster;

   if ( x_kante == NULL )
   {
      (void)printf( "Speicherplatz reicht nicht aus - " );
      (void)printf( "P R O G R A M M A B B R U C H ! ! ! \n" );
      exit(0);
   }
   x_kante->buchstabe = buchstabe;
   x_kante->knoten    = knoten;
   x_kante->naechster = naechster;

   return( x_kante );
} /*** mache_kante ***/

struct knoten *mache_knoten( akzept, index, kante )
   int            akzept, index;
   struct kante   *kante;
{
   struct knoten   *x_knoten;
   int             i;
   if ( freie_knoten == NULL )
   {
      for ( i = 0; i < 2000; i++ )
      {
         x_knoten = ( struct knoten* )malloc( sizeof( struct knoten ) );
         x_knoten->next = freie_knoten;
         freie_knoten   = x_knoten;
         daten[4]++;
      }
      speicherplatz += sizeof( struct knoten );
   }
   x_knoten = freie_knoten;
   freie_knoten = x_knoten->next;

   if ( x_knoten == NULL )
   {
      (void)printf( "Speicherplatz reicht nicht aus - " );
      (void)printf( "P R O G R A M M A B B R U C H ! ! ! \n" );
      exit(0);
   }
   x_knoten->akzept = akzept;
   x_knoten->index  = index;
   x_knoten->kante  = kante;
   x_knoten->next   = NULL;

   return( x_knoten );
} /*** mache_knoten ***/

struct knotenebene *mache_knotenebene( keyknoten, knotenliste, knotenebene )
   struct knoten        *keyknoten;
   struct knotenliste   *knotenliste;
   struct knotenebene   *knotenebene;
{
   struct knotenebene   *x_knotenebene;

   if ( freie_knotenebene == NULL )
   {
      x_knotenebene = (struct knotenebene*)malloc(sizeof(struct knotenebene));
      speicherplatz += sizeof( struct knotenebene );
      daten[5]++;
   }
   else
   {
      x_knotenebene     = freie_knotenebene;
      freie_knotenebene = x_knotenebene->naechster;
   }

   if ( x_knotenebene == NULL )
   {
      (void)printf( "Speicherplatz reicht nicht aus - " );
      (void)printf( "P R O G R A M M A B B R U C H ! ! ! \n" );
      exit(0);
   }
   x_knotenebene->keyknoten   = keyknoten;
   x_knotenebene->knotenliste = knotenliste;
   x_knotenebene->naechster   = knotenebene;

   return( x_knotenebene );
} /*** mache_knotenebene ***/

struct knotenkubus *mache_knotenkubus( keyknoten, knotenebene, knotenkubus )
   struct knoten        *keyknoten;
   struct knotenebene   *knotenebene;
   struct knotenkubus   *knotenkubus;
{
   struct knotenkubus   *x_knotenkubus;

   if ( freie_knotenkubus == NULL )
   {
      x_knotenkubus = (struct knotenkubus*)malloc(sizeof( struct knotenkubus ));
      speicherplatz += sizeof( struct knotenkubus );
      daten[6]++;
   }
   else
   {
      x_knotenkubus     = freie_knotenkubus;
      freie_knotenkubus = x_knotenkubus->naechster;
   }

   if ( x_knotenkubus == NULL )
   {
      (void)printf( "Speicherplatz reicht nicht aus - " );
      (void)printf( "P R O G R A M M A B B R U C H ! ! ! \n" );
      exit(0);
   }
   x_knotenkubus->keyknoten   = keyknoten;
   x_knotenkubus->knotenebene = knotenebene;
   x_knotenkubus->naechster   = knotenkubus;

   return( x_knotenkubus );
} /*** mache_knotenkubus ***/

struct knotenliste *mache_knotenliste( keyknoten, knoten, knotenliste )
   struct knoten        *keyknoten, *knoten;
   struct knotenliste   *knotenliste;
{
   struct knotenliste   *x_kl;
   int                  i;

   if ( freie_knotenliste == NULL )
   {
      for ( i = 0; i < 2000; i++ )
      {
         x_kl = ( struct knotenliste* )malloc( sizeof( struct knotenliste ) );
         x_kl->naechster = freie_knotenliste;
         freie_knotenliste = x_kl;
         daten[7]++;
      }
      speicherplatz += sizeof( struct knotenliste );
   }
   x_kl              = freie_knotenliste;
   freie_knotenliste = x_kl->naechster;

   if ( x_kl == NULL )
   {
      (void)printf( "Speicherplatz reicht nicht aus - " );
      (void)printf( "P R O G R A M M A B B R U C H ! ! ! \n" );
      exit(0);
   }
   x_kl->keyknoten = keyknoten;
   x_kl->knoten    = knoten;
   x_kl->naechster = knotenliste;

   return( x_kl );
} /*** mache_knotenliste ***/

struct stack *mache_stack( knoten, kante, stack )
   struct knoten   *knoten;
   struct kante    *kante;
   struct stack    *stack;
{
   struct stack   *x_stack;

   if ( freie_stack == NULL )
   {
      x_stack = ( struct stack* )malloc( sizeof( struct stack ) );
      speicherplatz += sizeof( struct stack );
      daten[8]++;
   }
   else
   {
      x_stack     = freie_stack;
      freie_stack = x_stack->naechster;
   }

   if ( x_stack == NULL )
   {
      (void)printf( "Speicherplatz reicht nicht aus - " );
      (void)printf( "P R O G R A M M A B B R U C H ! ! ! \n" );
      exit(0);
   }
   x_stack->knoten    = knoten;
   x_stack->kante     = kante;
   x_stack->naechster = stack;

   return( x_stack );
} /*** mache_stack ***/

struct wortpaar *mache_wortpaar( links, rechts, akzept, naechster )
   char              links[MAXLEN], rechts[MAXLEN];
   struct knoten     *akzept;
   struct wortpaar   *naechster;
{
   struct wortpaar   *x_wortpaar;

   if ( freie_wortpaar == NULL )
   {
      x_wortpaar = ( struct wortpaar* )malloc( sizeof( struct wortpaar ) );
      speicherplatz += sizeof( struct wortpaar );
      daten[9]++;
   }
   else
   {
      x_wortpaar     = freie_wortpaar;
      freie_wortpaar = x_wortpaar->naechster;
   }

   if ( x_wortpaar == NULL )
   {
      (void)printf( "Speicherplatz reicht nicht aus - " );
      (void)printf( "P R O G R A M M A B B R U C H ! ! ! \n" );
      exit(0);
   }
   (void)strcpy( x_wortpaar->links, links );
   (void)strcpy( x_wortpaar->rechts, rechts );
   x_wortpaar->akzept    = akzept;
   x_wortpaar->naechster = naechster;

   return( x_wortpaar );
} /*** mache_wortpaar ***/

struct alphabet *loesche_alphabet( alphabet )
   struct alphabet   *alphabet;
{
   struct alphabet   *sig;

   while ( alphabet != NULL )
   {
      sig      = alphabet;
      alphabet = alphabet->naechster;
      if ( sig->next == NULL )
      {
         sig->next = freie_alphabet;
         freie_alphabet = sig;
      }
   }
   return( NULL );
} /*** loesche_alphabet ***/

struct automat *loesche_automat( x_automat )
   struct automat   *x_automat;
{
   struct knotenliste   *loesche_knotenliste();
   struct knoten        *loesche_knoten(), *dummy;

   if ( x_automat != NULL )
   {
      dummy = x_automat->wurzel = NULL;
      while( x_automat->alleknoten != NULL )
      {
         x_automat->alleknoten->keyknoten = loesche_knoten
                                         ( x_automat->alleknoten->keyknoten );
         x_automat->alleknoten = loesche_knotenliste
                                 ( x_automat->alleknoten, dummy );
      }
      if ( x_automat->next == NULL )
      {
         x_automat->next = freie_automat;
         freie_automat        = x_automat;
      }
   }
   return( NULL );
} /*** loesche_automat ***/

struct kante *loesche_kante_mb( kante, buchstabe )
   struct kante   *kante;
   char           buchstabe;
{
   struct kante   *x_kante, *y_kante;

   if ( kante != NULL )
   {
      x_kante = kante;
      while (( x_kante != NULL )&&( x_kante->buchstabe != buchstabe ))
      {
         y_kante = x_kante;
         x_kante = x_kante->naechster;
      }
      if ( x_kante == kante )
      {
         y_kante            = x_kante->naechster;
         x_kante->naechster = freie_kante;
         freie_kante        = x_kante;
      }
      else if ( x_kante != NULL )
      {
         y_kante->naechster = x_kante->naechster;
         y_kante            = kante;
         x_kante->naechster = freie_kante;
         freie_kante        = x_kante;
      }
      else  y_kante = kante;
   }
   else  y_kante = kante;
   return( y_kante );
} /*** loesche_kante_mb ***/

struct kante *loesche_kante_mk( kante, knoten )
   struct kante    *kante;
   struct knoten   *knoten;
{
   struct kante   *x_kante, *y_kante;

   if ( kante != NULL )
   {
      x_kante = kante;
      while (( x_kante != NULL )&&( x_kante->knoten != knoten ))
      {
         y_kante = x_kante;
         x_kante = x_kante->naechster;
      }
      if ( x_kante == kante )
      {
         y_kante            = x_kante->naechster;
         x_kante->naechster = freie_kante;
         freie_kante        = x_kante;
      }
      else if ( x_kante != NULL )
      {
         y_kante->naechster = x_kante->naechster;
         y_kante            = kante;
         x_kante->naechster = freie_kante;
         freie_kante        = x_kante;
      }
      else
         y_kante = kante;
   }
   else  y_kante = kante;
   return( y_kante );
} /*** loesche_kante_mk ***/

struct knoten *loesche_knoten( knoten )
   struct knoten   *knoten;
{
   struct kante   *loesche_kante_mb();

   if ( knoten != NULL )
   {
      while ( knoten->kante != NULL )
         knoten->kante = loesche_kante_mb
                         ( knoten->kante, knoten->kante->buchstabe );
      if ( knoten->next == NULL )
      {
         knoten->next = freie_knoten;
         freie_knoten = knoten;
      }
}
   return( NULL );
} /*** loesche_knoten ***/

struct knotenebene *loesche_knotenebene( knotenebene, keyknoten )
   struct knotenebene    *knotenebene;
   struct knoten         *keyknoten;
{
   struct knotenebene   *x_knotenebene, *y_knotenebene;

   if ( knotenebene != NULL )
   {
      x_knotenebene = knotenebene;
      while (  ( x_knotenebene != NULL )
             &&( x_knotenebene->keyknoten != keyknoten ))
      {
         y_knotenebene = x_knotenebene;
         x_knotenebene = x_knotenebene->naechster;
      }
      if ( x_knotenebene == knotenebene )
      {
         y_knotenebene            = x_knotenebene->naechster;
         x_knotenebene->naechster = freie_knotenebene;
         freie_knotenebene        = x_knotenebene;
      }
      else if ( x_knotenebene != NULL )
      {
         y_knotenebene->naechster = x_knotenebene->naechster;
         y_knotenebene            = knotenebene;
         x_knotenebene->naechster = freie_knotenebene;
         freie_knotenebene        = x_knotenebene;
      }
      else  y_knotenebene = knotenebene;
   }
   else  y_knotenebene = knotenebene;
   return( y_knotenebene );
} /*** loesche_knotenebene ***/

struct knotenkubus *loesche_knotenkubus( knotenkubus, keyknoten )
   struct knotenkubus    *knotenkubus;
   struct knoten         *keyknoten;
{
   struct knotenkubus   *x_knotenkubus, *y_knotenkubus;

   if ( knotenkubus != NULL )
   {
      x_knotenkubus = knotenkubus;
      while (  ( x_knotenkubus != NULL )
             &&( x_knotenkubus->keyknoten != keyknoten ))
      {
         y_knotenkubus = x_knotenkubus;
         x_knotenkubus = x_knotenkubus->naechster;
      }
      if ( x_knotenkubus == knotenkubus )
      {
         y_knotenkubus            = x_knotenkubus->naechster;
         x_knotenkubus->naechster = freie_knotenkubus;
         freie_knotenkubus        = x_knotenkubus;
      }
      else if ( x_knotenkubus != NULL )
      {
         y_knotenkubus->naechster = x_knotenkubus->naechster;
         y_knotenkubus            = knotenkubus;
         x_knotenkubus->naechster = freie_knotenkubus;
         freie_knotenkubus        = x_knotenkubus;
      }
      else  y_knotenkubus = knotenkubus;
   }
   else  y_knotenkubus = knotenkubus;
   return( y_knotenkubus );
} /*** loesche_knotenkubus ***/

struct knotenliste *loesche_knotenliste( knotenliste, keyknoten )
   struct knotenliste    *knotenliste;
   struct knoten         *keyknoten;
{
   struct knotenliste   *x_knotenliste, *y_knotenliste;

   if ( knotenliste != NULL )
   {
      x_knotenliste = knotenliste;
      while (  ( x_knotenliste != NULL )
             &&( x_knotenliste->keyknoten != keyknoten ))
      {
         y_knotenliste = x_knotenliste;
         x_knotenliste = x_knotenliste->naechster;
      }
      if ( x_knotenliste == knotenliste )
      {
         y_knotenliste            = x_knotenliste->naechster;
         x_knotenliste->naechster = freie_knotenliste;
         freie_knotenliste        = x_knotenliste;
      }
      else if ( x_knotenliste != NULL )
      {
         y_knotenliste->naechster = x_knotenliste->naechster;
         y_knotenliste            = knotenliste;
         x_knotenliste->naechster = freie_knotenliste;
         freie_knotenliste        = x_knotenliste;
      }
      else  y_knotenliste = knotenliste;
   }
   else  y_knotenliste = knotenliste;
   return( y_knotenliste );
} /*** loesche_knotenliste ***/

struct wortpaar *loesche_regelsystem( wortpaar_wurzel )
   struct wortpaar   *wortpaar_wurzel;
{
   struct wortpaar *loesche_wortpaar();

   while ( wortpaar_wurzel != NULL )
      wortpaar_wurzel = loesche_wortpaar( wortpaar_wurzel, wortpaar_wurzel );
   return( NULL );
} /*** loesche_regelsystem ***/

struct stack *loesche_stack( stack )
   struct stack   *stack;
{
   struct stack   *x_stack;

   if ( stack != NULL )
   {
      x_stack          = stack->naechster;
      stack->naechster = freie_stack;
      freie_stack      = stack;
   }
   else  x_stack = stack;
   return( x_stack );
} /*** loesche_stack ***/

struct wortpaar *loesche_wortpaar( wortpaar_wurzel, wortpaar )
   struct wortpaar   *wortpaar_wurzel, *wortpaar;
{
   struct wortpaar   *x_wortpaar, *y_wortpaar;

   if ( wortpaar != NULL )
   {
      x_wortpaar = wortpaar_wurzel;
      while (( x_wortpaar != NULL )&&( x_wortpaar != wortpaar ))
      {
         y_wortpaar = x_wortpaar;
         x_wortpaar = x_wortpaar->naechster;
      }
      if ( x_wortpaar == wortpaar_wurzel )
      {
         y_wortpaar            = x_wortpaar->naechster;
         x_wortpaar->naechster = freie_wortpaar;
         freie_wortpaar        = x_wortpaar;
      }
      else if ( x_wortpaar != NULL )
      {
         y_wortpaar->naechster = x_wortpaar->naechster;
         y_wortpaar            = wortpaar_wurzel;
         x_wortpaar->naechster = freie_wortpaar;
         freie_wortpaar        = x_wortpaar;
      }
      else  y_wortpaar = wortpaar_wurzel;
   }
   else  y_wortpaar = wortpaar_wurzel;
   return( y_wortpaar );
} /*** loesche_wortpaar ***/
