int normalform( wort, dom, R0 )
   char              wort[MAXLEN];
   struct automat    *dom;
   struct wortpaar   *R0;

   /* bringe wort auf einen R0-irreduziblen nachfolger, dom steht zum
      pattern-matching zur verfuegung, war das zuletzt reduzierte wort
      eine linke regelseite, so gebe 0 sonst 1 retour */
{
   int               reduziere_wort(), erg, pos;
   struct kante      *finde_kante_mb(), *kante;
   struct knoten     *knoten;
   struct wortpaar   *finde_wortpaar(), *paar;

   pos = 0;
   erg = 1;

   if ( wort[0] != LEERWORT )
   {
      knoten = dom->wurzel;
      while ( wort[pos] != '\0' )
      {
         kante = finde_kante_mb( knoten->kante, wort[pos] );
         if ( kante != NULL )
         {
            knoten = kante->knoten;
            if ( knoten->akzept == 1 )
            {
               paar   = finde_wortpaar( R0, knoten );
               (void)reduziere_wort( wort, paar->rechts[0], pos, knoten->index);
               if ( wort[1] == '\0' )
               {
                  pos = 1;
                  erg = 0;
               }
               else
               {
                  erg    = 1;
                  pos    = 0;
                  knoten = dom->wurzel;
               }
            }
            else
               pos = pos + 1;
         }
         else
         {
            /* gehe zum fehlerknoten */
            kante = knoten->kante;
            knoten = kante->knoten;
         }
      } /* while */
   } /* if */

   return( erg );

} /*** normalform ***/

int reduziere_wort( wort, ch, pos, patlen )
   char              wort[MAXLEN], ch;
   int               pos, patlen;

   /* ersetze in wort an der stelle pos die letzten patlen buchstaben durch ch,
      gib die laenge des neuen wortes zurueck */
{
   int   i, k;

   if ( ch == LEERWORT )
   {
      for ( k = pos-patlen+1, i = pos+1; wort[i] != '\0'; k++, i++ )
         wort[k] = wort[i];
      wort[k] = '\0';
   }
   else
   {
      wort[pos-patlen+1] = ch;
      for ( k = pos-patlen+2, i = pos+1; wort[i] != '\0'; k++, i++ )
         wort[k] = wort[i];
      wort[k] = '\0';
   }
   if ( wort[0] == '\0' )
   {
      wort[0] = LEERWORT;
      wort[1] = '\0';
   }
   return( k );

} /*** reduziere_wort ***/

int umbenennung( wort, li, re )
   char   wort[MAXLEN], li, re;

  /* ersetze alle vorkommen von li in wort durch re, gebe die anzahl der 
     ersetzungen zurueck */
{
   char   str[MAXLEN];
   int    i, j, erg;

   erg = 0;
   if ( re == LEERWORT )
   {
      i = 0;
      j = 0;
      while ( wort[i] != '\0' )
      {
         if ( wort[i] == li )
         {
            i   = i + 1;
            erg = erg + 1;
         }
         else
         {
            str[j] = wort[i];
            i      = i + 1;
            j      = j + 1;
         }
      } /* while */

      /* kopiere str wieder in wort */
      if ( j == 0 )
      {
         wort[j] = LEERWORT;
         j       = 1;
      }
      else
         for ( i = 0; i < j; i++ )
            wort[i] = str[i];
      wort[j] = '\0';
   } /* if re */
   else
      for ( i = 0; wort[i] != '\0'; i++ )
         if ( wort[i] == li )
            {
               wort[i] = re;
               erg     = erg + 1;
             }
   return( erg );

} /*** umbenennung ***/

int groesser( wort1, wort2 )
   char   wort1[MAXLEN], wort2[MAXLEN];

   /* wort1=wort2 ==> erg=0, wort1<wort2 ==> erg<0, wort1>wort2 ==> erg>0
      dabei ist > die laengenlex. ordnung durch ASCII induziert */
{
   int   i, erg, weiter;

   if ( wort1[0] == LEERWORT )
      if ( wort2[0] == LEERWORT )
         erg = 0;
      else
         erg = -1;

   else if ( wort2[0] == LEERWORT )
      erg = 1;

   else
   {
      /* suche laengeres wort heraus */
      for ( i = 0, erg = 0; wort1[i] != '\0'; i++, erg++ ) /*nix*/ ;
      for ( i = 0         ; wort2[i] != '\0'; i++, erg-- ) /*nix*/ ;

      if ( erg == 0 )
         /* suche ersten unterschied zwischen wort1 und wort2 */
         for ( i = 0, weiter = 1; weiter == 1; i++ )
         {
            erg = (int)wort1[i] - (int)wort2[i];
            if (( erg != 0 )||( wort1[i] == '\0' ))
               weiter = 0;
         } /* for */

   } /* else */

   return( erg );

} /*** groesser ***/

