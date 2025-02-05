struct automat *ri_automat( ch, sigma, revdom, pas, alfwp, subwp, prewp )
   char              ch;
   struct alphabet   *sigma;
   struct automat    *revdom, *pas;
   struct wortpaar   *alfwp, *subwp, *prewp;

{
   struct automat       *entferne_sackgassen(), *ordne_automat(),
                        *mache_automat(), *ri;
   struct kante         *finde_kante_mb(), *kante;
   struct knoten        *alfkno, *subkno, *prekno;
   struct knotenliste   *finde_knotenliste(), *knoten_uebernahme(), *kl;
   struct knotenkubus   *init_ri_knoten(),  *init_ri_kanten(),
                        *finde_knotenkubus(), *kubus, *kk;
   struct knotenebene   *finde_knotenebene(), *ke;

   /* initialisiere Q */
   kubus = init_ri_knoten( prewp, alfwp, subwp );

   /* mache uebergaenge */
   kubus = init_ri_kanten( sigma, revdom, pas, kubus, prewp, alfwp, subwp );

   /* initialisiere (1,1,1) als akzept */
   kk = finde_knotenkubus( kubus, pas->wurzel );
   ke = finde_knotenebene( kk->knotenebene, pas->wurzel );
   kl = finde_knotenliste( ke->knotenliste, pas->wurzel );
   kl->knoten->akzept = 1;

   /* initialisiere (u,a,1) mit wort=u.ch als ri-wurzel */

   /* u ist das erste wort in prewp */
   prekno = prewp->akzept;

   /* finde alf-knoten fuer ch in pas */
   alfkno = pas->wurzel;
   kante  = finde_kante_mb( alfkno->kante, ch );
   alfkno = kante->knoten;

   /* sub-knoten ist die wurzel */
   subkno = pas->wurzel;

   /* suche zugehoerigen ri-knoten knoten */
   kk = finde_knotenkubus( kubus, prekno );
   ke = finde_knotenebene( kk->knotenebene, alfkno );
   kl = finde_knotenliste( ke->knotenliste, subkno );

   ri             = mache_automat();
   ri->wurzel     = kl->knoten;
   ri->alleknoten = knoten_uebernahme( ri->wurzel, kubus );
   ri             = entferne_sackgassen( ri );
   ri             = ordne_automat( ri );

   return( ri );

} /*** ri_automat ***/

struct knotenkubus *init_ri_knoten( prewp, alfwp, subwp )
   struct wortpaar   *prewp, *alfwp, *subwp;

   /* initialisiere Q = pre(wort) x sigma0 x sub(regel), achte darauf, dass
      in jeder dimension die reihenfolge der knoten beibehalten wird */
{
   struct kante          *kandum;
   struct knoten         *mache_knoten(), *rikno, *prekno, *alfkno, *subkno;
   struct knotenliste    *mache_knotenliste(), *liste;
   struct knotenebene    *mache_knotenebene(), *ebene;
   struct knotenkubus    *mache_knotenkubus(), *kubus;
   struct stack          *loesche_stack(), *mache_stack(),
                         *alfst, *prest, *subst;
   struct wortpaar       *pre, *alf, *sub;

   kandum = NULL;
   kubus  = NULL;
   prest  = NULL;

   /* lege alle pre(wort)-knoten auf stack prest */
   for ( pre = prewp; pre != NULL; pre = pre->naechster )
      prest = mache_stack( pre->akzept, kandum, prest );

   while ( prest != NULL )
   {
      prekno = prest->knoten;
      ebene  = NULL;
      alfst  = NULL;

      /* lege alle alf(sigma)-knoten auf stack alfst */
      for ( alf = alfwp; alf != NULL; alf = alf->naechster )
         alfst = mache_stack( alf->akzept, kandum, alfst );

      while ( alfst != NULL )
      {
         alfkno = alfst->knoten;
         liste  = NULL;
         subst  = NULL;

         /* lege alle sub(regel)-knoten auf stack subst */
         for ( sub = subwp; sub != NULL; sub = sub->naechster )
            subst = mache_stack( sub->akzept, kandum, subst );

         while ( subst != NULL )
         {
            subkno = subst->knoten;
            rikno  = mache_knoten( 0, -1, kandum );
            liste  = mache_knotenliste( subkno, rikno, liste );
            subst  = loesche_stack( subst );

         } /* while subst */

         ebene  = mache_knotenebene( alfkno, liste, ebene );
         alfst  = loesche_stack( alfst );

      } /* while alfst */

      kubus  = mache_knotenkubus( prekno, ebene, kubus );
      prest  = loesche_stack( prest );

   } /* while prest */

   return ( kubus );

} /*** init_ri_knoten ***/

