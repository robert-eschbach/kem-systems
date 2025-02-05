struct wortpaar *normalisation( sigma, dom, R0, R1 )
   struct alphabet   *sigma;
   struct automat    *dom;
   struct wortpaar   *R0, *R1;

   /* in dom ist das reduzierte system R0 ueber sigma repraesentiert,
      R1 beinhaltet zusaetzliche monadische regeln ueber sigma,
      best. ein zu R0 + R1 aequivalentes reduziertes system R0
      und repraesentiere es in dom, vgl. aho/corasick */
{
   struct alphabet   *sig;
   struct automat    *loesche_fail(), *ordne_automat();
   struct kante      *finde_kante_mb(), *loesche_kante_mb(),
                     *mache_kante(), *kan;
   struct wortpaar   *suffix_infix_reduktion(), *loesche_wortpaar(),
                     *praefix_reduktion(), *trenne();

   while ( R1 != NULL )
   {
      if ( R0 != NULL )
      {
         /* entferne uebergaenge fuer fail und loops an der dom-wurzel */
         dom = loesche_fail( dom );

         for ( kan = dom->wurzel->kante; kan != NULL; kan = kan->naechster )
            if ( kan->knoten == dom->wurzel )
               dom->wurzel->kante = loesche_kante_mb( dom->wurzel->kante,
                                                      kan->buchstabe );
      } /* if R0 != NULL */

      R0  = praefix_reduktion( dom, R0, R1 );
      R1  = NULL;
      dom = ordne_automat( dom );

      for ( sig = sigma; sig != NULL; sig = sig->naechster )
      {
         /* mache notwendige loops an der dom-wurzel */
         kan = finde_kante_mb( dom->wurzel->kante, sig->buchstabe );
         if ( kan == NULL )
            dom->wurzel->kante = mache_kante( sig->buchstabe,
                                 dom->wurzel, dom->wurzel->kante );
      } /* for */

      R0  = suffix_infix_reduktion( dom, R0, R1 );
      R1  = trenne( R0 );
      dom = ordne_automat( dom );

   } /* while ( R1 != NULL ) */

   return( R0 );

} /*** normalisation ***/

struct wortpaar *praefix_reduktion( dom, R0, R1 )
   struct automat    *dom;
   struct wortpaar   *R0, *R1;
{
   int               groesser(), reduziere_wort(), umbenennung(), 
                     gr, flagge, pos;
   char              ch;
   struct automat    *loesche_pfadende_pr(); 
   struct kante      *finde_kante_mb(), *loesche_kante_mb(), 
                     *loesche_kante_mk(), *kante;
   struct knoten     *knoten;
   struct wortpaar   *finde_wortpaar(), *pfad_einbauen(), *loesche_wortpaar(), 
                     *reduziere_links(),
                     *trenne(), *paar, *reduz, *wopa;

   reduz = NULL;