struct wortpaar *vertraeglichkeit( R0 )
   struct wortpaar   *R0;

   /* teste R0 auf >-vertraeglichkeit, is dies nicht der fall, so loesche R0 */
{
   int               groesser(), gr;
   struct wortpaar   *loesche_regelsystem(), *wopa;

   wopa = R0;
   while ( wopa != NULL )
   {
      gr = groesser( wopa->links, wopa->rechts );
      if ( gr > 0 )
         wopa = wopa->naechster;
      else
      {
         R0   = loesche_regelsystem( R0 );
         wopa = NULL;
         (void)printf( "Wortersetzungssystem ist nicht >-vertraeglich !!!\n" );
      }
   }

   return( R0 );

} /*** vertraeglichkeit ***/

struct wortpaar *bestimme_iducp( dom, R0 )
   struct automat    *dom;
   struct wortpaar   *R0;

   /* bestimme die menge aller, modulo linksredution, unaufloesbarer
      kritistischen paare von R0 */
{
   char                 links[MAXLEN], rechts[MAXLEN];
   int                  groesser(), normalform(), i, j, ovl;
   struct kante         *kante;
   struct knoten        *fehl, *knodum, *kno1, *kno2;
   struct knotenliste   *kl;
   struct stack         *loesche_stack(), *mache_stack(), *stack;
   struct wortpaar      *finde_wortpaar(), *mache_wortpaar(), 
                        *iducp, *wopa1, *wopa2;

   iducp  = NULL;
   stack  = NULL;
   knodum = NULL;
   kl     = dom->alleknoten;

   while ( kl != NULL )
   {
      kno1 = kl->keyknoten;
      if ( kno1->akzept == 1 )
      {
         wopa1 = finde_wortpaar( R0, kno1 );
         fehl  = kno1->kante->knoten;
         ovl   = fehl->index;

         while ( ovl > 0 )
         {
            /* finde alle regeln die zu endknoten hinter dem fehlerknoten
               fehl gehoeren, bilde aus ihnen mit wopa1 kritische paare,
               reduziere sie mit linksreduktion auf normalform, uebernehme
               nicht aufgeloeste paare in iducp */

            stack = mache_stack( fehl, fehl->kante->naechster, stack );

            while ( stack != NULL )
            {
               kno2  = stack->knoten;
               kante = stack->kante;

               /* nichtakzeptierende knoten besitzen mind. 2 kanten,
                  akzeptierende jedoch genau eine kante, erste kante
                  verzweigt bei nicht-wurzelknoten auf den jeweiligen
                  fehlerknoten */

               if ( kante != NULL )
                  stack = mache_stack( kante->knoten,
                                       kante->knoten->kante->naechster, stack );
               else
               {
                  if ( kno2->akzept == 1 )
                  {
                     wopa2 = finde_wortpaar( R0, kno2 );

                     /* mache kritisches paar */
                     if ( wopa1->rechts[0] == LEERWORT )
                     {
                        for ( i=0, j=ovl; wopa2->links[j] != '\0'; i++, j++ )
                           links[i] = wopa2->links[j];
                        links[i] = '\0';
                     }
                     else
                     {
                        links[0] = wopa1->rechts[0];
                        for ( i=1, j=ovl; wopa2->links[j] != '\0'; i++, j++ )
                           links[i] = wopa2->links[j];
                        links[i] = '\0';
                     }
                     if ( wopa2->rechts[0] == LEERWORT )
                     {
                        for ( i = 0, j = kno1->index - ovl; i < j; i++ )
                           rechts[i] = wopa1->links[i];
                        rechts[i] = '\0';
                     }
                     else
                     {
                        for ( i = 0, j = kno1->index - ovl; i < j; i++ )
                           rechts[i] = wopa1->links[i];
                        rechts[i] = wopa2->rechts[0];
                        rechts[i+1] = '\0';
                     }

                     (void)normalform( links, dom, R0 );
                     (void)normalform( rechts, dom, R0 );

                     /* gilt links != rechts, uebernehme paar nach iducp */
                     if ( groesser( links, rechts ) != 0 )
                        iducp = mache_wortpaar( links, rechts, knodum, iducp );

                  } /* if kno2 */

                  stack = loesche_stack( stack );
                  if ( stack != NULL )
                     stack->kante = stack->kante->naechster;

               } /* else kante */

            } /* while stack != NULL */

            fehl = fehl->kante->knoten;
            ovl  = fehl->index;

         } /* while ovl > 0 */

      } /* if kno1 */

      kl = kl->naechster;

   } /* while kl */

   return( iducp );

} /*** bestimme_iducp ***/