struct knotenkubus *init_ri_kanten( sigma, revdom, pas, kubus,
                                    prewp, alfwp, subwp )
   struct alphabet      *sigma;
   struct automat       *revdom, *pas;
   struct knotenkubus   *kubus;
   struct wortpaar      *prewp, *alfwp, *subwp;

   /* bestimme uebergangsrelation fuer ri */
{
   int                  ersetze_vh(), i, len, match;
   char                 wort[MAXLEN];
   struct alphabet      *sig;
   struct kante         *finde_kante_mb(), *mache_kante(), *kante, *rikan;
   struct knoten        *alfkno, *prekno, *rikno1, *rikno2,
                        *subkno1, *subkno2;
   struct knotenebene   *finde_knotenebene(), *ke1, *ke2;
   struct knotenliste   *finde_knotenliste(), *kl1, *kl2;
   struct knotenkubus   *finde_knotenkubus(), *kk1, *kk2;
   struct wortpaar      *alf, *pre, *sub;

   pre = prewp;
   kk1 = kubus;
   while ( pre != NULL )
   {
      alf = alfwp;
      ke1 = kk1->knotenebene;
      while ( alf != NULL )
      {
         sub = subwp;
         kl1 = ke1->knotenliste;
         while ( sub != NULL )
         {
            subkno1   = sub->akzept;
            rikno1    = kl1->knoten;
            rikan     = rikno1->kante;

            /* bestimme uebergaenge rikan fuer rikno1 */
            for ( sig = sigma; sig != NULL; sig = sig->naechster )
            {
               /* wort = pre-links.alf-links.sub-links.sig-buchstabe */
               len = 0;

               if ( pre->links[0] != LEERWORT )
               for ( i = 0; pre->links[i] != '\0'; i++, len++ )
                  wort[len] = pre->links[i];

               if ( alf->links[0] != LEERWORT )
               for ( i = 0; alf->links[i] != '\0'; i++, len++ )
                  wort[len] = alf->links[i];

               /* die erste reduktion muss innerhalb von pre.alf greifen */
               match = len;

               if ( sub->links[0] != LEERWORT )
               for ( i = 0; ( sub->links[i]!='\0' )&&(len<MAXLEN); i++, len++ )
                  wort[len] = sub->links[i];

               if ( len == MAXLEN )
               {
                  (void)printf( "maximale Wortlaenge ueberschritten -" );
                  (void)printf( "P R O G R A M M A B B R U C H ! ! !\n" );
                  exit( 0 );
               }

               wort[len]   = sig->buchstabe;
               wort[len+1] = '\0';

               /* test1 : sub.ch in sub(regel)? */
               kante = finde_kante_mb( subkno1->kante, wort[len] );
               if ( kante != NULL )
               {
                  subkno2 = kante->knoten;
                  if ( (subkno2->index) & SUB )
                  {
                     kl2    = finde_knotenliste( ke1->knotenliste, subkno2 );
                     rikno2 = kl2->knoten;
                     rikan  = mache_kante( wort[len], rikno2, rikan );
                  }

               } /* if kante */

               /* test2 : wort suffix-reduzibel mit l-->r und |l|>|sub|+1,
                          match mit |pre.alf| initialisiert */
               while ( match > 0 )
               {
                  /* ist wort an einer position kleiner als match suffix-
                     reduzibel modulo des reduzierten systems R0, so reduziere
                     wort dort und gebe die position retour */
                  match = ersetze_vh( wort, revdom, match );

                  if ( match >= 0 )
                  {
                     /* finde pre-knoten in pas, wort[match] = r */
                     prekno = pas->wurzel;
                     for ( i = 0; i < match; i++ )
                     {
                         kante  = finde_kante_mb( prekno->kante, wort[i] );
                         prekno = kante->knoten;
                     }
   
                     /* finde alf-knoten in pas */
                     alfkno = pas->wurzel;
                     if ( wort[match] != '\0' )
                     {
                        kante  = finde_kante_mb( alfkno->kante, wort[match] );
                        alfkno = kante->knoten;
                     }
                     else
                        match = 0;
   
                     /* sub-knoten ist die wurzel, da neues sub leer ist */
                     subkno2 = pas->wurzel;
   
                     /* suche zugehoerigen ri-knoten rikno2 */
                     kk2    = finde_knotenkubus( kubus, prekno );
                     ke2    = finde_knotenebene( kk2->knotenebene, alfkno );
                     kl2    = finde_knotenliste( ke2->knotenliste, subkno2 );
                     rikno2 = kl2->knoten;
   
                     /* mache uebergang von rikno1 mit ch nach rikno2 */
                     rikan = mache_kante( sig->buchstabe, rikno2, rikan );
   
                  } /* if match */

               } /* while match */

            } /* for sig */

            rikno1->kante = rikan;
            sub           = sub->naechster;
            kl1           = kl1->naechster;

         } /* while sub */

         alf = alf->naechster;
         ke1 = ke1->naechster;

      } /* while alf */

      pre = pre->naechster;
      kk1 = kk1->naechster;

   } /* while pre */

   return ( kubus );

} /*** init_ri_kanten ***/