   while ( R1 != NULL )
   {
      knoten = dom->wurzel;
      flagge = pos = 0;

      /* nimm die erste regel aus R1 und verfolge den pfad fuer die linke
         regelseite, soweit er in dom vorhanden ist */
      if ( R1->links[1] != '\0' )
      {
         while ( flagge == 0 )
         {
            ch = R1->links[pos];
            if ( ch != '\0' )
               if ( knoten->akzept == 0 )
               {
                  kante = finde_kante_mb( knoten->kante, ch );
                  if ( kante != NULL )
                  {
                     /* Fall 0 : Pfad noch weiter vorhanden */
                     knoten = kante->knoten;
                     pos    = pos + 1;
                  }
                  else
                     /* Fall 1 : Pfad weicht ab */
                     flagge = 1;
               }
               else /* knoten->akzept = 1 */
                  /* Fall 2 : anderer Pfad ist echter praefix zum Pfad */
                  flagge = 2;
            else /* ch = '\0' */
               if ( knoten->akzept == 0 )
                  /* Fall 4 : Pfad ist echter praefix zu einem anderen Pfad */
                  flagge = 4;
               else
                  /* Fall 3 : Pfad ist identisch zu einem anderen Pfad */
                  flagge = 3;
         }   /* while flagge */

      } /* if != '\0' */
      else
         /* Fall 5 : Buchstabenumbenennung */
         flagge = 5;

      switch ( flagge )
      {
         case 1 :
            /* baue restlichen pfad fuer R1 ein, setze akzept-flaggen */
            R1 = pfad_einbauen( dom, knoten, R1 );
            /* uebernehme erste R1-regel nach R0 */
            paar            = R1;
            R1              = R1->naechster;
            paar->naechster = R0;
            R0              = paar;
            break;

         case 2 :
            /* reduziere 1. R1-regel mit knoten-regel */
            paar = finde_wortpaar( R0, knoten );
            gr   = reduziere_wort( R1->links, paar->rechts[0], pos-1, pos );
            if ( gr == 1 )
            {
               gr = groesser( R1->links, R1->rechts );
               if ( gr < 0 )
               {
                  ch             = R1->links[0];
                  R1->links[0]  = R1->rechts[0];
                  R1->rechts[0] = ch;
               }
            }
            if ( gr == 0 )
               R1 = loesche_wortpaar( R1, R1 );
            break;

         case 3 :
            /* reduziere 1. R1-regel mit knoten-regel */
            paar = finde_wortpaar( R0, knoten );
            gr   = groesser( paar->rechts, R1->rechts );
            if ( gr > 0 )
            {
               R1->links[0]    = paar->rechts[0];
               R1->links[1]    = '\0';
               paar->rechts[0] = R1->rechts[0];
            }
            else if ( gr < 0 )
            {
               R1->links[0]  = R1->rechts[0];
               R1->links[1]  = '\0';
               R1->rechts[0] = paar->rechts[0];
            }
            else
               R1 = loesche_wortpaar( R1, R1 );
            break;

         case 4 :
            /* uebernehme erste R1-regel nach R0 */
            paar            = R1;
            R1              = R1->naechster;
            paar->naechster = R0;
            R0              = paar;
            R0->akzept      = knoten;

            /* suche die regeln, die zu endknoten hinter knoten gehoeren, 
               entferne diese aus R0 und pack sie in reduz */
            R0             = reduziere_links( knoten, R0, reduz );
            reduz          = trenne( R0 );
            knoten->index  = pos;
            knoten->akzept = 1;

            while ( reduz != NULL )
            {
               /* nehme 1.reduz-regel, reduziere sie mit 1. R0-regel 
                  und pack sie nach groessenvergleich in R1 */
               gr = reduziere_wort( reduz->links, R0->rechts[0], pos-1, pos );
               if ( gr == 1 )
               {
                   gr = groesser( reduz->links, reduz->rechts );
                   if ( gr < 0 )
                   {
                      ch               = reduz->links[0];
                      reduz->links[0]  = reduz->rechts[0];
                      reduz->rechts[0] = ch;
                   }
               }
               if ( gr != 0 )
               {
                  paar            = reduz;
                  reduz           = reduz->naechster;
                  paar->naechster = R1;
                  R1              = paar;
               }
               else
                  reduz = loesche_wortpaar( reduz, reduz );

            } /* while reduz */

            /* unterbreche verbindungen zu nachfolgenden -1knoten */
            while ( knoten->kante != NULL )
               knoten->kante = loesche_kante_mb( knoten->kante,
                                                 knoten->kante->buchstabe );
            break;

         case 5 :
            /* reduziere R1 mit 1. R1-regel a-->r */
            paar = R1;
            wopa = paar->naechster;
            while ( wopa != NULL )
            {
               /* ersetze alle a-vorkommen durch r und orientiere regel */
               gr = umbenennung( wopa->links, R1->links[0], R1->rechts[0] );
               if ( wopa->rechts[0] == R1->links[0] )
                  wopa->rechts[0] = R1->rechts[0];
               if ( gr != 0)
               {
                  gr = groesser(wopa->links, wopa->rechts );
                  if ( gr < 0 )
                  {
                     ch              = wopa->links[0];
                     wopa->links[0]  = wopa->rechts[0];
                     wopa->rechts[0] = ch;
                  }
               }
               else
                 gr = 1;
               if ( gr != 0 )
               {
                  paar = wopa;
                  wopa = paar->naechster;
               }
               else
               {
                  R1   = loesche_wortpaar( R1, wopa );
                  wopa = paar->naechster;
               }
            } /* while wopa */

            /* schiebe 1. R1-regel nach R0 */
            paar            = R1;
            R1              = R1->naechster;
            paar->naechster = R0;
            R0              = paar;

            /* reduziere R0 und entferne ueberfluessige pfade */
            paar = R0;
            wopa = paar->naechster;
            while ( wopa != NULL )
            {
               /* ersetze alle a-vorkommen durch r und orientiere regel */
               gr = umbenennung( wopa->links, R0->links[0], R0->rechts[0] );
               if ( wopa->rechts[0] == R0->links[0] )
                  wopa->rechts[0] = R0->rechts[0];
               if ( gr != 0)
               {
                  /* wopa->links wurde reduziert, entferne pfad */
                  dom = loesche_pfadende_pr( dom, wopa->akzept );
                  wopa->akzept = NULL;

                  /* orientiere neue regel und bringe sie nach R1 */
                  gr = groesser( wopa->links, wopa->rechts );
                  if ( gr < 0 )
                  {
                     ch              = wopa->links[0];
                     wopa->links[0]  = wopa->rechts[0];
                     wopa->rechts[0] = ch;
                  }
                  if ( gr != 0 )
                  {
                     paar->naechster = wopa->naechster;
                     wopa->naechster = R1;
                     R1              = wopa;
                  }
                  else
                     R0 = loesche_wortpaar( R0, wopa );
               }
               else
                  paar = wopa;

               wopa = paar->naechster;

            } /* while wopa */

            /* baue pfad fuer a in dom ein, setze akzept-flaggen */
            R0 = pfad_einbauen( dom, dom->wurzel, R0 );
            break;

       } /* switch flagge */

   } /* while R1 */