struct automat *irreduzible( sigma, dom )
   struct alphabet   *sigma;
   struct automat    *dom;

   /* konstruiere aus dom einen dea fuer IRR(R), R normalisiert */
{
   char                  ch;
   struct automat        *mache_automat(), *irr;
   struct alphabet       *sig;
   struct kante          *finde_kante_mb(), *mache_kante(), *kan;
   struct knoten         *mache_knoten(), *domkno, *irrkno;
   struct knotenliste    *finde_knotenliste(), *mache_knotenliste(),
                         *domkl, *irrkl;

   irr = mache_automat();
   kan = NULL;

   /* kopiere alle nichtakz. knoten von dom auf akz. von irr, trage in 
      dom- und irr-alleknoten die zu den keyknoten geh. irr- und dom-knoten
      als knoten ein */
   for ( domkl = dom->alleknoten; domkl != NULL; domkl = domkl->naechster )
   {
      domkno = domkl->keyknoten;
      if ( domkno->akzept == 0 )
      {
         irrkno          = mache_knoten( 1, 0, kan );
         domkl->knoten   = irrkno;
         irr->alleknoten = mache_knotenliste( irrkno, domkno, irr->alleknoten );
      }
   }

   /* die dom-wurzel ist der letzte knoten in dom-alleknoten, daher ist
      der erste knoten in irr-alleknoten die irr-wurzel */
   irr->wurzel = irr->alleknoten->keyknoten;

   for ( irrkl = irr->alleknoten; irrkl != NULL; irrkl = irrkl->naechster )
   {
      for ( sig = sigma; sig != NULL; sig = sig->naechster )
      {
         irrkno = irrkl->keyknoten;
         domkno = irrkl->knoten;
         ch     = sig->buchstabe;
         kan    = finde_kante_mb( domkno->kante, ch );

         while ( kan == NULL )
         {
            /* gehe zum domkno-fehlerknoten ueber, spaetestens wenn die
               dom-wurzel erreicht wird, findet man eine ch-kante */
            domkno = domkno->kante->knoten;
            kan    = finde_kante_mb( domkno->kante, ch );
         }

         domkno = kan->knoten;

         if ( domkno->akzept == 0 )
         {
            domkl         = finde_knotenliste( dom->alleknoten, domkno );
            irrkno->kante = mache_kante( ch, domkl->knoten, irrkno->kante );
         }

      } /* for sig */

   } /* for irrkl */

   /* entferne korrespondenz zwischen dom- und irr-knoten
      in dom- und irr-alleknoten */

   for ( domkl = dom->alleknoten; domkl != NULL; domkl = domkl->naechster )
      domkl->knoten = NULL;

   for ( irrkl = dom->alleknoten; irrkl != NULL; irrkl = irrkl->naechster )
      irrkl->knoten = NULL;

   return( irr );

} /*** irreduzible ***/

struct wortpaar *path_loop( ch, nea, R1 )
   char              ch;
   struct automat    *nea;
   struct wortpaar   *R1;

   /* fuer alle von automat akzeptierten worte wort, ausser buchstabe,
      mache neue regel "wort-->buchstabe", entsprechend dem pumpinglemma
      fuer regulaere sprachen, mache fuer jeden einfachen loop in automat
      eine spezielle regel */
{
   char              str1[MAXLEN], str2[MAXLEN], loop[MAXLEN], wort[MAXLEN];
   int               groesser(), i, k, len, pos, anz;
   struct kante      *kan;
   struct knoten     *kno1, *kno2, *knodum;
   struct stack      *mache_stack(), *loesche_stack(), *stack;
   struct wortpaar   *mache_wortpaar();

   if ( nea == NULL ) return( R1 );

   anz     = 0;         /* anzahl der knoten auf dem stack */
   len     = 0;         /* laenge des bisher gelesenen wortes */
   wort[0] = '\0';      /* bisher gelesenes wort */
   knodum  = NULL;
   str1[0] = ch;
   str1[1] = '\0';      /* rechte seite eines akzeptierenden pfades */
   str2[0] = LEERWORT;
   str2[1] = '\0';      /* rechte seite eines einfachen loops */

   stack = NULL;
   stack = mache_stack( nea->wurzel, nea->wurzel->kante, stack );
   anz = anz + 1;
   stack->knoten->index = anz;

   while ( stack != NULL )
   {
      kno1 = stack->knoten;
      kan  = stack->kante;

      if ( kan != NULL )
      {
         kno2 = kan->knoten;
         pos  = kno2->index;
         /* loop gefunden ? */
         if ( pos != 0 )
         {
            for ( i = pos-1, k = 0; wort[i] != '\0'; i++, k++ )
               loop[k] = wort[i];
            loop[k]      = kan->buchstabe;
            k            = k + 1;
            loop[k]      = '\0';
            R1       = mache_wortpaar( loop, str2, knodum, R1 );
            stack->kante = kan->naechster;
         } /* if pos */
         else
         {
            anz         = anz + 1;
            kno2->index = anz;
            stack       = mache_stack( kno2, kno2->kante, stack );
            wort[len]   = kan->buchstabe;
            len         = len + 1;
            if ( len == MAXLEN )
            {
               (void)printf( "maximale Wortlaenge ueberschritten -" );
               (void)printf( "P R O G R A M M A B B R U C H ! ! !\n" );
               exit( 0 );
            }
            wort[len]   = '\0';
            if ( kno2->akzept == 1 )
               if ( groesser( wort, str1 ) > 0 )
                  R1 = mache_wortpaar( wort, str1, knodum, R1 );
         }
      } /* if kan */
      else
      {
         kno1->index = 0;
         anz         = anz - 1;
         len         = len - 1;
         wort[len]   = '\0';
         stack       = loesche_stack( stack );
         if ( stack != NULL )
            stack->kante = stack->kante->naechster;
      }

   } /* while stack != NULL */

   return( R1 );

} /*** path_loop ***/