struct automat *entferne_sackgassen( nea1 )
   struct automat   *nea1;
{
   struct automat       *mache_automat(), *loesche_automat(), *nea2;
   struct kante         *mache_kante(), *loesche_kante_mk(), *kan1, *kan2;
   struct knoten        *loesche_knoten(), *mache_knoten(), *kno1, *kno2;
   struct knotenliste   *mache_knotenliste(), *finde_knotenliste(), *kl1, *kl2;
   struct stack         *mache_stack(), *loesche_stack(), *stack, *st;
   char                 ch;
   int                  anzakz;

   /* bilde nea2, er ist nea1 mit gedrehten kanten,wobei akzeptierende */
   /* nea1-knoten der nea2-wurzel entsprechen */
   nea2   = mache_automat();
   kl2    = NULL;
   kan2   = NULL;
   stack  = NULL;
   anzakz = 0;

   /* bilde knoten von nea2 in korrespondenz */
   nea2->wurzel = mache_knoten( 0, 0, kan2 );
   for ( kl1 = nea1->alleknoten; kl1 != NULL; kl1 = kl1->naechster )
   {
      if ( kl1->keyknoten->akzept == 0 )
         kno2 = mache_knoten( 0, -1, kan2 );
      else
      {
         kno2   = nea2->wurzel;
         anzakz = anzakz + 1;
      }
      kl2         = mache_knotenliste( kno2, kl1->keyknoten, kl2 );
      kl1->knoten = kno2;
   }
   nea2->alleknoten = kl2;

   if ( anzakz == 0 )
   {
      nea2->wurzel = loesche_knoten( nea2->wurzel );
      nea1 = loesche_automat( nea1 );
      nea2 = loesche_automat( nea2 );
      return( nea1 );
   }

   /* kopiere kanten von nea1 umgedreht auf nea2 */
   for ( kl2 = nea2->alleknoten; kl2 != NULL; kl2 = kl2->naechster )
   {
      kno1 = kl2->knoten;
      for ( kan1 = kno1->kante; kan1 != NULL; kan1 = kan1->naechster )
      {
         kno1 = kan1->knoten;
         ch   = kan1->buchstabe;
         kl1  = finde_knotenliste( nea1->alleknoten, kno1 );
         kno2 = kl1->knoten;
         kno2->kante = mache_kante( ch, kl2->keyknoten, kno2->kante );
      }
   }
   /* bestimme alle von stack-knoten aus erreichbare nea2-knoten, */
   /* setze deren index auf 0, andere indices bleiben auf -1 */
   stack = mache_stack( nea2->wurzel, nea2->wurzel->kante, stack );
   while (stack != NULL )
   {
      kan2 = stack->kante;
      if ( kan2 != NULL )
      {
         kno2 = kan2->knoten;
         if ( kno2->index != 0 )
         {
            kno2->index = 0;
            stack       = mache_stack( kno2, kno2->kante, stack );
         }
         else
            stack->kante = stack->kante->naechster;
      }
      else
      {
         stack = loesche_stack( stack );
         if ( stack != NULL )
            stack->kante = stack->kante->naechster;
      }
   } /* while stack */