   return( R0 );

} /*** praefix_reduktion ***/

struct wortpaar *suffix_infix_reduktion( dom, R0, R1 )
   struct automat    *dom;
   struct wortpaar   *R0, *R1;

   /* bestimme rekursiv nach den indizes fuer alle aktiven knoten
      ausser der wurzel in dom die fehlerfunktion, wird fehlermaessig
      auf einen akzeptknoten verzweigt so verschiebe die betroffenen
      R0 regeln nach R1, markiere ueberfluessige knoten mit -1 bzw. -2 
      fehlerkanten werden 1. kanten */
{
   char                 ch;
   int                  groesser(), reduziere_wort(), gr, pos;
   struct automat       *loesche_pfadende_sir();
   struct kante         *finde_kante_mb(), *mache_kante(), *kan, *kante;
   struct knoten        *kno1, *kno2, *knoten, *knodum;
   struct knotenliste   *loesche_knotenliste(), *mache_knotenliste(), *kldum,
                        *queue, *queueende;
   struct wortpaar      *finde_wortpaar(), *loesche_wortpaar(),
                        *reduziere_links(), *trenne(), *wopa, *paar, *reduz;

   knodum = NULL;
   reduz  = NULL;
   queue  = queueende = kldum = NULL;

   /* fehlerknoten von knoten der tiefe 1 ist die wurzel, die ersten
      kanten an der wurzel verzweigen zur wurzel */
   for ( kante = dom->wurzel->kante; kante != NULL; kante = kante->naechster )
   {
      knoten = kante->knoten;
      if ( knoten != dom->wurzel )
      {
         knoten->kante = mache_kante( FEHLER, dom->wurzel, knoten->kante );
         if ( queue != NULL )
         {
            queueende->naechster = mache_knotenliste( knoten, knodum, kldum );
            queueende = queueende->naechster;
         }
         else
            queue = queueende = mache_knotenliste( knoten, knodum, kldum );
      }
   } /* for */

   while ( queue != NULL )
   {
      kno1  = queue->keyknoten;
      queue = loesche_knotenliste( queue, queue->keyknoten );

      /* 1.kante an kno1 ist die fehlerverzweigung von kno1 */
      for ( kante = kno1->kante->naechster; kante != NULL; /* nix */  )
      {
         ch   = kante->buchstabe;
         kno2 = kante->knoten;
         kante = kante->naechster;
         /* die kanten, die die fehlerfunktion darstellen sind die
            jeweils ersten in der liste von kanten */
         knoten = kno1;
         do
         {
            knoten = knoten->kante->knoten;
            kan    = finde_kante_mb( knoten->kante, ch);
         } while ( kan == NULL );

         knoten = kan->knoten;

         while ( knoten->index == -2 )
            knoten = knoten->kante->knoten;

         if ( knoten->akzept == 1 )
         {
            /* suche die regeln, die zu endknoten hinter kno2 gehoeren,
               entferne diese aus R0 und pack sie in reduz */
            pos   = kno2->index - 1;
            R0    = reduziere_links( kno2, R0, reduz );
            reduz = trenne( R0 );
            paar  = finde_wortpaar( R0, knoten );

            while ( reduz != NULL )
            {
               /* nehme 1. reduz-regel, reduziere sie mit knoten-regel
                  und pack sie in R1 */
               gr   = reduziere_wort
                      ( reduz->links, paar->rechts[0], pos, knoten->index );
               if ( gr == 1 )
               {
                  gr = groesser( reduz->links, reduz->rechts );
                  if ( gr < 0 )
                  {
                     ch               = reduz->links[0];
                     reduz->links[0]  = reduz->rechts[0];
                     reduz->rechts[0] = ch;
                  }
               }
               if ( gr != 0 )
               {
                  wopa            = reduz;
                  reduz           = reduz->naechster;
                  wopa->naechster = R1;
                  R1              = wopa;
               }
               else
                  reduz = loesche_wortpaar( reduz, reduz );
   
            } /* while reduz */

            /* deaktiviere das einfache ende des pfades nach kno2, markiere
               knoten zwischen letzter verzweigung und kno2 excl. mit -2 */
            dom = loesche_pfadende_sir( dom, kno2 );
         }
         else /* uebernehme kno2 in queue */
         {
            kno2->kante = mache_kante( FEHLER, knoten, kno2->kante );
            if ( queue != NULL )
            {
               queueende->naechster = mache_knotenliste( kno2, knodum, kldum );
               queueende = queueende->naechster;
            }
            else
               queue = queueende = mache_knotenliste( kno2, knodum, kldum );
         }

      } /* for */

   } /* while */

   /* wurden knoten, auf die fehlermaessig verzweigt wurde, -2knoten,
      so lenke die fehlerverzweigungen auf aktive knoten um,
      an der wurzel existieren nur aktive knoten als nachfolger */
   for ( queue = dom->alleknoten; queue != NULL; queue = queue->naechster )
   {
      knoten = queue->keyknoten;
      kante  = knoten->kante;

      /* ist fehler( knoten ) inaktiv, so setze
         fehler( knoten ) := fehler( fehler ( knoten ) ) */
      if ( kante != NULL )
         while (( kante->knoten->index == -2 ))
            kante->knoten = kante->knoten->kante->knoten;
   }

   /* aus technischen gruenden kopiere R1 ans ende von R0 */
   for ( paar = R0; paar->naechster != NULL; paar = paar->naechster )
      /* nix */;
   paar->naechster = R1;

   return( R0 );

} /*** suffix_infix_reduktion ***/