struct automat *automat_automat( nea1, nea2 )
   struct automat   *nea1, *nea2;

   /* bestimme einen nondeterministischen endlichen automaten, der den
      schnitt der regulaeren mengen von nea1 und nea2 akzeptiert */
{
   struct automat        *entferne_sackgassen(), *ordne_automat(), 
                         *mache_automat(), *nea;
   struct kante          *finde_kante_mb(), *mache_kante(),
                         *kan1, *kan2, *kante;
   struct knoten         *mache_knoten(), *kno1, *kno2, *knoten;
   struct knotenliste    *finde_knotenliste(), *knoten_uebernahme(),
                         *mache_knotenliste(), *liste, *kl1, *kl2;
   struct knotenebene    *finde_knotenebene(), *mache_knotenebene(),
                         *ebene, *ke1, *ke2;
   struct knotenkubus    *mache_knotenkubus(), *kubus;

   if ( nea1 == NULL ) return( nea1 );
   if ( nea2 == NULL ) return( nea2 );

   kante = NULL;
   ebene = NULL;

   /* initialisiere Q = {} x Q1 x Q2 */
   for ( kl1 = nea1->alleknoten; kl1 != NULL; kl1 = kl1->naechster )
   {
      liste = NULL;

      for ( kl2 = nea2->alleknoten; kl2 != NULL; kl2 = kl2->naechster )
      {
         knoten = mache_knoten( 0, -1, kante );
         liste  = mache_knotenliste( kl2->keyknoten, knoten, liste );

      } /* for kl2 */

      ebene = mache_knotenebene( kl1->keyknoten, liste, ebene );

   } /* for kl1 */

   knoten = NULL;
   kubus  = NULL;
   kubus  = mache_knotenkubus( knoten, ebene, kubus );

   /* bestimme fuer alle knoten der knotenebene die zugehoerigen kanten */
   ke1 = ebene;

   while ( ke1 != NULL )
   {
      kno1  = ke1->keyknoten;      /* nea1-knoten */
      liste = ke1->knotenliste;

      while ( liste != NULL )
      {
         kno2           = liste->keyknoten;              /* nea2-knoten   */
         knoten         = liste->knoten;                /* = (kno1,kno2) */
         knoten->akzept = kno1->akzept * kno2->akzept;
         kan1           = kno1->kante;

         while ( kan1 != NULL )
         {
            ke2  = finde_knotenebene( ebene, kan1->knoten );
            kan2 = finde_kante_mb( kno2->kante, kan1->buchstabe );

            /* finde alle uebergaenge von kno2 mit kan1-buchstabe */
            while ( kan2 != NULL )
            {
               kl1 = finde_knotenliste( ke2->knotenliste, kan2->knoten );
               knoten->kante = mache_kante( kan1->buchstabe,
                                            kl1->knoten, knoten->kante );
               kan2 = finde_kante_mb( kan2->naechster, kan1->buchstabe );

            } /* while kan2 */

            kan1 = kan1->naechster;

         } /* while kan1 */

         liste = liste->naechster;

      } /* while liste */

      ke1 = ke1->naechster;

   } /* while ke1 */

   /* initialisiere die wurzel */
   knoten = NULL;
   ke1    = finde_knotenebene( ebene, nea1->wurzel );
   kl1    = finde_knotenliste( ke1->knotenliste, nea2->wurzel );

   /* uebernehme alle von der automat-wurzel erreichbare automat-knoten,
      setze deren index von -1 auf 0 */
   nea             = mache_automat();
   nea->wurzel     = kl1->knoten;
   nea->alleknoten = knoten_uebernahme( nea->wurzel, kubus );
   nea             = entferne_sackgassen( nea );
   nea             = ordne_automat( nea );

   return( nea );

} /*** automat_automat ***/