   /* uebernehme indices der nea2-knoten auf zugehoerige nea1-knoten */
   /* entferne danach nea2 */
   for ( kl1 = nea1->alleknoten; kl1 != NULL; kl1 = kl1->naechster )
   {
      kl1->keyknoten->index = kl1->knoten->index;
      kl1->knoten           = NULL;
   }
   nea2 = loesche_automat( nea2 );

   /* unterbreche verbindungen zwischen 0- und -1-knoten in nea1 */
   for ( kl1 = nea1->alleknoten; kl1 != NULL; kl1 = kl1->naechster )
   {
      kno1 = kl1->keyknoten;
      if ( kno1->index == 0 )
      {
         kan1 = kno1->kante;
         while ( kan1 != NULL )
         {
            kno2 = kan1->knoten;   /* kno2 ist diesmal ein nea1-knoten */
            kan1 = kan1->naechster;
            if ( kno2->index < 0 )
               kno1->kante = loesche_kante_mk( kno1->kante, kno2 );
         }
      }
   }
   return( nea1 );

} /*** entferne_sackgassen ***/

struct automat *ordne_automat( nea )
   struct automat   *nea;
{
   struct automat       *loesche_automat();
   struct knoten        *loesche_knoten();
   struct knotenliste   *loesche_knotenliste();
   struct knotenliste   *klalt, *klneu;

   if ( nea == NULL ) return( nea );

   while ( nea->alleknoten->keyknoten->index < 0 )
   {
      nea->alleknoten->keyknoten = loesche_knoten
                                   ( nea->alleknoten->keyknoten );
      nea->alleknoten = loesche_knotenliste( nea->alleknoten,
                                             nea->alleknoten->keyknoten );
   }
   klalt = nea->alleknoten;

   if ( klalt == NULL )
   {
      nea = loesche_automat( nea );
      return( nea );
   }
   klneu = nea->alleknoten->naechster;

   while ( klneu != NULL )
   {
      if ( klneu->keyknoten->index < 0 )
      {
         klneu->keyknoten = loesche_knoten( klneu->keyknoten );
         klneu            = loesche_knotenliste( klneu, klneu->keyknoten );
         klalt->naechster = klneu;
      }
      else
      {
         klalt = klneu;
         klneu = klneu->naechster;
      }
   }

   return( nea );

} /*** ordne_automat ***/

struct knotenliste *knoten_uebernahme( wurzel, kubus )
   struct knoten        *wurzel;
   struct knotenkubus   *kubus;

   /* uebernehme alle von der wurzel erreichbare knoten, loese kubus auf,
      uebernommene knoten werden mit index=0 markiert */
{
   struct kante         *loesche_kante_mb(), *kante;
   struct knoten        *loesche_knoten(), *kno, *knodum;
   struct knotenebene   *loesche_knotenebene(), *ke;
   struct knotenliste   *loesche_knotenliste(), *mache_knotenliste(),
                        *liste, *kl;
   struct knotenkubus   *loesche_knotenkubus(), *kk;
   struct stack         *loesche_stack(), *mache_stack(), *stack;

   liste         = NULL;
   knodum        = NULL;
   stack         = NULL;
   wurzel->index = 0;
   liste         = mache_knotenliste( wurzel, knodum, liste );
   stack         = mache_stack( wurzel, wurzel->kante, stack );

   while ( stack != NULL )
   {
      kante = stack->kante;
      if ( kante != NULL )
      {
         kno = kante->knoten;
         if ( kno->index != 0 )
         {
            kno->index = 0;
            liste      = mache_knotenliste( kno, knodum, liste );
            stack      = mache_stack( kno, kno->kante, stack );
         }
         else
            stack->kante = stack->kante->naechster;
      }
      else
      {
         stack = loesche_stack( stack );
         if ( stack != NULL )
            stack->kante = stack->kante->naechster;
      }
   } /* while stack */

   /* entferne kubus, loesche ueberfluessige ri-knoten */
   for ( kk = kubus; kk != NULL; /* nix */ )
   {
      for ( ke = kk->knotenebene; ke != NULL; /* nix */ )
      {
         for ( kl = ke->knotenliste; kl != NULL; /* nix */ )
         {
            if ( kl->knoten->index != 0 )
            {
/***
               for ( kante = kl->knoten->kante; kante != NULL;  )
                  kante = loesche_kante_mb( kante, kante->buchstabe );
***/
               kl->knoten = loesche_knoten( kl->knoten );
            }
            kl = loesche_knotenliste( kl, kl->keyknoten );

         } /* for kl */

         ke = loesche_knotenebene( ke, ke->keyknoten );

      } /* for ke */

      kk = loesche_knotenkubus( kk, kk->keyknoten );

   } /* for kk */

   return ( liste );

} /*** knoten_uebernahme ***/