struct wortpaar *reduziere_links( knoten, R0, R1 )
   struct knoten     *knoten;
   struct wortpaar   *R0, *R1;

   /* finde alle R0-regeln, die zu endknoten hinter knoten gehoeren, und 
      verschiebe sie nach R1, markiere knoten des baumes an knoten mit -1 */
{
   struct kante      *kan;
   struct knoten     *kno;
   struct stack      *loesche_stack(), *mache_stack(), *stack;
   struct wortpaar   *reg, *dummy;

   stack = NULL;
   stack = mache_stack( knoten, knoten->kante, stack );
   while ( stack != NULL )
   {
      kno = stack->knoten;
      kan = stack->kante;

      if ( kan != NULL )
         stack = mache_stack( kan->knoten, kan->knoten->kante, stack );
      else
      {
         if ( kno->akzept == 1 )
         {
            /* schicke die zu kno gehoerende R0-regel zu R1 */
            if ( R0->akzept != kno )
            {
               for ( reg = R0;
                     reg->naechster->akzept != kno;
                     reg = reg->naechster ) /* nix */ ;
               dummy            = reg->naechster;
               reg->naechster   = dummy->naechster;
               dummy->naechster = R1;
               R1               = dummy;
               R1->akzept       = NULL;
            }
            else
            {
               dummy            = R0;
               R0               = R0->naechster;
               dummy->naechster = R1;
               R1               = dummy;
               R1->akzept       = NULL;
            }

         } /* if kno->akzept */

         /* kno zum loeschen freigeben */
         kno->index = -1;
         stack      = loesche_stack( stack );
         if ( stack != NULL )
            stack->kante = stack->kante->naechster;

      } /* else kan */
   } /* while stack != NULL */

   /* aus technischen gruenden kopiere R1 ans ende von R0 */
   for ( reg = R0; reg->naechster != NULL; reg = reg->naechster )
      /* nix */;
   reg->naechster = R1;

   return( R0 );

} /*** reduziere_links ***/