struct automat *reversdomain( R0 )
   struct wortpaar *R0;

   /* baue einen dea revdom, der die linken regelseiten eines reduzierten
      systems regel in umgekehrter lesart akzeptiert, an die jeweiligen
      akzeptoren baue eine kante nach nirgendwo an, die die zugehoerige
      rechte regelseite repraesentieren soll */
{
   char                 ch;
   int                  len, i;
   struct automat       *mache_automat(), *revdom;
   struct kante         *mache_kante(), *kante;
   struct knoten        *mache_knoten(), *knoten, *neukno;
   struct knotenliste   *mache_knotenliste();
   struct wortpaar      *reg;

   kante          = NULL;
   neukno         = NULL;
   revdom         = mache_automat();
   revdom->wurzel = mache_knoten( 0, 0, kante );
   revdom->alleknoten = mache_knotenliste( revdom->wurzel, neukno,
                                           revdom->alleknoten );

   for ( reg = R0; reg != NULL; reg = reg->naechster )
   {
      knoten = revdom->wurzel;

      /* finde ende von reg->links  */
      for ( len = 0; reg->links[len] != '\0'; len++ ) /*nix*/;

      /* baue reg->links rueckwaerts in revdom ein */
      for ( i = len-1; i >= 0; i-- )
      {
         ch    = reg->links[i];
         kante = finde_kante_mb( knoten->kante, ch );

         if ( kante != NULL )
            knoten = kante->knoten;
         else
         {
            neukno        = mache_knoten( 0, 0, kante );
            knoten->kante = mache_kante( ch, neukno, knoten->kante );
            knoten        = NULL;
            revdom->alleknoten = mache_knotenliste
                                 ( neukno, knoten, revdom->alleknoten );
            knoten = neukno;

         } /* else */

      } /* for i */

      /* behandle endknoten und rechte seite */
      knoten->akzept = 1;
      ch             = reg->rechts[0];
      neukno         = NULL;
      knoten->kante  = mache_kante( ch, neukno, knoten->kante );

   } /* for reg */

   return( revdom );

} /*** reversdomain */

int ersetze_vh( wort, revdom, maxpos )
   char             wort[MAXLEN];
   struct automat   *revdom;
   int              maxpos;

   /* ist wort an einer position kleiner als maxpos suffix-reduzibel modulo
      des reduzierten in revdom umgekehrt repraensierten systems R0, so
      reduziere wort dort und gebe die position retour */
{
   char                 ch;
   int                  match, len;
   struct kante         *finde_kante_mb(), *kante;
   struct knoten        *knoten;

   /* finde ende von wort */
   for ( len = 0; wort[len] != '\0'; len++ )
      /* nix */;

   match  = -1;
   knoten = revdom->wurzel;
   do
   {
      len   = len - 1;
      kante = finde_kante_mb( knoten->kante, wort[len] );
      if ( kante == NULL )
         len = 0;
      else
      {
         knoten = kante->knoten;
         if ( knoten->akzept == 1 )
         if ( len < maxpos )
         {
            match = len;
            len   = 0;
            ch    = knoten->kante->buchstabe;
            if (( ch == LEERWORT )&&( match > 0 ))
               wort[match] = '\0';
            else
            {
               wort[match]   = ch;
               wort[match+1] = '\0';
            }

         } /* if knoten if len */
         else
            len = 0;

      } /* else kante */

   } while ( len > 0 );

   return( match );

} /*** ersetze_vh ***/