struct wortpaar *pfad_einbauen( dom, knoten, R1 )
   struct automat    *dom;
   struct knoten     *knoten;
   struct wortpaar   *R1;

   /* baue in dom restlichen pfad fuer R1->links an knoten ein,
      das praefix der laenge knoten->index ist bereits vorhanden,
      setze alle zugehoerige akzept-flaggen */
{
   int                  i;
   struct kante         *mache_kante(), *kante;
   struct knoten        *mache_knoten(), *neuknoten;
   struct knotenliste   *mache_knotenliste();

   kante = NULL;
   for ( i = knoten->index; R1->links[i] != '\0'; i++ )
   {
      neuknoten     = mache_knoten( 0, i+1, kante );
      knoten->kante = mache_kante( R1->links[i],
                                   neuknoten, knoten->kante );
      knoten          = NULL;
      dom->alleknoten = mache_knotenliste( neuknoten, knoten, dom->alleknoten );
      knoten          = neuknoten;
   }
   knoten->akzept = 1;
   R1->akzept     = knoten;

   return( R1 );

} /*** pfad_einbauen ***/

struct automat *loesche_fail( dom )
   struct automat   *dom;

   /* entferne bisherige fehlerverzweigungen */
{
   struct kante         *loesche_kante_mb();
   struct knoten        *knoten;
   struct knotenliste   *knotenliste;

   knotenliste = dom->alleknoten;

   while ( knotenliste != NULL )
   {
      knoten = knotenliste->keyknoten;
      if ( knoten != dom->wurzel )
         knoten->kante = loesche_kante_mb( knoten->kante, FEHLER );
      knotenliste = knotenliste->naechster;
   }

   return( dom );

} /*** loesche_fail ***/