struct wortpaar *pas_alf( pas, sigma )
   struct automat    *pas;
   struct alphabet   *sigma;

   /* pas beinhaltet zu beginn nichts, ergaenze pfade fuer sigma0,
      konstruiere wortpaarliste ( a, LEERWORT, akzept ) fuer sigma0 */
{
   char                  alfli[MAXLEN], alfre[MAXLEN];
   struct alphabet       *sig;
   struct kante          *mache_kante(), *kandum;
   struct knoten         *mache_knoten(), *knodum, *alfkno;
   struct knotenliste    *mache_knotenliste();
   struct wortpaar       *mache_wortpaar(), *alfwp;

   alfre[0] = LEERWORT;
   alfre[1] = '\0';
   alfli[1] = '\0';
   kandum = NULL;
   knodum = NULL;
   alfwp  = NULL;
   pas->wurzel     = mache_knoten( 0, ALF, kandum );
   pas->alleknoten = mache_knotenliste( pas->wurzel, knodum, pas->alleknoten );

   for ( sig = sigma; sig != NULL; sig = sig->naechster )
   {
      alfli[0]           = sig->buchstabe;
      alfkno             = mache_knoten( 0, ALF, kandum );
      pas->wurzel->kante = mache_kante( alfli[0], alfkno, pas->wurzel->kante );
      pas->alleknoten    = mache_knotenliste( alfkno, knodum, pas->alleknoten );
      alfwp              = mache_wortpaar( alfli, alfre, alfkno, alfwp );

   } /* for sig */

   pas->wurzel->kante = mache_kante( alfre[0], pas->wurzel, pas->wurzel->kante);
   alfwp              = mache_wortpaar( alfre, alfre, pas->wurzel, alfwp );

   return( alfwp );

} /*** pas_alf ***/

struct wortpaar *pas_sub( pas, R0 )
   struct automat    *pas;
   struct wortpaar   *R0;

   /* pas beinhaltet zu beginn die wurzel und pfade fuer sigma0, ergaenze pfade
      fuer sub(R0), konstruiere wortpaarliste ( sub, LEERWORT, akzept ) fuer
      sub(R0) */
{
   char                  subli[MAXLEN], subre[MAXLEN];
   int                   i, j, k;
   struct kante          *finde_kante_mb(), *mache_kante(), *kandum, *subkan;
   struct knoten         *mache_knoten(), *knodum, *subkno1, *subkno2;
   struct knotenliste    *mache_knotenliste();
   struct wortpaar       *mache_wortpaar(), *wopa, *subwp;

   subre[0] = LEERWORT;
   subre[1] = '\0';
   kandum = NULL;
   knodum = NULL;
   subwp  = NULL;

   /* mache pfade fuer alle echten infixe linker seiten von R0 */
   for ( wopa = R0; wopa != NULL; wopa = wopa->naechster )
   {
      if ( wopa->links[1] != '\0' )
      for ( i = 1; wopa->links[i+1] != '\0'; i++ )
      {
         subkno1  = pas->wurzel;
         subli[0] = '\0';

         for ( j = i, k = 0; wopa->links[j+1] != '\0'; j++, k++ )
         {
            subli[k]   = wopa->links[j];
            subli[k+1] = '\0';
            subkan     = finde_kante_mb( subkno1->kante, subli[k] );

            if ( subkan == NULL )
            {
               subkno2         = mache_knoten( 0, SUB, kandum );
               subkno1->kante  = mache_kante(subli[k], subkno2, subkno1->kante);
               pas->alleknoten = mache_knotenliste( subkno2, knodum,
                                                    pas->alleknoten );
               subwp = mache_wortpaar( subli, subre, subkno2, subwp );
            }
            else
            {
               subkno2 = subkan->knoten;
               if ( !( subkno2->index & SUB ) )
               {
                  subkno2->index = subkno2->index + SUB;
                  subwp = mache_wortpaar( subli, subre, subkno2, subwp );
               }
            }

            subkno1 = subkno2;

         } /* for j */

      } /* if-for i */

   } /* for wopa */

   subwp              = mache_wortpaar( subre, subre, pas->wurzel, subwp );
   pas->wurzel->index = pas->wurzel->index + SUB;

   return( subwp );

} /*** pas_sub ***/