struct automat *loesche_pfadende_pr( dom, knoten )
   struct automat   *dom;
   struct knoten    *knoten;

   /* diese version ist von praefix_reduktion aufgerufen worden,
      gehe von knoten aus rueckwaerts bis zur ersten verzweigung, markiere
      die uebergangenen knoten mit -1, entferne an -1-knoten den uebergang,
      loesche am verzweigungsknoten die kante in richtung knoten, vorsicht :
      an der wurzel koennte sich nur eine kante befinden */
{
   int                  okay;
   struct kante         *finde_kante_mk(), *loesche_kante_mk(), *kan;
   struct knoten        *kno1, *kno2;
   struct knotenliste   *finde_knotenliste(), *kl;

   kl   = finde_knotenliste( dom->alleknoten, knoten );
   kno2 = knoten;
   okay = 0;

   while ( okay == 0 )
   {      
      /* soehne sind spaeter als ihre vaeter generiert und frueher in der liste 
         aufgefuehrt */
      kan = NULL;
      while ( kan == NULL )
      {
         kl   = kl->naechster;
         kno1 = kl->keyknoten;
         kan  = finde_kante_mk( kno1->kante, kno2 );
      }
      /* entferne uebergang kan von kno1 nach kno2 */
      kno2->index = -1;
      kno1->kante = loesche_kante_mk( kno1->kante, kno2 );

      /* ist kno1 der gesuchte verzweigungsknoten ? */
      if ( ( kno1->kante != NULL ) || ( kno1->index == 0 ) )
         okay = 1;
      else   /* verzweigungsknoten noch nicht gefunden */
         kno2 = kno1;
   }

   return( dom );

} /*** loesche_pfadende_pr ***/

struct automat *loesche_pfadende_sir( dom, knoten )
   struct automat   *dom;
   struct knoten    *knoten;

   /* diese version ist von suffix_infix_reduktion aufgerufen worden,
      gehe von knoten aus rueckwaerts bis zur ersten verzweigung, markiere
      die uebergangenen knoten mit -2, knoten wird mit -1 markiert,
      entferne an -2-knoten die lesenden Uebergaenge, loesche am  
      verzweigungsknoten die kante in richtung knoten, ist die wurzel 
      der verzweigungsknoten, so wird die kante zur wurzel umgeleitet */
{
   int                  okay;
   struct kante         *finde_kante_mk(), *loesche_kante_mk(), *kan;
   struct knoten        *kno1, *kno2;
   struct knotenliste   *finde_knotenliste(), *kl;

   kl   = finde_knotenliste( dom->alleknoten, knoten );
   kno2 = knoten;
   okay = 0;

   while ( okay == 0 )
   {      
      /* soehne sind spaeter als ihre vaeter generiert und frueher in der liste 
         aufgefuehrt, wenn ein fehleruebergang existiert, so ist es die erste
         kante an einem knoten */
      kan = NULL;
      while ( ( kan == NULL ) || ( kan->buchstabe == FEHLER ) )
      {
         kl   = kl->naechster;
         kno1 = kl->keyknoten;
         kan  = finde_kante_mk( kno1->kante, kno2 );
      }
      if ( kno1->index == 0 )
      {
         /* lenke kan zur wurzel um */
         kan->knoten = dom->wurzel;
         kno2->index = -2;
         okay        = 1;
      }
      else
      {
         /* entferne uebergang kan von kno1 nach kno2 */
         kno2->index = -2;
         kno1->kante = loesche_kante_mk( kno1->kante, kno2 );

         /* ist kno1 der gesuchte verzweigungsknoten ? */
         if ( kno1->kante->naechster != NULL )
            okay = 1;
         else   /* verzweigungsknoten noch nicht gefunden */
            kno2 = kno1;
      }
   }
   knoten->index = -1;

   return( dom );

} /*** loesche_pfadende_sir ***/

struct wortpaar *trenne( R0 )
   struct wortpaar   *R0;

   /* am ende von R0 befindet sich eine liste R0-reduzibler regeln,
      die extrahiert werden sollen, |R0| > 0 */
{
   struct wortpaar   *wopa1, *wopa2;

   if ( R0 == NULL ) return( R0 );

   wopa1 = R0;
   wopa2 = wopa1->naechster;

   while (( wopa2 != NULL )&&( wopa2->akzept != NULL ))
   {
      wopa1 = wopa2;
      wopa2 = wopa1->naechster;
   }

   wopa1->naechster = NULL;

   return( wopa2 );

} /*** trenne ***/