struct wortpaar *pas_pre( pas, wort )
   struct automat    *pas;
   char              wort[MAXLEN];

   /* pas beinhaltet zu beginn die wurzel, pfade fuer sigma0 und sub(R0),
      ergaenze pfade fuer pre(wort) konstruiere wortpaarliste
      ( pre, LEERWORT, akzept ) fuer pre(wort) */
{
   char                  preli[MAXLEN], prere[MAXLEN];
   int                   i;
   struct kante          *finde_kante_mb(), *mache_kante(), *kandum, *prekan;
   struct knoten         *mache_knoten(), *knodum, *prekno1, *prekno2;
   struct knotenliste    *mache_knotenliste();
   struct wortpaar       *mache_wortpaar(), *prewp;

   prere[0]       = LEERWORT;
   prere[1]       = '\0';
   preli[0]       = '\0';
   kandum         = NULL;
   knodum         = NULL;
   prewp          = NULL;
   prewp          = mache_wortpaar( prere, prere, pas->wurzel, prewp );
   prekno1        = pas->wurzel;
   prekno1->index = prekno1->index + PRE;

   /* mache pfad fuer alle echten praefixe wort */
   for ( i = 0; wort[i+1] != '\0'; i++ )
   {
      preli[i]   = wort[i];
      preli[i+1] = '\0';
      prekan     = finde_kante_mb( prekno1->kante, preli[i] );

      if ( prekan == NULL )
      {
         prekno2         = mache_knoten( 0, PRE, kandum );
         prekno1->kante  = mache_kante( preli[i], prekno2, prekno1->kante );
         pas->alleknoten = mache_knotenliste( prekno2, knodum, pas->alleknoten);
      }
      else
      {
         prekno2        = prekan->knoten;
         prekno2->index = prekno2->index + PRE;
      }

      prewp   = mache_wortpaar( preli, prere, prekno2, prewp );
      prekno1 = prekno2;

   } /* for i */

   return( prewp );

} /*** pas_pre ***/

struct wortpaar *loesche_pas_sub( pas, subwp )
   struct automat    *pas;
   struct wortpaar   *subwp;

   /* entferne alle reinen sub-knoten und kanten dahin aus pas, loesche subwp */
{
   struct kante          *loesche_kante_mk(), *subkan;
   struct knoten         *loesche_knoten(), *subkno;
   struct knotenliste    *loesche_knotenliste();
   struct wortpaar       *loesche_regelsystem();

   /* zu loeschende knoten stehen am anfang von pas->alleknoten, erste kante
      an der pas-wurzel ist der epsilon-uebergang */

   pas->wurzel->index = pas->wurzel->index - SUB;

   for ( subkan = pas->wurzel->kante->naechster;
         subkan != NULL; subkan = subkan->naechster)
   {
      subkno = subkan->knoten;
      if ( subkno->index & SUB )
         subkno->index = subkno->index - SUB;
      while ( subkno->kante != NULL )
         subkno->kante = loesche_kante_mk( subkno->kante,
                                           subkno->kante->knoten );
   }

   subkno = pas->alleknoten->keyknoten;

   while ( subkno->index == SUB )
   {
      pas->alleknoten = loesche_knotenliste( pas->alleknoten, subkno );
/***
      while ( subkno->kante != NULL )
         subkno->kante = loesche_kante_mk( subkno->kante,
                                           subkno->kante->knoten );
***/
      subkno = loesche_knoten( subkno );
      subkno = pas->alleknoten->keyknoten;
   }

   subwp = loesche_regelsystem( subwp );

   return( subwp );

} /*** loesche_pas_sub ***/

struct wortpaar *loesche_pas_pre( pas, prewp )
   struct automat    *pas;
   struct wortpaar   *prewp;

   /* entferne alle reinen pre-knoten und kanten dahin aus pas, loesche prewp */
{
   int                   flagge;
   struct kante          *loesche_kante_mk();
   struct knoten         *loesche_knoten(), *prekno;
   struct knotenliste    *loesche_knotenliste();
   struct wortpaar       *loesche_wortpaar();

   flagge = 0;

   /* die erste linke seite in prewp ist die laengeste derer, reine pre-knoten
      stehen am anfang von pas-alleknoten, pre-kanten am anfang der kantenliste
      eines betreffenden knotens */
   while ( prewp != NULL )
   {
      prekno = prewp->akzept;
      if ( prekno->index == PRE )
      {
/***
         while ( prekno->kante != NULL )
            prekno->kante = loesche_kante_mk( prekno->kante,
                                              prekno->kante->knoten );
***/
         pas->alleknoten = loesche_knotenliste( pas->alleknoten, prekno );
         prekno          = loesche_knoten( prekno );
         flagge          = 1;
      }
      else
      {
         if ( flagge == 1 )
         {
            prekno->kante = loesche_kante_mk( prekno->kante,
                                              prekno->kante->knoten );
            flagge = 0;
         }
         prekno->index = prekno->index - PRE;         
      }
      prewp = loesche_wortpaar( prewp, prewp );

   } /* while prewp */

   return( prewp );

} /*** loesche_pas_pre ***/

